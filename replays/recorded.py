"""Independent checks against the checkpoints in an ISD!! 1.30 .rpy and the credits score."""

import struct

# Both fixed arrays include the final input terminator at index runFrame.
FRAME_SLOTS = 144000
MAX_TAPE_BYTES = 35 + 5 * FRAME_SLOTS + 11 * 112 + 9


def number(row, col, size=4, signed=False):
    return int.from_bytes(row[col : col + size], "little", signed=signed)


def counters(row):
    """Ten values written by captureStage. Omit wall time, personal bests and drawing state."""
    return {
        "score": str(number(row, 64) * 10**18 + number(row, 80, 8)),
        "lives": number(row, 5, 1, True),
        "bombs": number(row, 6, 1),
        "misses": number(row, 20, 2),
        "bombs_used": number(row, 22, 2),
        "breaks": number(row, 26, 2),
        "captures": number(row, 28, 2),
        "power": number(row, 36),
        "graze": number(row, 40),
        "bonus": str(number(row, 88, 8, True)),
    }


def replay_length(tape):
    n = number(tape, 31)
    if not (0 < n < FRAME_SLOTS and len(tape) == 35 + (n + 1) * 5 + 11 * 112 + 9):
        raise ValueError("invalid length for ISD 1.30")
    if (
        tape[35 + n] != 255
        or 255 in tape[35 : 35 + n]
        or struct.unpack_from("<d", tape, len(tape) - 9)[0] != 1.30
    ):
        raise ValueError("invalid input terminator or version")
    return n


def full_replay(tape):
    """Check the supported full-run header before passing a local tape to the game."""
    n = replay_length(tape)
    if tape[29] or tape[30]:
        raise ValueError("practice replays are not supported")
    if tape[28] > 1 or tape[-1] > 1 or any(key > 127 for key in tape[35 : 35 + n]):
        raise ValueError("invalid replay options or inputs")
    start = 35 + 5 * (n + 1) + 10 * 112
    difficulty, stage, ship = tape[start + 2 : start + 5]
    if difficulty > 3 or ship > 1 or stage != (7 if difficulty == 3 else 1):
        raise ValueError("invalid replay starting state")
    return n


def playback_end(row):
    """Classify the observed update independently of the saved checkpoints."""
    if row[502] and row[505] == 255:
        return "terminator"
    if row[5] == 255:
        return "out"
    if row[502] and row[3] == 10:
        return "clear"
    return "playing"


def checkpoints(tape, rows):
    """A mismatch here can be a property of retail playback. Report it separately."""
    n = replay_length(tape)
    base = 35 + 5 * (n + 1)

    def slot(i):
        return tape[base + 112 * i : base + 112 * (i + 1)]

    def examine(saved, row):
        values = counters(saved)
        played = counters(row) if row is not None else {}
        return {
            "recorded": values,
            "played": played,
            "different": [key for key in values if values[key] != played.get(key)],
        }

    # In a recorded loss, saveReplay writes the current stage into its own slot.
    # Its segment still refers to the previous transition, not to the last input.
    stages = []
    lost = None
    for i in (0, 1, 2, 3, 4, 6):
        saved = slot(i)
        if not saved[3]:
            continue
        if saved[3] != i + 1:
            raise ValueError("unexpected stage in replay")
        if saved[5] == 255 and not slot(9)[3]:
            if lost is not None:
                raise ValueError("multiple terminal snapshots")
            lost = saved
            continue
        # Stage::endWave captured the pre-increment runFrame. After that update the observer
        # sees frame f+1 and the next stage. Do not substitute the last row of the old stage.
        f = number(saved, 52)
        found = (
            0 < f < len(rows)
            and rows[f - 1, 3] == i + 1
            and rows[f, 3] == (10 if i in (4, 6) else i + 2)
        )
        stages.append(
            {
                "stage": i + 1,
                "frame": f + 1,
                "found": bool(found),
                **examine(saved, rows[f] if found else None),
            }
        )
    last = rows[-1]
    clear = playback_end(last) == "clear"
    if lost is not None:
        kind = "out"
        final = lost
        expected = n
        found = bool(len(rows) == n and last[5] == 255 and last[3] == lost[3])
    elif slot(9)[3] == 10:
        kind = "clear"
        final = slot(9)
        # ISD 1.30 stores the tape at credits tick 2700 and ends playback at 889.
        expected = n - 1811
        found = bool(clear and len(rows) == expected)
    else:
        kind = None
        final = slot(9)
        expected = None
        found = False
    return {
        "header_frames": n,
        "stage_checks": stages,
        "recorded_end": {
            "kind": kind,
            "stage": final[3] if kind else None,
            "expected_frame": expected,
            "matched": found,
        },
        "final": examine(final, last if found or (clear and kind == "clear") else None),
    }


def credits(rows):
    """Recompute all three subtotals and the 100 additions from Stage.cpp, using observed rank."""
    if playback_end(rows[-1]) != "clear":
        return None
    result = rows[rows[:, 3] == 10]
    if len(result) != 890 or any(number(r, 476) != i for i, r in enumerate(result)):
        raise ValueError("incomplete credits")
    r = result[31]
    difficulty = int(r[2]) + 1
    grade = int(r[417]) + 1
    factor = (number(r, 28, 2) + 1) * grade * difficulty
    subtotal = [
        int(r[5]) * factor * 2500000000000000,
        int(r[6]) * factor * 625000000000000,
        (number(r, 88, 8, True) + 100000000000000) * grade * difficulty * 512,
    ]
    mod = 1 << 64
    sub = [(x % mod) // 100 for x in subtotal]
    award = [x * difficulty * difficulty % mod for x in sub]
    high, low = number(result[0], 64), number(result[0], 80, 8)
    wrong = []
    ready = bool(r[416] and not result[30, 416])
    for i, row in enumerate(result):
        # The update for stage frame 50 is observed with the counter already incremented.
        if 51 <= i <= 150:
            for value in award:
                for _ in range(10):
                    carry, low = divmod(
                        min((low + value) % mod, 9999999999999999990), 10**18
                    )
                    high += carry
            if difficulty == 4:
                high += high // 100
        if number(row, 64) != high or number(row, 80, 8) != low:
            wrong.append(number(row, 472))
        if 31 <= i <= 150:
            ready &= [number(row, 424 + 8 * j, 8) for j in range(6)] == sub + award
    return {
        "before": counters(result[0])["score"],
        "rank": grade - 1,
        "subtotals": list(map(str, sub)),
        "awards": list(map(str, award)),
        "first_award_frame": number(result[51], 472),
        "last_award_frame": number(result[150], 472),
        "final": str(high * 10**18 + low),
        "result_fields_ok": ready,
        "different_frames": len(wrong),
        "first_difference": wrong[0] if wrong else None,
    }
