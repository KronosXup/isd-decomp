"""Read the contribution map and linker fixups of a VC9 CodeView PDB.

Only MSF 7.0, DBI v70 and i386 fixups are supported. See LLVM's MSF and
DBI format descriptions. These records are written by LINK /debugtype:cv,fixup.
"""

import struct
from dataclasses import dataclass
from pathlib import Path

from shared import require


def u32(data, at):
    return struct.unpack_from("<I", data, at)[0]


class MultiStream:
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        data = self.data
        require(data[:32] == b"Microsoft C/C++ MSF 7.00\r\n\x1aDS\0\0\0", "not an MSF 7 PDB")
        block, _, count, size, _, root = struct.unpack_from("<6I", data, 32)
        self.block = block
        require(block in (512, 1024, 2048, 4096) and count * block == len(data), "invalid MSF size")
        require(self.pages(size) * 4 <= block, "multi-page MSF block map is unsupported")
        directory = self.gather(data, root * block, size)
        num = u32(directory, 0)
        sizes = struct.unpack_from(f"<{num}I", directory, 4)
        self.streams = []
        pos = 4 * (1 + num)
        for n in sizes:
            if n == 0xFFFFFFFF:
                n = 0
            self.streams.append(self.gather(directory, pos, n))
            pos += self.pages(n) * 4
        require(pos == len(directory), "unconsumed stream directory")

    def pages(self, n):
        return (n + self.block - 1) // self.block

    def gather(self, buf, pos, n):
        indices = struct.unpack_from(f"<{self.pages(n)}I", buf, pos)
        result = b"".join(self.data[i * self.block : (i + 1) * self.block] for i in indices)[:n]
        require(len(result) == n, "short MSF stream")
        return result


@dataclass(frozen=True)
class Chunk:
    sid: int
    offset: int
    size: int
    flags: int
    module: int
    data_crc: int
    rel_crc: int

    @property
    def alignment(self):
        return 1 << max(0, ((self.flags >> 20) & 15) - 1)


@dataclass(frozen=True)
class Fixup:
    kind: int
    flags: int
    site: int
    target: int


class Database:
    def __init__(self, path, *, fixups=True):
        s = MultiStream(path).streams
        self.identifier = s[1][12:28]
        dbi = s[3]
        require(
            u32(dbi, 4) == 19990903 and struct.unpack_from("<H", dbi, 58)[0] == 0x14C,
            "expected x86 DBI v70",
        )
        self.age = u32(dbi, 8)
        mods, contrib, segs, files, servers, _, debug, ec = struct.unpack_from("<8I", dbi, 24)
        self.modules = []
        pos = 64
        while pos < 64 + mods:
            m = pos + 64
            j = dbi.index(0, m)
            k = dbi.index(0, j + 1)
            self.modules.append((dbi[m:j].decode("utf8"), dbi[j + 1 : k].decode("utf8")))
            pos = (k + 4) & ~3
        require(pos == 64 + mods, "bad module table size")
        require(u32(dbi, pos) == 0xEFFE0000 + 19970605, "expected VC section contribution table")
        self.chunks = [
            Chunk(*row) for row in struct.iter_unpack("<H2xIIIH2xII", dbi[pos + 4 : pos + contrib])
        ]
        pos += contrib + segs + files + servers + ec
        require(pos + debug == len(dbi) and debug >= 12, "unexpected debug streams")
        tables = struct.unpack_from(f"<{debug // 2}H", dbi, pos)
        if not fixups:
            require(tables[2] == 0xFFFF, "unexpected diagnostic fixup stream")
            self.fixups = []
            return
        require(tables[2] < len(s), "missing LINK fixups")
        self.fixups = [Fixup(*r) for r in struct.iter_unpack("<HHII", s[tables[2]])]
        require(len({f.site for f in self.fixups}) == len(self.fixups), "duplicate PDB fixup")
