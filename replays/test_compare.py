#!/usr/bin/env python3
"""Regression tests on artificial input, without running or bundling a game."""

import json
import struct
import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
from compare import CORE, GEOMETRY, Trace, compare, segments, sha, summary
from recorded import FRAME_SLOTS, MAX_TAPE_BYTES, checkpoints, credits, full_replay, replay_length
from suite import cases


def tape(n=6):
    b = bytearray(35 + 5 * (n + 1) + 11 * 112 + 9)
    struct.pack_into("<I", b, 31, n)
    b[35 : 35 + n] = range(1, n + 1)
    b[35 + n] = 255
    struct.pack_into("<d", b, len(b) - 9, 1.3)
    return b


def frames(n=6):
    rows = np.zeros((n, 640), dtype="u1")
    rows[:, 3] = 1
    rows[:, 500] = 1
    rows[:, 480] = 1
    rows[:, 472] = rows[:, 505] = np.arange(1, n + 1)
    rows[-1, 5] = 255
    return rows


def put(row, at, value, size=4):
    row[at : at + size] = list(value.to_bytes(size, "little"))


def artificial(root, rows, attributes):
    (root / "game/replay").mkdir(parents=True)
    assets = {
        "replay/trial.rpy": tape(),
        "Illusion.exe": b"not-a-program",
        "img.dat": b"1",
        "sound.dat": b"2",
        "keyconfig.stg": b"3",
        "IllusionScore.stg": b"4",
        "Config.txt": b"5",
    }
    for k, value in assets.items():
        (root / "game" / k).write_bytes(value)
    meta = {
        "mode": "fp",
        "limit": 0,
        "rate": 1,
        "points": 0,
        "returncode": 0,
        "same_exe": True,
        "same_replay": True,
        "files": {k: sha(v) for k, v in assets.items()},
    }
    (root / "result.json").write_text(json.dumps(meta))
    (root / "game.log").write_text(f"game status=0 observed={len(rows)} finish=1\n")
    rows.tofile(root / "frames.bin")
    attributes.tofile(root / "attributes.bin")
    return Trace(root)


class ReplayTest(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.attrs = np.zeros((6, 3), dtype="<u8")
        self.base = artificial(self.root / "a", frames(), self.attrs)

    def test_passes(self):
        r = compare(self.base, artificial(self.root / "b", frames(), self.attrs))
        self.assertTrue(r["passed"])
        self.assertEqual(r["changed_offsets"], [])
        self.assertEqual(sum(b - a for a, b in CORE), 491)
        self.assertEqual(sum(b - a for a, b in GEOMETRY), 80)

    def test_external_full_replay(self):
        for level in range(4):
            for ship in range(2):
                data = tape()
                start = len(data) - 9 - 112
                data[start + 2 : start + 5] = bytes([level, 7 if level == 3 else 1, ship])
                before = bytes(data)
                self.assertEqual(full_replay(data), 6)
                self.assertEqual(data, before)

    def test_terminator_must_fit_in_fixed_arrays(self):
        for n in (FRAME_SLOTS - 1, FRAME_SLOTS):
            data = bytearray(35 + 5 * (n + 1) + 11 * 112 + 9)
            struct.pack_into("<I", data, 31, n)
            data[35 + n] = 255
            struct.pack_into("<d", data, len(data) - 9, 1.30)
            data[-9 - 112 + 3] = 1
            if n < FRAME_SLOTS:
                self.assertEqual(len(data), MAX_TAPE_BYTES)
                self.assertEqual(full_replay(data), n)
            else:
                with self.assertRaisesRegex(ValueError, "length"):
                    full_replay(data)

    def test_external_invalid_header(self):
        good = tape()
        start = len(good) - 9 - 112
        good[start + 3] = 1
        for i, value in (
            (28, 2), (29, 1), (30, 1), (35, 128),
            (start + 2, 4), (start + 3, 7), (start + 4, 2), (-1, 2),
        ):
            with self.subTest(offset=i):
                b = good.copy()
                b[i] = value
                with self.assertRaises(ValueError):
                    full_replay(b)
        for b in (good[:-1], good + b"X", b""):
            with self.assertRaises(ValueError):
                full_replay(b)

    def test_gap_input_and_unfinished(self):
        for col, value in (
            (472, 4),
            (505, 250),
            (500, 0),
            (503, 1),
            (5, 255),
            (480, 4),
            (488, 1),
        ):
            x = frames()
            x[2, col] = value
            with self.subTest(col=col), self.assertRaises(ValueError):
                segments(x, False, 0, 1, tape())
        with self.assertRaisesRegex(ValueError, "partial"):
            segments(frames()[:-1], False, 0, 1, tape())

    def test_restart_checks_prefix(self):
        x = np.vstack((frames()[:2], frames()))
        self.assertEqual(segments(x, True, 0, 1, tape()), 2)
        with self.assertRaises(ValueError):
            segments(x, False, 0, 1, tape())
        x[1, 505] ^= 16
        with self.assertRaisesRegex(ValueError, "input stream"):
            segments(x, True, 0, 1, tape())

    def test_final_terminator_is_observed_but_not_a_clear(self):
        # Surviving the recorded loss lets updateWeapons read inputs[runFrame] == 0xff.
        data = frames(7)
        data[:, 3] = 7
        data[-1, [5, 502, 505]] = (3, 1, 255)
        attributes = np.zeros((7, 3), dtype="<u8")
        a = artificial(self.root / "retail", data, attributes)
        b = artificial(self.root / "native", data, attributes)
        report = compare(a, b)
        self.assertTrue(report["passed"])
        self.assertEqual(report["compared"], 7)
        self.assertEqual(report["reference"]["last"]["end"], "terminator")
        self.assertFalse(report["reference"]["tape_checks"]["recorded_end"]["matched"])
        self.assertFalse(compare(a, self.base)["passed"])
        data[-1, 3] = 10
        self.assertEqual(summary(data[-1])["end"], "terminator")
        self.assertIsNone(credits(data))

    def test_reject_nonterminal_or_extra_input(self):
        for length, ended, key in [(7, 0, 255), (7, 1, 0), (8, 1, 255), (6, 1, 255)]:
            x = frames(length)
            x[-1, [5, 502, 505]] = (1, ended, key)
            with self.subTest(length=length, ended=ended, key=key), self.assertRaises(ValueError):
                segments(x, False, 0, 1, tape())

    def test_speed(self):
        x = frames()
        x[2:, 480] = 20
        self.assertEqual(segments(x, False, 0, 20, tape()), 0)
        with self.assertRaises(ValueError):
            segments(x, False, 0, 20, tape(), True)
        x[4, 480] = 1
        with self.assertRaises(ValueError):
            segments(x, False, 0, 20, tape())

    def test_wrong_version_or_terminator(self):
        for pos in (31, 35, 41, -2):
            b = tape()
            b[pos] = 255 if b[pos] != 255 else 0
            with self.assertRaises(ValueError):
                replay_length(b)

    def test_missing_attribute_diagnostic_fails(self):
        path = self.root / "a"
        (path / "attributes.bin").unlink()
        with self.assertRaisesRegex(ValueError, "attribute"):
            Trace(path)

    def test_mixed_settings_fail(self):
        right = artificial(self.root / "b", frames(), self.attrs)
        right.meta["points"] = 1
        with self.assertRaisesRegex(ValueError, "setting"):
            compare(self.base, right)

    def test_mixed_save_rejected(self):
        right = artificial(self.root / "b", frames(), self.attrs)
        right.meta["files"]["IllusionScore.stg"] = sha(b"other")
        with self.assertRaisesRegex(ValueError, "different starting"):
            compare(self.base, right)

    def test_short_recording(self):
        path = self.root / "a"
        (path / "frames.bin").write_bytes(b"x" * 639)
        with self.assertRaisesRegex(ValueError, "size"):
            Trace(path)

    def test_changed_core_and_object_position(self):
        for col in (
            3,
            64,
            96,
            140,
            401,
            408,
            416,
            504,
            520,
            532,
            556,
            580,
            604,
            628,
            632,
        ):
            with self.subTest(col=col):
                x = frames()
                x[3, col] ^= 1
                r = compare(self.base, artificial(self.root / str(col), x, self.attrs))
                self.assertFalse(r["passed"])
                self.assertEqual(
                    r["field_differences"]["full_sample"], {"first": 4, "count": 1}
                )

    def test_display_and_color(self):
        x = frames()
        x[0, 32] = x[0, 400] = x[0, 484] = x[0, 536] = 1
        r = compare(self.base, artificial(self.root / "b", x, self.attrs))
        self.assertTrue(r["passed"])
        self.assertEqual(r["field_differences"]["bullets_all"]["first"], 1)
        self.assertEqual(r["changed_offsets"], [32, 400, 484, 536])
        self.attrs[0, 0] = 1
        r = compare(self.base, artificial(self.root / "c", x, self.attrs))
        self.assertFalse(r["passed"])
        self.assertTrue(r["same_core_and_geometry"])

    def test_recorded_game_over_is_not_a_stage_clear(self):
        for stage in (1, 5, 7):
            b = tape()
            at = len(b) - 1241 + 112 * (stage - 1)
            b[at + 3] = stage
            b[at + 5] = 255
            b[at + 80] = 19
            rows = frames()
            rows[:, 3] = stage
            rows[-1, 80] = 19
            check = checkpoints(b, rows)
            self.assertEqual(check["stage_checks"], [])
            self.assertEqual(check["recorded_end"], {
                "kind": "out", "stage": stage, "expected_frame": 6, "matched": True,
            })
            self.assertEqual(check["final"]["different"], [])
            rows[-1, 80] = 20
            self.assertEqual(checkpoints(b, rows)["final"]["different"], ["score"])
            rows[-1, 3] = 3
            self.assertFalse(checkpoints(b, rows)["recorded_end"]["matched"])
            rows[-2, 5] = 255
            self.assertFalse(checkpoints(b, rows[:-1])["recorded_end"]["matched"])

    def test_recorded_clear_has_a_distinct_playback_endpoint(self):
        n = 1817
        b = bytearray(1281 + n * 5)
        struct.pack_into("<I", b, 31, n)
        b[35 + n] = 255
        struct.pack_into("<d", b, len(b) - 9, 1.3)
        b[len(b) - 1241 + 9 * 112 + 3] = 10
        rows = frames()
        self.assertFalse(checkpoints(b, rows)["recorded_end"]["matched"])
        rows[-1, 3] = 10
        rows[-1, 5] = 0
        rows[-1, 502] = 1
        self.assertTrue(checkpoints(b, rows)["recorded_end"]["matched"])
        rows[-2] = rows[-1]
        self.assertFalse(checkpoints(b, rows[:-1])["recorded_end"]["matched"])

    def test_snapshot_is_after_stage_change(self):
        b = tape()
        pos = len(b) - 1241
        b[pos + 3] = 1
        struct.pack_into("<I", b, pos + 52, 3)
        b[pos + 80] = 7
        rows = frames()
        rows[3:, 3] = 2
        rows[3, 80] = 7
        x = checkpoints(b, rows)["stage_checks"][0]
        self.assertEqual((x["frame"], x["different"]), (4, []))
        rows[3, 80] = 0
        self.assertEqual(
            checkpoints(b, rows)["stage_checks"][0]["different"], ["score"]
        )

    def test_score_carry_and_credits(self):
        x = np.zeros((890, 640), dtype="u1")
        x[:, 3] = 10
        x[-1, 502] = 1
        x[31:, 416] = 1
        award = 512_000_000_000_000
        for i, row in enumerate(x):
            put(row, 472, 1000 + i)
            put(row, 476, i)
            if i >= 31:
                put(row, 440, award, 8)
                put(row, 464, award, 8)
            high, low = divmod(
                10**18 - 10 + min(100, max(0, i - 50)) * 10 * award, 10**18
            )
            put(row, 64, high)
            put(row, 80, low, 8)
        result = credits(x)
        self.assertEqual(result["different_frames"], 0)
        self.assertTrue(result["result_fields_ok"])
        self.assertEqual(summary(x[-1])["score"], str(10**18 - 10 + 1000 * award))
        x[54, 81] ^= 4
        self.assertEqual(credits(x)["first_difference"], 1054)
        with self.assertRaises(ValueError):
            credits(x[1:])

    def test_case_counts(self):
        for full, extra, expected in (
            (False, False, 3),
            (False, True, 6),
            (True, False, 18),
            (True, True, 41),
        ):
            items = list(cases(full, extra))
            self.assertEqual(len(items), expected)
            self.assertEqual(len({i.name for i in items}), expected)
            self.assertEqual(
                len({(i.tape, i.rate, i.late, i.points, i.retry) for i in items}),
                expected,
            )


if __name__ == "__main__":
    unittest.main()
