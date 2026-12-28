#!/usr/bin/env python3
"""Independent comparison of the raw linker, manifest, and final file."""

import argparse
import sys
from pathlib import Path

import pefile

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent / "checks"))
sys.path.insert(0, str(Path(__file__).resolve().parent / "tools"))
from comparison import differences, imports, load_json
from finish import native_to_release
from identity import restore
from original import reference
from provenance import trace
from shared import TARGET_SHA256, TARGET_SIZE, digest, dump, require, tsv
from solution import expected, verify_order
from winbuild import check_kit

BASE = 0x400000
GAME = (0x401000, 0x43D170)


def string_table():
    records = list(tsv("text.tsv"))
    require(len(records) == 370, "字符串清单不完整")
    for r in records:
        yield int(r["address"], 16), r["coff"], int(r["bytes"]), r["sha256"]


def highlow(pe):
    sites = set()
    for block in pe.DIRECTORY_ENTRY_BASERELOC:
        for r in block.entries:
            if r.type:
                a = BASE + r.rva
                require(r.type == 3 and a not in sites, f"invalid relocation {a:#x}")
                sites.add(a)
    return sites


def game_checks(ref, final):
    start, stop = GAME
    reference_sites = highlow(ref)
    sites = highlow(final)
    require(reference_sites == sites and len(sites) == 40260, "全程序重定位地址表不同")
    old = ref.get_data(start - BASE, stop - start)
    new = final.get_data(start - BASE, stop - start)
    result = []
    targets = list(tsv("functions.tsv"))
    require([int(t["id"]) for t in targets] == list(range(101)), "函数清单不完整")
    locations = [int(t["start"], 16) for t in targets] + [stop]
    require(locations[0] == start, "游戏区起点有误")
    for j, t in enumerate(targets):
        a, b = locations[j : j + 2]
        size = int(t["bytes"])
        require(a + size == int(t["last"], 16) + 1 <= b, t["name"])
        expected = old[a - start : b - start]
        actual = new[a - start : b - start]
        extent = max(size, len(expected.rstrip(b"\xcc")))
        require(len(actual) == b - a and actual == expected, f"游戏函数或对齐不同 {t['name']}")
        local = sorted(s for s in sites if a <= s < b)
        require(not local or local[-1] + 4 <= b, "跨函数重定位")
        result.append(
            {
                "id": j,
                "name": t["name"],
                "address": t["start"],
                "body": size,
                "tables": extent - size,
                "alignment": b - a - extent,
                "highlow": len(local),
                "sha256": digest(actual),
            }
        )
    totals = {k: sum(r[k] for r in result) for k in ("body", "tables", "alignment", "highlow")}
    require(
        totals == {"body": 241820, "tables": 3360, "alignment": 948, "highlow": 14360}, "游戏区计数不同"
    )
    require(len(old) == len(new) == 246128 and old == new, "游戏区不是连续精确匹配")

    literals = []
    for r in tsv("literals.tsv"):
        val = bytes.fromhex(r["coff"].split("@")[1])[::-1]
        va = int(r["address"], 16)
        require(final.get_data(va - BASE, len(val)) == val, f"数值常量不同 {r['coff']}")
        literals.append((va, len(val)))
    literals.extend((int(r["address"], 16), int(r["bytes"])) for r in tsv("strings.tsv"))
    require(len(literals) == len(set(literals)) == 616, "常量清单不完整")
    values = bytearray()
    for va, length in sorted(literals):
        v = final.get_data(va - BASE, length)
        require(len(v) == length and ref.get_data(va - BASE, length) == v, f"常量不同 {va:#x}")
        values.extend(v)
    require(len(values) == 4644, "常量总长不符")
    for va, name, length, expected in string_table():
        text = final.get_data(va - BASE, length)
        require(len(text) == length and text == ref.get_data(va - BASE, length), f"字符串不同 {name}")
        require(text.endswith(b"\0") and digest(text) == expected, f"CP932 摘要不同 {name}")
        require(text.decode("cp932").encode("cp932") == text, f"CP932 编码不同 {name}")
    return dict(
        matched=len(result),
        bytes=len(new),
        sha256=digest(new),
        **totals,
        constants=len(literals),
        cp932_literals=370,
        constant_bytes=len(values),
        constant_sha256=digest(values),
        details=result,
    )


def components(ref, target):
    current = pefile.PE(data=target)
    original = pefile.PE(data=ref)
    require(current.OPTIONAL_HEADER.AddressOfEntryPoint == 0x13E12E, "CRT 入口不同")
    require(current.OPTIONAL_HEADER.CheckSum == current.generate_checksum(), "PE 校验和无效")
    require(imports(original) == imports(current), "系统导入不同")

    def slots(pe):
        return [
            (m.dll, t.name or t.ordinal, t.address)
            for m in pe.DIRECTORY_ENTRY_IMPORT
            for t in m.imports
        ]

    require(slots(original) == slots(current), "IAT 地址不同")
    require(original.RICH_HEADER.values == current.RICH_HEADER.values, "工具链记录不同")
    dlls = {name.decode(): len(entries) for name, entries in imports(current)}
    require(len(dlls) == 4 and sum(dlls.values()) == 226, "导入计数不同")
    ranges = [("headers", 0, original.OPTIONAL_HEADER.SizeOfHeaders)]
    for s in original.sections:
        ranges.append((s.Name.rstrip(b"\0").decode(), s.PointerToRawData, s.SizeOfRawData))
    sections = {}
    end = 0
    for name, pos, size in ranges:
        require(pos == end, "unexpected gap between sections")
        end = pos + size
        sections[name] = differences(ref[pos:end], target[pos:end])
    require(end == len(target), "未覆盖整个文件")
    return {
        "entry": "0053e12e",
        "imports": dlls,
        "sections": sections,
        "full_highlow": len(highlow(current)),
        "game": game_checks(original, current),
    }


def check_release(raw, normalized, fields):
    # This whitelist is intentionally independent of the implementation.
    expected = {
        0x108: (4, 0x54A95AEA),
        0x158: (4, 0x2B35D4),
        0x278: (4, 0x1300),
        0x2029E4: (4, 0x54A95AEA),
        0x2660C4: (16, int.from_bytes(bytes.fromhex("bb9fdc1c35f4d84fa96b111f6286e133"), "little")),
        0x2660D4: (4, 514),
        0x2852C0: (4, 1252),
        0x2852D0: (4, 1252),
        0x2852E0: (4, 1252),
    }
    require(len(raw) == len(normalized) == TARGET_SIZE, "release size")
    allowed = set()
    for start, (length, value) in expected.items():
        require(
            int.from_bytes(normalized[start : start + length], "little") == value,
            f"标识异常 {start:#x}",
        )
        allowed.update(range(start, start + length))
    changes = [n for n, (a, b) in enumerate(zip(raw, normalized, strict=True)) if a != b]
    require(set(changes) <= allowed and changes == fields["changed_offsets"], "未申报的构建修改")
    rebuilt, report = native_to_release(raw)
    require(rebuilt == normalized and fields == report, "无法重现标识和资源字段处理")


def check_link(link, native, ref):
    before = pefile.PE(data=link)
    require(before.generate_checksum() == before.OPTIONAL_HEADER.CheckSum, "LINK 校验和无效")
    require(len(link) == TARGET_SIZE - 512, "原始 LINK 长度异常")
    old = before.sections[3]
    require(old.Misc_VirtualSize == 0x1160 and old.SizeOfRawData == 0x1200, "嵌入前资源异常")
    require([r.id for r in before.DIRECTORY_ENTRY_RESOURCE.entries] == [3, 14], "初始资源列表不同")
    after = pefile.PE(data=native)
    for idx in (0, 1, 2, 4):
        a, b = before.sections[idx], after.sections[idx]
        require(a.get_data() == b.get_data(), f"嵌入清单时更改了节 {idx}")
        if idx != 1:
            require(b.get_data() == ref.sections[idx].get_data(), f"未处理的节与参照不符 {idx}")
    for entry in (14, 3):

        def contents(pe, entry=entry):
            (item,) = [n for n in pe.DIRECTORY_ENTRY_RESOURCE.entries if n.id == entry]
            desc = item.directory.entries[0].directory.entries[0].data.struct
            return pe.get_data(desc.OffsetToData, desc.Size)

        require(contents(before) == contents(after) == contents(ref), "图标资源发生变化")
    require(before.RICH_HEADER.values == ref.RICH_HEADER.values, "工具链签名不同")
    require(imports(before) == imports(ref), "原生导入顺序、符号或提示值不同")


def verify_build(original, build, kit=None):
    require(digest(original) == TARGET_SHA256, "参照错误")
    build = Path(build)
    link = (build / "link/Illusion.exe").read_bytes()
    raw = (build / "native/Illusion.exe").read_bytes()
    final = (build / "Release/Illusion.exe").read_bytes()
    results = {
        k: differences(original, v) for k, v in (("link", link), ("native", raw), ("release", final))
    }
    require(results["release"]["equal"], f"整文件未通过 {results['release']}")
    fields = load_json(build / "normalization.json")
    check_release(raw, final, fields)
    check_link(link, raw, pefile.PE(data=original))
    before = load_json(build / "source-before.json")
    require(before == load_json(build / "source-after.json") == expected(), "构建前后的工程清单有误")
    if kit:
        check_kit(kit)
    require((build / "order.txt").read_bytes() == verify_order(), "实际排序表不同")
    five = restore(raw)
    require((build / "identity5/Illusion.exe").read_bytes() == five, "五字段副本与计算结果不一致")
    results["identity5"] = differences(original, five)
    profile = {k: v for k, v in before.items() if k.endswith(".lib")}
    require(len(profile) == 14, "需要 14 份原厂静态库")
    host = load_json(build / "host.json")["host"]
    require(host in {"wine", "windows"}, "构建环境未识别")
    if host == "windows":
        require(five == original and five == final, "Windows 仍有历史标识以外的差异")
    compiled = trace(build, pefile.PE(data=raw), kit)
    report = components(original, raw)
    check = list(tsv("dx.tsv"))
    nbytes = 0
    for row in check:
        offset = int(row["address"], 16) - BASE - 0x1000 + 0x400
        size = int(row["size"])
        require(raw[offset : offset + size] == original[offset : offset + size], row["name"])
        nbytes += size
    require(nbytes == 14053 and len(check) == 59, "DxLib 计数不符")
    return {
        "stages": results,
        "native": report,
        "source": compiled,
        "libraries": profile,
        "dx_entries": len(check),
        "dx_bytes": nbytes,
        "normalization": fields,
        "full_file_equal": True,
    }


def show(stages):
    for label in ("link", "native", "identity5", "release"):
        item = stages[label]
        print(f"{label:<10} {item['size']:>9} bytes  {item['different_positions']:>8} differences")
    print("SHA-256", stages["release"]["sha256"])


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--original", required=True, type=Path, help="ISD_v130.zip 或原版文件")
    method = cli.add_mutually_exclusive_group(required=True)
    method.add_argument("--build", type=Path, help="留存 LINK、原生成品和 PDB 的构建目录")
    method.add_argument("--candidate", type=Path, help="严格比较一个文件，不修改任何输入")
    cli.add_argument("--kit", type=Path, help="额外追溯 3,906 个库代码块")
    cli.add_argument("--json", type=Path)
    args = cli.parse_args()
    if args.kit and not args.build:
        cli.error("--kit 需要 --build")
    if args.json and args.json.exists():
        cli.error("请改用新报告名")
    ref = reference(args.original)
    if args.build:
        result = verify_build(ref, args.build, args.kit)
        show(result["stages"])
        print("101 个游戏函数，59 个库入口，14,360 处游戏重定位，616 个常量，零忽略区间。")
        if not args.kit:
            print("未指定 --kit，本次未逐块核对静态库来源。")
        ok = result["full_file_equal"]
    else:
        result = differences(ref, args.candidate.read_bytes())
        print(result)
        ok = result["equal"]
    if args.json:
        dump(args.json, result)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
