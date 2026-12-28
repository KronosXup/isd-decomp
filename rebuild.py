#!/usr/bin/env python3
"""Rebuild ISD!! 1.30, verify all bytes and retain raw outputs."""

import argparse
import subprocess
import sys
from pathlib import Path
from tempfile import mkdtemp
from zipfile import BadZipFile

ROOT = Path(__file__).resolve().parent
sys.path[:0] = [str(ROOT), str(ROOT / "tools"), str(ROOT / "checks")]
from finish import finish
from guest import export_kit, import_build
from identity import restore
from original import icon_from_zip, reference
from prepare import prepare
from shared import TARGET_SHA256, digest, dump, file_hash, fresh, require
from solution import stage

from cold import isolated, unpack_project
from package import pack
from verify import show, verify_build


def finalize(original, folder, kit, *, windows=False):
    native = (folder / "native/Illusion.exe").read_bytes()
    five = restore(native)
    (fresh(folder / "identity5") / "Illusion.exe").write_bytes(five)
    if windows:
        require(digest(five) == TARGET_SHA256, "Windows 除五项历史标识外仍有差异，请检查原始输出")
    else:
        dump(folder / "host.json", {"host": "wine"})
    finish(folder, native)
    result = verify_build(reference(original), folder, kit)
    show(result["stages"])
    dump(folder / "audit.json", result)
    return result


def run(a):
    if a.accept_windows:
        folder = a.accept_windows.resolve()
        target = folder / "windows-build"
        import_build(folder, a.results or folder / "windows/results.zip", target)
        finalize(a.original, target, folder / "kit", windows=True)
        return
    if a.out:
        folder = fresh(a.out)
    else:
        base = ROOT / ".local/runs"
        base.mkdir(parents=True, exist_ok=True)
        folder = Path(mkdtemp(dir=base, prefix="stock-"))
    print(f"本次输出 {folder}", flush=True)
    icon = icon_from_zip(a.original)
    kit = folder / "kit"
    prepare(a.archives, kit, a.sevenzip, a.download)
    source = stage(folder / "VS2008", kit, icon)
    archive = folder / "ISD-1.30-VS2008.zip"
    pack(archive, project=source)
    if a.windows or a.windows_only:
        export_kit(folder)
    if a.windows_only:
        return
    results = {}
    for label in ("build", "unpacked"):
        target = folder / label
        if label == "unpacked":
            source = unpack_project(archive, folder / "from-zip")
        isolated(kit, source, target)
        report = finalize(a.original, target, kit)
        results[label] = report["stages"]
    first = (folder / "build/Release/Illusion.exe").read_bytes()
    require((folder / "unpacked/Release/Illusion.exe").read_bytes() == first, "独立复编文件不一致")
    dump(folder / "comparison.json", {"project_sha256": file_hash(archive), "runs": results})
    if a.smoke:
        subprocess.run(
            [
                sys.executable,
                "-IB",
                str(ROOT / "checks/smoke.py"),
                "--original",
                str(a.original),
                "--build",
                str(folder / "build"),
                "--out",
                str(folder / "smoke"),
                *(["--xvfb-bin", str(a.xvfb_bin)] if a.xvfb_bin else []),
            ],
            check=True,
        )
    print("两次独立构建全部通过，报告见", folder / "comparison.json")


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--original", type=Path, required=True, help="自备 ISD_v130.zip")
    cli.add_argument("--archives", type=Path, default=ROOT / ".local/archives")
    cli.add_argument("--download", action="store_true", help="仅向官方站点请求缺失的工具包")
    cli.add_argument("--sevenzip", type=Path)
    cli.add_argument("--out", type=Path, help="新建或空目录")
    cli.add_argument("--smoke", action="store_true", help="隔离、静音的开局与重开测试")
    cli.add_argument("--xvfb-bin", type=Path)
    win = cli.add_mutually_exclusive_group()
    win.add_argument("--windows", action="store_true", help="同时准备 Windows 离线复编材料")
    win.add_argument("--windows-only", action="store_true", help="只打包 Windows 复编材料")
    win.add_argument("--accept-windows", type=Path, metavar="RUN", help="验收一次 Windows 构建")
    cli.add_argument("--results", type=Path, help="指定来宾导出的 results.zip")
    a = cli.parse_args()
    if a.xvfb_bin and not a.smoke:
        cli.error("--xvfb-bin 需要 --smoke")
    if a.results and not a.accept_windows:
        cli.error("--results 需要 --accept-windows")
    if a.accept_windows and (a.out or a.download or a.sevenzip or a.smoke):
        cli.error("验收 Windows 结果时只需 --original、--accept-windows 和可选的 --results")
    if a.windows_only and a.smoke:
        cli.error("--smoke 需要先完成本机 Wine 构建")
    try:
        run(a)
    except (OSError, ValueError, KeyError, BadZipFile, subprocess.CalledProcessError) as exc:
        sys.exit(str(exc))


if __name__ == "__main__":
    main()
