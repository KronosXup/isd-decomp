#!/usr/bin/env python3
"""Control build with the complete VC 3.13d library and its Bullet dependencies."""

import argparse
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from prepare import DX, PACKAGES
from shared import dump, file_hash, fresh, inventory, require
from solution import HEADERS, stage
from vs2008 import project
from winbuild import Windows, check_kit


def build(kit, package, sevenzip, output, icon):
    require(file_hash(package) == PACKAGES[DX][2], "VC 开发包不同")
    check_kit(kit)
    out = fresh(output)
    src = stage(out / "VS2008", kit, kit / "dx/lib", icon=icon.read_bytes())
    vcproj = src / "Illusion/Illusion.vcproj"
    settings = vcproj.read_bytes()
    options = b";DX_NON_MODEL;DX_NON_BULLET_PHYSICS"
    require(settings.count(options) == 1, "预期的库配置不同")
    vcproj.write_bytes(settings.replace(options, b""))
    base = "DxLib_VC/プロジェクトに追加すべきファイル_VC用/"
    dependencies = ["libbullet" + n + "_vc6.lib" for n in ("collision", "dynamics", "math")]
    with TemporaryDirectory() as tmp:
        archive = Path(tmp) / "vendor.7z"
        archive.write_bytes(package.read_bytes()[162816:])
        subprocess.run(
            [
                str(sevenzip),
                "e",
                "-y",
                "-o" + tmp,
                str(archive),
                *[base + name for name in (*dependencies, *HEADERS)],
            ],
            check=True,
            stdout=subprocess.DEVNULL,
        )
        for name in HEADERS:
            require(
                file_hash(Path(tmp) / name) == file_hash(src / "DxLib" / name), f"开发包头文件不同 {name}"
            )
        for name in dependencies:
            (src / "DxLib" / name).write_bytes((Path(tmp) / name).read_bytes())
    with Windows(kit, out, vc9_only=True) as win:
        project(win, out, src, trace=False, vendor=True)
    dump(out / "outputs.json", inventory(out))


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    for key in ("kit", "package", "sevenzip", "out", "icon"):
        cli.add_argument("--" + key, type=Path, required=True)
    a = cli.parse_args()
    build(a.kit, a.package, a.sevenzip, a.out, a.icon)
