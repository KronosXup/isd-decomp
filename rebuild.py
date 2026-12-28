#!/usr/bin/env python3
"""从用户自备的 ISD_v130.zip 出发，在两个独立环境中编译并逐字节复验。"""

import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path
from tempfile import mkdtemp
from zipfile import BadZipFile

ROOT = Path(__file__).resolve().parent
sys.path[:0] = [str(ROOT), str(ROOT / "tools"), str(ROOT / "checks")]
sys.dont_write_bytecode = True

from prepare import vendor_files
from shared import TARGET_SHA256, TARGET_SIZE, dump, file_hash, fresh, require


def options():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--original", type=Path, required=True, help="本机自备的 ISD_v130.zip")
    parser.add_argument(
        "--archives", type=Path, default=ROOT / ".local/archives", help="四份官方归档的目录"
    )
    parser.add_argument("--download", action="store_true", help="只从官方地址下载缺少的工具及 DxLib 归档")
    parser.add_argument("--out", type=Path, help="空输出目录，默认在 .local/runs 下新建目录")
    parser.add_argument("--sevenzip", type=Path, help="7zz 或 7z 路径")
    parser.add_argument("-j", "--jobs", type=int, default=4, help="DxLib 并行编译数，默认 4")
    parser.add_argument("--controls", action="store_true", help="增加原库、完整版和移动路径三项对照")
    parser.add_argument("--smoke", action="store_true", help="在隔离的 Xvfb 中静音检查开局、存档与重开")
    parser.add_argument("--xvfb-bin", type=Path, help="含 Xvfb、xvfb-run、xauth 的目录")
    return parser.parse_args()


def preflight(a):
    require(sys.version_info >= (3, 11), "需要 Python 3.11 或更高版本")
    require(
        sys.platform == "linux" and Path(sys.executable).resolve().is_relative_to("/usr"),
        "隔离构建需要 /usr 下的 Linux Python 或其 venv",
    )
    require(1 <= a.jobs <= 32, "-j 应为 1 至 32")
    require(a.smoke or not a.xvfb_bin, "--xvfb-bin 只配合 --smoke 使用")
    require(a.original.is_file(), "未找到用户自备的 ISD_v130.zip")
    if a.out is not None:
        require(not a.out.exists() or (a.out.is_dir() and not any(a.out.iterdir())), "请使用空输出目录")
    for binary in ("bwrap", "wine", "wineserver", "localedef", "cmp"):
        require(shutil.which(binary), "缺少 " + binary)
    archiver = a.sevenzip or shutil.which("7zz") or shutil.which("7z")
    require(
        archiver and Path(archiver).is_file() and os.access(archiver, os.X_OK),
        "需要 7-Zip，可用 --sevenzip 指定可执行文件",
    )
    if a.smoke:
        require(shutil.which("cc"), "静音测试需要 C 编译器")
        for name in ("Xvfb", "xvfb-run", "xauth"):
            binary = a.xvfb_bin / name if a.xvfb_bin else shutil.which(name)
            require(binary and os.access(binary, os.X_OK), "静音测试缺少 " + name)
    return Path(archiver).resolve()


def run(a):
    archiver = preflight(a)
    try:
        import pefile
    except ModuleNotFoundError as e:
        raise ValueError(
            "需要 pefile，请在当前 Python 环境执行 python -m pip install -r requirements.txt"
        ) from e
    require(pefile.__version__ == "2024.8.26", "请安装 requirements.txt 中固定的 pefile 版本")
    from original import icon_from_zip, reference

    from cold import isolated

    # All reads of the game data happen outside the compilation namespaces.
    icon = icon_from_zip(a.original)
    print("已核验 1.30 程序，提取图标", len(icon), "字节", flush=True)
    archives = vendor_files(a.archives, a.download)
    if a.out is None:
        parent = ROOT / ".local/runs"
        parent.mkdir(parents=True, exist_ok=True)
        out = Path(mkdtemp(prefix="isd-", dir=parent))
    else:
        out = fresh(a.out.resolve())
    print("本次本地输出", out, flush=True)
    isolated(archives, out, archiver, a.jobs, controls=a.controls, icon=icon)

    def invoke(script, log, *args):
        with (out / log).open("xb") as output:
            proc = subprocess.run(
                [sys.executable, "-IB", ROOT / script, *args],
                stdout=output,
                stderr=subprocess.STDOUT,
                check=False,
            )
        lines = (out / log).read_text(encoding="utf-8", errors="replace").splitlines()
        if proc.returncode:
            print("\n".join(lines[-30:]), file=sys.stderr)
            raise ValueError(f"{script} 未通过，见 {out / log}")
        print("\n".join(lines[-4:] if script.startswith("test_") else lines), flush=True)

    common = [
        "--original",
        a.original,
        "--kit",
        out / "kit",
        "--build",
        out / "build",
        "--direct",
        out / "direct",
    ]
    if a.controls:
        common.append("--controls")
    invoke("verify.py", "verify.log", *common, "--json", out / "comparison.json")
    comparison = json.loads((out / "comparison.json").read_text(encoding="utf-8"))
    ref = reference(a.original)
    for name in ("build", "direct"):
        path = out / name / "Release/Illusion.exe"
        stage = (comparison if name == "build" else comparison["direct"])["stages"]["release"]
        require(
            stage["ignored_ranges"] == []
            and stage["different_positions"] == 0
            and path.stat().st_size == TARGET_SIZE
            and file_hash(path) == TARGET_SHA256,
            name + " 整文件验收失败",
        )
        subprocess.run(["cmp", "-", path], input=ref, check=True)
    invoke("test_phase12.py", "tests.log", *common, "-v")
    if a.smoke:
        check = ["--original", a.original, "--build", out / "build", "--out", out / "smoke"]
        if a.controls:
            check.append("--projects")
        if a.xvfb_bin:
            check.extend(["--xvfb-bin", a.xvfb_bin.resolve()])
        invoke("checks/smoke.py", "smoke.log", *check)
    dump(
        out / "passed.json",
        {
            "target_sha256": TARGET_SHA256,
            "bytes": TARGET_SIZE,
            "ignored_ranges": [],
            "cmp_equal": ["build", "direct"],
            "regression": True,
            "controls": a.controls,
            "smoke": a.smoke,
            "comparison_sha256": file_hash(out / "comparison.json"),
            "private_project_sha256": file_hash(out / "ISD-1.30-VS2008.zip"),
        },
    )
    print("两份最终副本均与原版逐字节一致，零忽略。")
    print("本机工程", out / "build/VS2008/Illusion.sln")
    print("比较记录", out / "comparison.json")


if __name__ == "__main__":
    try:
        run(options())
    except (ValueError, OSError, BadZipFile, subprocess.CalledProcessError) as e:
        sys.exit(f"复编停止，已有文件保留。{e}")
