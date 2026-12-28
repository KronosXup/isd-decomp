"""Make a fresh VCBuild process with no access to the original or previous object files."""

import shutil
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZipFile

import ordlookup
import pefile
from shared import ROOT, dump, file_hash, fresh, require
from solution import check_solution, order_file
from winbuild import check_kit

WORKER = (
    "build.py",
    "tools/shared.py",
    "tools/solution.py",
    "tools/vs2008.py",
    "tools/winbuild.py",
    "evidence/solution.sha256",
    "toolchain/game-order.txt",
)


def isolated(kit, project, out):
    require(shutil.which("bwrap"), "需要 bubblewrap")
    python = Path(sys.executable).resolve()
    require(python.is_relative_to("/usr"), "请使用 /usr 下的 Python 3.11+ 或由它创建的 venv")
    check_solution(project)
    check_kit(kit)
    out = fresh(out)
    args = ["bwrap", "--die-with-parent", "--unshare-all", "--clearenv"]

    def bind(src, dst):
        args.extend(["--ro-bind", str(src), str(dst)])

    bind("/usr", "/usr")
    for name in ("/bin", "/sbin", "/lib", "/lib64"):
        p = Path(name)
        if p.is_symlink():
            args.extend(["--symlink", str(p.readlink()), name])
        elif p.is_dir():
            bind(p, p)
    for name in ("/etc/ld.so.cache", "/etc/fonts", "/etc/passwd", "/etc/group"):
        if Path(name).exists():
            bind(name, name)
    args.extend(
        [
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
            "--dir",
            "/run",
        ]
    )
    for k, v in {
        "HOME": "/tmp/home",
        "USER": "builder",
        "PATH": "/usr/bin:/bin",
        "LC_ALL": "C.UTF-8",
        "TMPDIR": "/tmp",
    }.items():
        args.extend(["--setenv", k, v])
    with TemporaryDirectory() as tmp:
        deps = Path(tmp)
        shutil.copyfile(pefile.__file__, deps / "pefile.py")
        shutil.copytree(
            Path(ordlookup.__file__).parent,
            deps / "ordlookup",
            ignore=shutil.ignore_patterns("__pycache__"),
        )
        bind(deps, "/deps")
        for name in WORKER:
            bind(ROOT / name, "/src/" + name)
        bind(kit / "vc9", "/kit/vc9")
        bind(kit / "sdk", "/kit/sdk")
        bind(project, "/project")
        args.extend(
            ["--bind", str(out), "/out", "--chdir", "/src", str(python), "-IB", "/src/build.py"]
        )
        subprocess.run(args, check=True)
    check_kit(kit)
    check_solution(project)
    dump(
        out / "isolation.json",
        {
            "worker": {n: file_hash(ROOT / n) for n in WORKER},
            "reference_mounted": False,
            "network": False,
            "sound_device": False,
            "wine_pdb_provider": "VC9 SP1 mspdbcore.dll as mspdb80.dll in the temporary prefix",
        },
    )


def unpack_project(archive, dest):
    """Unpack only the known project members, never archive-provided destination paths."""
    from solution import expected

    dest = fresh(dest)
    with ZipFile(archive) as z:
        names = ["★Illusion/" + name for name in expected()]
        require(sorted(z.namelist()) == sorted(names + ["order.txt"]), "VS2008 ZIP 文件清单不符")
        require(z.read("order.txt") == order_file(), "ZIP 内的排序表有误")
        for name in expected():
            target = dest / name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(z.read("★Illusion/" + name))
    check_solution(dest)
    return dest
