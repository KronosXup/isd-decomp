"""Run the VS2008 solution in a disposable prefix. VCBuild owns link and MT."""

import ctypes
import os
import select
import shutil
import struct
import threading
from contextlib import contextmanager

import pefile
from shared import dump, file_hash, fresh, require
from solution import check_solution, order_file
from winbuild import VC9

SOLUTION_DIR = "なおき/ゲーム部屋/★Illusion"
PDB_PATH = "e:\\" + SOLUTION_DIR.replace("/", "\\") + r"\Release\Illusion.pdb"


@contextmanager
def original_link(exe, path):
    """Observe the first completed EXE before VCBuild calls its manifest tool.

    No replacement linker, modified command line, second link or PE writer
    is used here. Keep the result only if the native checksum is valid.
    """
    exe.parent.mkdir(parents=True, exist_ok=True)
    syslib = ctypes.CDLL(None, use_errno=True)
    fd = syslib.inotify_init1(os.O_NONBLOCK | os.O_CLOEXEC)
    require(fd >= 0, "无法监视本次构建的输出目录")
    try:
        wd = syslib.inotify_add_watch(fd, os.fsencode(exe.parent), 0x8 | 0x80)
        require(wd >= 0, "无法留存清单嵌入前的文件")
        stop = threading.Event()

        def copy_on_close():
            while not stop.is_set():
                if not select.select([fd], [], [], 0.05)[0]:
                    continue
                data, offset = os.read(fd, 32768), 0
                while offset < len(data):
                    size = struct.unpack_from("<I", data, offset + 12)[0]
                    name = data[offset + 16 : offset + 16 + size].rstrip(b"\0")
                    offset += 16 + size
                    if name.lower() != os.fsencode(exe.name.lower()):
                        continue
                    try:
                        snapshot = exe.read_bytes()
                        pe = pefile.PE(data=snapshot, fast_load=True)
                        if pe.OPTIONAL_HEADER.DATA_DIRECTORY[2].Size == 0x1160:
                            path.write_bytes(snapshot)
                            return
                    except (OSError, pefile.PEFormatError):
                        continue

        observer = threading.Thread(target=copy_on_close, daemon=True)
        observer.start()
        try:
            yield
        finally:
            stop.set()
            observer.join()
    finally:
        os.close(fd)
    require(path.is_file(), "没有捕获本次 LINK 的原始文件，VCBuild 输出已独立保留")
    link = pefile.PE(data=path.read_bytes(), fast_load=True)
    require(link.generate_checksum() == link.OPTIONAL_HEADER.CheckSum, "原始 LINK 校验和不符")


def project(win, output, source):
    vc = win.c / "Kit/vc9/bin"
    for module in ("vcbuild.dll", "VCProjectEngine.dll"):
        win.run(vc, r"C:\windows\syswow64\regsvr32.exe", "/s", module)
    info = win.run(vc, VC9 + r"\vcbuild.exe", "/?")
    require("9.00.30729" in info, "不是 VS 2008 SP1 的 VCBuild")

    # This drive is private to this one Wine prefix. The real output path
    # generates the PDB record naturally. The solution has no /PDBALTPATH.
    drive = win.prefix / "drive_e"
    drive.mkdir()
    (win.prefix / "dosdevices/e:").symlink_to("../drive_e")
    folder = SOLUTION_DIR
    (drive / "order.txt").write_bytes(order_file())
    (output / "order.txt").write_bytes(order_file())
    root = drive / folder
    before = check_solution(source)
    dump(output / "source-before.json", before)
    shutil.copytree(source, root)
    src = root / "Illusion"
    win.env.update(
        INCLUDE=r"C:\Kit\vc9\include;C:\Kit\sdk\include",
        LIB=r"C:\Kit\sdk\lib;C:\Kit\vc9\lib",
        VCInstallDir="C:\\Kit\\vc9\\",
        VSInstallDir="C:\\Kit\\",
        WindowsSdkDir="C:\\Kit\\sdk\\",
    )
    # Retain the actual LTCG object and fixup records for independent audit.
    win.env["LINK"] = r"/debugtype:cv,fixup /ltcgout:Release\Illusion.obj"

    raw = fresh(output / "link")
    native = fresh(output / "native")
    out = root / "Release"
    tmp = src / "Release"
    solution = "e:\\" + folder.replace("/", "\\") + r"\Illusion.sln"
    try:
        with original_link(out / "Illusion.exe", raw / "Illusion.exe"):
            log = win.run(
                win.work,
                VC9 + r"\vcbuild.exe",
                "/nologo",
                "/useenv",
                "/rebuild",
                "/nocolor",
                solution,
                "Release|Win32",
            )
    finally:
        if out.is_dir():
            for f in out.glob("Illusion.*"):
                shutil.copyfile(f, native / f.name)
        if tmp.is_dir():
            shutil.copytree(tmp, output / "intermediate")
    after = {name: file_hash(root / name) for name in before}
    dump(output / "source-after.json", after)
    require(before == after and (drive / "order.txt").read_bytes() == order_file(), "构建输入发生变化")
    (output / "VCBuild.log").write_text(log + "\n", encoding="utf-8")
    require("0 error(s), 0 warning(s)" in log, "VCBuild 报告了警告或错误")
    require("1 Projects succeeded, 0 Projects failed" in log, "解决方案构建失败")
    print("VCBuild 9.00.30729  Release|Win32  0 errors, 0 warnings", flush=True)
    print("LINK", file_hash(raw / "Illusion.exe"), flush=True)
    print("VCBuild + MT", file_hash(native / "Illusion.exe"), flush=True)
    return (native / "Illusion.exe").read_bytes()
