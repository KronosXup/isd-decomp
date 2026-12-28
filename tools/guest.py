"""Export a private build kit and import the relevant native Windows records."""

from zipfile import ZIP_DEFLATED, ZipFile

from shared import ROOT, dump, file_hash, fresh, inventory, require
from solution import check_solution, expected, order_file
from winbuild import check_kit


def manifest(lines):
    rows = [line.split("  ", 1) for line in lines.decode("utf-8-sig").splitlines()]
    files = {name: value for value, name in rows}
    require(len(files) == len(rows), "清单出现同名文件")
    return files


def export_kit(run):
    kit = run / "kit"
    check_kit(kit)
    check_solution(run / "VS2008")
    dest = fresh(run / "windows")
    for name in ("build.ps1", "build.cmd", "Capture.cs", "sxs.config"):
        data = (ROOT / "windows" / name).read_text(encoding="utf-8").replace("\n", "\r\n")
        encoding = "utf-8-sig" if name.endswith(".ps1") else "utf-8"
        (dest / name).write_bytes(data.encode(encoding))
    sources = {"solution.zip": run / "ISD-1.30-VS2008.zip"}
    for part in ("vc9", "sdk"):
        for name in inventory(kit / part):
            sources[f"kit/{part}/{name}"] = kit / part / name
    rows = "".join(f"{file_hash(f)}  {name}\n" for name, f in sources.items())
    (run / "windows-inputs.sha256").write_text(rows, encoding="utf-8")
    with ZipFile(dest / "input.zip", "x", compression=ZIP_DEFLATED, compresslevel=5) as z:
        for name, path in sources.items():
            z.write(path, name)
        z.writestr("manifest.sha256", rows)
    print(f"已准备离线 Windows 构建目录 {dest}，仅供本机使用", flush=True)


def import_build(run, archive, dest):
    checks = manifest((run / "windows-inputs.sha256").read_bytes())
    check_kit(run / "kit")
    artifacts = [
        "link/Illusion.exe",
        "native/Illusion.exe",
        "native/Illusion.map",
        "native/Illusion.pdb",
        "intermediate/BuildLog.htm",
        "intermediate/Illusion.obj",
        "VCBuild.log",
        "order.txt",
        "windows.txt",
    ]
    artifacts += ["intermediate/" + p.stem + ".obj" for p in sorted((ROOT / "Illusion").glob("*.cpp"))]
    with ZipFile(archive) as z:
        names = {n.replace("\\", "/"): n for n in z.namelist()}
        require(len(names) == len(z.namelist()), "结果包存在重名项")
        require(manifest(z.read(names["inputs.sha256"])) == checks, "来宾使用了不同的构建输入")
        before = manifest(z.read(names["source.sha256"]))
        after = manifest(z.read(names["export.sha256"]))
        require(before == expected() == after, "Windows 构建输入有变化")
        require(z.read(names["order.txt"]) == order_file(), "Windows 排序表有变化")
        fresh(dest)
        for name in artifacts:
            target = dest / name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(z.read(names[name]))
    dump(dest / "source-before.json", before)
    dump(dest / "source-after.json", after)
    dump(
        dest / "host.json",
        {
            "host": "windows",
            "os": (dest / "windows.txt").read_text().strip(),
            "inputs": len(checks),
            "results_sha256": file_hash(archive),
        },
    )
