#!/usr/bin/env python3
"""Opt-in local replay test: run the verified release and a native rebuild in separate sandboxes."""

import argparse
import json
import shutil
import subprocess
import sys
import time
from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZipFile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path[:0] = [str(HERE), str(ROOT), str(ROOT / "checks"), str(ROOT / "tools")]
from compare import RETAIL, Trace, compare
from original import reference
from recorded import MAX_TAPE_BYTES, full_replay
from shared import digest, dump, file_hash, fresh, inventory, require
from smoke import FILES

from verify import verify_build

IN_BOX = {
    "author": "55cc07756b8b78d4696e34e3d8913b86f5d6661392fb2a27140d642fa669b7fe",
    "151216": "644deb15592e4422568bd153af7b13831ebe8fa34ee2ed7905b58cebd81936fa",
    "160103": "d369168a330ec190f1f115328de7b6f8907a3a9c814756091bbd0499da5ee9a5",
}
OTHER = {
    "extra-white": "a17133448a3c084b729a2eec361a62b0de4a6f1186632a4e92e1eedd4c142480",
    "extra-black": "10d80e96806f42f9c9efdd405e4c2a5843b917e0ec9e52e9274cc6323ccbe584",
    "ordinary-black": "171851e9e6d58f6a7317769d56ac6114ac5065e19e81234b472536b6c5ab3c4a",
}


def prepare(a, tmp):
    require(
        shutil.which("bwrap") and sys.platform == "linux", "需要 Linux 与 Bubblewrap"
    )
    original = reference(a.original)
    report = verify_build(original, a.build)
    compiled = (a.build / "native/Illusion.exe").read_bytes()
    require(digest(compiled) == report["stages"]["native"]["sha256"], "原生结果有变化")
    require(
        digest(original) == RETAIL and original != compiled,
        "请使用尚未还原标识的原生成品",
    )
    assets = {}
    with ZipFile(a.original) as z:
        for leaf, expected in FILES.items():
            value = z.read("ISD_v130/" + leaf)
            require(digest(value) == expected, leaf + " 不匹配")
            assets[leaf] = value
        if a.replay_file is not None:
            with a.replay_file.open("rb") as stream:
                tape = stream.read(MAX_TAPE_BYTES + 1)
            full_replay(tape)
        elif a.replay in IN_BOX:
            matches = [
                b
                for n in z.namelist()
                if n.startswith("ISD_v130/replay/")
                and n.lower().endswith(".rpy")
                and digest(b := z.read(n)) == IN_BOX[a.replay]
            ]
            require(len(matches) == 1, "缺少指定录像")
            tape = matches[0]
        else:
            require(a.fixtures is not None, "额外录像需用 --fixtures 指定自备样本目录")
            tape = (a.fixtures / (a.replay + ".rpy")).read_bytes()
            require(digest(tape) == OTHER[a.replay], "不是已核验的附加录像")
    settings = assets["Config.txt"].splitlines(keepends=True)
    for i, v in [(0, "1.0"), (1, "0"), (2, "0"), (3, "1"), (5, str(a.points))]:
        settings[i] = v.encode() + b"\t" + settings[i].split(b"\t", 1)[1]
    assets["Config.txt"] = b"".join(settings)
    assets["replay/trial.rpy"] = tape
    for source, output, link in (
        (ROOT / "checks/window.c", "window", ["-lX11", "-lXtst", "-lpng"]),
        (HERE / "sample.c", "sample", ["-lxxhash"]),
    ):
        subprocess.run(
            ["cc", "-O2", str(source), *link, "-o", str(tmp / output)], check=True
        )
    loc = fresh(tmp / "locale")
    subprocess.run(
        [
            "localedef",
            "--no-archive",
            "-i",
            "ja_JP",
            "-f",
            "UTF-8",
            str(loc / "ja_JP.UTF-8"),
        ],
        check=True,
    )
    return assets, original, compiled


def execute(a, tmp, output, variant, assets, exe):
    run = fresh(output / variant)
    g = fresh(run / "game")
    (g / "replay").mkdir()
    for name, body in assets.items():
        (g / name).write_bytes(body)
    (g / "Illusion.exe").write_bytes(exe)
    files = inventory(g)
    (run / "checks").write_text(
        "".join(f"{v}  {k}\n" for k, v in files.items()), encoding="ascii"
    )
    args = [
        "bwrap",
        "--die-with-parent",
        "--unshare-all",
        "--clearenv",
        "--proc",
        "/proc",
        "--dev",
        "/dev",
        "--tmpfs",
        "/tmp",
        "--dir",
        "/tmp/isd-home",
        "--dir",
        "/var/tmp",
        "--dir",
        "/run",
        "--bind",
        str(run),
        "/work",
        "--ro-bind",
        str(tmp),
        "/test",
        "--ro-bind",
        str(HERE / "inside.sh"),
        "/inside.sh",
        "--chdir",
        "/work/game",
    ]
    for name in (
        "/usr",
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
    if a.xvfb_bin:
        for leaf in ("Xvfb", "xvfb-run", "xauth"):
            args.extend(
                ["--ro-bind", str((a.xvfb_bin / leaf).resolve()), "/x11/" + leaf]
            )
    env = {
        "HOME": "/tmp/isd-home",
        "USER": "local",
        "XDG_RUNTIME_DIR": "/tmp",
        "PATH": "/test:/x11:/usr/bin:/bin",
        "LANG": "ja_JP.UTF-8",
        "LC_ALL": "ja_JP.UTF-8",
        "LOCPATH": "/test/locale",
        "WINEPREFIX": "/tmp/isd-home/wine",
        "WINEDEBUG": "-all",
        "WINEDLLOVERRIDES": "winepulse.drv,winealsa.drv,winemenubuilder.exe,mscoree,mshtml=d",
        "LIBGL_ALWAYS_SOFTWARE": "1",
        "GALLIUM_DRIVER": "llvmpipe",
        "LP_NUM_THREADS": "2",
        "PULSE_SERVER": "unix:/dev/null",
        "SDL_AUDIODRIVER": "dummy",
        "ALSOFT_DRIVERS": "null",
        "TEST": variant,
        "RETRY": str(int(a.retry)),
        "LATE": str(int(a.late_fast)),
        "RATE": str(a.rate),
    }
    for k, v in env.items():
        args.extend(["--setenv", k, v])
    args += [
        "xvfb-run",
        "-a",
        "-e",
        "/work/x.log",
        "-s",
        "-screen 0 1024x768x24 -nolisten tcp +extension GLX",
        "/bin/bash",
        "/inside.sh",
    ]
    start = time.monotonic()
    with (run / "host.log").open("wb") as log:
        result = subprocess.run(
            args,
            check=False,
            stdout=log,
            stderr=subprocess.STDOUT,
            timeout=240 + 1800 // a.rate,
        )
    require(
        result.returncode == 0, f"{variant} 运行失败，请查看 {run}/host.log 和 game.log"
    )
    if variant == "seed":
        return (g / "IllusionScore.stg").read_bytes()
    meta = {
        "variant": variant,
        "rep": a.replay,
        "mode": "fp",
        "points": a.points,
        "rate": a.rate,
        "limit": 0,
        "files": files,
        "returncode": result.returncode,
        "seconds": round(time.monotonic() - start, 3),
        "restart": a.retry,
        "preheld": a.rate != 1 and not a.late_fast,
        "same_exe": file_hash(g / "Illusion.exe") == files["Illusion.exe"],
        "same_replay": file_hash(g / "replay/trial.rpy") == files["replay/trial.rpy"],
    }
    dump(run / "result.json", meta)
    return Trace(run)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ("original", "build", "out"):
        cli.add_argument("--" + name, type=Path, required=True)
    selection = cli.add_mutually_exclusive_group()
    selection.add_argument("--replay", choices=tuple(IN_BOX) + tuple(OTHER))
    selection.add_argument("--replay-file", type=Path, help="本机 ISD 1.30 正篇或 Extra 的原始 .rpy")
    cli.add_argument("--rate", type=int, choices=(1, 4, 20), default=20)
    cli.add_argument("--points", type=int, choices=(0, 1))
    cli.add_argument(
        "--retry", action="store_true", help="开局按一次 Backspace，再从新第 1 帧比较"
    )
    cli.add_argument(
        "--late-fast", action="store_true", help="先按原速开局，随后再按住 Ctrl"
    )
    cli.add_argument("--fixtures", type=Path, help="可选的额外录像目录")
    cli.add_argument(
        "--test-save", type=Path, help="可选的双机体测试存档，仅读取并复制到临时沙箱"
    )
    cli.add_argument("--xvfb-bin", type=Path)
    a = cli.parse_args()
    if a.replay_file is not None and a.fixtures:
        cli.error("--replay-file 和 --fixtures 不能同时使用")
    if a.replay is None:
        a.replay = "external" if a.replay_file is not None else "author"
    if a.late_fast and a.rate == 1:
        cli.error("--late-fast 仅用于快进")
    if a.points is None:
        a.points = int(a.replay != "author")
    out = fresh(a.out)
    print("本项会在独立静音沙箱内运行已核验的原版和原始复编成品。", flush=True)
    with TemporaryDirectory() as work:
        tmp = Path(work)
        assets, original, compiled = prepare(a, tmp)
        if a.test_save:
            seed = a.test_save.read_bytes()
            require(
                digest(seed)
                == "d165a245672985eb75e0c97ee5265578f19cc2dfd6b3d105b3aa1807a7e75cd3",
                "请使用对应的测试存档，或省略此选项让游戏新建",
            )
        else:
            seed = execute(a, tmp, out, "seed", assets, compiled)
        require(len(seed) == 5338, "存档长度有误")
        assets["IllusionScore.stg"] = seed
        # Run one Wine prefix at a time. Both processes receive the same initial files.
        left = execute(a, tmp, out, "retail", assets, original)
        right = execute(a, tmp, out, "rebuilt", assets, compiled)
        report = compare(left, right)
    dump(out / "report.json", report)
    print(
        json.dumps(
            {
                k: report[k]
                for k in (
                    "compared",
                    "same_core_and_geometry",
                    "passed",
                    "object_record_differences",
                    "changed_offsets",
                )
            },
            indent=2,
        )
    )
    if not report["passed"]:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
