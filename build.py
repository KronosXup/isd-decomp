#!/usr/bin/env python3
"""Build the restored VC9 solution from source. Only the separately checked ICO is needed here."""

import argparse
import shutil
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent / "tools"))
from library import dxlib, native_archives
from prepare import prepare
from shared import ROOT, dump, file_hash, fresh, inventory, require
from solution import check_icon, stage
from vs2008 import project
from winbuild import Windows, check_kit


def rebuild(kit, output, icon, jobs=4, baseline=False):
    require(1 <= jobs <= 32, "并行数应介于 1 和 32")
    icon_bytes = check_icon(icon.read_bytes())
    out = fresh(output)
    record = {
        "kit_manifest": check_kit(kit),
        "baseline": baseline,
        "icon_sha256": file_hash(icon),
        "solution": file_hash(ROOT / "Illusion.sln"),
        "build_driver": file_hash(ROOT / "build.py"),
        "inputs": {folder: inventory(ROOT / folder) for folder in ("Illusion", "toolchain", "tools")},
    }
    dump(out / "sources.json", record)
    with Windows(kit, out) as win:
        dx = dxlib(win, jobs)
        shutil.copytree(dx, out / "dx")
        profile = None
        if not baseline:
            profile = out / "compat"
            details = native_archives(win, dx, kit, profile)
            dump(out / "symbols.json", details)
            print(
                f"输入库符号  {len(details['libraries'])} 个库，"
                f"{details['changed_members']} 个成员，{details['groups']} 组",
                flush=True,
            )
        solution = stage(out / "VS2008", kit, dx, profile, icon=icon_bytes)
        raw = project(win, out, solution)
    if not baseline:
        from finish import finish

        finish(out, raw)
    dump(out / "outputs.json", inventory(out))


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cmds = cli.add_subparsers(dest="command", required=True)
    install = cmds.add_parser("prepare", help="展开已核对的 SDK、编译器、DxLib 归档")
    install.add_argument("--archives", type=Path, required=True)
    install.add_argument("--kit", type=Path, required=True)
    install.add_argument("--sevenzip", type=Path)
    install.add_argument("--download", action="store_true", help="仅从官方地址下载缺失的包")
    for name, description in [("build", "完整复编"), ("baseline", "保留原始静态库，不处理构建标识")]:
        build = cmds.add_parser(name, help=description)
        build.add_argument("--icon", type=Path, required=True, help="单独核验的本地 ICO")
        build.add_argument("--kit", type=Path, required=True)
        build.add_argument("--out", type=Path, required=True)
        build.add_argument("-j", "--jobs", type=int, default=4)
    args = cli.parse_args()
    if args.command == "prepare":
        prepare(args.archives, args.kit, args.sevenzip, args.download)
    else:
        rebuild(args.kit.resolve(), args.out, args.icon, args.jobs, args.command == "baseline")


if __name__ == "__main__":
    main()
