#!/usr/bin/env python3
"""Regression suite for the project, its build products and the comparison boundary."""

import argparse
import json
import struct
import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from xml.etree import ElementTree as ET
from zipfile import ZipFile

import pefile

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / "checks"))
sys.path.insert(0, str(Path(__file__).resolve().parent / "tools"))
from archives import RELOC, Object, audit_indexes, entries, public_indexes
from comdat import PLAN, classes
from controls import check_controls
from finish import native_to_release
from linkdb import Database
from shared import ROOT, TARGET_SHA256, TARGET_SIZE, digest, fresh, inventory, tsv
from symbols import FILTER, confirm, vc6_sections

from cold import selected
from package import pack
from verify import (
    check_link,
    check_release,
    differences,
    highlow,
    imports,
    reference,
    string_table,
    verify_build,
    verify_direct,
)

PARAMS = None


def flipped(data, byte):
    buf = bytearray(data)
    buf[byte] ^= 1
    return bytes(buf)


class TestPhase12(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.src = ROOT / "Illusion"
        cls.sln = (ROOT / "Illusion.sln").read_text(encoding="cp932")
        cls.project = (cls.src / "Illusion.vcproj").read_text(encoding="cp932")
        cls.xml = ET.fromstring(cls.project.split("\n", 1)[1])
        cls.reference = reference(PARAMS.original)
        cls.build = PARAMS.build
        cls.kit = PARAMS.kit
        cls.report = verify_build(cls.reference, cls.build, cls.kit)
        cls.direct = PARAMS.direct or cls.build.parent / "direct"
        cls.clean = verify_direct(cls.reference, cls.build, cls.direct)
        cls.raw = (cls.build / "native/Illusion.exe").read_bytes()
        cls.pre = (cls.build / "link/Illusion.exe").read_bytes()
        cls.final = (cls.build / "Release/Illusion.exe").read_bytes()
        cls.pe = pefile.PE(data=cls.raw)
        cls.ref = pefile.PE(data=cls.reference)
        cls.db = Database(cls.build / "native/Illusion.pdb")
        cls.symbols = json.loads((cls.build / "symbols.json").read_text())

    def test_whole_file(self):
        self.assertEqual(self.reference, self.final)
        self.assertEqual(len(self.final), TARGET_SIZE)
        self.assertEqual(digest(self.final), TARGET_SHA256)
        self.assertEqual(self.report["stages"]["release"]["ignored_ranges"], [])

    def test_no_exe_or_reference_in_source_mount(self):
        paths = {k: p for p, k in selected()}
        self.assertTrue(all(not k.startswith("evidence") for k in paths))
        self.assertNotIn("verify.py", paths)
        self.assertFalse(
            any(p.suffix.lower() in (".exe", ".obj", ".lib", ".zip", ".ico") for p in paths.values())
        )
        self.assertTrue(all(p.read_bytes()[:2] not in (b"MZ", b"PK") for p in paths.values()))

    def test_project_file_inventory(self):
        listed = [f.get("RelativePath").split("\\")[-1] for f in self.xml.findall(".//File")]
        expected = [p.name for p in self.src.iterdir() if p.suffix in (".cpp", ".h", ".rc")]
        expected.append("Illusion.ico")  # Generated only in the local solution.
        self.assertCountEqual(listed, expected)
        order = [n for n in listed if n.endswith(".cpp")]
        self.assertEqual(len(order), 18)
        self.assertEqual(order, self.report["source"]["unit_order"])
        self.assertEqual(sum(n.endswith(".h") for n in listed), 4)

    def test_vc9_configuration(self):
        self.assertIn("Format Version 10.00", self.sln)
        self.assertIn(self.xml.get("ProjectGUID"), self.sln)
        self.assertEqual(self.xml.get("Version"), "9.00")
        config = self.xml.find(".//Configuration[@Name='Release|Win32']")
        self.assertEqual(config.get("WholeProgramOptimization"), "1")
        self.assertEqual(config.get("CharacterSet"), "2")
        tool = config.find("Tool[@Name='VCCLCompilerTool']")
        self.assertEqual(tool.get("RuntimeLibrary"), "0")
        self.assertEqual(tool.get("Optimization"), "2")
        self.assertEqual(tool.get("DebugInformationFormat"), "3")
        self.assertEqual(tool.get("WarningLevel"), "3")

    def test_no_synthetic_link_inputs_in_project(self):
        self.assertNotRegex(self.project.lower(), r"/(?:order|alternatename|include|pdbaltpath):|\.obj\b")
        self.assertNotRegex(self.project.lower(), "custombuild|commandline|postbuildevent")
        self.assertFalse(any(self.src.glob("part*.cpp")))

    def test_plain_cpp(self):
        for f in [*self.src.glob("*.cpp"), *self.src.glob("*.h")]:
            text = f.read_bytes().decode("cp932")
            self.assertNotRegex(text, r'#include\s*".*\.cpp"|#pragma\s+(?:code_seg|bss_seg)|__asm\b')
            self.assertNotIn("GAME_INLINE(", text)
            self.assertNotIn("GAME(", text)
            self.assertNotIn("__declspec(noinline)", text)

    def test_historical_path(self):
        cv = self.pe.DIRECTORY_ENTRY_DEBUG[0].struct.PointerToRawData
        path = self.raw[cv + 24 : cv + 86].rstrip(b"\0").decode("utf8")
        self.assertEqual(path, r"e:\なおき\ゲーム部屋\★Illusion\Release\Illusion.pdb")

    def test_complete_function_range(self):
        game = self.report["native"]["game"]
        self.assertEqual((game["matched"], game["bytes"], game["highlow"]), (101, 246128, 14360))
        self.assertEqual((game["body"], game["tables"], game["alignment"]), (241820, 3360, 948))
        self.assertEqual(game["sha256"], "9f7141549bbd067b027d01e8217b9c0179ae1c443d66c19585585fcb88314230")
        self.assertEqual([v["id"] for v in game["details"]], list(range(101)))

    def test_frame_clock_from_main(self):
        t = list(tsv("functions.tsv"))[2]
        self.assertEqual((t["unit"], t["name"], t["bytes"]), ("Main.cpp", "Clock", "239"))
        self.assertFalse((self.build / "intermediate/timing.obj").exists())
        code = (self.src / "Main.cpp").read_text(encoding="cp932")
        self.assertIn("meanFrameMs += frameTimes[i];", code)

    def test_pool(self):
        game = self.report["native"]["game"]
        self.assertEqual((game["constants"], game["constant_bytes"]), (616, 4644))
        self.assertEqual(len(list(tsv("literals.tsv"))), 610)
        self.assertEqual(len({v for v, _, _, _ in string_table()}), 370)

    def test_dxlib_and_crt(self):
        self.assertEqual(self.report["dx_entries"], 59)
        self.assertEqual(self.report["dx_bytes"], 14053)
        self.assertEqual(self.report["source"]["dxlib_rel32"], 905)
        self.assertEqual(self.pe.OPTIONAL_HEADER.AddressOfEntryPoint, 0x13E12E)

    def test_dxlib_symbol_sources(self):
        api = self.report["source"]["dxlib"]
        self.assertEqual(len(api), 59)
        self.assertEqual(sum(x["highlow"] + x["rel32"] for x in api), 656)
        self.assertEqual(sum(x["references_from_game"] for x in api), 905)
        (folded,) = [x for x in api if len(x["aliases"]) > 1]
        self.assertEqual(folded["name"], "DeleteGraph")
        self.assertIn("?DeleteSoundMem@DxLib@@YAHHH@Z", folded["aliases"])
        self.assertEqual(folded["compiled_from"], "DxSound.obj")
        aliases = {x["early_alias"]: x["name"] for x in api}
        self.assertEqual(aliases["_logging"], "SetUseDXArchiveFlag")
        self.assertEqual(aliases["_limitFps"], "SetWindowIconID")

    def test_system_import_table(self):
        self.assertEqual(imports(self.pe), imports(self.ref))
        self.assertEqual(
            {lib.upper(): len(items) for lib, items in imports(self.pe)},
            {b"KERNEL32.DLL": 130, b"USER32.DLL": 71, b"GDI32.DLL": 22, b"SHELL32.DLL": 3},
        )

    def test_native_code_coverage(self):
        src = self.report["source"]
        self.assertEqual(src["source_functions"], 101)
        self.assertEqual(src["archive_code_verified"], 3906)
        self.assertEqual(src["import_thunks"], 1)
        self.assertEqual(src["code_contributions"], 4008)
        self.assertEqual(src["game_rel32"], 3675)

    def test_all_relocations(self):
        self.assertEqual(highlow(self.ref), highlow(self.pe))
        self.assertEqual(len(highlow(self.pe)), 40260)
        self.assertEqual(len(self.db.fixups), 58409)
        self.assertEqual(self.report["source"]["fixup_counts"], {"6": 40260, "7": 467, "20": 17682})

    def test_native_sections_before_normalization(self):
        for i in (0, 2, 4):
            self.assertEqual(self.pe.sections[i].get_data(), self.ref.sections[i].get_data())
        self.assertEqual(self.pe.RICH_HEADER.values, self.ref.RICH_HEADER.values)

    def test_icon_then_manifest(self):
        check_link(self.pre, self.raw, self.ref)
        self.assertEqual(len(self.pre), 2767360)
        self.assertEqual([d.id for d in self.pe.DIRECTORY_ENTRY_RESOURCE.entries], [3, 14, 24])
        self.assertEqual(self.pe.sections[3].get_data()[-256:], b"PADDINGXXPADDING" * 16)

    def test_code_patch_rejected_before_mt(self):
        with self.assertRaises(ValueError):
            check_link(flipped(self.pre, 0x450), self.raw, self.ref)

    def test_all_nine_metadata_fields_declared(self):
        changes = self.report["normalization"]
        self.assertEqual(len(changes["fields"]), 9)
        self.assertEqual(sum(x["size"] for x in changes["fields"]), 48)
        self.assertEqual(
            len(changes["changed_offsets"]), self.report["stages"]["native"]["different_positions"]
        )
        self.assertNotEqual(self.raw, self.final)

    def test_metadata_idempotent(self):
        final, report = native_to_release(self.final)
        self.assertEqual(final, self.final)
        self.assertFalse(report["changed_offsets"])

    def test_unknown_resource_descriptor_refused(self):
        raw = bytearray(self.raw)
        struct.pack_into("<I", raw, 0x2852D0, 65001)
        checksum = pefile.PE(data=bytes(raw), fast_load=True).generate_checksum()
        struct.pack_into("<I", raw, 0x158, checksum)
        with self.assertRaisesRegex(ValueError, "GROUP_ICON"):
            native_to_release(bytes(raw))

    def test_metadata_not_a_blanket_exception(self):
        for pos in (0x108, 0x2660C5, 0x2852C0, 0x400):
            with self.subTest(pos=pos), self.assertRaises(ValueError):
                check_release(self.raw, flipped(self.final, pos), self.report["normalization"])

    def test_does_not_overwrite(self):
        with TemporaryDirectory() as tmp:
            folder = fresh(Path(tmp) / "dest")
            sentinel = folder / "marker"
            sentinel.write_bytes(b"old")
            with self.assertRaises(ValueError):
                fresh(folder)
            self.assertEqual(sentinel.read_bytes(), b"old")

    def test_vendor_dependencies_not_repacked(self):
        supplied = self.kit / "dx/lib"
        libdir = self.build / "VS2008/DxLib"
        adapted = set(self.symbols["libraries"])
        untouched = {f.stem for f in supplied.glob("*.lib")} - adapted
        self.assertIn("zlib", untouched)
        self.assertEqual(len(untouched) + len(adapted), 11)
        for stem in untouched:
            with self.subTest(library=stem):
                file = stem + ".lib"
                self.assertEqual((supplied / file).read_bytes(), (libdir / file).read_bytes())
                self.assertFalse((self.build / "compat" / file).exists())

    def test_original_crt_untouched(self):
        self.assertNotIn("libcmt", self.symbols["libraries"])
        self.assertFalse((self.build / "compat/libcmt.lib").exists())
        self.assertEqual(len(list((self.build / "dx").glob("*.obj"))), 64)

    def test_compatibility_scope(self):
        self.assertEqual(len(self.symbols["libraries"]), 5)
        self.assertEqual(self.symbols["changed_members"], 37)
        self.assertEqual(self.symbols["archive_members_verified"], self.symbols["members_examined"])
        self.assertEqual(self.symbols["groups"], 71)
        self.assertEqual(self.symbols["aliases"], 228)
        self.assertEqual(self.symbols["alias_references_checked"], 387)
        self.assertEqual(self.symbols["thunk_headers_moved"], 6)
        self.assertEqual(self.symbols["changed_members"], len(self.symbols["members"]))
        self.assertIn(FILTER, self.symbols["members"])
        self.assertTrue(all(v["sections"] for v in self.symbols["members"].values()))

    def test_independent_solution(self):
        self.assertEqual(self.clean["stages"]["release"], self.report["stages"]["release"])
        self.assertEqual(self.clean["unit_order"], self.report["source"]["unit_order"])
        self.assertFalse(self.clean["ltcgout"])
        self.assertFalse(self.clean["diagnostic_fixups"])
        self.assertTrue(self.clean["pdb_matches_native_image"])
        self.assertEqual((self.direct / "Release/Illusion.exe").read_bytes(), self.reference)
        self.assertFalse((self.direct / "intermediate/Illusion.obj").exists())
        self.assertEqual(len(list((self.direct / "intermediate").glob("*.obj"))), 18)

    def test_ordinary_solution_dependencies(self):
        root = self.build / "VS2008"
        portable = list(root.rglob("*"))
        self.assertEqual(sum(p.is_file() for p in portable), 42)
        self.assertEqual(len(list((root / "DxLib").glob("*.lib"))), 11)
        self.assertEqual(len(list((root / "DxLib").glob("*.h"))), 5)
        self.assertFalse(any(p.suffix in {".py", ".exe", ".obj", ".tsv", ".dll", ".pdb"} for p in portable))
        self.assertEqual(
            self.xml.find(".//Tool[@Name='VCCLCompilerTool']").get("AdditionalIncludeDirectories"),
            r"..\DxLib",
        )
        self.assertEqual(
            self.xml.find(".//Tool[@Name='VCLinkerTool']").get("AdditionalLibraryDirectories"), r"..\DxLib"
        )
        self.assertFalse(
            any(
                "vc8" in c["argv"][0].lower()
                for c in json.loads((self.direct / "commands.json").read_text())
            )
        )

    def test_portable_round_trip(self):
        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            first, second = root / "a.zip", root / "b.zip"
            pack(first, self.build / "VS2008")
            pack(second, self.build / "VS2008")
            self.assertEqual(first.read_bytes(), second.read_bytes())
            with ZipFile(first) as z:
                self.assertEqual(len(z.namelist()), 42)
                self.assertTrue(all(n.startswith("★Illusion/") for n in z.namelist()))
                z.extractall(root)
            self.assertEqual(inventory(root / "★Illusion"), inventory(self.build / "VS2008"))

    def test_direct_link_original(self):
        before = (self.direct / "link/Illusion.exe").read_bytes()
        raw = (self.direct / "native/Illusion.exe").read_bytes()
        check_link(before, raw, self.ref)
        check_release(raw, self.final, self.clean["normalization"])
        self.assertEqual(len(self.clean["normalization"]["fields"]), 9)
        self.assertEqual(
            self.clean["stages"]["native"]["different_positions"],
            len(self.clean["normalization"]["changed_offsets"]),
        )
        with self.assertRaisesRegex(ValueError, "unexpected diagnostic"):
            Database(self.build / "native/Illusion.pdb", fixups=False)

    def test_project_encoding(self):
        for f in [ROOT / "Illusion.sln", *self.src.iterdir()]:
            if f.suffix in (".sln", ".vcproj", ".cpp", ".h", ".rc"):
                raw = f.read_bytes()
                with self.subTest(file=f.name):
                    self.assertNotIn(b"\n", raw.replace(b"\r\n", b""))
                    self.assertEqual(raw, raw.decode("cp932").encode("cp932"))
        self.assertNotIn("libcmt.lib", self.project.lower())
        self.assertNotIn("oldnames.lib", self.project.lower())

    def test_typed_storage(self):
        info = self.report["source"]["globals"]
        self.assertEqual(info, self.clean["globals"])
        self.assertEqual((info["objects"], info["references"], info["distinct_targets"]), (154, 9221, 556))
        self.assertEqual(info["name_cursor"], {"column": 0xA295CC, "row": 0xA295CD})
        self.assertEqual((info["start"], info["end_exclusive"]), (0x8AC978, 0xAF6E81))
        self.assertEqual(info["bytes"] + info["between_objects"], 0xAF6E81 - 0x8AC978)
        self.assertEqual(len(list(tsv("globals.tsv"))), 154)

    def test_name_based_icf(self):
        self.assertEqual(self.symbols["comdats_examined"], 6982)
        self.assertEqual(self.symbols["equivalence_classes"], 6269)
        self.assertEqual(self.symbols["preferences"], 63)
        self.assertEqual(self.symbols["automatic_membership"], 48)
        spec = PLAN.read_text("ascii")
        self.assertNotRegex(spec, r":\d+|\b00[4-9a-fA-F][\da-fA-F]{5}\b")
        self.assertNotIn("$T", spec)
        self.assertNotIn("$L", spec)
        self.assertEqual(len(spec.splitlines()) - 1, 63)

    def test_graph_rejects_same_bytes_with_different_callee(self):
        names = {"DxGraphicsWin.obj", "DxGraphicsD3D9.obj"}
        objects = {
            m.name: Object(m.data)
            for m in entries((self.build / "dx/DxLib.lib").read_bytes())
            if m.name in names
        }
        key = "DxGraphicsWin.obj"
        original = objects[key]
        indices = {s.name: s.section for s in original.symbols.values() if s.section > 0}
        first = indices["?Graphics_Hardware_SetDrawBright_PF@DxLib@@YAHHHH@Z"]
        second = indices["?Graphics_Hardware_SetDrawBlendMode_PF@DxLib@@YAHHH@Z"]
        old, _ = classes(objects)
        self.assertEqual(old[key, first], old[key, second])
        changed = bytearray(original.blob)
        pos = original.headers[first][3]
        self.assertEqual(len(original.relocations(first)), RELOC.size)
        struct.pack_into("<I", changed, pos + 4, original.labels(first)[0].index)
        objects[key] = Object(bytes(changed))
        self.assertEqual(original.data(first), objects[key].data(first))
        self.assertEqual(original.sites(first), objects[key].sites(first))
        new, _ = classes(objects)
        self.assertNotEqual(new[key, first], new[key, second])

    def test_library_public_symbols(self):
        self.assertEqual(self.symbols["preserved_public_names"], 6636)
        self.assertEqual(self.symbols["private_links"], 6)
        self.assertEqual(self.symbols["original_index_entries"], 6660)
        self.assertEqual(self.symbols["prepared_index_entries"], 6666)
        total = sum(audit_indexes(p.read_bytes())[1] for p in (self.build / "compat").glob("*.lib"))
        self.assertEqual(total, self.symbols["prepared_index_entries"])

    def test_compiler_symbol_vocabulary(self):
        self.assertEqual(self.symbols["new_spellings"], [])
        public = set()
        for path in (self.build / "compat").glob("*.lib"):
            source = self.build / "dx" if path.stem == "DxLib" else self.kit / "dx/lib"
            for m in entries((source / path.name).read_bytes()):
                if m.name.endswith(".obj"):
                    public.update(s.name for s in Object(m.data).symbols.values())
        self.assertTrue(set(self.symbols["promoted_names"]) <= public)
        self.assertEqual(len(self.symbols["promoted_names"]), self.symbols["private_links"])
        for path in (self.build / "compat").glob("*.lib"):
            for m in entries(path.read_bytes()):
                if m.name.endswith(".obj"):
                    self.assertTrue({s.name for s in Object(m.data).symbols.values()} <= public)

    def test_microsoft_librarian(self):
        calls = json.loads((self.build / "commands.json").read_text())
        libs = [cmd for cmd in calls if cmd["argv"][0].lower().endswith("lib.exe")]
        self.assertEqual(len(libs), 1 + len(self.symbols["libraries"]))
        checked = set()
        for job in libs:
            if "/Libraries/" not in job["cwd"]:
                continue
            cmd = job["argv"]
            name = cmd[2].split(":", 1)[1]
            archive = (self.build / "compat" / name).read_bytes()
            audit_indexes(archive, complete=True)
            files = [m.name for m in entries(archive) if m.name.endswith(".obj")]
            self.assertEqual(files, cmd[3:][::-1])
            self.assertTrue(all(entry.lower().endswith(".obj") for entry in files))
            checked.add(name[:-4])
        self.assertEqual(checked, set(self.symbols["libraries"]))

    def test_inconsistent_archive_indexes(self):
        raw = (self.build / "compat/DxUseCLib.lib").read_bytes()
        first, _, _, _, _ = public_indexes(raw)
        with self.assertRaisesRegex(ValueError, "inconsistent"):
            audit_indexes(flipped(raw, first + 60 + 4))

    def test_dshow_changes_six_headers_and_no_data(self):
        def original(folder):
            return next(
                m.data
                for m in entries((folder / "DxUseCLib.lib").read_bytes())
                if m.name == "DxUseCStrmBaseFilter.obj"
            )

        first = Object(original(self.kit / "dx/lib"))
        last = Object(original(self.build / "compat"))
        order = vc6_sections(first)
        differences = [(before, after) for before, after in enumerate(order, 1) if before != after]
        self.assertEqual(len(differences), 6)
        for a, b in differences:
            self.assertEqual(order[b - 1], a)
            self.assertEqual(first.headers[a], last.headers[b])
            self.assertEqual(first.relocations(a), last.relocations(b))
            self.assertEqual(first.data(a), last.data(b))

    def test_archive_mutation_is_detected(self):
        def member(base):
            return next(
                m.data
                for m in entries((base / "DxUseCLib.lib").read_bytes())
                if m.name == "DxUseCStrmBaseFilter.obj"
            )

        raw = member(self.kit / "dx/lib")
        new = member(self.build / "compat")
        confirm(FILTER, raw, new)
        obj = Object(new)
        section = next(s for s in obj.headers.values() if s[0] == ".text" and s[4] > 0)
        for off in (section[2], section[3], obj.offset(1) + 8):
            with self.subTest(off=off), self.assertRaises(ValueError):
                confirm(FILTER, raw, flipped(new, off))

    def test_comparator_covers_padding_and_headers(self):
        for offset in (0, 0x108, 0x1FF, 0x400, 0x4BE, 0x2660D8, 0x286501, TARGET_SIZE - 1):
            with self.subTest(offset=offset):
                report = differences(self.reference, flipped(self.final, offset))
                self.assertEqual((report["different_positions"], report["first_difference"]), (1, offset))
                self.assertFalse(report["equal"])
                self.assertFalse(report["ignored_ranges"])

    def test_file_boundaries(self):
        for sample in (self.final[:-1], self.final + b"\0"):
            with self.subTest(length=len(sample)):
                report = differences(self.reference, sample)
                self.assertEqual(report["different_positions"], 1)
                self.assertEqual(report["first_difference"], min(len(sample), TARGET_SIZE))


class TestControls(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.report = check_controls(reference(PARAMS.original), PARAMS.build, PARAMS.kit)

    def test_stock_symbols(self):
        r = self.report["baseline"]
        self.assertEqual(r["game_different_positions"], 1040)
        self.assertEqual(r["other_game_differences"], 0)
        self.assertEqual(r["native"]["game_starts"], 101)
        self.assertEqual(r["native"]["dx_starts"], 46)
        self.assertEqual(r["native"]["float_addresses"], 610)
        self.assertEqual(r["compiler"]["equal_coff_relocations"], 20470)
        self.assertEqual(sum(r["named_targets"].values()), 904)
        self.assertFalse(r["native"]["different_positions"]["equal"])

    def test_whole_development_library(self):
        r = self.report["vendor"]
        self.assertEqual(r["comparison"]["size"], 3699712)
        self.assertEqual(r["text_virtual_increase"], 359376)
        self.assertFalse(r["comparison"]["equal"])

    def test_moved_project(self):
        r = self.report["relocated"]
        self.assertTrue(r["game_equal"])
        self.assertEqual(r["shifted_library_references"], 105)
        self.assertEqual(r["rdata_change"], -24)
        self.assertFalse(r["comparison"]["equal"])


def load_tests(loader, standard, pattern):
    if PARAMS.controls:
        return standard
    return loader.loadTestsFromTestCase(TestPhase12)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ("original", "build", "kit"):
        cli.add_argument("--" + name, type=Path, required=True)
    cli.add_argument("--direct", type=Path, help="默认检查与 build 同级的 direct 目录")
    cli.add_argument("--controls", action="store_true", help="一并检查三份对照构建")
    PARAMS, extra = cli.parse_known_args()
    unittest.main(argv=[sys.argv[0], *extra])
