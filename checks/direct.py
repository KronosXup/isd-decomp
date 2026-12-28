#!/usr/bin/env python3
"""Invoke VCBuild on a standalone VS2008 project. No VC8, preparation or normalization."""

import argparse
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from shared import ROOT, dump, file_hash, fresh, inventory, require
from solution import check_solution
from vs2008 import project
from winbuild import Windows, check_kit


def direct(kit, solution, output, relocated=False):
    kit_hash = check_kit(kit, vc9_only=True)
    out = fresh(output)
    dump(
        out / "sources.json",
        {
            "solution": file_hash(solution / "Illusion.sln"),
            "project": inventory(solution / "Illusion"),
            "relocated": relocated,
            "driver": file_hash(ROOT / "checks/direct.py"),
            "kit_manifest": kit_hash,
            "portable": check_solution(solution),
        },
    )
    with Windows(kit, out, vc9_only=True) as win:
        project(win, out, solution, trace=False, relocated=relocated)
    require(not (out / "intermediate/Illusion.obj").exists(), "意外的 LTCG 诊断选项")


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--kit", type=Path, required=True)
    cli.add_argument("--solution", type=Path, required=True)
    cli.add_argument("--out", type=Path, required=True)
    cli.add_argument("--relocated", action="store_true", help="改用较短的普通项目路径作对照")
    a = cli.parse_args()
    direct(a.kit, a.solution, a.out, a.relocated)
