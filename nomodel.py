#!/usr/bin/env python3
"""Prepare the Windows comparison project using only the original no-model development package."""

import argparse
import shutil
import subprocess
import sys
from pathlib import Path
from xml.etree import ElementTree as ET
from zipfile import BadZipFile

ROOT = Path(__file__).resolve().parent
sys.path[:0] = [str(ROOT / "checks"), str(ROOT / "tools")]
sys.dont_write_bytecode = True

from original import icon_from_zip
from prepare import AUXILIARY
from shared import file_hash, fresh, require
from solution import HEADERS, check_solution

ARCHIVE = "DxLibNoneModel_VC_3_13d.exe"
SHA256 = "c7ad0a026f11b2c2078d8ea4a8d09147ec65af52de3391f16aba0fd2229257f4"
BULLET = ("libbulletcollision_vc6", "libbulletdynamics_vc6", "libbulletmath_vc6")
LIBS = sorted([s + ".lib" for s in ("DxLib", *AUXILIARY, *BULLET)], key=str.lower)


def project_xml(template):
    """Preserve the game files and use the stock VC2008 sample's Release settings."""
    xml = ET.fromstring(template.read_bytes().decode("cp932").split("?>", 1)[1])
    conf = xml.find("./Configurations/Configuration[@Name='Release|Win32']")
    # Ordinary VC9 tools with no build events, custom commands, or LINK overrides.
    conf[:] = []
    names = (
        "VCPreBuildEventTool VCCustomBuildTool VCXMLDataGeneratorTool VCWebServiceProxyGeneratorTool "
        "VCMIDLTool VCCLCompilerTool VCManagedResourceCompilerTool VCResourceCompilerTool VCPreLinkEventTool "
        "VCLinkerTool VCALinkTool VCManifestTool VCXDCMakeTool VCBscMakeTool VCFxCopTool VCAppVerifierTool "
        "VCPostBuildEventTool"
    )
    tools = {n: ET.SubElement(conf, "Tool", Name=n) for n in names.split()}
    tools["VCCLCompilerTool"].attrib.update(
        Optimization="2",
        EnableIntrinsicFunctions="true",
        PreprocessorDefinitions="WIN32;NDEBUG;_WINDOWS;_CRT_SECURE_NO_WARNINGS",
        RuntimeLibrary="0",
        EnableFunctionLevelLinking="true",
        UsePrecompiledHeader="0",
        WarningLevel="3",
        DebugInformationFormat="3",
        AdditionalIncludeDirectories=r"..\DxLib",
    )
    tools["VCLinkerTool"].attrib.update(
        LinkIncremental="1",
        GenerateDebugInformation="true",
        SubSystem="2",
        OptimizeReferences="2",
        EnableCOMDATFolding="2",
        TargetMachine="1",
        AdditionalLibraryDirectories=r"..\DxLib",
    )
    folder = ET.SubElement(xml.find("Files"), "Filter", Name="Libraries", Filter="lib")
    for name in LIBS:
        ET.SubElement(folder, "File", RelativePath="..\\DxLib\\" + name)
    ET.indent(xml, space="\t")
    result = '<?xml version="1.0" encoding="shift_jis"?>\n' + ET.tostring(xml, encoding="unicode") + "\n"
    return result.replace("\n", "\r\n").encode("cp932")


def prepare(original, package, out, sevenzip=None):
    require(file_hash(package) == SHA256, "请提供原版 " + ARCHIVE + "，完整版与此分包不同")
    icon = icon_from_zip(original)
    exe = sevenzip or shutil.which("7zz") or shutil.which("7z")
    require(exe, "需要 7zz 或 7z，可用 --sevenzip 指定路径")
    out = fresh(out)
    libs = fresh(out / "DxLib")
    files = ["DxLibNoneModel_VC/" + n for n in (*HEADERS, *LIBS)]
    # Use 7-Zip to read only the five headers and fourteen x86 Release libraries.
    subprocess.run(
        [str(exe), "e", "-y", "-o" + str(libs), str(package.resolve()), *files],
        check=True,
        stdout=subprocess.DEVNULL,
    )
    game = fresh(out / "Illusion")
    source = ROOT / "Illusion"
    shutil.copyfile(ROOT / "Illusion.sln", out / "Illusion.sln")
    for path in source.iterdir():
        if path.suffix in (".cpp", ".h", ".rc") and path.is_file():
            shutil.copyfile(path, game / path.name)
    (game / "Illusion.ico").write_bytes(icon)
    (game / "Illusion.vcproj").write_bytes(project_xml(source / "Illusion.vcproj"))
    return check_solution(out, vendor=True)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    for key in ("original", "package", "out"):
        cli.add_argument("--" + key, required=True, type=Path)
    cli.add_argument("--sevenzip", type=Path)
    a = cli.parse_args()
    try:
        hashes = prepare(a.original, a.package, a.out, a.sevenzip)
    except (ValueError, OSError, BadZipFile, subprocess.CalledProcessError) as e:
        sys.exit(str(e))
    print("已生成使用官方无模型库的对照工程，文件数", len(hashes))
    print(a.out / "Illusion.sln")
    for n in ("DxLib.lib", "DxUseCLib.lib"):
        print(n, hashes["DxLib/" + n])
