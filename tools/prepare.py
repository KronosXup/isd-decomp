"""Extract four pinned vendor archives without running any installer or SFX."""

import re
import shutil
import subprocess
import urllib.request
import zipfile
from pathlib import Path
from tempfile import TemporaryDirectory

from shared import KIT_SHA256, dump, file_hash, fresh, inventory, require

VS = "VS2008ExpressWithSP1ENUX1504728.iso"
SDK = "6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso"
DX = "DxLib_VC3_13d.exe"
SOURCE = "DxLibMake3_13d.zip"
MS = "https://download.microsoft.com/download/"
LIB = "https://dxlib.xsrv.jp/DxLib/"
PACKAGES = {
    VS: (
        MS + "e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/",
        784902144,
        "6d3b5eedfa461969c5d645871b53002d162a2e238486900d2fdf71774d53fb91",
    ),
    SDK: (
        MS + "4/2/6/42684501-9ec5-43dd-9dfe-c8c9dfa6a66f/",
        1237436416,
        "f544c8ec782921a64ffed4b41206aa3d6e16d0cf47c78a5bc26308ae0c2251ea",
    ),
    DX: (LIB, 18683673, "5722eaa4b8e3c301a7e405dbf2b72d93bacf993f5f98b4aa14e4f27cb7ee8dfe"),
    SOURCE: (LIB, 2919656, "857108a07345f53fec9cd99856cc518bf196dc7f2b0f707eb82fb34708056982"),
}
AUXILIARY = (
    "DxDrawFunc",
    "DxUseCLib",
    "libjpeg",
    "libpng",
    "libtheora_static",
    "libtiff",
    "ogg_static",
    "vorbis_static",
    "vorbisfile_static",
    "zlib",
)
PLATFORM = ("kernel32", "user32", "gdi32", "shell32", "uuid", "advapi32")


def vendor_files(folder, download=False):
    folder = Path(folder).resolve()
    if download:
        folder.mkdir(parents=True, exist_ok=True)
    for leaf, (url, size, expected) in PACKAGES.items():
        p = folder / leaf
        if not p.is_file() and download:
            print(f"下载 {leaf}", flush=True)
            # A failed transfer must not leave a fixed .partial filename that
            # blocks future runs. Never replace an existing cached input.
            with TemporaryDirectory(dir=folder, prefix=".download-") as scratch:
                partial = Path(scratch) / leaf
                with urllib.request.urlopen(url + leaf, timeout=180) as src, partial.open("xb") as dest:
                    require(src.geturl().startswith("https://"), "需要 HTTPS 下载源")
                    while data := src.read(1 << 20):
                        require(dest.tell() + len(data) <= size, "下载文件过大")
                        dest.write(data)
                require(
                    partial.stat().st_size == size and file_hash(partial) == expected, f"校验失败 {leaf}"
                )
                try:
                    p.hardlink_to(partial)
                except FileExistsError:
                    pass  # Another run populated the same cache. Validate its copy below.
        require(p.is_file(), f"缺少 {p}，可用 --download 显式下载")
        require(p.stat().st_size == size and file_hash(p) == expected, f"输入散列或长度不符 {p}")
        print(f"已核对 {leaf}", flush=True)
    return folder


def single(folder, pattern):
    matches = [p for p in folder.iterdir() if re.fullmatch(pattern, p.name, re.IGNORECASE)]
    require(len(matches) == 1, f"预期唯一文件 {pattern}，找到 {len(matches)} 个")
    return matches[0]


def copy(src, dest):
    dest.parent.mkdir(parents=True, exist_ok=True)
    require(not dest.exists(), f"工具名称重复 {dest}")
    shutil.copyfile(src, dest)


def vc8(iso, kit, stage, extract):
    cab = stage / "vc8cab"
    files = stage / "vc8bin"
    extract(
        iso,
        cab,
        "Setup/WinSDKCompiler-WinSDKCompiler_X86_VC8CppCompiler-common.0.cab",
        "Setup/WinSDKCompiler-WinSDKCompiler_VC8CppHeaders-common.0.cab",
        "Setup/WinSDK-WinSDK_BIN_VC8_Runtime_X86_CRT-common.0.cab",
    )
    require(len(list(cab.glob("*.cab"))) == 3, "Windows SDK 6.0 归档结构异常")
    headers = stage / "vc8hdr"
    for p in sorted(cab.glob("*.cab")):
        extract(p, headers if "Headers" in p.name else files)
    target = kit / "vc8/bin"
    for name in (
        "cl.exe",
        "clui.dll",
        "c1xx.dll",
        "c1.dll",
        "c2.dll",
        "mspdb80.dll",
        "mspdbcore.dll",
        "msobj80.dll",
        "cl.exe.config",
    ):
        src = single(files, re.escape(name.replace(".", "_")) + r"\..+")
        copy(src, target / ("1033" if name.endswith("ui.dll") else "") / name)
    for name in ("msvcr80.dll", "msvcp80.dll", "manifest"):
        src = single(files, re.escape(name) + r"\.8\.0\.50727\.762\.98CB.+")
        copy(src, target / ("Microsoft.VC80.CRT.manifest" if name == "manifest" else name))
    for p in sorted(headers.iterdir()):
        stem = p.name.split(".")[0]
        # Exclude the two managed-only gcroot variants. No CLR headers are used.
        if stem.lower() == "gcroot_h" or ("_" in stem and not stem.endswith(("_h", "_inl"))):
            continue
        name = re.sub(r"_(inl|h)$", r".\1", stem)
        copy(p, kit / "vc8/include" / name)


def engine(iso, kit, stage, extract):
    # WinSDK 6.0 x64 host MT also embeds manifests into Win32 executables.
    cab = "WinSDKWin32Tools-WinSDKWin32Tools-amd64.0.cab"
    mt = stage / "mt"
    extract(iso, mt, "Setup/" + cab)
    extract(mt / cab, mt, "mt_exe.*")
    copy(single(mt, r"mt_exe\..+"), kit / "sdk/bin/mt.exe")
    tools = {
        "vcbuild.exe": "FL_vsbuild_exe_",
        "vcbuild.dll": "FL_vcbuild_dll_",
        "1033/vcbuildui.dll": "FL_vcbuildui_dll_",
        "1033/VCProjectUI.dll": "FL_prjbldui_dll_",
        "VCProjectEngine.dll": "FL_vcpdb_dll_",
        "VCProjectEngine.dll.config": "FL_VCProjectEngine_Dll_Express_Config_",
        "atl90.dll": "atl90.dll.",
        "Microsoft.VC90.ATL.manifest": "manifest.30729.01.Microsoft_VC90_ATL_x86.SP",
        "VCProject.dll": "FL_VCProject_dll_97664_",
        "VCBuildHelper.exe": "FL_VcBuildHelper_exe_",
    }
    files = stage / "engine"
    extract(
        stage / "vc9/vs_setup.cab",
        files,
        *[name + "*" for name in tools.values()],
        "*_h_*",
        "*_inl_*",
        "*_inc_*",
        "*_hpp_*",
    )
    for dest, name in tools.items():
        copy(single(files, re.escape(name) + ".*"), kit / "vc9/bin" / dest)
    for src in sorted(files.iterdir()):
        name = src.name.split(".")[0]
        m = re.fullmatch(r"(?:FL_)?(.+)_(h|inl|hpp|inc)_[\d_]+(?:x86|cn)_ln", name, re.IGNORECASE)
        if m:
            dest = (m[1] + "." + m[2]).lower()
            if dest == "gcroot.h":  # Managed-only variants with the same filename.
                continue
            if dest == "sourceannotations.h":
                dest = "codeanalysis/" + dest
            copy(src, kit / "vc9/include" / dest)


def vc9(iso, kit, stage, extract):
    layers = stage / "vc9"
    extract(
        iso,
        layers,
        "VCExpress/Ixpvc.exe",
        "VCExpress/WCU/WinSDK/WinSDK_Build.exe",
        "VCExpress/WCU/WinSDK/WinSDK_Exp32Tools.exe",
    )
    extract(layers / "Ixpvc.exe", layers, "vs_setup.cab")
    files = stage / "vc9bin"
    compiler = (
        "cl.exe",
        "clui.dll",
        "c1xx.dll",
        "c1.dll",
        "c2.dll",
        "link.exe",
        "linkui.dll",
        "lib.exe",
        "cvtres.exe",
        "cvtresui.dll",
        "mspdbcore.dll",
        "msobj71.dll",
        "libcmt.lib",
        "libcpmt.lib",
        "oldnames.lib",
        "libcmt.pdb",
        "libcpmt.pdb",
        "msvcr90.dll",
        "msvcp90.dll",
        "Microsoft.VC90.CRT.manifest",
    )
    extract(layers / "vs_setup.cab", files, *["*" + s.replace(".", "_") + "_*" for s in compiler])
    for name in compiler:
        pattern = r"(?:FL_)?" + re.escape(name.replace(".", "_"))
        if "90." in name:
            pattern += r"_in_x86_for_Redist_2\..+"
        else:
            pattern += r"_[0-9_]+x86_(?:ln|enu)\..+"
        p = single(files, pattern)
        target = kit / "vc9" / ("lib" if name.endswith((".lib", ".pdb")) else "bin")
        if name.endswith("ui.dll"):
            target /= "1033"
        if name == "msobj71.dll":
            name = "msobj80.dll"
        copy(p, target / name)
    # Use the matching in-process Microsoft provider. This Wine prefix lacks
    # the authenticated RPC service used by the MSPDBSRV front end.
    copy(kit / "vc9/bin/mspdbcore.dll", kit / "vc9/bin/mspdb80.dll")
    extract(layers / "WinSDK_Build.exe", layers, "*Headers-common.*.cab", "*Libs_x86-common.0.cab")
    extract(layers / "WinSDK_Exp32Tools.exe", layers, "*.cab")
    headers = stage / "headers"
    for cab in sorted(layers.glob("*Headers-common.*.cab")):
        extract(cab, headers)
    for p in sorted(headers.iterdir()):
        stem = p.name.split(".")[0]
        match = re.fullmatch(r"(.+)_(h|inl|hpp|idl|inc|rh)", stem, re.IGNORECASE)
        if match:
            copy(p, kit / "sdk/include" / (match[1] + "." + match[2]))
    libs = stage / "sdk"
    extract(single(layers, r".+Libs_x86-common\.0\.cab"), libs, *[s + "_lib.*" for s in PLATFORM])
    for name in PLATFORM:
        copy(single(libs, name + r"_lib\..+"), kit / "sdk/lib" / (name + ".lib"))
    extract(single(layers, r".+ExpressTools-common\.0\.cab"), libs, "rc_exe.*", "rcdll_dll.*")
    for name in ("rc.exe", "rcdll.dll"):
        copy(single(libs, name.replace(".", "_") + r"\..+"), kit / "sdk/bin" / name)


def dxlib(downloads, kit, stage, extract):
    # Valid only after the SFX hash has been checked. Never execute it.
    archive = stage / "vc.7z"
    archive.write_bytes((downloads / DX).read_bytes()[162816:])
    base = "DxLib_VC/プロジェクトに追加すべきファイル_VC用/"
    extract(archive, kit / "dx/lib", *[base + s + ".lib" for s in ("DxLib", *AUXILIARY)])
    expected = "f373da712d67bdcb1fcd0f589ce9e4a307f2d53695e271a31d44c2ce57e07b85"
    require(file_hash(kit / "dx/lib/DxLib.lib") == expected, "DxLib 3.13d x86 开发包不符")
    with zipfile.ZipFile(downloads / SOURCE, metadata_encoding="cp932") as z:
        for name in z.namelist():
            if re.fullmatch(r"DxLibMake/(?:Windows/)?[a-zA-Z0-9_.-]+\.(?:cpp|h|inl)", name):
                dest = kit / "dx/src" / name.removeprefix("DxLibMake/")
                dest.parent.mkdir(exist_ok=True, parents=True)
                dest.write_bytes(z.read(name))


def prepare(archives, root, sevenzip=None, download=False):
    exe = sevenzip or shutil.which("7zz") or shutil.which("7z")
    require(exe, "需要 7zz 或 7z。也可用 --sevenzip 指定路径")
    exe = str(Path(exe).resolve())
    downloads = vendor_files(archives, download)
    kit = fresh(root)

    def extract(src, dst, *patterns):
        dst.mkdir(parents=True, exist_ok=True)
        args = [exe, "e", "-y", "-ssc-", "-o" + str(dst)]
        if src.suffix == ".iso":
            args.append("-tudf")
        proc = subprocess.run(
            [*args, str(src), *patterns],
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            timeout=240,
            check=False,
        )
        require(proc.returncode == 0, proc.stdout[-1200:].decode(errors="replace"))

    with TemporaryDirectory(dir=kit) as scratch:
        work = Path(scratch)
        vc8(downloads / SDK, kit, work, extract)
        vc9(downloads / VS, kit, work, extract)
        engine(downloads / SDK, kit, work, extract)
        dxlib(downloads, kit, work, extract)
    dump(kit / "inputs.json", {leaf: info[2] for leaf, info in PACKAGES.items()})
    dump(kit / "files.json", inventory(kit))
    require(file_hash(kit / "files.json") == KIT_SHA256, "归档展开结果与已验证版本不符")
    print(f"已在 {kit} 准备工具和库")
