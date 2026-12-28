"""Record and normalize only host-specific resource fields and build identity."""

import argparse
import struct
import sys
from pathlib import Path

import pefile

if __name__ == "__main__":
    sys.path.insert(0, str(Path(__file__).resolve().parent))
from identity import positions, restore
from shared import TARGET_SHA256, TARGET_SIZE, digest, dump, fresh, require


def resource_positions(pe):
    sec = pe.sections[3]
    rsrc = pe.OPTIONAL_HEADER.DATA_DIRECTORY[2]
    require(sec.Name.rstrip(b"\0") == b".rsrc", "unexpected resource section")
    require(
        sec.VirtualAddress == rsrc.VirtualAddress == 0x6F8000
        and rsrc.Size == 0x1300
        and sec.SizeOfRawData == 0x1400
        and sec.PointerToRawData == 0x285200,
        "unexpected resource dimensions",
    )
    require(sec.Misc_VirtualSize in (0x1300, 0x2000), "unexpected resource size")
    records = [(".rsrc.VirtualSize", sec.get_file_offset() + 8, rsrc.Size)]
    entries = pe.DIRECTORY_ENTRY_RESOURCE.entries
    require([node.id for node in entries] == [3, 14, 24], "unexpected resource types")
    for typ, node, n in zip(("ICON", "GROUP_ICON", "MANIFEST"), entries, (4264, 20, 346), strict=True):
        (child,) = node.directory.entries
        (language,) = child.directory.entries
        value = language.data.struct
        require(
            language.id == 1033 and value.Size == n and value.CodePage in (0, 1252),
            "unexpected " + typ + " descriptor",
        )
        records.append((typ + ".CodePage", value.get_file_offset() + 8, 1252))
    return records


def native_to_release(raw):
    require(len(raw) == TARGET_SIZE, "VCBuild 输出长度不符")
    p = pefile.PE(data=raw)
    require(p.generate_checksum() == p.OPTIONAL_HEADER.CheckSum, "原生映像校验和不符")
    fields = resource_positions(p)
    buf = bytearray(raw)
    for name, at, number in fields:
        struct.pack_into("<I", buf, at, number)
    final = restore(bytes(buf))
    desc = [(name, pos, 4) for name, pos, _ in fields] + list(positions(p))
    report, allowed = [], set()
    for name, at, length in desc:
        old, new = raw[at : at + length], final[at : at + length]
        report.append(
            {"field": name, "offset": at, "size": length, "before": old.hex(), "after": new.hex()}
        )
        allowed.update(range(at, at + length))
    changes = [i for i, (a, b) in enumerate(zip(raw, final, strict=True)) if a != b]
    require(len(allowed) == 48 and set(changes) <= allowed, "change outside the nine named fields")
    return final, {
        "native_sha256": digest(raw),
        "final_sha256": digest(final),
        "fields": report,
        "changed_offsets": changes,
    }


def finish(out, raw):
    final, changes = native_to_release(raw)
    dump(out / "normalization.json", changes)
    require(digest(final) == TARGET_SHA256, "整文件散列未通过，原始产物已保留")
    release = fresh(out / "Release")
    (release / "Illusion.exe").write_bytes(final)
    print("Release", digest(final), "changed bytes", len(changes["changed_offsets"]), flush=True)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description="在空目录生成历史标识副本，保留 VCBuild 的原始文件")
    cli.add_argument("--native", type=Path, required=True)
    cli.add_argument("--out", type=Path, required=True)
    args = cli.parse_args()
    source = args.native.read_bytes()
    finish(fresh(args.out), source)
