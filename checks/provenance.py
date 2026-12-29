"""Independent provenance checks for the compiler and static-library code."""

import re
import struct
from bisect import bisect_right
from collections import Counter, defaultdict
from html import unescape
from pathlib import PureWindowsPath

from archives import RELOC, Object, entries
from globals_pdb import check_globals
from linkdb import Database, u32
from shared import read_map, require, tsv
from solution import vendor_names
from vs2008 import PDB_PATH

BASE = 0x400000
GAME_END = 0x43D170


def build_log(root):
    log = (root / "VCBuild.log").read_text(encoding="utf-8")
    require("0 error(s), 0 warning(s)" in log and "1 Projects succeeded" in log, "VCBuild 未通过")
    report = unescape((root / "intermediate/BuildLog.htm").read_text(encoding="utf-16"))
    args = re.findall(r"\[\n(.+?)\n\]", report, re.DOTALL)
    (comp,) = [a for a in args if "/O2 " in a and "/Fo" in a]
    (link,) = [a for a in args if a.startswith("/OUT:")]
    for option in ("/GL ", "/MT ", "/Gy ", "/Zi "):
        require(option in comp, f"missing compiler option {option}")
    for option in ("/LTCG ", "/OPT:REF ", "/OPT:ICF ", "/RELEASE ", "/DYNAMICBASE ", "/MANIFEST "):
        require(option in link, f"missing linker option {option}")
    require(
        not re.search(r"[-/](?:order|alternatename|include|pdbaltpath):", link, re.IGNORECASE),
        "LINK 使用了额外的排序、符号或路径选项",
    )
    require(report.lower().count('command line "link.exe') == 1, "链接次数异常")
    require(report.lower().count('command line "mt.exe') == 1, "清单嵌入次数异常")
    units = list(dict.fromkeys(r["unit"] for r in tsv("functions.tsv")))
    compiled = re.findall(r"\\(\w+\.cpp)\b", comp)
    ordered = re.findall(r"\\(\w+)\.obj\b", link)
    require(len(units) == 18 and sorted(compiled) == sorted(units), "编译单元清单不符")
    require([u + ".cpp" for u in ordered] == units, "VCBuild 对象输入顺序不同")
    require(all((root / "intermediate" / (u + ".obj")).is_file() for u in ordered), "缺少实际编译单元")
    return units


def contribution_data(obj, index):
    sites = []
    for pos, symbol, kind in RELOC.iter_unpack(obj.relocations(index)):
        # The x86 exception-list head is a fixed FS:[0] reference.
        if kind == 6 and obj.symbols[symbol].name == "__except_list":
            require(u32(obj.data(index), pos) == 0, "bad exception-list operand")
            continue
        sites.append((pos, kind))
    return obj.data(index), tuple(sorted(sites))


def code_inventory(kit):
    originals = [kit / "vc9/lib/libcmt.lib"]
    originals.extend(kit / "dx" / name for name in vendor_names() if name.endswith(".lib"))
    result = defaultdict(set)
    for path in originals:
        for member in entries(path.read_bytes()):
            if not member.data.startswith(b"L\x01"):
                continue
            obj = Object(member.data)
            for index, (name, size, _, _, _, flags) in obj.headers.items():
                if not size or not flags & 0x20 or not name.startswith(".text"):
                    continue
                key = path.name.lower(), member.name.lower(), size
                result[key].add(contribution_data(obj, index))
    return result


def unbound(mem, rva, length, refs):
    """Read the compiler's original addends from the linker PDB, for comparison only."""
    view = bytearray(mem[rva : rva + length])
    sites = []
    end = 0
    for fix in sorted(refs, key=lambda f: f.site):
        offset = fix.site - rva
        require(end <= offset <= length - 4, "跨贡献块的重定位")
        end = offset + 4
        if fix.kind == 20:
            value = fix.target - fix.site - 4
        elif fix.kind == 6:
            value = BASE + fix.target
        else:
            raise ValueError(f"unexpected .text fixup {fix.kind}")
        addend = (u32(view, offset) - value) & 0xFFFFFFFF
        struct.pack_into("<I", view, offset, addend)
        sites.append((offset, fix.kind))
    return bytes(view), tuple(sites)


def check_pdb(pe, db):
    (info,) = pe.DIRECTORY_ENTRY_DEBUG
    pos = info.struct.PointerToRawData
    require(pe.__data__[pos : pos + 4] == b"RSDS", "非 CodeView 映像")
    require(pe.__data__[pos + 4 : pos + 20] == db.identifier, "原始 PDB 标识不一致")
    require(u32(pe.__data__, pos + 20) == db.age, "原始 PDB age 不一致")
    require(pe.__data__[pos + 24 : pos + 86] == PDB_PATH.encode("utf8") + b"\0", "原始 PDB 路径不同")


def verify_dxlib(target, db, code, addrs, refs, calls):
    """Distinguish the API's declaring object from the body kept by LINK /OPT:ICF."""
    by_address = defaultdict(dict)
    for address, name, obj in read_map(target / "Illusion.map"):
        if obj.startswith("DxLib:"):
            by_address[address][name] = obj.split(":", 1)[1]
    rows = list(tsv("dx.tsv"))
    old = Counter(min(int(r["candidates"]), 2) for r in rows)
    require(old == {0: 4, 1: 47, 2: 8}, "旧版候选分类不同")
    locations = {rva + BASE: i for i, rva in enumerate(addrs)}
    targets = Counter(f.target + BASE for f in calls)
    fields = Counter()
    result = []
    for r in rows:
        va = int(r["address"], 16)
        names = by_address[va]
        i = locations[va]
        c = code[i]
        require(names.get(r["symbol"]) == r["object"], "DxLib 声明对象或符号不同")
        require(int(r["size"]) == c.size and targets[va] > 0, "DxLib 长度或调用数不同")
        owner, archive = [PureWindowsPath(n).name for n in db.modules[c.module]]
        require(archive.lower() == "dxlib.lib" and owner in names.values(), "DxLib 实体归属异常")
        fixes = Counter(f.kind for f in refs[i])
        fields.update(fixes)
        result.append(
            {
                "address": r["address"],
                "name": r["name"],
                "early_alias": r["early_alias"],
                "candidates": int(r["candidates"]),
                "size": c.size,
                "aliases": names,
                "compiled_from": owner,
                "references_from_game": targets[va],
                "highlow": fixes[6],
                "rel32": fixes[20],
            }
        )
    require(fields == {6: 421, 20: 235}, "DxLib 入口引用数不同")
    return result


def trace(build, pe, kit=None):
    target = build / "native"
    units = build_log(build)
    db = Database(target / "Illusion.pdb")
    symbols = {n: a for a, n, _ in read_map(target / "Illusion.map")}
    cg = Object((build / "intermediate/Illusion.obj").read_bytes())
    counts = Counter(h[0] for h in cg.headers.values())
    require(counts[".text"] == 123 and counts[".rdata"] == 982, "LTCG 贡献计数不同")
    dir32 = sum(kind == 6 for i in cg.headers for _, kind in cg.sites(i))
    require(dir32 == 14396, "LTCG OBJ 的 DIR32 计数不同")
    require(not any("LayoutPartitionProbe_" in s.name for s in cg.symbols.values()), "发现旧版探针")
    names = {s.name: s.section for s in cg.symbols.values() if s.section > 0 and s.storage == 2}
    check_pdb(pe, db)

    code = sorted((c for c in db.chunks if c.sid == 1), key=lambda c: c.offset)
    require(len(code) == 4008, "代码贡献块数量不符")
    fixnum = Counter(f.kind for f in db.fixups)
    require(fixnum == {6: 40260, 20: 17682, 7: 467}, "LINK 原始重定位记录数不符")
    live = {e.rva for b in pe.DIRECTORY_ENTRY_BASERELOC for e in b.entries if e.type == 3}
    require(live == {f.site for f in db.fixups if f.kind == 6}, "PDB 与 PE 的重定位集合不同")
    base = pe.sections[0].VirtualAddress
    addrs = [base + c.offset for c in code]
    refs = defaultdict(list)
    for f in db.fixups:
        if base <= f.site < base + pe.sections[0].Misc_VirtualSize:
            refs[bisect_right(addrs, f.site) - 1].append(f)
    game = list(tsv("functions.tsv"))
    raw = pe.get_memory_mapped_image()
    archive = code_inventory(kit) if kit else None
    names_seen = set()
    verified, thunks = 0, 0
    for i, (c, off) in enumerate(zip(code, addrs, strict=True)):
        owner, lib = [PureWindowsPath(n).name for n in db.modules[c.module]]
        data = unbound(raw, off, c.size, refs[i])
        if i < len(game):
            r = game[i]
            name = r["coff"]
            require(symbols[name] == BASE + off == int(r["start"], 16), f"函数位置异常 {name}")
            require(owner == r["unit"][:-4] + ".obj", f"编译单元不同 {owner}")
            require(cg.headers[names[name]][0] == ".text", f"非代码符号 {name}")
            require(contribution_data(cg, names[name]) == data, f"源码与原生链接不符 {name}")
            names_seen.add(owner)
        elif owner == "Import:KERNEL32.dll" or owner == "KERNEL32.dll":
            require(
                symbols["_RtlUnwind@16"] == BASE + off
                and c.size == 6
                and data[1] == ((2, 6),)
                and u32(data[0], 2) == 0
                and refs[i][0].target + BASE == symbols["__imp__RtlUnwind@16"],
                "意外的导入跳板",
            )
            thunks += 1
        elif archive is not None:
            key = lib.lower(), owner.lower(), c.size
            require(data in archive[key], f"原始库内找不到代码 {owner} {off:#x}")
            verified += 1
    require(len(names_seen) == len(units) and thunks == 1, "不完整的游戏或跳板贡献")
    require(archive is None or verified == 3906, "缺少库代码贡献")
    local = [f for f in db.fixups if base <= f.site < GAME_END - BASE]
    calls = [f for f in local if f.kind == 20]
    targets = {int(t["address"], 16) for t in tsv("dx.tsv")}
    dx = [f for f in calls if f.target + BASE in targets]
    require(len(dx) == 905 and {f.target + BASE for f in dx} == targets, "DxLib 调用关系异常")
    require(len(local) == 18035 and len(calls) == 3675, "游戏引用计数异常")
    for r in tsv("literals.tsv"):
        require(symbols[r["coff"]] == int(r["address"], 16), "数值常量地址不符")
    return {
        "unit_order": units,
        "code_contributions": len(code),
        "source_functions": len(game),
        "ltcg_text": counts[".text"],
        "ltcg_rdata": counts[".rdata"],
        "archive_code_verified": verified if archive is not None else None,
        "import_thunks": thunks,
        "fixup_counts": {str(k): v for k, v in sorted(fixnum.items())},
        "game_references": len(local),
        "game_rel32": len(calls),
        "dxlib_rel32": len(dx),
        "dxlib": verify_dxlib(target, db, code, addrs, refs, calls),
        "globals": check_globals(target, pe),
        "pdb_matches_native_image": True,
    }
