#!/usr/bin/env python3
"""Offline checks of the text-only package, source encoding and input validation."""

import argparse
import io
import re
import shutil
import sys
import unittest
import warnings
from contextlib import redirect_stdout
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch
from zipfile import ZIP_DEFLATED, ZipFile

ROOT = Path(__file__).resolve().parent
sys.path[:0] = [str(ROOT), str(ROOT / "tools"), str(ROOT / "checks")]
sys.dont_write_bytecode = True

import prepare
from comparison import differences, load_json
from original import ENTRY, extract_icon, icon_from_zip, reference
from provenance import build_log
from shared import TARGET_SHA256, TARGET_SIZE, digest, file_hash, tsv
from solution import ICON_SHA256, check_icon, check_solution, expected

from cold import WORKER, unpack_project
from package import pack, selected
from verify import check_release, verify_build

ORIGINAL = RUN = None


class SourceTests(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.work = Path(temp.name)

    def copy(self):
        src = self.work / "tree"
        for p, name in selected():
            (src / name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(p, src / name)
        return src

    def test_inventory(self):
        files = [n for _, n in selected()]
        extensions = {
            ".md",
            ".py",
            ".sh",
            ".txt",
            ".c",
            ".cpp",
            ".inl",
            ".h",
            ".sln",
            ".vcproj",
            ".rc",
            ".tsv",
            ".json",
            ".cs",
            ".cmd",
            ".ps1",
            ".config",
            ".sha256",
        }
        self.assertEqual(sum(n.endswith(".cpp") for n in files), 18)
        self.assertEqual(sum(n.endswith(".h") for n in files), 4)
        self.assertEqual(len(files), len(set(files)))
        for name in files:
            with self.subTest(name=name):
                self.assertTrue(
                    Path(name).suffix in extensions or name in (".gitattributes", ".gitignore")
                )
                self.assertFalse(Path(name).is_absolute())
                self.assertNotIn("..", Path(name).parts)
        self.assertNotIn("Illusion/Illusion.ico", files)

    def test_same_archive_after_portable_extract(self):
        first, second = self.work / "a.zip", self.work / "b.zip"
        pack(first)
        with ZipFile(first) as z:
            z.extractall(self.work / "unzip")
            self.assertEqual(z.namelist(), ["isd-decomp/" + r for _, r in selected()])
        pack(second, root=self.work / "unzip/isd-decomp")
        self.assertEqual(first.read_bytes(), second.read_bytes())

    def test_private_inputs_cannot_accidentally_join_source_zip(self):
        root = self.copy()
        for rel in (
            "Illusion/Illusion.ico",
            "Illusion/extra.cpp",
            "tools/local.py",
            "DxLib/DxLib.lib",
            "evidence/temporary.tsv",
            ".local/runs/a/Illusion.exe",
            ".git/config",
            "game.zip",
            "Illusion/Config.txt",
            "img.dat",
            "sound.dat",
            "build/VCBuild.log",
            "local.png",
        ):
            path = root / rel
            path.parent.mkdir(exist_ok=True, parents=True)
            path.write_bytes(b"PRIVATE TEST INPUT")
        self.assertEqual(pack(self.work / "a.zip", root=root), pack(self.work / "b.zip"))

    def test_invalid_selected_file(self):
        root = self.copy()
        file = root / "Illusion/Entry.cpp"
        old = file.read_bytes()
        for content in (
            b"PK\x03\x04",
            b"MZbinary",
            b"!<arch>\n",
            b"bad\0file",
            old.replace(b"\r\n", b"\n"),
        ):
            file.write_bytes(content)
            with self.assertRaises(ValueError):
                list(selected(root))
        file.unlink()
        file.symlink_to(ROOT / "Illusion/Entry.cpp")
        with self.assertRaises(ValueError):
            list(selected(root))

    def test_no_overwrite(self):
        target = self.work / "existing.zip"
        target.write_bytes(b"keep")
        with self.assertRaises(FileExistsError):
            pack(target)
        self.assertEqual(target.read_bytes(), b"keep")

    def test_unverified_icon_and_program_rejected(self):
        for size in (0, 4285, 4286, 4287):
            with self.assertRaises(ValueError):
                check_icon(bytes(size))
        with self.assertRaises(ValueError):
            extract_icon(bytes(TARGET_SIZE))
        archive = self.work / "wrong.zip"
        with ZipFile(archive, "x", compression=ZIP_DEFLATED) as z:
            z.writestr(ENTRY, bytes(TARGET_SIZE))
        with self.assertRaisesRegex(ValueError, "SHA-256"):
            icon_from_zip(archive)

    def test_missing_duplicate_and_short_entry(self):
        for i, entries in enumerate(((), (b"short",), (bytes(TARGET_SIZE), bytes(TARGET_SIZE)))):
            archive = self.work / f"{i}.zip"
            with warnings.catch_warnings(), ZipFile(archive, "x", compression=ZIP_DEFLATED) as z:
                warnings.simplefilter("ignore", UserWarning)
                for data in entries:
                    z.writestr(ENTRY, data)
            with self.assertRaisesRegex(ValueError, "唯一"):
                icon_from_zip(archive)

    def test_real_icon(self):
        if ORIGINAL is None:
            self.skipTest("pass --original to test the local 1.30 icon")
        icon = icon_from_zip(ORIGINAL)
        self.assertEqual((len(icon), digest(icon)), (4286, ICON_SHA256))
        self.assertEqual(icon, extract_icon(reference(ORIGINAL)))

    def test_interrupted_or_invalid_download_does_not_poison_cache(self):
        class Reply(io.BytesIO):
            @staticmethod
            def geturl():
                return "https://example.invalid/kit"

        body = b"test archive"
        fixed = {"kit": ("https://example.invalid/", len(body), digest(body))}
        stale = self.work / "kit.partial"
        stale.write_bytes(b"preserve")
        with (
            patch.object(prepare, "PACKAGES", fixed),
            patch.object(
                prepare.urllib.request, "urlopen", side_effect=[Reply(b"bad"), Reply(body)]
            ) as fetch,
            redirect_stdout(io.StringIO()),
        ):
            with self.assertRaises(ValueError):
                prepare.vendor_files(self.work, download=True)
            self.assertEqual(list(self.work.iterdir()), [stale])
            prepare.vendor_files(self.work, download=True)
            prepare.vendor_files(self.work)
            self.assertEqual(fetch.call_count, 2)
        self.assertEqual((self.work / "kit").read_bytes(), body)
        self.assertEqual(stale.read_bytes(), b"preserve")

    def test_local_doc_links(self):
        members = {p.resolve() for p, _ in selected()}
        for page in (p for p in members if p.suffix == ".md"):
            for link in re.findall(r"\]\(([^)]+)\)", page.read_text(encoding="utf-8")):
                if link.startswith(("https://", "#")):
                    continue
                with self.subTest(page=page.name, link=link):
                    self.assertIn((page.parent / link.split("#")[0]).resolve(), members)

    def test_windows_rows(self):
        rows = list(tsv("phase13.tsv"))
        self.assertEqual(len(rows), 9)
        plain, trace, header = rows[6:]
        self.assertEqual([r["project"] for r in rows[6:]], ["plain", "trace", "header"])
        self.assertTrue(all(r["run"] == "nomodel" for r in rows[6:]))
        self.assertEqual(plain["text_sha256"], trace["text_sha256"])
        self.assertNotEqual(plain["text_sha256"], header["text_sha256"])
        self.assertEqual(plain["identity_only_sha256"], trace["identity_only_sha256"])
        self.assertEqual(int(plain["game_diff_bytes"]), 1040)
        for j, name in enumerate(("all-published", "one-rebuilt", "two-rebuilt")):
            a, b = rows[j], rows[j + 3]
            self.assertEqual((a["run"], b["run"]), ("list1", "zip1"))
            self.assertEqual((a["project"], b["project"]), (name, name))
            for key in (
                "text_sha256",
                "identity_only_sha256",
                "text_diff_bytes",
                "game_diff_bytes",
            ):
                self.assertEqual(a[key], b[key])
            self.assertNotEqual(a["native_sha256"], b["native_sha256"])
        for r in rows:
            self.assertGreater(int(r["identity_only_diff_bytes"]), 0)
            self.assertGreater(int(r["native_diff_bytes"]), 0)
            self.assertEqual(int(r["game_size_bytes"]), 246128)
            fields = (
                "native_size_bytes",
                "game_diff_bytes",
                "text_diff_bytes",
                "link_diff_bytes",
                "native_diff_bytes",
                "identity_only_diff_bytes",
            )
            line = (
                "| "
                + r["run"]
                + " | "
                + r["project"]
                + " | "
                + " | ".join(f"{int(r[k]):,}" for k in fields)
                + " |"
            )
            self.assertIn(line, (ROOT / "evidence/phase13.md").read_text(encoding="utf-8"))

    def test_release_project(self):
        files = expected()
        self.assertEqual(len(files), 46)
        self.assertEqual(sum(n.endswith(".lib") for n in files), 14)
        for name, value in files.items():
            if not name.startswith("DxLib/") and not name.endswith(".ico"):
                self.assertEqual(file_hash(ROOT / name), value, name)
        self.assertIn("Illusion/aim-player.inl", files)
        project = (ROOT / "Illusion/Illusion.vcproj").read_bytes()
        self.assertNotIn(b"/ORDER", project.upper())
        self.assertNotIn(b"FunctionOrder", project)
        self.assertIn(b"aim-player.inl", project)
        for option in (b"DX_NON_MODEL", b"DX_NON_BULLET_PHYSICS", b"VCCustomBuildTool"):
            self.assertNotIn(option, project)
        for path in (ROOT / "Illusion").iterdir():
            if path.suffix in {".cpp", ".h", ".inl"}:
                s = path.read_text("cp932")
                self.assertNotIn("__forceinline", s)
                self.assertNotIn("LayoutPartitionProbe_", s)
                self.assertNotIn("stopSoundIfPlaying(", s)
                self.assertFalse(re.search(r"__asm\b|__declspec\s*\(\s*naked|_emit\b", s))

    def test_no_order_inputs(self):
        self.assertFalse(any("order.txt" in name for name in WORKER))
        self.assertNotIn("toolchain/game-order.txt", {n for _, n in selected()})
        for file in ("windows/build.ps1", "tools/vs2008.py"):
            source = (ROOT / file).read_text(encoding="utf-8").lower()
            self.assertNotIn("order.txt", source)
            self.assertNotIn("/order:", source)
        units = [row["unit"] for row in tsv("functions.tsv")]
        self.assertEqual(units[98], "Boss.cpp")
        self.assertEqual(
            len([i for i, unit in enumerate(units) if not i or unit != units[i - 1]]),
            18,
        )
        self.assertEqual(len(set(units)), 18)

    def test_layout_evidence(self):
        runs = {r["id"]: r for r in tsv("runs.tsv")}
        rows = {r["run"]: r for r in tsv("layout.tsv")}
        for k, r in rows.items():
            self.assertEqual(r["native_sha256"], runs[k]["native_sha256"])
        self.assertEqual(rows["clean-win"]["order_entries"], "101")
        self.assertEqual(rows["inline98"]["order_entries"], "98")
        self.assertEqual(rows["order-off"]["game_addresses"], "2")
        self.assertEqual(runs["auto-input"]["identity9_diff"], "2")
        self.assertEqual(rows["auto-input"]["reloc_virtual_size"], "120200")
        for k in ("no-order", "no-order-zip", "no-order-win"):
            values = (
                "order_entries",
                "forced_functions",
                "ltcg_text",
                "ltcg_rdata",
                "obj_dir32",
                "game_addresses",
                "reloc_virtual_size",
            )
            self.assertEqual(
                tuple(int(rows[k][c]) for c in values),
                (0, 0, 123, 982, 14396, 101, 120196),
            )
            self.assertEqual(runs[k]["text_diff"], "0")
            self.assertEqual(runs[k]["identity9_diff"], "0")
        self.assertEqual(runs["no-order-win"]["identity5_diff"], "0")
        wine = load_json(ROOT / "evidence/wine-pdb.json")
        self.assertEqual(wine["stages"]["native"]["sha256"], runs["no-order"]["native_sha256"])
        self.assertEqual(
            wine["environment"]["worker"],
            {name: file_hash(ROOT / name) for name in WORKER},
        )

    def test_boundaries(self):
        funcs = list(tsv("functions.tsv"))
        self.assertEqual([int(t["id"]) for t in funcs], list(range(101)))
        self.assertEqual(sum(int(t["bytes"]) for t in funcs), 241820)
        self.assertEqual(sum(int(t["ins"]) for t in funcs), 65896)
        self.assertEqual(len(list(tsv("globals.tsv"))), 154)
        self.assertEqual(len(list(tsv("literals.tsv"))), 610)
        self.assertEqual(len(list(tsv("strings.tsv"))), 6)
        self.assertEqual(len(list(tsv("text.tsv"))), 370)
        self.assertEqual(len(list(tsv("dx.tsv"))), 59)
        for t in funcs:
            self.assertIn(
                t["name"] + "(", (ROOT / "Illusion" / t["unit"]).read_text("cp932"), t["name"]
            )

    def test_history_counts(self):
        rows = list(tsv("trials.tsv"))
        self.assertEqual(len({(r["family"], r["label"]) for r in rows}), 695)
        self.assertEqual(sum(r["status"] == "native success" for r in rows), 657)
        self.assertEqual(sum(bool(r["identity9_diff"]) for r in rows), 580)
        self.assertEqual(sum(r["identity9_diff"] == "0" for r in rows), 4)
        samples = {r["id"]: r for r in tsv("runs.tsv")}
        self.assertEqual(len(samples), 34)
        self.assertEqual(int(samples["near-game"]["game_diff"]), 9)
        self.assertGreater(int(samples["near-game"]["native_diff"]), 600000)
        fields = list(tsv("fields.tsv"))
        for run in {f["run"] for f in fields}:
            group = [f for f in fields if f["run"] == run]
            self.assertEqual(len(group), 9)
            self.assertEqual(sum(int(t["width"]) for t in group), 48)
            self.assertEqual(
                sum(int(t["changed_bytes"]) for t in group), int(samples[run]["native_diff"])
            )
            for t in group:
                old = bytes.fromhex(t["native_le"])
                new = bytes.fromhex(t["original_le"])
                self.assertEqual(len(old), int(t["width"]))
                self.assertEqual(
                    sum(x != y for x, y in zip(old, new, strict=True)), int(t["changed_bytes"])
                )
        saved = load_json(ROOT / "evidence/accepted.json")
        self.assertEqual(saved["stages"]["native"]["sha256"], samples["no-order-win"]["native_sha256"])
        self.assertTrue(saved["stages"]["identity5"]["equal"])
        self.assertEqual(saved["stages"]["release"]["sha256"], TARGET_SHA256)
        self.assertEqual(saved["source"]["archive_code_verified"], 3906)

    def test_retail_playback_frames(self):
        cases = list(tsv("replay-frames.tsv"))
        traces = list(tsv("replay-frame-hashes.tsv"))
        native = load_json(ROOT / "evidence/accepted.json")["stages"]["native"]["sha256"]
        self.assertEqual([r["case"] for r in cases], [f"r{i:02d}" for i in range(1, 12)])
        self.assertEqual(len(traces), 2 * len(cases))
        for key in ("tape_sha256", "inputs_sha256"):
            fingerprints = {r[key] for r in cases}
            self.assertEqual(len(fingerprints), len(cases))
            self.assertTrue(fingerprints.isdisjoint(r[key] for r in tsv("replay-noorder.tsv")))
        for ship, frames, saved in (("white", 161040, 1), ("black", 267047, 3)):
            runs = [r for r in cases if r["ship"] == ship and r["practice"] == "0"]
            self.assertEqual(len(runs), 5)
            self.assertEqual(sum(int(r["frames"]) for r in runs), frames)
            self.assertEqual(sum(int(r["recorded_end_match"]) for r in runs), saved)
        self.assertEqual(sum(int(r["frames"]) for r in cases), 442268)
        self.assertEqual(sum(int(r["pickups"]) for r in cases), 1409202)
        self.assertEqual(sum(r["end"] == "terminator" for r in cases), 1)
        for row in cases:
            with self.subTest(case=row["case"]):
                sides = {r["program"]: r for r in traces if r["case"] == row["case"]}
                self.assertEqual(set(sides), {"retail", "native"})
                a, b = sides["retail"], sides["native"]
                self.assertEqual(a["exe_sha256"], TARGET_SHA256)
                self.assertEqual(b["exe_sha256"], native)
                for key in ("frames", "end", "stage"):
                    self.assertEqual(a[key], row[key])
                    self.assertEqual(b[key], row[key])
                for key in ("keys", "state", "rng", "pixels", "pickups"):
                    self.assertRegex(a[key + "_sha256"], r"^[0-9a-f]{64}$")
                    self.assertEqual(a[key + "_sha256"], b[key + "_sha256"])
                self.assertEqual(a["lives"], b["lives"])
                self.assertEqual(row["passed"], "1")
                self.assertEqual(row["unpaired"], "0")
                for key in ("input", "state", "rng", "fp", "image", "pixel"):
                    self.assertEqual(row[key + "_diff"], "0")
                self.assertEqual(sum(int(row[f"item_{i}"]) for i in range(1, 9)), int(row["pickups"]))
                if row["end"] == "terminator":
                    self.assertEqual(int(row["frames"]), int(row["recorded_inputs"]) + 1)
                else:
                    self.assertLessEqual(int(row["frames"]), int(row["recorded_inputs"]))
                matched = (
                    row["end"] == row["recorded_end"]
                    and row["stage"] == row["recorded_end_stage"]
                    and row["frames"] == row["expected_end_frame"]
                )
                self.assertEqual(int(row["recorded_end_match"]), int(matched))

    def test_no_order_replay_records(self):
        cases = list(tsv("replay-noorder.tsv"))
        target = load_json(ROOT / "evidence/accepted.json")["stages"]["native"]["sha256"]
        self.assertEqual(len(cases), 9)
        self.assertEqual(sum(int(r["frames"]) for r in cases), 322970)
        self.assertEqual(sum(r["end"] == "clear" for r in cases), 3)
        self.assertEqual(sum(r["source"] == "simulation" for r in cases), 8)
        for k in ("tape_sha256", "inputs_sha256"):
            self.assertEqual(len({r[k] for r in cases}), len(cases))
        for row in cases:
            with self.subTest(sample=row["case"]):
                self.assertEqual(row["retail_sha256"], TARGET_SHA256)
                self.assertEqual(row["native_sha256"], target)
                self.assertEqual(row["passed"], "1")
                self.assertEqual(row["same_endpoint"], "1")
                self.assertEqual(row["frames"], row["expected_end_frame"])
                self.assertEqual(row["end"], row["recorded_end"])
                self.assertEqual(row["stage"], row["recorded_end_stage"])
                self.assertEqual(row["matched_transitions"], row["stored_transitions"])
                for field in ("core", "objects", "input", "enemies_all", "items_all",
                              "bullets_except_color", "lasers_except_color", "shots_except_color"):
                    self.assertEqual(row[field + "_diff"], "0")
                for field in ("core_sha256", "geometry_sha256"):
                    self.assertEqual(row[field + "_a"], row[field + "_b"])
                if row["case"] == "author":
                    self.assertEqual(row["final_diff"], "score")
                    self.assertNotEqual(row["score"], row["recorded_score"])
                else:
                    self.assertEqual(row["final_diff"], "")
                    self.assertEqual(row["score"], row["recorded_score"])

    def test_replay_records(self):
        second = load_json(ROOT / "evidence/replay-build.json")
        tally = load_json(ROOT / "evidence/replay-summary.json")
        self.assertEqual(tally["reference"], TARGET_SHA256)
        self.assertEqual(tally["rebuilt"], second["stages"]["native"]["sha256"])
        self.assertNotEqual(tally["rebuilt"], TARGET_SHA256)
        self.assertTrue(second["stages"]["identity5"]["equal"])
        self.assertEqual(second["native_sections"][".text"]["different_positions"], 0)
        self.assertEqual(len(second["libraries"]), 14)
        stock = list(tsv("replay-stock.tsv"))
        rows = list(tsv("replay-final.tsv"))
        self.assertEqual(sum(int(r["frames"]) for r in stock), 199798)
        self.assertEqual(len({r["case"] for r in rows}), tally["cases"])
        self.assertEqual((len(stock), len(rows), len(tally["tapes"])), (3, 41, 6))
        self.assertEqual(sum(int(r["frames"]) for r in rows), tally["frames"])
        self.assertEqual(sum(r["end"] == "clear" for r in rows), tally["clear_cases"])
        for r in rows + stock:
            self.assertEqual((r["passed"], r["same_length"]), ("1", "1"))
            self.assertEqual(r["core_sha256_a"], r["core_sha256_b"])
            self.assertEqual(r["geometry_sha256_a"], r["geometry_sha256_b"])
            for key in (
                "core",
                "objects",
                "bullets_except_color",
                "lasers_except_color",
                "shots_except_color",
            ):
                self.assertEqual(r[key + "_diff"], "0")
        for key, count in tally["different_frames"].items():
            self.assertEqual(sum(int(r[key]) for r in rows), count)
        saved = list(tsv("replay-saved.tsv"))
        self.assertEqual(sum(r["checkpoint"] != "final" for r in saved), 22)
        self.assertEqual(
            [[r["tape"], r["checkpoint"], r["differences"]] for r in saved if r["differences"]],
            [["author", "final", "score"]],
        )
        repeated = list(tsv("replay-bundled.tsv"))
        result = load_json(ROOT / "evidence/replay-bundled.json")
        baseline = {r["case"]: r for r in rows}
        self.assertEqual(len(repeated), result["passed_cases"])
        self.assertEqual(len(repeated), 18)
        self.assertEqual(sum(int(r["frames"]) for r in repeated), result["frames"])
        self.assertEqual(result["frames"], 1164687)
        for fresh in repeated:
            self.assertEqual(fresh["passed"], "1")
            self.assertEqual(fresh["core_sha256_a"], fresh["core_sha256_b"])
            self.assertEqual(fresh["geometry_sha256_a"], fresh["geometry_sha256_b"])
            for field in (
                "score",
                "frames",
                "end",
                "misses",
                "lives",
                "graze",
                "bombs_used",
                "geometry_sha256_a",
            ):
                self.assertEqual(fresh[field], baseline[fresh["case"]][field])
        controls = {r["changed"]: r for r in tsv("replay-controls.tsv")}
        first = controls["author-held-on"]
        self.assertEqual(len(controls), 8)
        self.assertEqual(int(first["first_score"]), 8165)
        self.assertEqual(int(first["first_score_a"]) - int(first["first_score_b"]), 13416510)

    def test_full_file_includes_tail(self):
        self.assertEqual(differences(b"abc", b"abd")["first_difference"], 2)
        self.assertEqual(differences(b"abc", b"abcd")["different_positions"], 1)
        self.assertEqual(differences(b"abc", b"ab")["first_difference"], 2)
        self.assertEqual(differences(b"abc", b"ab")["ignored_ranges"], [])

    def test_old_order_files_and_flags_rejected(self):
        if RUN is None:
            self.skipTest("requires the project ZIP and the actual VCBuild log")
        project = RUN / "ISD-1.30-VS2008.zip"
        with ZipFile(project) as z:
            self.assertEqual(sorted(z.namelist()), sorted("★Illusion/" + n for n in expected()))
        modified = self.work / "extra-file.zip"
        shutil.copyfile(project, modified)
        with ZipFile(modified, "a") as z:
            z.writestr("order.txt", b"")
        with self.assertRaisesRegex(ValueError, "ZIP"):
            unpack_project(modified, self.work / "reject")
        run = next(RUN / name for name in ("build", "windows-build") if (RUN / name).is_dir())
        shutil.copyfile(run / "VCBuild.log", self.work / "VCBuild.log")
        log = Path("intermediate/BuildLog.htm")
        (self.work / log.parent).mkdir()
        text = (run / log).read_text("utf-16")
        self.assertIn("/LTCG ", text)
        for flag in ("/ORDER:@order.txt", "-order:@empty.txt"):
            with self.subTest(flag=flag):
                (self.work / log).write_text(text.replace("/LTCG ", f"/LTCG {flag} "), "utf-16")
                with self.assertRaisesRegex(ValueError, "LINK 使用"):
                    build_log(self.work)

    def test_real_run(self):
        if RUN is None:
            self.skipTest("pass --original and --run for archived outputs")
        ref = reference(ORIGINAL)
        self.assertEqual(check_solution(RUN / "VS2008"), expected())
        targets = [RUN / k for k in ("build", "unpacked", "windows-build") if (RUN / k).exists()]
        self.assertTrue(targets)
        for path in targets:
            with self.subTest(run=path.name):
                report = verify_build(ref, path, RUN / "kit")
                self.assertEqual(report, load_json(path / "audit.json"))
                self.assertEqual(report["native"]["game"]["matched"], 101)
                self.assertEqual(report["source"]["archive_code_verified"], 3906)
                self.assertFalse(report["stages"]["release"]["ignored_ranges"])
                self.assertEqual((path / "Release/Illusion.exe").read_bytes(), ref)
                if path.name == "windows-build":
                    self.assertEqual((path / "identity5/Illusion.exe").read_bytes(), ref)
                # Refuse even one unlisted position. No image is ever written.
                raw = (path / "native/Illusion.exe").read_bytes()
                receipt = load_json(path / "normalization.json")
                test = bytearray(ref)
                test[0x405] ^= 1
                with self.assertRaises(ValueError):
                    check_release(raw, bytes(test), receipt)
                with self.assertRaises(ValueError):
                    check_release(raw, ref, dict(receipt, changed_offsets=[]))
                self.assertEqual(differences(ref, bytes(test))["different_positions"], 1)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--original", type=Path)
    cli.add_argument("--run", type=Path)
    args, remaining = cli.parse_known_args()
    if args.run and not args.original:
        cli.error("--run requires --original")
    ORIGINAL, RUN = args.original, args.run
    unittest.main(argv=[sys.argv[0], *remaining])
