#!/usr/bin/env python3
"""Read-only per-logical-frame comparison for ISD!! 1.30. No game code is run here."""

import argparse
import hashlib
import json
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
from recorded import checkpoints, credits, number, playback_end, replay_length

WIDTH = 640
RETAIL = "bf2f972be20f07c84e17aaa3be82bed1e637eb201349e6adf88ea9ce91ca57d6"
OBJECTS = ("enemies", "bullets", "lasers", "items", "shots")
# Fixed logical state, excluding wall time, drawing cadence and the spell award animation.
# Include the actual award, capture flag, the entire boss, results and floating-point controls.
CORE = ((0, 32), (36, 400), (401, 402), (408, 480), (488, 506), (632, 636))
GEOMETRY = tuple((512 + i * 24 + 8, 512 + i * 24 + 24) for i in range(5))
FIELDS = {
    "core": CORE,
    "objects": GEOMETRY,
    "score": ((64, 68), (80, 88)),
    "player_xy": ((96, 112),),
    "lives": ((5, 6),),
    "misses": ((20, 22),),
    "graze": ((40, 44),),
    "boss_hp": ((140, 144),),
    "boss": ((112, 400),),
    "result": ((416, 472),),
    "input": ((505, 506),),
    "stage": ((3, 4), (476, 480)),
    "hit": ((504, 505),),
    "fp_control": ((632, 636),),
    "elapsed": ((32, 36),),
    "spell_animation": ((400, 401), (402, 408)),
    "steps": ((480, 484),),
    "draw_counter": ((484, 488),),
    "full_sample": ((0, WIDTH),),
}
for i, name in enumerate(OBJECTS):
    start = 512 + i * 24
    for kind, a, b in (
        ("all", 0, 8),
        ("slots", 8, 16),
        ("count", 16, 20),
        ("xy", 20, 24),
    ):
        FIELDS[name + "_" + kind] = ((start + a, start + b),)


def require(test, message):
    if not test:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def u32(rows, offset):
    return rows[:, offset : offset + 4].copy().view("<u4").ravel()


def summary(row):
    return {
        "frame": number(row, 472),
        "stage": number(row, 3, 1),
        "stage_frame": number(row, 476),
        "ship": number(row, 4, 1),
        "difficulty": number(row, 2, 1),
        "end": playback_end(row),
        "lives": number(row, 5, 1, True),
        "misses": number(row, 20, 2),
        "bombs_used": number(row, 22, 2),
        "score": str(number(row, 64) * 10**18 + number(row, 80, 8)),
        "graze": number(row, 40),
        "boss_hp": number(row, 140, 4, True),
    }


def mark(flags):
    indices = np.flatnonzero(flags)
    return {
        "count": int(indices.size),
        "first": int(indices[0]) + 1 if indices.size else None,
    }


def mask(diff, spans):
    flags = np.zeros(len(diff), dtype=bool)
    for a, b in spans:
        flags |= diff[:, a:b].any(axis=1)
    return flags


def span_hash(data, spans):
    return sha(np.concatenate([data[:, a:b] for a, b in spans], axis=1).tobytes())


def segments(data, retry, points, rate, replay, preheld=False):
    """A retry is accepted only with exactly two independent, contiguous runs."""
    limit = replay_length(replay)
    ids = u32(data, 472)
    beginnings = np.flatnonzero(ids == 1)
    require(
        len(beginnings) == 1 + int(retry) and beginnings[0] == 0,
        "unexpected restart count",
    )
    require(np.all(data[:, 500] == 1) and not data[:, 503].any(), "outside replay mode")
    require(np.all(u32(data, 488) == points), "unexpected point display")
    end = int(beginnings[-1])
    for x in [data[:end], data[end:]] if end else [data]:
        require(np.array_equal(u32(x, 472), np.arange(1, len(x) + 1)), "frame gap")
        # File.cpp stores N keys and one 0xff. Player.cpp can consume that last
        # byte in its own update. Keep the update in the comparison if observed.
        require(
            len(x) <= limit or (len(x) == limit + 1 and playback_end(x[-1]) == "terminator"),
            "input overrun",
        )
        require(
            x[:, 505].tobytes() == replay[35 : 35 + len(x)],
            "input stream differs from replay",
        )
    require(
        not data[:-1, 502].any() and not np.any(data[:-1, 5] == 255),
        "premature terminal record",
    )
    require(summary(data[-1])["end"] != "playing", "partial run")
    steps = u32(data[end:], 480)
    require(
        rate in (1, 4, 20) and rate in steps and np.isin(steps, [1, rate]).all(),
        "unexpected playback speed",
    )
    require(not preheld or np.all(steps == rate), "fast key did not cover full replay")
    if not preheld and rate != 1:
        require(
            steps[0] == 1 and np.all(steps[1:] >= steps[:-1]),
            "unexpected fast key timing",
        )
    return end


class Trace:
    def __init__(self, path):
        path = Path(path)
        meta = json.loads((path / "result.json").read_text(encoding="utf-8"))
        self.meta = meta
        require(
            meta["returncode"] == 0 and meta["same_exe"] and meta["same_replay"],
            "process or inputs changed",
        )
        require(
            meta["mode"] == "fp" and int(meta["limit"]) == 0,
            "requires a full recording",
        )
        game = path / "game"
        replay = (game / "replay/trial.rpy").read_bytes()
        require(sha(replay) == meta["files"]["replay/trial.rpy"], "replay digest")
        require(
            sha((game / "Illusion.exe").read_bytes()) == meta["files"]["Illusion.exe"],
            "EXE digest",
        )
        n = (path / "frames.bin").stat().st_size
        require(n and n % WIDTH == 0, "bad sample size")
        data = np.memmap(path / "frames.bin", mode="r", dtype="u1").reshape(-1, WIDTH)
        self.prefix = segments(
            data,
            meta.get("restart", False),
            meta["points"],
            int(meta["rate"]),
            replay,
            meta.get("preheld", False),
        )
        self.data = data[self.prefix :]
        self.raw_sha = sha(data)
        self.tape = replay
        attr = path / "attributes.bin"
        require(
            attr.is_file() and attr.stat().st_size == len(data) * 24,
            "missing or invalid attribute sidecar",
        )
        full = np.memmap(attr, mode="r", dtype="<u8").reshape(-1, 3)
        self.attribute_sha = sha(full)
        self.attributes = full[self.prefix :]
        log = (path / "game.log").read_text(errors="replace")
        require(
            f"game status=0 observed={len(self.data)} finish=1" in log,
            "missing completion record",
        )
        self.replay_sha = sha(replay)
        self.exe_sha = meta["files"]["Illusion.exe"]

    def record(self):
        a = self.data
        starts = np.flatnonzero(a[:-1, 3] != a[1:, 3]) + 1
        speed = u32(a, 480)
        fast = np.flatnonzero(speed != 1)
        return {
            "exe_sha256": self.exe_sha,
            "prefix": self.prefix,
            "frames": len(a),
            "raw_sample_sha256": self.raw_sha,
            "raw_attributes_sha256": self.attribute_sha,
            "tape_checks": checkpoints(self.tape, a),
            "credits": credits(a),
            "core_sha256": span_hash(a, CORE),
            "geometry_sha256": span_hash(a, GEOMETRY),
            "first_fast": int(fast[0]) + 1 if len(fast) else None,
            "initial_draw": number(a[0], 484),
            "stages": [summary(a[i]) for i in [0, *starts]],
            "last": summary(a[-1]),
        }


def compare(left, right):
    require(left.replay_sha == right.replay_sha, "replay differs")
    for key in ("points", "rate", "restart", "preheld"):
        require(
            left.meta.get(key, False) == right.meta.get(key, False),
            f"setting differs: {key}",
        )
    for k in (
        "img.dat",
        "sound.dat",
        "keyconfig.stg",
        "IllusionScore.stg",
        "Config.txt",
    ):
        require(
            left.meta["files"][k] == right.meta["files"][k],
            f"different starting file: {k}",
        )
    a, b = left.data, right.data
    n = min(len(a), len(b))
    d = a[:n] != b[:n]
    groups = {name: mark(mask(d, spans)) for name, spans in FIELDS.items()}
    all_obj = mark(d[:, 512:632].any(axis=1))
    extra = left.attributes[:n] != right.attributes[:n]
    for i, key in enumerate(("bullets", "lasers", "shots")):
        groups[key + "_except_color"] = mark(extra[:, i])
    left_record, right_record = left.record(), right.record()
    core_and_geo = (
        len(a) == len(b)
        and not groups["core"]["count"]
        and not groups["objects"]["count"]
    )
    attr_ok = all(
        not value["count"]
        for field, value in groups.items()
        if field.endswith("_except_color")
    )
    other_objects_ok = (
        not groups["enemies_all"]["count"] and not groups["items_all"]["count"]
    )
    formula_ok = all(
        not info or (info["result_fields_ok"] and not info["different_frames"])
        for info in (left_record["credits"], right_record["credits"])
    )
    return {
        "replay_sha256": left.replay_sha,
        "points": int(left.meta["points"]),
        "restart": bool(left.prefix),
        "speed": int(left.meta["rate"]),
        "compared": n,
        "same_length": len(a) == len(b),
        "reference": left_record,
        "candidate": right_record,
        "preheld": bool(left.meta.get("preheld", False)),
        "seed_sha256": left.meta["files"]["IllusionScore.stg"],
        "config_sha256": left.meta["files"]["Config.txt"],
        "attributes_checked": True,
        "field_differences": groups,
        "object_record_differences": all_obj,
        "changed_offsets": np.flatnonzero(d.any(axis=0)).tolist(),
        "same_core_and_geometry": core_and_geo,
        "passed": core_and_geo and other_objects_ok and attr_ok and formula_ok,
    }


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("reference", type=Path)
    cli.add_argument("candidate", type=Path)
    cli.add_argument("--json", type=Path)
    args = cli.parse_args()
    a, b = Trace(args.reference), Trace(args.candidate)
    require(a.exe_sha == RETAIL, "wrong reference")
    result = compare(a, b)
    data = json.dumps(result, indent=2, ensure_ascii=False)
    if args.json:
        with args.json.open("x", encoding="utf-8") as f:
            f.write(data + "\n")
    print(
        json.dumps(
            {
                k: result[k]
                for k in (
                    "compared",
                    "same_length",
                    "same_core_and_geometry",
                    "passed",
                    "object_record_differences",
                    "changed_offsets",
                )
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
