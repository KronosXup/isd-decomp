"""Small utilities shared by the ISD 1.30 native build and verifier."""

import csv
import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
KIT_SHA256 = "161e7a5ddd9354d570241b3d464c9775857c073af6b06f76e30977f5b86e9268"
TARGET_SIZE = 2767872
TARGET_SHA256 = "bf2f972be20f07c84e17aaa3be82bed1e637eb201349e6adf88ea9ce91ca57d6"


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def file_hash(path):
    with Path(path).open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def dump(path, value):
    Path(path).write_text(json.dumps(value, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def tsv(filename):
    with (ROOT / "evidence" / filename).open(encoding="utf-8") as f:
        yield from csv.DictReader(f, delimiter="\t", quoting=csv.QUOTE_NONE)


def fresh(path):
    path = Path(path).absolute()
    path.mkdir(parents=True, exist_ok=True)
    require(not any(path.iterdir()), f"需要空目录，已有文件会保留在 {path}")
    return path


def inventory(path):
    return {
        p.relative_to(path).as_posix(): file_hash(p)
        for p in sorted(path.rglob("*"))
        if p.is_file() and "__pycache__" not in p.parts
    }


def read_map(path):
    pattern = re.compile(r"\s*([0-9a-fA-F]{4}):[\da-fA-F]{8}\s+(\S+)\s+([\da-fA-F]{8})\s+(.*)")
    for line in Path(path).read_text(encoding="latin1").splitlines():
        match = pattern.fullmatch(line)
        if match:
            tail = match[4].strip().split()
            if int(match[1], 16):
                yield int(match[3], 16), match[2], tail[-1] if tail else ""
