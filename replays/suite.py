#!/usr/bin/env python3
"""Run the stock tapes or all recorded conditions. An offline review re-reads the raw traces."""

import argparse
import csv
import json
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from compare import FIELDS, RETAIL, Trace, compare, mark, mask, require, summary
from run import FILES, IN_BOX, OTHER
from shared import dump, fresh


@dataclass(frozen=True)
class Case:
    name: str
    tape: str
    points: int
    rate: int
    retry: bool
    late: bool


def cases(matrix, extras):
    tapes = list(IN_BOX) + (list(OTHER) if extras else [])
    for tape in tapes:
        extra = tape.startswith("extra-")
        for speed, rate in (
            [("normal", 1), ("diag4", 4), ("held", 20), ("fast", 20)]
            if matrix
            else [("held", 20)]
        ):
            if matrix and extra:
                yield Case(tape + "-" + speed, tape, 1, rate, False, speed == "fast")
            yield Case(
                tape + "-" + speed + ("-retry" if extra else ""),
                tape,
                int(tape != "author"),
                rate,
                extra,
                speed == "fast",
            )
            if matrix and tape == "author":
                yield Case(
                    tape + "-" + speed + "-on", tape, 1, rate, False, speed == "fast"
                )
        if matrix and tape != "author":
            yield Case(
                tape + "-off" + ("-retry" if extra else ""), tape, 0, 20, extra, False
            )


def run_one(args, folder, item):
    command = [
        sys.executable,
        "-IB",
        str(HERE / "run.py"),
        "--original",
        str(args.original),
        "--build",
        str(args.build),
        "--out",
        str(folder),
        "--replay",
        item.tape,
        "--rate",
        str(item.rate),
        "--points",
        str(item.points),
    ]
    for name in ("fixtures", "xvfb_bin", "test_save"):
        value = getattr(args, name)
        if value is not None:
            command.extend(["--" + name.replace("_", "-"), str(value)])
    if item.retry:
        command.append("--retry")
    if item.late:
        command.append("--late-fast")
    subprocess.run(command, check=True)


def read_pair(folder, item):
    left, right = (Trace(folder / f) for f in ("retail", "rebuilt"))
    require(
        left.exe_sha == RETAIL and right.exe_sha != RETAIL,
        "unexpected pair of executables",
    )
    require(left.replay_sha == (IN_BOX | OTHER)[item.tape], "unexpected replay")
    for t, variant in ((left, "retail"), (right, "rebuilt")):
        m = t.meta
        require(m["variant"] == variant and m["rep"] == item.tape, "wrong case")
        require(
            all(
                m["files"][k] == FILES[k]
                for k in ("img.dat", "sound.dat", "keyconfig.stg")
            ),
            "media differ",
        )
        require(
            m["points"] == item.points
            and int(m["rate"]) == item.rate
            and bool(t.prefix) == item.retry
            and bool(m["preheld"]) == (item.rate > 1 and not item.late),
            "incorrect case settings",
        )
    return compare(left, right)


def table(path, rows):
    with path.open("x", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(
            f, fieldnames=list(rows[0]), delimiter="\t", lineterminator="\n"
        )
        writer.writeheader()
        writer.writerows(rows)


def brief(item, r):
    a, b = r["reference"], r["candidate"]
    d = r["field_differences"]
    last = a["last"]
    row = {
        "case": item.name,
        "tape": item.tape,
        "speed": r["speed"],
        "points": r["points"],
        "retry": int(item.retry),
        "first_fast_a": a["first_fast"],
        "first_fast_b": b["first_fast"],
        "prefix_a": a["prefix"],
        "prefix_b": b["prefix"],
        "frames": r["compared"],
        "end": last["end"],
        "stage": last["stage"],
        "misses": last["misses"],
        "lives": last["lives"],
        "bombs_used": last["bombs_used"],
        "graze": last["graze"],
        "score": last["score"],
        "passed": int(r["passed"]),
        "same_length": int(r["same_length"]),
    }
    for k in (
        "core",
        "objects",
        "input",
        "player_xy",
        "score",
        "boss",
        "enemies_all",
        "items_all",
        "bullets_all",
        "lasers_all",
        "shots_all",
        "bullets_except_color",
        "lasers_except_color",
        "shots_except_color",
        "elapsed",
        "draw_counter",
        "steps",
        "spell_animation",
        "full_sample",
    ):
        row[k + "_diff"] = d[k]["count"]
    row["object_full_diff"] = r["object_record_differences"]["count"]
    for k in (
        "core_sha256",
        "geometry_sha256",
        "raw_sample_sha256",
        "raw_attributes_sha256",
    ):
        row[k + "_a"] = a[k]
        row[k + "_b"] = b[k]
    return row


def saved(tape, record):
    checks = record["tape_checks"]
    for event in [
        *checks["stage_checks"],
        dict(checks["final"], stage="final", frame=record["frames"]),
    ]:
        yield {
            "tape": tape,
            "checkpoint": event["stage"],
            "frame": event["frame"],
            "differences": ",".join(event["different"]),
            "recorded_score": event["recorded"]["score"],
            **event["played"],
        }


def contrast(root, left, right):
    # The settings are deliberately different. Compare the common prefix without the setting flag.
    rows = []
    for variant in ("retail", "rebuilt"):
        a = Trace(root / left / variant)
        b = Trace(root / right / variant)
        require(a.replay_sha == b.replay_sha and a.exe_sha == b.exe_sha, "bad control")
        require(
            a.meta["files"]["IllusionScore.stg"]
            == b.meta["files"]["IllusionScore.stg"],
            "different save",
        )
        n = min(len(a.data), len(b.data))
        d = a.data[:n] != b.data[:n]
        out = {
            "usual": left,
            "changed": right,
            "frames_a": len(a.data),
            "frames_b": len(b.data),
            "end_b": summary(b.data[-1])["end"],
            "score_b": summary(b.data[-1])["score"],
        }
        for key in (
            "input",
            "score",
            "lives",
            "graze",
            "hit",
            "misses",
            "player_xy",
            "boss_hp",
            "objects",
        ):
            out["first_" + key] = mark(mask(d, FIELDS[key]))["first"]
        require(out["first_input"] is None, "broken control")
        for tag, data in (("a", a.data), ("b", b.data)):
            out["first_score_" + tag] = (
                summary(data[out["first_score"] - 1])["score"]
                if out["first_score"]
                else None
            )
        rows.append(out)
    require(rows[0] == rows[1], "the response to a setting change differs")
    return rows[0]


def review(inputs, items, out, matrix):
    archive = {}
    tables = []
    for item in items:
        r = read_pair(inputs / item.name, item)
        tables.append(brief(item, r))
        archive[item.name] = r
    dump(out / "comparisons.json", archive)
    table(out / "replay-final.tsv", tables)
    builds = {r["candidate"]["exe_sha256"] for r in archive.values()}
    require(len(builds) == 1, "rebuilt EXE changed within suite")
    require(
        all(x["passed"] for x in archive.values()),
        "differing playback, inspect comparisons.json",
    )
    records = []
    controls = []
    profiles = {}
    counts = {}
    tapes = dict.fromkeys(item.tape for item in items)
    for item in items:
        record = archive[item.name]["reference"]
        key = (item.tape, item.points, item.retry)
        signature = (record["frames"], record["core_sha256"], record["geometry_sha256"])
        require(
            profiles.setdefault(key, signature) == signature,
            "logical state differs between speeds",
        )
        counts.setdefault(item.rate, []).append(record["frames"])
    for tape in tapes:
        extra = tape.startswith("extra-")
        normal = tape + "-held" + ("-retry" if extra else "")
        entry = archive[normal]
        record = entry["reference"]
        require(record["last"]["end"] == "clear", normal + " did not clear")
        records.extend(saved(tape, record))
        if matrix:
            other = (
                "author-held-on"
                if tape == "author"
                else tape + "-off" + ("-retry" if extra else "")
            )
            controls.append(contrast(inputs, normal, other))
            if extra:
                controls.append(contrast(inputs, normal, tape + "-held"))
    table(out / "replay-saved.tsv", records)
    if controls:
        table(out / "replay-controls.tsv", controls)
    rollup = {
        "reference": RETAIL,
        "rebuilt": next(iter(builds)),
        "tapes": {t: (IN_BOX | OTHER)[t] for t in tapes},
        "seeds": sorted({r["seed_sha256"] for r in archive.values()}),
        "cases": len(tables),
        "observations": sum(x["frames"] for x in tables) * 2,
        "restart_prefix_frames_a": sum(x["prefix_a"] for x in tables),
        "restart_prefix_frames_b": sum(x["prefix_b"] for x in tables),
        "settings_compared": len(controls),
        "fields_per_checkpoint": 10,
        "distinct_conditions_without_speed": len(profiles),
        "frames": sum(x["frames"] for x in tables),
        "by_rate": {k: {"cases": len(v), "frames": sum(v)} for k, v in counts.items()},
        "same_core_and_geometry": sum(
            int(r["same_core_and_geometry"]) for r in archive.values()
        ),
        "passed_cases": sum(x["passed"] for x in tables),
        "clear_cases": sum(x["end"] == "clear" for x in tables),
        "out_cases": sum(x["end"] == "out" for x in tables),
        "one_clear_per_tape": sum(
            x["frame"] for x in records if x["checkpoint"] == "final"
        ),
        "saved_stages": sum(x["checkpoint"] != "final" for x in records),
        "saved_differences": [
            [x["tape"], x["checkpoint"], x["differences"]]
            for x in records
            if x["differences"]
        ],
        "different_frames": {
            k: sum(row[k] for row in tables) for k in tables[0] if k.endswith("_diff")
        },
        "changed_offsets": sorted(
            {v for r in archive.values() for v in r["changed_offsets"]}
        ),
    }
    dump(out / "replay-summary.json", rollup)
    print(json.dumps(rollup, indent=2))


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--out", type=Path, required=True)
    cli.add_argument("--original", type=Path)
    cli.add_argument("--build", type=Path)
    cli.add_argument("--review", type=Path, help="只读复核已经采集的各对结果")
    cli.add_argument(
        "--matrix", action="store_true", help="补原速、4 倍、途中快进及更换设置的对照"
    )
    cli.add_argument("--fixtures", type=Path, help="另加三份自备测试录像")
    cli.add_argument("--test-save", type=Path)
    cli.add_argument("--xvfb-bin", type=Path)
    args = cli.parse_args()
    if not args.review and not (args.original and args.build):
        cli.error("运行需指定 --original 和 --build，离线复核用 --review")
    if args.review and (args.original or args.build or args.test_save or args.xvfb_bin):
        cli.error("离线复核不接受运行参数")
    out = fresh(args.out)
    extras = bool(args.fixtures) or bool(
        args.review and (args.review / "extra-white-held-retry").exists()
    )
    items = list(cases(args.matrix, extras))
    inputs = args.review or fresh(out / "pairs")
    if not args.review:
        for i, item in enumerate(items, 1):
            print(f"[{i}/{len(items)}] {item.name}", flush=True)
            run_one(args, inputs / item.name, item)
    review(inputs, items, out, args.matrix)


if __name__ == "__main__":
    main()
