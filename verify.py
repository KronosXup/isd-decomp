#!/usr/bin/env python3
"""Independent comparison of the raw linker, manifest, and final file."""

import argparse
import sys
from pathlib import Path

import pefile

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent / "checks"))
sys.path.insert(0, str(Path(__file__).resolve().parent / "tools"))
from collections import Counter
from tempfile import TemporaryDirectory

from comparison import baseline, differences, imports, load_json, verify_inventory
from controls import check_controls
from finish import native_to_release
from globals_pdb import check_globals
from linkdb import Database
from original import extract_icon, reference
from provenance import build_log, check_pdb, trace
from shared import (
    ROOT,
    TARGET_SHA256,
    TARGET_SIZE,
    digest,
    dump,
    file_hash,
    inventory,
    require,
    tsv,
)
from solution import ICON_SHA256, check_solution
from solution import stage as stage_solution
from symbols import prepare_members, verify_archives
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
            int.from_bytes(normalized[start : start + length], "little") == value, f"标识异常 {start:#x}"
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


def validate_inputs(build, kit, original):
    src = load_json(build / "sources.json")
    require(src["icon_sha256"] == ICON_SHA256, "构建使用的图标不同")
    require(not src["baseline"], "对照构建不作为整文件验收结果")
    require(src["solution"] == file_hash(ROOT / "Illusion.sln"), "解决方案已更改")
    require(src["build_driver"] == file_hash(ROOT / "build.py"), "构建入口已更改")
    for key in ("Illusion", "toolchain", "tools"):
        require(src["inputs"][key] == inventory(ROOT / key), f"源码发生变化 {key}")
    verify_inventory(build)
    calls = load_json(build / "commands.json")
    tools = Counter(c["argv"][0].lower().split("\\")[-1] for c in calls)
    inputs = load_json(build / "symbols.json")
    require(
        tools["cl.exe"] == 66 and tools["lib.exe"] == 1 + len(inputs["libraries"]), "编译器调用记录不同"
    )
    builds = [c for c in calls if c["argv"][0].lower().endswith("vcbuild.exe") and "/rebuild" in c["argv"]]
    require(len(builds) == 1 and builds[0]["argv"][-1] == "Release|Win32", "解决方案构建记录不同")
    require(all(c["exit_code"] == 0 for c in calls), "构建中有工具失败")
    check_solution(build / "VS2008")
    libraries = {c["argv"][2].lower() for c in calls if c["argv"][0].lower().endswith("lib.exe")}
    require(libraries == {"/out:" + s.lower() + ".lib" for s in inputs["libraries"]}, "静态库创建记录不同")
    if kit:
        require(src["kit_manifest"] == check_kit(kit), "输入工具链不符")
        with TemporaryDirectory() as td:
            recreated = verify_archives(prepare_members(build / "dx", kit), build / "compat")
            require(recreated == inputs, "库符号摘要不符")
            rebuilt = stage_solution(
                Path(td) / "solution", kit, build / "dx", build / "compat", icon=extract_icon(original)
            )
            require(inventory(rebuilt) == inventory(build / "VS2008"), "独立工程包与输入不符")
    return {k: v for k, v in inputs.items() if k != "members"}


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
    profile = validate_inputs(build, kit, original)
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


def verify_direct(original, primary, direct):
    """Verify a clean build of the solution without LTCG diagnostics or library preparation."""
    verify_inventory(direct)
    src = load_json(direct / "sources.json")
    base = load_json(primary / "sources.json")
    require(src["kit_manifest"] == base["kit_manifest"], "两次调用的工具链不同")
    require(src["solution"] == base["solution"] == file_hash(ROOT / "Illusion.sln"), "解决方案已更改")
    require(base["inputs"]["Illusion"] == inventory(ROOT / "Illusion"), "游戏源码不同")
    expected = {**base["inputs"]["Illusion"], "Illusion.ico": ICON_SHA256}
    require(src["project"] == expected, "独立工程的源码或图标不同")
    require(not src["relocated"], "独立复编应使用历史目录")
    require(src["driver"] == file_hash(ROOT / "checks/direct.py"), "单独复编入口已更改")
    require(src["portable"] == check_solution(primary / "VS2008"), "独立工程不符")
    require(not (direct / "compat").exists() and not (direct / "dx").exists(), "单独构建不应生成库")
    require(not (direct / "intermediate/Illusion.obj").exists(), "应取消 /LTCGOUT")
    calls = load_json(direct / "commands.json")
    require(all(c["exit_code"] == 0 for c in calls), "工程独立构建失败")
    tools = Counter(c["argv"][0].lower().split("\\")[-1] for c in calls)
    require(tools["lib.exe"] == 0 and tools["cl.exe"] == 1, "单独构建不应额外编译静态库")
    (rebuild,) = [
        c for c in calls if c["argv"][0].lower().endswith("vcbuild.exe") and "/rebuild" in c["argv"]
    ]
    require("/useenv" in rebuild["argv"] and rebuild["argv"][-1] == "Release|Win32", "配置有误")
    units = build_log(direct)
    raw = (direct / "native/Illusion.exe").read_bytes()
    pre = (direct / "link/Illusion.exe").read_bytes()
    final = (direct / "Release/Illusion.exe").read_bytes()
    check_link(pre, raw, pefile.PE(data=original))
    db = Database(direct / "native/Illusion.pdb", fixups=False)
    pe = pefile.PE(data=raw)
    check_pdb(pe, db)
    fields = load_json(direct / "normalization.json")
    check_release(raw, final, fields)
    require(final == original == (primary / "Release/Illusion.exe").read_bytes(), "两次复编未通过整包比对")
    return {
        "stages": {
            k: differences(original, v) for k, v in (("link", pre), ("native", raw), ("release", final))
        },
        "unit_order": units,
        "globals": check_globals(direct / "native", pe),
        "diagnostic_fixups": False,
        "ltcgout": False,
        "pdb_matches_native_image": True,
        "normalization": fields,
        "full_file_equal": True,
    }


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--original", type=Path, required=True)
    choice = cli.add_mutually_exclusive_group(required=True)
    choice.add_argument("--build", type=Path)
    choice.add_argument("--candidate", type=Path)
    choice.add_argument("--baseline", type=Path)
    cli.add_argument("--kit", type=Path)
    cli.add_argument("--direct", type=Path, help="配合 --build 核对无诊断开关的第二次构建")
    cli.add_argument("--json", type=Path)
    cli.add_argument("--controls", action="store_true", help="检查 cold.py --controls 的三份对照产物")
    args = cli.parse_args()
    if (args.kit or args.direct) and not args.build:
        cli.error("--kit 和 --direct 只适用于 --build")
    if args.controls and not (args.build and args.kit):
        cli.error("--controls 需要 --build 和 --kit")
    ref = reference(args.original)
    if args.baseline:
        result = baseline(ref, args.baseline)
        print("原库对照", result["different_positions"], flush=True)
        ok = True
    elif args.build:
        result = verify_build(ref, args.build, args.kit)
        for name, stage in result["stages"].items():
            print(f"{name:<8} {stage['size']:>9} bytes  {stage['different_positions']:>8} differences")
        if args.direct:
            result["direct"] = verify_direct(ref, args.build, args.direct)
            for name, stage in result["direct"]["stages"].items():
                print(
                    f"direct {name:<8} {stage['size']:>9} bytes  {stage['different_positions']:>8} differences"
                )
        if args.controls:
            result["controls"] = check_controls(ref, args.build, args.kit)
            print("三个对照均符合预期，未把对照产物计入匹配")
        print(
            "VC9",
            result["source"]["source_functions"],
            "functions,",
            result["native"]["game"]["constants"],
            "constants",
        )
        print("SHA-256", result["stages"]["release"]["sha256"])
        ok = result["full_file_equal"]
    else:
        result = differences(ref, args.candidate.read_bytes())
        print(result)
        ok = result["equal"]
    if args.json:
        require(not args.json.exists(), "输出报告已存在")
        dump(args.json, result)
    if not ok:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
