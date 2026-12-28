"""Whole-file comparison and independently measured diagnostic baselines."""

import json

import pefile
from shared import digest, inventory, read_map, require, tsv


def differences(original, output):
    """Compare positions, including extra or missing tail bytes. No masking."""
    total = abs(len(original) - len(output))
    first = None
    for i, (a, b) in enumerate(zip(original, output, strict=False)):
        if a != b:
            total += 1
            if first is None:
                first = i
    if total and first is None:
        first = min(len(output), len(original))
    return {
        "size": len(output),
        "sha256": digest(output),
        "different_positions": total,
        "first_difference": first,
        "equal": (original == output),
        "ignored_ranges": [],
    }


def load_json(p):
    return json.loads(p.read_text(encoding="utf-8"))


def imports(pe):
    return [
        (dll.dll, [(t.name, t.hint, t.ordinal) for t in dll.imports]) for dll in pe.DIRECTORY_ENTRY_IMPORT
    ]


def verify_inventory(build):
    actual = inventory(build)
    outputs = load_json(build / "outputs.json")
    del actual["outputs.json"]
    require(actual == outputs, "输出文件清单或散列不同")


def baseline(original, build):
    """Diagnostic comparison only. Never accepts a raw build as a matched release."""
    raw = (build / "native/Illusion.exe").read_bytes()

    sy = {n: a for a, n, _ in read_map(build / "native/Illusion.map")}
    p, r = pefile.PE(data=raw), pefile.PE(data=original)
    return {
        "unmodified_libraries": load_json(build / "sources.json")["baseline"],
        "different_positions": differences(original, raw),
        "sections": {
            q.Name.rstrip(b"\0").decode(): differences(q.get_data(), s.get_data())
            for q, s in zip(r.sections, p.sections, strict=True)
        },
        "imports_identical": imports(p) == imports(r),
        "rich_header_identical": p.RICH_HEADER.values == r.RICH_HEADER.values,
        "game_starts": sum(sy.get(t["coff"]) == int(t["start"], 16) for t in tsv("functions.tsv")),
        "dx_starts": sum(sy.get(t["symbol"]) == int(t["address"], 16) for t in tsv("dx.tsv")),
        "float_addresses": sum(sy.get(t["coff"]) == int(t["address"], 16) for t in tsv("literals.tsv")),
    }
