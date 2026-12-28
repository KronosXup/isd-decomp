#!/usr/bin/env python3
"""Measure an existing PE or re-check an archived set of native Windows builds. Read only."""

import argparse
import json
import sys
from pathlib import Path
from zipfile import ZipFile

import pefile

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parents[1] / "tools")]
from comparison import differences
from identity import restore
from original import reference
from shared import digest, require, tsv

LEGACY = ("all-published", "one-rebuilt", "two-rebuilt")
RUNS = {"list1": LEGACY, "zip1": LEGACY, "nomodel": ("plain", "trace", "header")}
GAME_RVA = 0x1000
GAME_BYTES = 246128


def regions(raw):
    with pefile.PE(data=raw, fast_load=True) as pe:
        (text,) = [s for s in pe.sections if s.Name.rstrip(b"\0") == b".text"]
        require(
            pe.FILE_HEADER.Machine == 0x14C and text.VirtualAddress == GAME_RVA,
            "需要代码节位于 RVA 0x1000 的 x86 PE",
        )
        code = text.get_data()
        require(len(code) == text.SizeOfRawData >= GAME_BYTES, "代码节不完整")
        game = pe.get_data(GAME_RVA, GAME_BYTES)
        require(len(game) == GAME_BYTES and game == code[:GAME_BYTES], "游戏区越界")
        return game, code


def measure(original, raw):
    game, text = regions(raw)
    ref_game, ref_text = regions(original)
    native = differences(original, raw)
    return {
        "native_size_bytes": len(raw),
        "game_size_bytes": len(game),
        "game_diff_bytes": differences(ref_game, game)["different_positions"],
        "text_size_bytes": len(text),
        "text_diff_bytes": differences(ref_text, text)["different_positions"],
        "native_diff_bytes": native["different_positions"],
        "native_sha256": native["sha256"],
        "text_sha256": digest(text),
    }


def records(original, archive, run):
    """Windows ZIP entries may use backslashes. No member is extracted to disk."""
    with ZipFile(archive) as z:
        paths = {info.filename.replace("\\", "/"): info for info in z.infolist()}
        require(len(paths) == len(z.infolist()), "结果 ZIP 含重名文件")

        def image(project, stage):
            key = f"{project}/{stage}/Illusion.exe"
            require(key in paths and paths[key].file_size <= 4 * 1024 * 1024, "记录缺失或异常 " + key)
            return z.read(paths[key])

        for project in RUNS[run]:
            link, native = image(project, "link"), image(project, "native")
            require(regions(link) == regions(native), "嵌入清单后代码变化")
            # This diagnostic changes only a temporary value in memory. It is
            # separate from the unaltered measurements and never writes an EXE.
            identity = restore(native)
            yield dict(
                run=run,
                project=project,
                **measure(original, native),
                link_size_bytes=len(link),
                link_diff_bytes=differences(original, link)["different_positions"],
                link_sha256=digest(link),
                identity_only_diff_bytes=differences(original, identity)["different_positions"],
                identity_only_sha256=digest(identity),
            )


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--original", required=True, type=Path)
    opt = cli.add_mutually_exclusive_group(required=True)
    opt.add_argument("--candidate", type=Path, help="测量指定文件，不改写任何字段")
    opt.add_argument("--results", type=Path, help="只读检查内部原始构建记录 ZIP")
    cli.add_argument("--run", choices=RUNS)
    a = cli.parse_args()
    if bool(a.results) != bool(a.run):
        cli.error("--results 与 --run 需同时指定")
    ref = reference(a.original)
    if a.candidate:
        raw = a.candidate.read_bytes()
        print(
            json.dumps(dict(**measure(ref, raw), whole_file_equal=ref == raw, ignored_ranges=[]), indent=2)
        )
        return
    expected = [r for r in tsv("phase13.tsv") if r["run"] == a.run]
    actual = [{k: str(v) for k, v in r.items()} for r in records(ref, a.results, a.run)]
    require(actual == expected, "实测值与该次记录不一致")
    print(a.run, "三份原始记录与表中各项一致，均未达到整文件匹配。")


if __name__ == "__main__":
    main()
