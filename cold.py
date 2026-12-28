#!/usr/bin/env python3
"""Rebuild offline in empty directories with no host home or reference archive."""

import argparse
import shutil
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZipFile

import ordlookup
import pefile

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / "tools"))
from finish import finish
from prepare import DX, PACKAGES
from shared import TARGET_SHA256, dump, file_hash, fresh, inventory, require
from solution import ICON_SHA256, check_icon

from package import pack


def selected():
    root = Path(__file__).resolve().parent
    yield root / "Illusion.sln", "Illusion.sln"
    yield root / "build.py", "build.py"
    yield root / "checks/direct.py", "checks/direct.py"
    for folder, extensions in {
        "Illusion": (".cpp", ".h", ".rc", ".vcproj"),
        "toolchain": (".tsv", ".txt"),
        "tools": (".py",),
    }.items():
        for path in sorted((root / folder).iterdir()):
            if path.suffix in extensions and path.is_file() and not path.is_symlink():
                yield path, folder + "/" + path.name


def isolated(archives, out, sevenzip, jobs, direct=True, controls=False, *, icon):
    archiver = sevenzip or shutil.which("7zz") or shutil.which("7z")
    require(archiver and shutil.which("bwrap"), "需要 bubblewrap 和 7zz 或 7z")
    f7 = Path(archiver).resolve()
    python = Path(sys.executable).resolve()
    require(python.is_relative_to("/usr"), "此隔离脚本需使用 /usr 下的 Python 或由它创建的 venv")
    out = fresh(out)
    files = {}
    with TemporaryDirectory() as temp:
        root = Path(temp)
        # The ZIP is never a sandbox input. Mount this authenticated icon as a
        # separate, read-only file for the game projects, not for preparation.
        resource = root / "Illusion.ico"
        resource.write_bytes(check_icon(icon))
        icon_mount = ["--ro-bind", str(resource), "/assets/Illusion.ico"]
        icon_arg = ["--icon", "/assets/Illusion.ico"]
        source = root / "source"
        for src, name in selected():
            (source / name).parent.mkdir(exist_ok=True, parents=True)
            shutil.copyfile(src, source / name)
            files[name] = file_hash(src)
        (root / "deps").mkdir()
        shutil.copyfile(pefile.__file__, root / "deps/pefile.py")
        shutil.copytree(
            Path(ordlookup.__file__).parent,
            root / "deps/ordlookup",
            ignore=shutil.ignore_patterns("__pycache__"),
        )
        base = ["bwrap", "--die-with-parent", "--unshare-all", "--clearenv", "--ro-bind", "/usr", "/usr"]
        for path in ("bin", "sbin", "lib", "lib64"):
            real = Path("/" + path)
            if real.is_symlink():
                base.extend(["--symlink", str(real.readlink()), str(real)])
            elif real.is_dir():
                base.extend(["--ro-bind", str(real), str(real)])
        for path in ("/etc/ld.so.cache", "/etc/fonts", "/etc/passwd", "/etc/group"):
            if Path(path).exists():
                base.extend(["--ro-bind", path, path])
        base += [
            "--proc",
            "/proc",
            "--dev",
            "/dev",
            "--tmpfs",
            "/tmp",
            "--dir",
            "/tmp/home",
            "--dir",
            "/var/tmp",
            "--ro-bind",
            str(source),
            "/src",
            "--ro-bind",
            str(root / "deps"),
            "/deps",
            "--chdir",
            "/src",
            "--setenv",
            "HOME",
            "/tmp/home",
            "--setenv",
            "USER",
            "local",
            "--setenv",
            "LOGNAME",
            "local",
            "--setenv",
            "LC_ALL",
            "C.UTF-8",
            "--setenv",
            "PATH",
            "/usr/bin:/bin",
            "--setenv",
            "PULSE_SERVER",
            "unix:/dev/null",
            "--setenv",
            "SDL_AUDIODRIVER",
            "dummy",
            "--setenv",
            "ALSOFT_DRIVERS",
            "null",
        ]
        run = [
            str(python),
            "-IB",
            "-c",
            "import sys,runpy;sys.path.insert(0,'/deps');runpy.run_path('/src/build.py',run_name='__main__')",
        ]
        kit = fresh(out / "kit")
        build = fresh(out / "build")
        tools = ["--ro-bind", str(f7), "/tools/7z"]
        if (f7.parent / "7z.so").exists():
            tools.extend(["--ro-bind", str(f7.parent / "7z.so"), "/tools/7z.so"])
        for leaf in PACKAGES:
            tools.extend(["--ro-bind", str((archives / leaf).resolve()), "/archives/" + leaf])
        print("隔离准备工具，输入仅含源码和四个官方归档", flush=True)
        subprocess.run(
            [
                *base,
                *tools,
                "--bind",
                str(kit),
                "/kit",
                *run,
                "prepare",
                "--kit",
                "/kit",
                "--archives",
                "/archives",
                "--sevenzip",
                "/tools/7z",
            ],
            check=True,
        )
        print("另起断网环境，构建目录为空，工具链只读", flush=True)
        subprocess.run(
            [
                *base,
                "--ro-bind",
                str(kit),
                "/kit",
                "--bind",
                str(build),
                "/out",
                *icon_mount,
                *run,
                "build",
                *icon_arg,
                "--kit",
                "/kit",
                "--out",
                "/out",
                "-j",
                str(jobs),
            ],
            check=True,
        )
        bundle = out / "ISD-1.30-VS2008.zip"
        pack(bundle, build / "VS2008")
        with ZipFile(bundle) as z:
            z.extractall(root / "extracted")
        portable = root / "extracted/★Illusion"
        require(inventory(portable) == inventory(build / "VS2008"), "解压后的工程内容不同")
        # Further builds can neither transform libraries nor restore identity.
        for name in (
            "tools/finish.py",
            "tools/identity.py",
            "tools/archives.py",
            "tools/comdat.py",
            "tools/symbols.py",
            "toolchain/icf.tsv",
        ):
            (source / name).unlink()
        if controls:
            baseline = fresh(out / "baseline")
            print("对照 1，用未处理符号的静态库重新编译", flush=True)
            subprocess.run(
                [
                    *base,
                    "--ro-bind",
                    str(kit),
                    "/kit",
                    "--bind",
                    str(baseline),
                    "/out",
                    *icon_mount,
                    *run,
                    "baseline",
                    *icon_arg,
                    "--kit",
                    "/kit",
                    "--out",
                    "/out",
                    "-j",
                    str(jobs),
                ],
                check=True,
            )
            full = fresh(out / "vendor")
            print("对照 2，直接使用官方完整开发库和 Bullet", flush=True)
            entry = source / "checks/vendor.py"
            shutil.copyfile(Path(__file__).resolve().parent / "checks/vendor.py", entry)
            vendor = [arg.replace("/src/build.py", "/src/checks/vendor.py") for arg in run]
            subprocess.run(
                [
                    *base,
                    *tools,
                    "--ro-bind",
                    str(kit),
                    "/kit",
                    "--bind",
                    str(full),
                    "/out",
                    *icon_mount,
                    *vendor,
                    *icon_arg,
                    "--kit",
                    "/kit",
                    "--out",
                    "/out",
                    "--package",
                    "/archives/" + DX,
                    "--sevenzip",
                    "/tools/7z",
                ],
                check=True,
            )
            entry.unlink()
        if direct:
            clean = fresh(out / "direct")
            # The sole project input is the ready-to-open VS2008 solution.
            runner = [arg.replace("/src/build.py", "/src/checks/direct.py") for arg in run]
            for name in ("build.py", "Illusion.sln", "tools/prepare.py", "tools/library.py"):
                (source / name).unlink()
            shutil.rmtree(source / "toolchain")
            shutil.rmtree(source / "Illusion")
            print("单独验证本机解决方案，不设置 LINK 诊断选项", flush=True)
            compiler = [
                *base,
                "--ro-bind",
                str(kit / "files.json"),
                "/kit/files.json",
                "--ro-bind",
                str(kit / "vc9"),
                "/kit/vc9",
                "--ro-bind",
                str(kit / "sdk"),
                "/kit/sdk",
                "--ro-bind",
                str(portable),
                "/project",
            ]
            args = [*runner, "--kit", "/kit", "--solution", "/project", "--out", "/out"]
            subprocess.run([*compiler, "--bind", str(clean), "/out", *args], check=True)
            if controls:
                print("对照 3，原样移动解决方案到普通目录再编译", flush=True)
                other = fresh(out / "relocated")
                subprocess.run([*compiler, "--bind", str(other), "/out", *args, "--relocated"], check=True)
                dump(other / "outputs.json", inventory(other))
            # The independent VCBuild sandbox has exited. Only now create a
            # separate comparison copy, preserving the entire native output.
            finish(clean, (clean / "native/Illusion.exe").read_bytes())
            dump(clean / "outputs.json", inventory(clean))
            require(file_hash(clean / "Release/Illusion.exe") == TARGET_SHA256, "独立工程复验失败")
    digest = file_hash(out / "build/Release/Illusion.exe")
    require(digest == TARGET_SHA256, "隔离构建未通过")
    dump(
        out / "isolation.json",
        {
            "network": False,
            "host_home": False,
            "host_audio": False,
            "prepared_from": {n: spec[2] for n, spec in PACKAGES.items()},
            "source_sha256": files,
            "compiled_with_readonly_kit": True,
            "reference_executable_input": False,
            "original_zip_mounted": False,
            "icon_sha256": ICON_SHA256,
            "icon_bytes": len(icon),
            "evidence_tables_mounted": False,
            "independent_solution": direct,
            "project_zip": file_hash(bundle),
            "build_controls": controls,
            "vendor_driver_sha256": file_hash(Path(__file__).resolve().parent / "checks/vendor.py")
            if controls
            else None,
            "direct_mounts": ["VS2008", "vc9", "sdk", "files.json"] if direct else [],
            "release_sha256": digest,
        },
    )
    print(out / "build/Release/Illusion.exe")


if __name__ == "__main__":
    sys.path.insert(0, str(Path(__file__).resolve().parent / "checks"))
    from original import icon_from_zip

    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--original", type=Path, required=True, help="从自备 ISD_v130.zip 单独读取图标")
    cli.add_argument("--archives", type=Path, required=True)
    cli.add_argument("--out", type=Path, required=True)
    cli.add_argument("--sevenzip", type=Path)
    cli.add_argument("-j", "--jobs", type=int, default=4)
    cli.add_argument("--single", action="store_true", help="跳过第二次仅解决方案验证")
    cli.add_argument(
        "--controls", action="store_true", help="增加不调整库符号、官方完整库和移动目录三项对照"
    )
    a = cli.parse_args()
    if a.controls and a.single:
        cli.error("--controls 需要启用独立解决方案构建")
    isolated(
        a.archives,
        a.out,
        a.sevenzip,
        a.jobs,
        direct=not a.single,
        controls=a.controls,
        icon=icon_from_zip(a.original),
    )
