"""Prepare project-private library symbols for the original LINK 9.0 ICF choices.

Inputs are the vendor libraries and the freshly compiled no-model DxLib.
No game object, PDB or executable is an input. Never write section data,
relocation records, COMDAT body lengths, alignment or fill bytes.
"""

import struct
from collections import Counter
from pathlib import Path

from archives import SECTION, SYMBOL, Object, audit_indexes, entries
from comdat import LIBRARIES, plan
from shared import digest, require

FILTER = "DxUseCLib/DxUseCStrmBaseFilter"
PUBLIC = 2
STATIC = 3


def vc6_sections(obj):
    """Return the section numbers in the DirectShow class emission order.

    The 3.13d VC6 library puts the adjustor thunks for two classes on the
    other side of their neighbours. Only the 40-byte section table entries
    move. COFF data pointers and all relocation tables stay where they are.
    """
    indices = list(obj.headers)
    by_name = {s.name: s.section for s in obj.symbols.values() if s.section > 0}
    for method, suffix in (
        ("QueryInterface", "AGJABU_GUID@@PAPAX@Z"),
        ("AddRef", "AGKXZ"),
        ("Release", "AGKXZ"),
    ):
        a = by_name[f"?{method}@D_CPosPassThru@@W3{suffix}"]
        b = by_name[f"?{method}@D_CSampleGrabber@@WJE@{suffix}"]
        require(a < b and obj.headers[a][0] == obj.headers[b][0] == ".text", "unexpected DirectShow thunks")
        indices[a - 1], indices[b - 1] = b, a
    return indices


def permute(original):
    obj = Object(original)
    order = vc6_sections(obj)
    updated = bytearray(original)
    mapping = dict(zip(order, obj.headers, strict=True))
    for old, new in mapping.items():
        left, right = obj.offset(old), obj.offset(new)
        updated[right : right + SECTION.size] = original[left : left + SECTION.size]
    for sym in obj.symbols.values():
        if sym.section <= 0:
            continue
        struct.pack_into("<h", updated, sym.offset + 12, mapping[sym.section])
        if sym.storage == STATIC and sym.aux and sym.name == obj.headers[sym.section][0]:
            parent = struct.unpack_from("<h", sym.aux, 12)[0]
            if parent in mapping:
                struct.pack_into("<h", updated, sym.offset + SYMBOL.size + 12, mapping[parent])
    return bytes(updated)


class Symbols:
    """Preserve all existing symbol indices while expressing linker aliases."""

    def __init__(self, key, member):
        self.name = key
        self.original = member.data
        self.obj = Object(member.data)
        self.records = bytearray(self.obj.blob[self.obj.table : self.obj.strings])
        self.strings = bytearray(self.obj.blob[self.obj.strings :])
        self.appended = {}
        self.spellings = {
            sym.name: self.original[sym.offset : sym.offset + 8] for sym in self.obj.symbols.values()
        }

    def spelling(self, text):
        if text in self.spellings:
            return self.spellings[text]
        value = text.encode("ascii")
        if len(value) <= 8:
            return value.ljust(8, b"\0")
        offset = len(self.strings)
        self.strings.extend(value + b"\0")
        return struct.pack("<II", 0, offset)

    def add(self, name, section, value=0, storage=PUBLIC):
        desired = (section, value, storage)
        if name in self.appended:
            require(self.appended[name] == desired, "conflicting external definition")
            return
        self.appended[name] = desired
        self.records.extend(SYMBOL.pack(self.spelling(name), value, section, 0, storage, 0))

    def rename(self, sym, name):
        pos = sym.index * SYMBOL.size
        self.records[pos : pos + 8] = self.spelling(name)

    def fold_into(self, section, owner, target):
        a, b = self.obj, owner.obj
        group = b.labels(target)[0].name
        require(a.headers[section][0] == b.headers[target][0], "incompatible sections")
        require(a.headers[section][5] & 0x1000 and b.headers[target][5] & 0x1000, "COMDAT required")
        require(a.data(section) == b.data(target), f"COMDAT bytes differ in {group}")
        require(a.sites(section) == b.sites(target), f"COFF reference types differ in {group}")
        # Keep the original COMDAT and its position, with a private label.
        # Ordinary dead-stripping then discards its unreferenced body.
        self.add(a.labels(section)[0].name, section, storage=STATIC)
        definition = a.section_symbol(section)
        if definition.aux[14] == 5:
            # The corresponding exception record is shared as well. Detach
            # the unused associative record from its still-live parent.
            start = (definition.index + 1) * SYMBOL.size + 12
            self.records[start : start + 3] = b"\0\0\1"
        for label in a.labels(section):
            pos = label.index * SYMBOL.size
            if self is owner:
                struct.pack_into("<h", self.records, pos + 12, target)
            else:
                require(label.value == 0, "cross-object reference to an interior label")
                if label.storage == PUBLIC:
                    owner.add(label.name, target)
                else:
                    # Retain the original private label. Give the same name
                    # external linkage at the selected body if necessary.
                    leader = b.labels(target)[0]
                    require(
                        leader.value == 0 and leader.storage in (STATIC, PUBLIC), "invalid section owner"
                    )
                    if leader.storage == STATIC:
                        owner.add(leader.name, target)
                    self.rename(label, leader.name)
                struct.pack_into("<IhHB", self.records, pos + 8, 0, 0, 0, PUBLIC)

    def order_definitions(self, target, aliases):
        # Keep the definition/auxiliary pair ahead of the first label.
        if not aliases:
            return
        start = min(self.obj.section_symbol(n).index for n in aliases) * SYMBOL.size
        end = self.obj.section_symbol(target).index * SYMBOL.size
        if start < end:
            a, b = slice(start, start + 36), slice(end, end + 36)
            self.records[a], self.records[b] = self.records[b], self.records[a]

    def finish(self):
        head = bytearray(self.obj.blob[: self.obj.table])
        struct.pack_into("<I", head, 12, len(self.records) // SYMBOL.size)
        struct.pack_into("<I", self.strings, 0, len(self.strings))
        result = bytes(head + self.records + self.strings)
        if self.name == FILTER:
            result = permute(result)
        return result, confirm(self.name, self.original, result)


def confirm(key, old, new):
    """Check complete immutable spans, then each individual payload and fixup table."""
    a, b = Object(old), Object(new)
    require(a.table == b.table and len(a.headers) == len(b.headers), "member extent changed")
    begin = a.offset(len(a.headers) + 1)
    require(old[begin : a.table] == new[begin : b.table], f"changed raw COFF bytes in {key}")
    require(old[:12] == new[:12] and old[16:20] == new[16:20], "unexpected object header change")
    indices = vc6_sections(a) if key == FILTER else list(a.headers)
    code = relocs = 0
    for src, dst in zip(indices, b.headers, strict=True):
        left, right = a.offset(src), b.offset(dst)
        require(
            old[left : left + SECTION.size] == new[right : right + SECTION.size], "section metadata changed"
        )
        require(a.data(src) == b.data(dst), "section bytes changed")
        require(a.relocations(src) == b.relocations(dst), "relocation records changed")
        if a.headers[src][5] & 0x20:
            code += a.headers[src][1]
        relocs += a.headers[src][4]
    return {
        "sections": len(indices),
        "code_bytes": code,
        "relocation_records": relocs,
        "payload_sha256": digest(old[begin : a.table]),
    }


def prepare_members(dx, kit):
    """Return the individual COFF objects for LIB.exe and a reproducible audit."""
    libs = {}
    for stem in LIBRARIES:
        path = (Path(dx) if stem == "DxLib" else Path(kit) / "dx/lib") / (stem + ".lib")
        libs[stem] = path.read_bytes()
    parts, groups, summary = plan(libs)
    keys = {key for owner, aliases in groups for key, _ in (owner, *aliases)}
    members = {key: Symbols(key, parts[key]) for key in sorted(keys)}
    details = {}
    for (key, target), aliases in groups:
        owner = members[key]
        for sym, section in aliases:
            members[sym].fold_into(section, owner, target)
        owner.order_definitions(target, [s for m, s in aliases if m == key])
    updates = {}
    for key, member in members.items():
        updates[key], details[key] = member.finish()
    prior = {s.name for member in members.values() for s in member.obj.symbols.values()}
    current = {s.name for data in updates.values() for s in Object(data).symbols.values()}
    require(current <= prior, "unexpected new COFF symbol name")
    inputs = {}
    original = Counter()
    old_count = 0
    for stem in sorted({s.split("/")[0] for s in keys}):
        old, n = audit_indexes(libs[stem])
        original.update(old)
        old_count += n
        inputs[stem] = [
            (part.name, updates.get(stem + "/" + part.name[:-4], part.data))
            for part in entries(libs[stem])
            if part.name.endswith(".obj")
        ]
    report = {
        "libraries": sorted(inputs),
        "changed_members": len(members),
        "groups": len(groups),
        "aliases": sum(len(aliases) for _, aliases in groups),
        "thunk_headers_moved": sum(i != n for i, n in enumerate(vc6_sections(members[FILTER].obj), 1)),
        **summary,
        "members": details,
        "original_index_entries": old_count,
        "new_spellings": sorted(current - prior),
    }
    return inputs, original, report


def verify_archives(prepared, folder):
    """Independently check the real librarian's output, without rewriting any index."""
    inputs, original, report = prepared
    public = Counter()
    total = count = 0
    require({p.name for p in folder.iterdir()} == {s + ".lib" for s in inputs}, "unexpected archive set")
    for stem, expected in inputs.items():
        raw = (folder / (stem + ".lib")).read_bytes()
        actual = [(m.name, m.data) for m in entries(raw) if m.name not in ("/", "//")]
        require(actual == expected, f"library contents or order differ {stem}")
        current, n = audit_indexes(raw, complete=True)
        public.update(current)
        total += n
        count += len(actual)
    require(not (original - public), "public definitions lost during folding")
    # Every new external name was already verified in the source member
    # inventory. The actual member bytes agree with those records.
    promoted = sorted(public - original)
    return {
        **report,
        "archive_members_verified": count,
        "preserved_public_names": len(original),
        "private_links": len(promoted),
        "promoted_names": promoted,
        "prepared_index_entries": total,
    }
