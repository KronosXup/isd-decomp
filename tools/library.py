"""Build the 3.13d no-model library. Other x86 archives come from the VC kit."""

import shutil
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from shared import ROOT, fresh, require
from winbuild import VC8, VC9

# These five files depend on SDK declarations and the old CLSCTX_ALL definition.
LEGACY_WINDOWS_DECLS = {"DxGraphics", "DxGraphicsAPIWin", "DxBaseImage", "DxFont", "DxSound"}


def dxlib(win, jobs):
    target = win.work / "Dx"
    target.mkdir()
    dev = win.work / "Develop"
    project = dev / "Project/Library/VCPP/Main"
    project.mkdir(parents=True)
    shutil.copytree(win.c / "Kit/dx/src", dev / "Source/Library/Main")
    files = (ROOT / "toolchain/dx_sources.txt").read_text(encoding="ascii").splitlines()
    require(len(files) == len({Path(f).stem for f in files}) == 64, "不完整的 DxLib 模块表")

    def one(f):
        stem = Path(f).stem
        flags = ("/D_WIN32_WINNT=0x0351", "/DWINVER=0x0410") if stem in LEGACY_WINDOWS_DECLS else ()
        obj = stem + ".obj"
        # Preserve the vendor's relative __FILE__ paths used by DxLib logging.
        path = "..\\..\\..\\..\\Source\\Library\\Main\\" + f.replace("/", "\\")
        win.run(
            project,
            VC8 + r"\cl.exe",
            "/nologo",
            "/c",
            "/O2",
            "/Ob2",
            "/Oi",
            "/Ot",
            "/Oy",
            "/Gy",
            "/MT",
            "/GS-",
            "/EHsc",
            "/DWIN32",
            "/DNDEBUG",
            "/D_LIB",
            "/D_MBCS",
            "/DDX_NON_MODEL",
            "/DDX_NON_BULLET_PHYSICS",
            r"/IC:\Kit\sdk\include",
            *flags,
            "/FoC:\\Work\\Dx\\" + obj,
            path,
        )
        require((target / obj).is_file(), f"缺少 {obj}")
        return obj

    with ThreadPoolExecutor(max_workers=jobs) as executor:
        objects = list(executor.map(one, files))
    win.run(target, VC9 + r"\lib.exe", "/nologo", "/out:DxLib.lib", *objects)
    print("DxLib 3.13d 已从 64 个 VC8 模块生成", flush=True)
    return target


def native_archives(win, dx, kit, output):
    """Assemble all project libraries with Microsoft's original LIB, including both indexes."""
    from symbols import prepare_members, verify_archives

    prepared = prepare_members(dx, kit)
    root = fresh(win.work / "Libraries")
    archives = fresh(output)
    for stem, members in prepared[0].items():
        folder = fresh(root / stem)
        for name, data in members:
            require(name.endswith(".obj") and Path(name).name == name, "invalid object filename")
            (folder / name).write_bytes(data)
        # LIB 9.0 enumerates these object inputs in reverse order.
        win.run(
            folder,
            VC9 + r"\lib.exe",
            "/nologo",
            "/out:" + stem + ".lib",
            *(n for n, _ in reversed(members)),
        )
        shutil.copyfile(folder / (stem + ".lib"), archives / (stem + ".lib"))
    return verify_archives(prepared, archives)
