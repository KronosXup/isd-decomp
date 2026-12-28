"""Check the classic VC9 x86 type and global symbol streams against the game image."""

import re
import struct

from linkdb import MultiStream, u32
from shared import read_map, require, tsv

START, END = 0x8AC978, 0xAF6E81
# CodeView simple types used by GV.h.
SIMPLE = {
    0x11: ("short", 2),
    0x20: ("unsigned char", 1),
    0x30: ("bool", 1),
    0x40: ("float", 4),
    0x41: ("double", 8),
    0x70: ("char", 1),
    0x74: ("int", 4),
}
ARRAY, STRUCT, FIELDS, MEMBER, GDATA32 = 0x1503, 0x1505, 0x1203, 0x150D, 0x110D


def records(stream, pos=0):
    while pos < len(stream):
        size, tag = struct.unpack_from("<HH", stream, pos)
        end = pos + 2 + size
        require(size >= 2 and end <= len(stream) and end % 4 == 0, "bad CodeView record")
        yield tag, stream[pos + 4 : end]
        pos = end


def numeric(buf, pos):
    number = struct.unpack_from("<H", buf, pos)[0]
    if number < 0x8000:
        return number, pos + 2
    if number == 0x8002:
        return struct.unpack_from("<H", buf, pos + 2)[0], pos + 4
    require(number == 0x8004, "unsupported CodeView length")
    return u32(buf, pos + 2), pos + 6


def name(buf, pos):
    return buf[pos : buf.index(0, pos)].decode("ascii")


class Types:
    def __init__(self, tpi):
        version, header, first, end, length = struct.unpack_from("<5I", tpi)
        require(version == 20040203 and header + length == len(tpi), "invalid TPI stream")
        self.table = dict(enumerate(records(tpi, header), first))
        require(len(self.table) == end - first, "wrong type count")
        self.structs = {}
        for tag, data in self.table.values():
            if tag == STRUCT:
                size, pos = numeric(data, 16)
                if size:
                    self.structs[data[pos : data.index(0, pos)]] = size, u32(data, 4)

    def describe(self, index):
        if index in SIMPLE:
            return SIMPLE[index]
        tag, data = self.table[index]
        if tag == STRUCT:
            size, pos = numeric(data, 16)
            label = name(data, pos)
            length, _ = self.structs[label.encode("ascii")]
            require(size in (0, length), "conflicting structure definitions")
            return label, length
        require(tag == ARRAY, "unexpected game variable type")
        size, _ = numeric(data, 8)
        elem, width = self.describe(u32(data, 0))
        base, dims, rest = elem.partition("[")
        require(width > 0 and size % width == 0, "invalid array length")
        return f"{base}[{size // width}]" + dims + rest, size

    def cursor(self):
        _, index = self.structs[b"NameCursor"]
        tag, data = self.table[index]
        require(tag == FIELDS, "missing cursor fields")
        result, pos = {}, 0
        while pos < len(data):
            kind, _, type_id = struct.unpack_from("<HHI", data, pos)
            require(kind == MEMBER and self.describe(type_id) == ("char", 1), "unexpected cursor field")
            offset, pos = numeric(data, pos + 8)
            label = name(data, pos)
            result[label] = offset
            pos = (pos + len(label) + 4) & ~3
        require(result == {"column": 0, "row": 1}, "cursor layout changed")
        return result


def check_globals(directory, pe):
    streams = MultiStream(directory / "Illusion.pdb").streams
    types = Types(streams[2])
    dbi = streams[3]
    symbol_index = struct.unpack_from("<H", dbi, 20)[0]
    variables = {}
    for tag, data in records(streams[symbol_index]):
        if tag != GDATA32:
            continue
        type_id, offset, section = struct.unpack_from("<IIH", data)
        if section != 3:
            continue
        address = pe.OPTIONAL_HEADER.ImageBase + pe.sections[section - 1].VirtualAddress + offset
        if START <= address < END:
            key = name(data, 10)
            require(key not in variables, "duplicate global name")
            variables[key] = (address, *types.describe(type_id))

    expected = {r["name"]: (int(r["address"], 16), r["type"], int(r["bytes"])) for r in tsv("globals.tsv")}
    require(len(expected) == 154 and variables == expected, "变量起点、类型或大小不同")
    mapped = {}
    for address, symbol, unit in read_map(directory / "Illusion.map"):
        if unit == "Main.obj" and START <= address < END:
            match = re.fullmatch(r"\?(\w+)@@3.*", symbol)
            require(match and match[1] not in mapped, "invalid global in MAP")
            mapped[match[1]] = address
    require(mapped == {k: row[0] for k, row in expected.items()}, "PDB 与 MAP 的全局变量不同")

    # These values come from the actual linked code. The caller compares every
    # byte of this range to the independent reference, including every operand.
    refs = []
    for block in pe.DIRECTORY_ENTRY_BASERELOC:
        for r in block.entries:
            if r.type == 3 and 0x1000 <= r.rva < 0x3D170:
                value = pe.get_dword_at_rva(r.rva)
                if START <= value < END:
                    refs.append(value)
    unique = set(refs)
    require(len(refs) == 9221 and len(unique) == 556, "全局引用数量不同")
    require(set(mapped.values()) <= unique, "缺少全局变量起点引用")
    fields = types.cursor()
    cursor = {k: mapped["cursor"] + v for k, v in fields.items()}
    require(set(cursor.values()) <= unique, "缺少光标行列引用")
    prev = START
    total = 0
    for address, _, width in sorted(variables.values()):
        require(prev <= address < address + width <= END, "global storage overlap")
        prev = address + width
        total += width
    require(prev == END and total == 2401507, "全局数据范围异常")
    return {
        "objects": len(variables),
        "bytes": total,
        "between_objects": END - START - total,
        "start": START,
        "end_exclusive": END,
        "references": len(refs),
        "distinct_targets": len(unique),
        "name_cursor": cursor,
    }
