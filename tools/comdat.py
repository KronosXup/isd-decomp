"""Identify duplicate sections by their contents and the targets of every reference.

A preference selects a named representative. It cannot make two different
sections equal. Work entirely on the compiler's original .lib members.
"""

import csv
import struct
from collections import defaultdict

from archives import RELOC, Object, entries
from shared import ROOT, require

PLAN = ROOT / "toolchain/icf.tsv"
LIBRARIES = ("DxLib", "DxUseCLib", "libjpeg", "libtiff", "vorbis_static")
KINDS = {
    "function": (".text",),
    "vtable": (".rdata",),
    "handler": (".text$x",),
    "unwind": (".xdata$x",),
    "exception": (".text$x", ".xdata$x"),
}


def classes(objects):
    """Refine equal read-only COMDATs until relocation targets also agree.

    Start with a strict match of section kind, raw data, offsets, and reference
    types. Then split classes on the destination class and intra-section offset
    of each reference. A cycle of references stabilizes without recursion.
    """
    cells = {}
    for member, obj in objects.items():
        for index, (section, size, _, _, _, flags) in obj.headers.items():
            if not size or not flags & 0x1000 or flags & 0x80000000:
                continue
            if section.startswith((".text", ".rdata", ".xdata")):
                cells[member, index] = (section, obj.data(index), obj.sites(index))

    definitions = defaultdict(set)
    for member, obj in objects.items():
        for sym in obj.symbols.values():
            if sym.storage == 2 and (member, sym.section) in cells:
                definitions[sym.name].add((sym.value, (member, sym.section)))

    def target(member, sym):
        entry = member, sym.section
        if entry in cells:
            return sym.value, entry
        if sym.section > 0:
            return None, ("local", member, sym.section, sym.value)
        if sym.storage == 2 and sym.section == 0 and not sym.value and len(definitions[sym.name]) == 1:
            return next(iter(definitions[sym.name]))
        return None, ("external", sym.section, sym.name, sym.value)

    refs = {}
    for key in cells:
        member, index = key
        obj = objects[member]
        refs[key] = [
            target(member, obj.symbols[n]) for _, n, _ in RELOC.iter_unpack(obj.relocations(index))
        ]

    def partition(values):
        numbers = {}
        return {k: numbers.setdefault(v, len(numbers)) for k, v in values.items()}

    current = partition(cells)
    while True:
        refined = partition(
            {k: (current[k], tuple((off, current.get(dst, dst)) for off, dst in refs[k])) for k in current}
        )
        if refined == current:
            break
        current = refined
    groups = defaultdict(list)
    for k, identifier in current.items():
        groups[identifier].append(k)
    return current, groups


def description(obj, index):
    # For exception records, use their parent method instead of VC6's local
    # compiler-generated labels. One preference can cover both associated parts.
    section = obj.headers[index][0]
    if section.endswith("$x"):
        aux = obj.section_symbol(index).aux
        if aux[14] == 5:
            index = struct.unpack_from("<H", aux, 12)[0]
    labels = obj.labels(index)
    return section, labels[0].name if labels else None


def selected(owner, candidates, descriptions, condition):
    mode, *names = condition.split()
    if mode == "member":
        require(not names, "unexpected member filter")
        return {v for v in candidates if v[0] == owner[0]}
    if mode == "library":
        require(not names, "unexpected library filter")
        return {v for v in candidates if v[0].split("/")[0] == owner[0].split("/")[0]}
    if mode == "all":
        require(not names, "unexpected COMDAT selection")
        return candidates
    require(mode in ("only", "except") and names, "missing COMDAT selectors")
    keep = set()
    for value in names:
        member, _, name = value.rpartition("!")
        matches = [
            key for key in candidates if descriptions[key][1] == name and (not member or member == key[0])
        ]
        require(len(matches) == 1 and matches[0] not in keep, f"ambiguous or missing symbol {value}")
        keep.add(matches[0])
    return keep if mode == "only" else candidates - keep


def plan(archives):
    parts = {}
    for stem, raw in archives.items():
        for part in entries(raw):
            if part.name.endswith(".obj"):
                key = stem + "/" + part.name[:-4]
                require(key not in parts, f"ambiguous archive member {key}")
                parts[key] = part
    objects = {key: Object(part.data) for key, part in parts.items()}
    ids, groups = classes(objects)
    spec = {key: description(objects[key[0]], key[1]) for key in ids}
    names = defaultdict(list)
    for (member, index), (kind, name) in spec.items():
        if name:
            names[member, kind, name].append((member, index))

    result, seen = [], set()
    with PLAN.open(encoding="ascii", newline="") as f:
        preferences = list(csv.DictReader(f, delimiter="\t", quoting=csv.QUOTE_NONE))
    for row in preferences:
        member, name = row["member"], row["prefer"]
        for kind in KINDS[row["kind"]]:
            matches = names[member, kind, name]
            require(len(matches) == 1, f"unknown or ambiguous library symbol {name}")
            (owner,) = matches
            candidates = set(groups[ids[owner]]) - {owner}
            aliases = selected(owner, candidates, spec, row["selection"])
            # A class can have multiple local representatives. Leave the final
            # cross-library fold to LINK, preserving the normal lazy indexes.
            require(seen.isdisjoint(aliases | {owner}), "conflicting folding preferences")
            seen.update(aliases | {owner})
            require(aliases, f"missing duplicate body for {name}")
            result.append((owner, sorted(aliases)))
    summary = {
        "members_examined": len(objects),
        "comdats_examined": len(ids),
        "equivalence_classes": len(groups),
        "preferences": len(preferences),
        "automatic_membership": sum(r["selection"] in ("all", "member", "library") for r in preferences),
        "alias_references_checked": sum(
            len(objects[k].sites(n)) for _, others in result for k, n in others
        ),
    }
    return parts, result, summary
