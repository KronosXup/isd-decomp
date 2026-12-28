"""Run the pinned Windows compilers in a per-build, silent Wine prefix."""

import json
import os
import shutil
import subprocess
import threading
from pathlib import Path
from tempfile import TemporaryDirectory, TemporaryFile

from shared import KIT_SHA256, dump, file_hash, inventory, require

VC9 = r"C:\Kit\vc9\bin"
VC8 = r"C:\Kit\vc8\bin"
SDK = r"C:\Kit\sdk\bin"


def silent_env(prefix):
    env = {k: v for k, v in os.environ.items() if k in ("PATH", "HOME", "USER", "LOGNAME", "TMPDIR")}
    env.update(
        WINEPREFIX=str(prefix),
        WINEDEBUG="-all",
        LC_ALL="C.UTF-8",
        TZ="UTC",
        SDL_AUDIODRIVER="dummy",
        PULSE_SERVER="unix:/dev/null",
        ALSOFT_DRIVERS="null",
        WINEDLLOVERRIDES="winepulse.drv,winealsa.drv,winemenubuilder.exe,mscoree,mshtml=d",
        WINEPATH=VC9 + ";" + SDK,
        INCLUDE=r"C:\Kit\vc8\include;C:\Kit\sdk\include",
        LIB=r"C:\Work\Dx;C:\Kit\sdk\lib;C:\Kit\vc9\lib;C:\Kit\dx\lib",
    )
    return env


def check_kit(kit, vc9_only=False):
    require(file_hash(kit / "files.json") == KIT_SHA256, "工具清单与已验证版本不符")
    files = json.loads((kit / "files.json").read_text(encoding="utf-8"))
    if vc9_only:
        files = {k: v for k, v in files.items() if k.startswith(("vc9/", "sdk/"))}
        actual = {f"{d}/{p}": v for d in ("vc9", "sdk") for p, v in inventory(kit / d).items()}
    else:
        actual = inventory(kit)
        del actual["files.json"]
    require(files == actual, "工具或 SDK 发生变化，请重新展开四个输入包")
    return file_hash(kit / "files.json")


class Windows:
    def __init__(self, kit, out, vc9_only=False):
        for cmd in ("wine", "wineserver", "localedef"):
            require(shutil.which(cmd), f"未找到 {cmd}")
        self.kit = kit.resolve()
        self.vc9_only = vc9_only
        self.out = out
        self.lock = threading.Lock()
        self.calls = []
        self.scratch = TemporaryDirectory(prefix=".private-", dir=out)
        self.prefix = Path(self.scratch.name) / "wine"
        self.c = self.prefix / "drive_c"
        self.work = self.c / "Work"
        self.env = silent_env(self.prefix)
        runtime = self.prefix.parent / "runtime"
        runtime.mkdir(mode=0o700)
        self.env["XDG_RUNTIME_DIR"] = str(runtime)

    def __enter__(self):
        try:
            self.start()
            return self
        except BaseException:
            self.__exit__(None, None, None)
            raise

    def __exit__(self, *exc):
        # This prefix was created by this instance; never stop a user session.
        if self.prefix.is_dir():
            for opt in ("-k", "-w"):
                subprocess.run(
                    ["wineserver", opt],
                    env=self.env,
                    stdin=subprocess.DEVNULL,
                    stdout=subprocess.DEVNULL,
                    stderr=subprocess.DEVNULL,
                    timeout=30,
                    check=False,
                )
        dump(self.out / "commands.json", sorted(self.calls, key=lambda c: (c["cwd"], c["argv"])))
        self.scratch.cleanup()

    def start(self):
        self.prefix.mkdir()
        locale = self.prefix.parent / "locale"
        locale.mkdir()
        subprocess.run(
            ["localedef", "--no-archive", "-i", "ja_JP", "-f", "UTF-8", str(locale / "ja_JP.UTF-8")],
            env=self.env,
            timeout=60,
            check=True,
        )
        self.env.update(LOCPATH=str(locale), LC_ALL="ja_JP.UTF-8")
        subprocess.run(
            ["wineserver", "-p120"],
            env=self.env,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
            timeout=15,
            check=True,
        )
        self.run(self.prefix, "cmd.exe", "/c", "ver")
        if self.vc9_only:
            for name in ("vc9", "sdk"):
                shutil.copytree(self.kit / name, self.c / "Kit" / name)
        else:
            shutil.copytree(self.kit, self.c / "Kit")
        self.work.mkdir()
        for name, cmd, version in (("VC8", VC8, "14.00.50727.762"), ("VC9", VC9, "15.00.30729.01")):
            if name == "VC8" and self.vc9_only:
                continue
            info = self.run(self.work, cmd + r"\cl.exe")
            require(version in info and "80x86" in info, f"意外的 {name} 编译器 {info[:180]}")
            print(name, version, "x86", flush=True)

    def run(self, wd, *args):
        with TemporaryFile() as log:
            proc = subprocess.run(
                ["wine", *args],
                cwd=wd,
                env=self.env,
                stdin=subprocess.DEVNULL,
                stdout=log,
                stderr=subprocess.STDOUT,
                timeout=240,
                check=False,
            )
            log.seek(0)
            data = log.read()
        try:
            message = data.decode("utf-8")
        except UnicodeDecodeError:
            message = data.decode("cp932", errors="replace")
        message = message.replace("\r", "").strip()
        entry = {
            "cwd": wd.relative_to(self.prefix).as_posix(),
            "argv": list(args),
            "exit_code": proc.returncode,
            "messages": message,
        }
        with self.lock:
            self.calls.append(entry)
        if proc.returncode:
            raise RuntimeError(f"{args[0]} exited {proc.returncode}\n{message[:1600]}\n{message[-400:]}")
        return message
