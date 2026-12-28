#!/usr/bin/env python3
"""Compile a complete staged project inside the isolated Wine worker."""

import sys
from pathlib import Path

root = Path(__file__).resolve().parent
sys.path[:0] = [str(root / "tools"), "/deps"]
from shared import dump, file_hash, fresh, require
from vs2008 import project
from winbuild import Windows


def main():
    require(
        root == Path("/src") and not Path("/dev/snd").exists(), "请通过 rebuild.py 启动隔离编译"
    )
    out = fresh(Path("/out"))
    with Windows(Path("/kit"), out) as win:
        names = ("cl.exe", "link.exe", "mspdb80.dll", "mspdbcore.dll", "mspdbsrv.exe")
        expected = {name: file_hash(Path("/kit/vc9/bin") / name) for name in names}

        def private_files():
            return {name: file_hash(win.c / "Kit/vc9/bin" / name) for name in names}

        require(private_files() == expected, "编译前工具副本有变化")
        project(win, out, Path("/project"))
        require(private_files() == expected, "编译后工具副本有变化")
        dump(out / "wine-tools.json", expected)


if __name__ == "__main__":
    main()
