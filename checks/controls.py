"""Three negative controls for the VC9 experiment. They never produce a matched release."""

import itertools
from collections import Counter, defaultdict

import pefile
from archives import Object
from comparison import baseline as compare
from comparison import differences, load_json, verify_inventory
from linkdb import Database
from provenance import build_log
from shared import file_hash, inventory, read_map, require, tsv
from solution import check_solution

BASE = 0x400000
START, END = 0x1000, 0x3D170


def same_codegen(build, baseline):
    """Compare every game section and every COFF relocation before binding."""
    left, right = [Object((p / "intermediate/Illusion.obj").read_bytes()) for p in (build, baseline)]
    require(left.headers == right.headers, "LTCG section tables differ")
    require(left.blob[left.table :] == right.blob[right.table :], "LTCG symbols differ")
    sections = Counter()
    relocs = 0
    for index, (name, _, _, _, count, _) in left.headers.items():
        sections[name] += 1
        require(left.relocations(index) == right.relocations(index), "compiler relocation records differ")
        relocs += count
        if name != ".debug$T":
            require(left.data(index) == right.data(index), f"compiler output differs in {name}")
    require(
        sections[".text"] == 119 and sections[".rdata"] == 982 and relocs == 20470, "unexpected codegen"
    )
    return {
        "section_counts": dict(sections),
        "all_non_debug_sections_equal": True,
        "equal_coff_relocations": relocs,
        "symbol_table_equal": True,
    }


def unprepared(original, build, baseline, kit):
    """Account for every game difference by a changed REL32 target of the same name."""
    require(load_json(baseline / "sources.json")["baseline"], "missing control flag")
    require(not (baseline / "compat").exists(), "control should not contain prepared symbols")
    for path in (baseline / "VS2008/DxLib").glob("*.lib"):
        directory = baseline / "dx" if path.name == "DxLib.lib" else kit / "dx/lib"
        require(file_hash(path) == file_hash(directory / path.name), f"control library differs {path.name}")
    for leaf in ("Illusion.sln", "Illusion"):
        lhs, rhs = [base / "VS2008" / leaf for base in (build, baseline)]
        require(
            (inventory(lhs) == inventory(rhs)) if lhs.is_dir() else (file_hash(lhs) == file_hash(rhs)),
            "control project differs",
        )

    dbs = [Database(p / "native/Illusion.pdb") for p in (build, baseline)]
    images = [pefile.PE(str(p / "native/Illusion.exe")) for p in (build, baseline)]
    a, b = [p.get_data(START, END - START) for p in images]
    require(
        a == pefile.PE(data=original, fast_load=True).get_data(START, END - START), "主构建的游戏区不同"
    )
    maps = [{n: va for va, n, _ in read_map(p / "native/Illusion.map")} for p in (build, baseline)]
    labels = defaultdict(set)
    for symbol in maps[0].keys() & maps[1].keys():
        labels[maps[0][symbol], maps[1][symbol]].add(symbol)
    api = {row["symbol"] for row in tsv("dx.tsv")}
    refs = [{f.site: f for f in db.fixups if START <= f.site < END} for db in dbs]
    require(refs[0].keys() == refs[1].keys() and len(refs[0]) == 18035, "game reference sites differ")
    changes = set()
    targets = Counter()
    delta = Counter()
    for site, old in refs[0].items():
        new = refs[1][site]
        require((old.kind, old.flags) == (new.kind, new.flags), "fixup type differs")
        if old.target == new.target:
            continue
        names = labels[BASE + old.target, BASE + new.target]
        require(old.kind == 20 and names, "unexplained modified reference")
        for image, fix in zip(images, (old, new), strict=True):
            require(
                image.get_dword_at_rva(site) == (fix.target - site - 4) & 0xFFFFFFFF, "nonzero REL32 addend"
            )
        changes.update(range(site - START, site - START + 4))
        category = "DxLib" if api & names else "CRT"
        targets[category] += 1
        delta[" / ".join(sorted(names))] += 1
    different = {i for i, (x, y) in enumerate(zip(a, b, strict=True)) if x != y}
    require(
        targets == {"DxLib": 361, "CRT": 543} and len(different) == 1040 and different <= changes,
        "game control contains other differences",
    )
    f = [int(r["start"], 16) - BASE - START for r in tsv("functions.tsv")] + [len(a)]
    exact = sum(a[x:y] == b[x:y] for x, y in itertools.pairwise(f))
    require(exact == 49, "control changed")
    return {
        "compiler": same_codegen(build, baseline),
        "native": compare(original, baseline),
        "fully_equal_game_slots": exact,
        "game_different_positions": len(different),
        "changed_rel32": dict(targets),
        "named_targets": dict(sorted(delta.items())),
        "other_game_differences": len(different - changes),
    }


def check_controls(original, build, kit):
    root = build.parent
    control, vendor, other = [root / k for k in ("baseline", "vendor", "relocated")]
    for p in (control, vendor, other):
        verify_inventory(p)
        build_log(p)
        require(
            not (p / "Release").exists() and not (p / "normalization.json").exists(), "controls must be raw"
        )
    check_solution(control / "VS2008")
    base = unprepared(original, build, control, kit)
    check_solution(vendor / "VS2008", vendor=True)
    vendor_dir = vendor / "VS2008/DxLib"
    for f in (kit / "dx/lib").glob("*.lib"):
        require(file_hash(f) == file_hash(vendor_dir / f.name), "official input archive differs")
    require(len(list(vendor_dir.glob("libbullet*_vc6.lib"))) == 3, "missing Bullet libraries")
    check_files = inventory(vendor / "VS2008/Illusion")
    current = inventory(build / "VS2008/Illusion")
    require(
        [k for k in current if current[k] != check_files[k]] == ["Illusion.vcproj"],
        "control source changed",
    )
    vcname = "VS2008/Illusion/Illusion.vcproj"
    require(
        (vendor / vcname).read_bytes()
        == (build / vcname).read_bytes().replace(b";DX_NON_MODEL;DX_NON_BULLET_PHYSICS", b""),
        "unexpected project difference",
    )
    full = (vendor / "native/Illusion.exe").read_bytes()
    usr = pefile.PE(data=original)
    stock = pefile.PE(data=full)
    size_increase = stock.sections[0].Misc_VirtualSize - usr.sections[0].Misc_VirtualSize
    require(len(full) == 3699712 and size_increase == 359376, "wrong vendor build")
    stock_result = {
        "comparison": differences(original, full),
        "text_virtual_increase": size_increase,
        "prebuilt_dxlib": file_hash(vendor_dir / "DxLib.lib"),
    }

    moved_source = load_json(other / "sources.json")
    require(
        moved_source["relocated"] and moved_source["portable"] == check_solution(build / "VS2008"),
        "moved solution differs",
    )
    raw = (other / "native/Illusion.exe").read_bytes()
    shifted = pefile.PE(data=raw)
    path = shifted.DIRECTORY_ENTRY_DEBUG[0].entry.PdbFileName.rstrip(b"\0").decode()
    require(path == r"e:\Dev\Illusion\Release\Illusion.pdb", "moved PDB path differs")
    require(
        shifted.get_data(START, END - START) == usr.get_data(START, END - START),
        "moved game interval differs",
    )
    code_a, code_b = usr.sections[0].get_data(), shifted.sections[0].get_data()
    changes = {i for i, (x, y) in enumerate(zip(code_a, code_b, strict=True)) if x != y}
    sites = []
    db = Database(build / "native/Illusion.pdb")
    for f in db.fixups:
        if not START <= f.site < START + len(code_a):
            continue
        va, vb = usr.get_dword_at_rva(f.site), shifted.get_dword_at_rva(f.site)
        if va != vb:
            require(f.kind == 6 and vb == va - 24, "unexpected code reference after moving PDB")
            sites.append(f.site - START)
    require(
        len(sites) == 105
        and len(changes) == 112
        and changes == {x + n for x in sites for n in range(4) if code_a[x + n] != code_b[x + n]},
        "unexpected result outside the path-dependent references",
    )
    return {
        "baseline": base,
        "vendor": stock_result,
        "relocated": {
            "comparison": differences(original, raw),
            "pdb_path": path,
            "game_equal": True,
            "changed_text_bytes": len(changes),
            "shifted_library_references": len(sites),
            "rdata_change": shifted.sections[1].Misc_VirtualSize - usr.sections[1].Misc_VirtualSize,
        },
    }
