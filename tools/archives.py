"""Read-only validation of Microsoft i386 archives, indexes and COFF sections."""

import struct
from collections import defaultdict
from dataclasses import dataclass

from shared import require

COFF = struct.Struct("<HHIIIHH")
SECTION = struct.Struct("<8sIIIIIIHHI")
SYMBOL = struct.Struct("<8sIhHBB")
RELOC = struct.Struct("<IIH")


def word(buf, at):
    return int.from_bytes(buf[at : at + 4], "little")


def cstring(data, at):
    return data[at : data.index(0, at)].decode("latin1")


@dataclass(frozen=True)
class Member:
    offset: int
    name: str
    data: bytes


def entries(raw):
    require(raw.startswith(b"!<arch>\n"), "expected an ar library")
    offset, strings = 8, b""
    while offset < len(raw):
        header = raw[offset : offset + 60]
        require(len(header) == 60 and header[58:] == b"\x60\n", "invalid library directory")
        size = int(header[48:58])
        block = raw[offset + 60 : offset + 60 + size]
        require(len(block) == size, "truncated member")
        key = header[:16].decode("latin1").rstrip()
        if key == "//":
            strings = block
        elif key != "/":
            if key.startswith("/"):
                key = cstring(strings, int(key[1:])).split("/\n")[0]
            key = key.rstrip("/").replace("\\", "/").split("/")[-1]
        yield Member(offset, key, block)
        offset += 60 + size + size % 2
    require(offset == len(raw), "invalid archive alignment")


@dataclass(frozen=True)
class Symbol:
    index: int
    offset: int
    name: str
    value: int
    section: int
    storage: int
    aux: bytes


class Object:
    def __init__(self, blob):
        self.blob = blob
        machine, count, _, table, nsyms, optional, _ = COFF.unpack_from(blob)
        require((machine, optional) == (0x14C, 0), "expected a classic x86 COFF object")
        self.table = table
        self.count = nsyms
        self.strings = table + nsyms * SYMBOL.size
        require(self.strings + word(blob, self.strings) == len(blob), "unexpected COFF string table")
        self.headers = {}
        for index in range(1, count + 1):
            name, _, _, size, addr, rel, _, nr, _, flags = SECTION.unpack_from(blob, self.offset(index))
            require(nr != 0xFFFF, "overflow relocation table not supported")
            self.headers[index] = name.rstrip(b"\0").decode("latin1"), size, addr, rel, nr, flags
        self.symbols = {}
        self.by_section = defaultdict(list)
        k = 0
        while k < nsyms:
            at = table + k * SYMBOL.size
            name, value, sec, _, storage, n = SYMBOL.unpack_from(blob, at)
            if name[:4] == bytes(4):
                name = cstring(blob, self.strings + word(name, 4))
            else:
                name = name.rstrip(b"\0").decode("latin1")
            sym = Symbol(k, at, name, value, sec, storage, blob[at + 18 : at + 18 * (n + 1)])
            self.symbols[k] = sym
            if sec > 0:
                require(sec <= count, "symbol outside object")
                self.by_section[sec].append(sym)
            k += 1 + n
        require(k == nsyms, "invalid auxiliary record count")

    @staticmethod
    def offset(index):
        return COFF.size + (index - 1) * SECTION.size

    def data(self, section):
        _, n, addr, _, _, _ = self.headers[section]
        return self.blob[addr : addr + n] if addr else bytes(n)

    def relocations(self, section):
        _, _, _, table, num, _ = self.headers[section]
        return self.blob[table : table + num * RELOC.size]

    def sites(self, section):
        return tuple((off, kind) for off, _, kind in RELOC.iter_unpack(self.relocations(section)))

    def section_symbol(self, section):
        name = self.headers[section][0]
        return next(s for s in self.by_section[section] if s.name == name and s.storage == 3 and s.aux)

    def labels(self, section):
        name = self.headers[section][0]
        return [s for s in self.by_section[section] if s.name != name]


def public_indexes(raw):
    """Return the public (name, member offset) keys and the MS object table."""
    scan = entries(raw)
    first, second = next(scan), next(scan)
    require(first.name == second.name == "/", "missing archive linker tables")
    d = first.data
    size = struct.unpack_from(">I", d)[0]
    addresses = struct.unpack_from(f">{size}I", d, 4)
    keys = d[4 + 4 * size :].split(b"\0")[:size]
    a = list(zip(keys, addresses, strict=True))
    d = second.data
    m = word(d, 0)
    members = struct.unpack_from(f"<{m}I", d, 4)
    size = word(d, 4 + m * 4)
    offsets = struct.unpack_from(f"<{size}H", d, 8 + m * 4)
    keys = d[8 + 4 * m + 2 * size :].split(b"\0")[:size]
    require(all(1 <= index <= m for index in offsets), "bad archive member index")
    b = list(zip(keys, (members[k - 1] for k in offsets), strict=True))
    require(sorted(a) == sorted(b), "inconsistent Microsoft library indexes")
    return first.offset, second.offset, a, b, members


def audit_indexes(raw, *, complete=False):
    """All lazy-loader entries must still reference definitions in their members."""
    from collections import Counter

    _, _, indexed, _, offsets = public_indexes(raw)
    declarations = {}
    exported = Counter()
    for part in entries(raw):
        if part.name in ("/", "//"):
            continue
        obj = Object(part.data)
        names = {
            s.name
            for s in obj.symbols.values()
            if s.storage == 2 and (s.section > 0 or s.section == 0 and s.value != 0)
        }
        declarations[part.offset] = names
        exported.update(names)
    require(set(offsets) == set(declarations), "member directory does not cover every object")
    for name, at in indexed:
        require(name.decode("latin1") in declarations[at], "archive index points to the wrong member")
    if complete:
        names = [name.decode("latin1") for name, _ in indexed]
        require(
            set(names) == set(exported) and len(names) == len(exported), "missing or duplicate public name"
        )
    return exported, len(indexed)
