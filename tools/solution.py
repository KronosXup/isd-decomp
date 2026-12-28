"""Stage a portable VS2008 solution with only project files and DxLib dependencies."""

import shutil

from shared import ROOT, digest, fresh, inventory, require

HEADERS = ("DxCompileConfig.h", "DxDataType.h", "DxDataTypeWin.h", "DxDirectX.h", "DxLib.h")
ICON_SHA256 = "730cda7a75019d6cc49048a109a9da01b32e9f51f28bcc8972384d56881512fb"


def check_icon(data):
    require(len(data) == 4286 and digest(data) == ICON_SHA256, "原版图标摘要不符")
    return data


def stage(root, kit, dx, prepared=None, *, icon):
    from prepare import AUXILIARY

    root = fresh(root)
    shutil.copyfile(ROOT / "Illusion.sln", root / "Illusion.sln")
    game = fresh(root / "Illusion")
    for path in (ROOT / "Illusion").iterdir():
        if path.is_file() and path.suffix in (".cpp", ".h", ".rc", ".vcproj"):
            shutil.copyfile(path, game / path.name)
    (game / "Illusion.ico").write_bytes(check_icon(icon))
    folder = fresh(root / "DxLib")
    for name in HEADERS:
        shutil.copyfile(kit / "dx/src" / name, folder / name)
    for stem in ("DxLib", *AUXILIARY):
        name = stem + ".lib"
        original = (dx if stem == "DxLib" else kit / "dx/lib") / name
        lib = prepared / name if prepared and (prepared / name).exists() else original
        shutil.copyfile(lib, folder / name)
    return root


def check_solution(root, *, vendor=False):
    files = inventory(root)
    expected = {
        "Illusion.sln": 1,
        "Illusion/*.vcproj": 1,
        "Illusion/*.cpp": 18,
        "Illusion/*.h": 4,
        "Illusion/*.ico": 1,
        "Illusion/*.rc": 1,
        "DxLib/*.h": 5,
        "DxLib/*.lib": 14 if vendor else 11,
    }
    for pattern, count in expected.items():
        require(len(list(root.glob(pattern))) == count, f"工程文件数量有误 {pattern}")
    require(len(files) == sum(expected.values()), "工程中含多余输入")
    require(not any(p.is_symlink() for p in root.rglob("*")), "工程中含外部链接")
    check_icon((root / "Illusion/Illusion.ico").read_bytes())
    return files
