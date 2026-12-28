"""Run the stock x86 VC9 toolchain in a disposable, silent Wine prefix."""

import json
import os
import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory, TemporaryFile

from shared import KIT_SHA256, dump, file_hash, inventory, require

VC9 = r"C:\Kit\vc9\bin"
SDK = r"C:\Kit\sdk\bin"


def silent_env(prefix):
    env = {
        k: v for k, v in os.environ.items() if k in ("PATH", "HOME", "USER", "LOGNAME", "TMPDIR")
    }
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
        INCLUDE=r"C:\Kit\vc9\include;C:\Kit\sdk\include",
        LIB=r"C:\Kit\sdk\lib;C:\Kit\vc9\lib",
    )
    return env


def check_kit(kit):
    require(file_hash(kit / "files.json") == KIT_SHA256, "工具清单与已验证版本不符")
    files = json.loads((kit / "files.json").read_text(encoding="utf-8"))
    actual = inventory(kit)
    del actual["files.json"]
    require(files == actual, "工具、SDK 或原厂开发库与清单不符")
    return KIT_SHA256


class Windows:
    def __init__(self, kit, out):
        for cmd in ("wine", "wineboot", "wineserver", "localedef"):
            require(shutil.which(cmd), f"未找到 {cmd}")
        self.kit = kit.resolve()
        self.out = out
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
            [
                "localedef",
                "--no-archive",
                "-i",
                "ja_JP",
                "-f",
                "UTF-8",
                str(locale / "ja_JP.UTF-8"),
            ],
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
        # Initialize the Wine services used by Microsoft's ordinary out-of-process PDB writer.
        self.env["_MSPDBSRV_"] = "-shutdowntime 3"
        for flag in ("-i", "-u"):
            subprocess.run(
                ["wineboot", flag],
                env=self.env,
                cwd=self.prefix,
                timeout=90,
                check=True,
                stdout=subprocess.DEVNULL,
            )
        self.run(self.prefix, "sc.exe", "query", "SamSs")
        self.run(self.prefix, "cmd.exe", "/c", "ver")
        for name in ("vc9", "sdk"):
            shutil.copytree(self.kit / name, self.c / "Kit" / name)
        self.work.mkdir()
        info = self.run(self.work, VC9 + r"\cl.exe")
        require("15.00.30729.01" in info and "80x86" in info, "需要 x86 VC9 SP1")
        print("VC9 15.00.30729.01 x86", flush=True)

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
        self.calls.append(entry)
        if proc.returncode:
            raise RuntimeError(
                f"{args[0]} exited {proc.returncode}\n{message[:1600]}\n{message[-400:]}"
            )
        return message
