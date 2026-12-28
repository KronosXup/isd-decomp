#!/usr/bin/env python3
"""Create a deterministic source ZIP from explicitly named text files only."""

import argparse
import sys
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent / "tools"))
from shared import ROOT, file_hash, require
from solution import check_solution

# This is the source release boundary. Do not enumerate output folders, use a
# filename glob, or mix the separate, locally generated VS2008 ZIP into it.
FILES = {
    "": """
        .gitattributes .gitignore README.md BUILDING.md THIRD_PARTY.md
        Illusion.sln build.py cold.py package.py rebuild.py requirements.txt
        test_source.py verify.py
    """,
    "Illusion": """
        Boss.cpp BossShot.cpp Bullet.cpp Collision.cpp Draw.cpp Enemy.cpp EnemyShot.cpp
        Entry.cpp File.cpp Input.cpp Item.cpp Main.cpp Math.cpp Menu.cpp Player.cpp
        Score.cpp Stage.cpp System.cpp GV.h define.h function.h struct.h
        Illusion.vcproj Illusion.rc
    """,
    "tools": """
        archives.py finish.py identity.py prepare.py shared.py
        solution.py guest.py vs2008.py winbuild.py
    """,
    "checks": """
        comparison.py game.sh globals_pdb.py linkdb.py
        original.py provenance.py smoke.py window.c
    """,
    "replays": "README.md compare.py recorded.py run.py suite.py sample.c inside.sh test_compare.py",
    "toolchain": "game-order.txt",
    "windows": "build.cmd build.ps1 Capture.cs sxs.config",
    "docs": "history.md order.md behavior.md",
    "evidence": """
        runs.tsv fields.tsv trials.tsv replay.tsv accepted.json wine-pdb.json
        replay-bundled.tsv replay-bundled.json
        replay-build.json replay-summary.json replay-final.tsv replay-saved.tsv replay-stock.tsv replay-controls.tsv
        solution.sha256 build.md dx.tsv functions.tsv globals.tsv literals.tsv phase13.md phase13.tsv strings.tsv text.tsv units.md
    """,
}
EXECUTABLE = {
    "build.py",
    "package.py",
    "rebuild.py",
    "test_source.py",
    "verify.py",
    "checks/smoke.py",
    "replays/compare.py",
    "replays/run.py",
    "replays/suite.py",
    "replays/test_compare.py",
}


def selected(root=ROOT):
    root = Path(root).resolve()
    files = [
        Path(folder) / name for folder, items in FILES.items() for name in items.split()
    ]
    require(len(files) == len(set(files)), "源码清单有重复项")
    for rel in sorted(files):
        f = root / rel
        require(f.is_file() and f.resolve() == f, f"缺少文件或遇到符号链接 {rel}")
        raw = f.read_bytes()
        require(
            raw and b"\0" not in raw and not raw.startswith((b"MZ", b"PK", b"!<arch>")),
            f"非文本输入 {rel}",
        )
        if rel.parts[0] == "Illusion" or rel.name in ("Illusion.sln", "game-order.txt"):
            check = raw.replace(b"\r\n", b"")
            require(b"\n" not in check and b"\r" not in check, f"工程需要 CRLF {rel}")
            require(raw.decode("cp932").encode("cp932") == raw, f"工程需要 CP932 {rel}")
        else:
            raw.decode("utf-8")
            require(b"\r" not in raw, f"脚本和说明应使用 LF {rel}")
        yield f, rel.as_posix()


def pack(path, project=None, *, root=ROOT):
    """The internal project ZIP is local only. It contains the icon and the vendor kit."""
    if project is None:
        files = [(p, "isd-decomp/" + n, n in EXECUTABLE) for p, n in selected(root)]
    else:
        files = [
            (project / n, "★Illusion/" + n, False) for n in check_solution(project)
        ]
        files.append((ROOT / "toolchain/game-order.txt", "order.txt", False))
    with ZipFile(path, "x") as z:
        for p, name, executable in files:
            info = ZipInfo(name)
            info.create_system = 3
            info.external_attr = (0o100755 if executable else 0o100644) << 16
            z.writestr(
                info, p.read_bytes(), compress_type=ZIP_DEFLATED, compresslevel=9
            )
    with ZipFile(path) as z:
        require(not z.testzip(), "ZIP CRC 校验失败")
        require(z.namelist() == [name for _, name, _ in files], "ZIP 清单不符")
        require(
            all(z.read(name) == p.read_bytes() for p, name, _ in files),
            "ZIP 文件内容有误",
        )
    return file_hash(path)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("output", type=Path)
    a = cli.parse_args()
    print(pack(a.output), a.output)
