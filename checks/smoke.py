#!/usr/bin/env python3
"""Offline Wine smoke test for the native and release builds. Never runs the reference."""

import argparse
import shutil
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZipFile

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from controls import check_controls
from shared import ROOT, digest, dump, fresh, inventory, require

from verify import reference, verify_build, verify_direct

FILES = {
    "img.dat": "2edfb88489604ed69cd223c08ba150bd2712ed080e526c54d05536fa0b430d0c",
    "sound.dat": "15fc18d82667067dc4813dd38c9d694d10a22dcacc05dc994d74a5e1781ab274",
    "Config.txt": "0d112bcdb8578be7cd0ff820666fad156406e6e6006b163282c00991dc13fb88",
    "keyconfig.stg": "882f0ace9c11bed9604f72fe70ab55a5ac8dbf5e79721b2e99689dd490dd5997",
}
FRAMES = ("name", "input", "title", "difficulty", "pilot", "play", "stage", "reopen")


def run_case(game, out, driver, xvfb):
    args = [
        "bwrap",
        "--die-with-parent",
        "--unshare-all",
        "--clearenv",
        "--ro-bind",
        "/usr",
        "/usr",
        "--proc",
        "/proc",
        "--dev",
        "/dev",
        "--tmpfs",
        "/tmp",
        "--dir",
        "/var/tmp",
        "--dir",
        "/run",
        "--dir",
        "/tmp/isd-home",
        "--bind",
        str(game),
        "/game",
        "--bind",
        str(out),
        "/screens",
        "--ro-bind",
        str(driver),
        "/test/window",
        "--ro-bind",
        str(ROOT / "checks/game.sh"),
        "/test/game.sh",
        "--ro-bind",
        str(driver.parent / "locale"),
        "/locale",
        "--chdir",
        "/game",
    ]
    for name in (
        "/bin",
        "/sbin",
        "/lib",
        "/lib64",
        "/etc/ld.so.cache",
        "/etc/fonts",
        "/etc/passwd",
        "/etc/group",
    ):
        p = Path(name)
        if p.is_symlink():
            args.extend(["--symlink", str(p.readlink()), name])
        elif p.exists():
            args.extend(["--ro-bind", name, name])
    for command in ("Xvfb", "xvfb-run", "xauth"):
        path = str(xvfb / command) if xvfb else shutil.which(command)
        require(path and Path(path).is_file(), f"缺少 {command}")
        args.extend(["--ro-bind", str(Path(path).resolve()), "/test/" + command])
    env = {
        "HOME": "/tmp/isd-home",
        "USER": "local",
        "XDG_RUNTIME_DIR": "/tmp",
        "PATH": "/test:/usr/bin:/bin",
        "LANG": "ja_JP.UTF-8",
        "LC_ALL": "ja_JP.UTF-8",
        "LOCPATH": "/locale",
        "WINEPREFIX": "/tmp/isd-home/wine",
        "WINEDEBUG": "-all",
        "WINEDLLOVERRIDES": "winepulse.drv,winealsa.drv,winemenubuilder.exe,mscoree,mshtml=d",
        "LIBGL_ALWAYS_SOFTWARE": "1",
        "GALLIUM_DRIVER": "llvmpipe",
        "LP_NUM_THREADS": "3",
        "PULSE_SERVER": "unix:/dev/null",
        "SDL_AUDIODRIVER": "dummy",
        "ALSOFT_DRIVERS": "null",
    }
    for k, v in env.items():
        args.extend(["--setenv", k, v])
    args.extend(
        [
            "/test/xvfb-run",
            "-a",
            "-e",
            "/tmp/x.log",
            "-s",
            "-screen 0 1024x768x24 -nolisten tcp +extension GLX",
            "/bin/bash",
            "/test/game.sh",
        ]
    )
    proc = subprocess.run(args, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=90, check=False)
    log = proc.stdout.decode("utf8", "replace")
    require(
        proc.returncode == 0 and log.count("ILLUSION - Super Dimension.") == 2,
        f"Wine/Xvfb test failed ({proc.returncode})\n{log[-1200:]}",
    )
    require(all((out / (f + ".png")).is_file() for f in FRAMES), "missing screenshot")
    saved = (game / "IllusionScore.stg").read_bytes()
    require(len(saved) == 5338 and saved[5280:5290] == b"AB" + bytes(8), "unexpected test name or save")
    return {
        "launches": 2,
        "screen_geometry": [640, 480],
        "files": inventory(out),
        "save_length": len(saved),
        "save_sha256": digest(saved),
        "name": "AB",
    }


def run(archive, build, out, xvfb, projects=False):
    original = reference(archive)
    base = build.parent
    report = verify_build(original, build, base / "kit" if projects else None)
    variants = {
        name: (build / name, report["stages"][name.lower()]["sha256"]) for name in ("native", "Release")
    }
    if projects:
        direct = verify_direct(original, build, base / "direct")
        controls = check_controls(original, build, base / "kit")
        variants["direct"] = (base / "direct/native", direct["stages"]["native"]["sha256"])
        variants["relocated"] = (base / "relocated/native", controls["relocated"]["comparison"]["sha256"])

    out = fresh(out)
    stats = {}
    with TemporaryDirectory() as temp, ZipFile(archive) as z:
        root = Path(temp)
        driver = root / "window"
        subprocess.run(
            ["cc", "-O2", str(ROOT / "checks/window.c"), "-lX11", "-lXtst", "-lpng", "-o", driver],
            check=True,
        )
        locale = root / "locale"
        locale.mkdir()
        subprocess.run(
            ["localedef", "--no-archive", "-i", "ja_JP", "-f", "UTF-8", locale / "ja_JP.UTF-8"], check=True
        )
        for name, (path, exe_hash) in variants.items():
            print(f"静音验证 {name} 的首次开局和保存后再进", flush=True)
            screen = fresh(out / name)
            game = fresh(root / name)
            for leaf, checksum in FILES.items():
                data = z.read("ISD_v130/" + leaf)
                require(digest(data) == checksum, f"{leaf} 与本版不匹配")
                if leaf == "Config.txt":
                    # Only the test copy uses a 1:1 viewport.
                    data = b"1.0\t" + data.split(b"\t", 1)[1]
                (game / leaf).write_bytes(data)
            exe = (path / "Illusion.exe").read_bytes()
            require(digest(exe) == exe_hash, "file changed after verification")
            (game / "Illusion.exe").write_bytes(exe)
            stats[name] = run_case(game, screen, driver, xvfb)
            stats[name]["exe_sha256"] = digest(exe)
    require(len({v["save_sha256"] for v in stats.values()}) == 1, "保存数据不同")
    dump(
        out / "smoke.json",
        {"audio_output": False, "network": False, "frame_exact_test": False, "cases": stats},
    )
    print(f"{len(stats)} 份程序共 {len(stats) * 2} 次正常退出，首次开局及重新进入后的临时存档相同。")


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--original", type=Path, required=True)
    cli.add_argument("--build", type=Path, required=True)
    cli.add_argument("--out", type=Path, required=True)
    cli.add_argument("--xvfb-bin", type=Path)
    cli.add_argument(
        "--projects",
        action="store_true",
        help="一并启动独立工程与移动路径原生构建，需要 cold.py --controls",
    )
    params = cli.parse_args()
    run(params.original, params.build, params.out, params.xvfb_bin, params.projects)
