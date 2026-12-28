"""Full comparison, including file-length changes."""

import json

from shared import digest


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
        (dll.dll, [(t.name, t.hint, t.ordinal) for t in dll.imports])
        for dll in pe.DIRECTORY_ENTRY_IMPORT
    ]
