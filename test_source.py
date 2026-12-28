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
from original import ENTRY, extract_icon, icon_from_zip, reference
from shared import TARGET_SIZE, digest, tsv
from solution import ICON_SHA256, check_icon

import nomodel
from package import pack, selected

ORIGINAL = NOMODEL = SEVENZIP = None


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
        extensions = {".md", ".py", ".sh", ".txt", ".c", ".cpp", ".h", ".sln", ".vcproj", ".rc", ".tsv"}
        self.assertEqual(sum(n.endswith(".cpp") for n in files), 18)
        self.assertEqual(sum(n.endswith(".h") for n in files), 4)
        self.assertEqual(len(files), len(set(files)))
        for name in files:
            with self.subTest(name=name):
                self.assertTrue(Path(name).suffix in extensions or name in (".gitattributes", ".gitignore"))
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

    def test_nomodel_project(self):
        xml = nomodel.project_xml(ROOT / "Illusion/Illusion.vcproj")
        self.assertEqual(digest(xml), "2565866ecfaaa52efc8c6500eab1584575855764b06b371e0b7e93f495aee6cb")
        self.assertEqual(xml.count(b'.lib"'), 14)
        for flag in (
            b"AdditionalDependencies",
            b"DX_NON_MODEL",
            b"GenerateMapFile",
            b"SetChecksum",
            b"CommandLine=",
        ):
            self.assertNotIn(flag, xml)
        invalid = self.work / "other.exe"
        invalid.write_bytes(b"not the requested 3.13d package")
        with self.assertRaisesRegex(ValueError, "DxLibNoneModel"):
            nomodel.prepare(ORIGINAL, invalid, self.work / "wrong")

    def test_real_nomodel(self):
        if NOMODEL is None:
            self.skipTest("pass --original and --nomodel for the official no-model package")
        project = self.work / "Windows project"
        files = nomodel.prepare(ORIGINAL, NOMODEL, project, SEVENZIP)
        self.assertEqual(len(files), 45)
        self.assertEqual(
            files["DxLib/DxLib.lib"], "f85809dc6d21bed93ffdca0f4f6d2bb464dd48bcd3b1b8848ea607161e184dd7"
        )
        self.assertEqual(
            files["DxLib/DxUseCLib.lib"], "d1509ac803665b1dec063255e87f0a2654384f2d354ffaa459e19fb089910209"
        )
        self.assertEqual(files["Illusion/Illusion.ico"], ICON_SHA256)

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
            for key in ("text_sha256", "identity_only_sha256", "text_diff_bytes", "game_diff_bytes"):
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


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--original", type=Path)
    cli.add_argument("--nomodel", type=Path)
    cli.add_argument("--sevenzip", type=Path)
    args, remaining = cli.parse_known_args()
    if args.nomodel and not args.original:
        cli.error("--nomodel requires --original")
    ORIGINAL, NOMODEL, SEVENZIP = args.original, args.nomodel, args.sevenzip
    unittest.main(argv=[sys.argv[0], *remaining])
