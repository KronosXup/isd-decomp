"""Stage a portable VS2008 solution with only project files and DxLib dependencies."""

import shutil

from shared import ROOT, digest, fresh, inventory, require, tsv

ICON_SHA256 = "730cda7a75019d6cc49048a109a9da01b32e9f51f28bcc8972384d56881512fb"


def check_icon(data):
    require(len(data) == 4286 and digest(data) == ICON_SHA256, "原版图标摘要不符")
    return data


def expected():
    listing = ROOT / "evidence/solution.sha256"
    rows = [line.split("  ", 1) for line in listing.read_text("ascii").splitlines()]
    files = {name: digest for digest, name in rows}
    require(len(files) == len(rows) == 45, "工程应有 45 个输入")
    return files


def vendor_names():
    return [k[6:] for k in expected() if k.startswith("DxLib/")]


def order_file():
    data = (ROOT / "toolchain/game-order.txt").read_bytes()
    require(
        digest(data) == "2e1de94df59f98b3adafda54324bd892a26b9e225a574021f7b9463f85c007d9",
        "排序表不是已验收版本",
    )
    return data


def verify_order():
    rows = list(tsv("functions.tsv"))
    symbols = [t["coff"].removeprefix("_") for t in rows]
    data = order_file()
    require(len(symbols) == len(set(symbols)) == 101, "函数顺序表有误")
    require(data == ("\r\n".join(symbols) + "\r\n").encode("ascii"), "/ORDER 与函数表不一致")
    return data


def check_solution(root):
    files = inventory(root)
    require(files == expected(), "45 项工程输入与已验收的文件不一致")
    require(not any(p.is_symlink() for p in root.rglob("*")), "工程含符号链接")
    check_icon((root / "Illusion/Illusion.ico").read_bytes())
    return files


def stage(root, kit, icon):
    verify_order()
    root = fresh(root)
    for name in expected():
        dst = root / name
        dst.parent.mkdir(parents=True, exist_ok=True)
        if name == "Illusion/Illusion.ico":
            dst.write_bytes(check_icon(icon))
        else:
            src = kit / "dx" / dst.name if name.startswith("DxLib/") else ROOT / name
            shutil.copyfile(src, dst)
    check_solution(root)
    return root
