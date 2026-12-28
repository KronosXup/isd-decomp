#!/usr/bin/env python3
"""Compile a complete staged project inside the isolated Wine worker."""

import sys
from pathlib import Path

root = Path(__file__).resolve().parent
sys.path[:0] = [str(root / "tools"), "/deps"]
from shared import fresh, require
from vs2008 import project
from winbuild import Windows


def main():
    require(root == Path("/src") and not Path("/dev/snd").exists(), "请通过 rebuild.py 启动隔离编译")
    out = fresh(Path("/out"))
    with Windows(Path("/kit"), out) as win:
        project(win, out, Path("/project"))


if __name__ == "__main__":
    main()
