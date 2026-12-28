"""Read an authenticated ISD 1.30 program as data, never execute or unpack it."""

import struct
from pathlib import Path
from zipfile import ZipFile

import pefile
from shared import TARGET_SHA256, TARGET_SIZE, digest, require
from solution import check_icon

ENTRY = "ISD_v130/Illusion.exe"


def reference(path):
    """Accept a direct image for comparison or a ZIP with one exact member."""
    path = Path(path)
    if path.suffix.lower() == ".zip":
        with ZipFile(path) as z:
            require(
                z.namelist().count(ENTRY) == 1 and z.getinfo(ENTRY).file_size == TARGET_SIZE,
                "需要 ISD_v130.zip 中唯一的 ISD_v130/Illusion.exe",
            )
            data = z.read(ENTRY)
    else:
        require(path.stat().st_size == TARGET_SIZE, "程序长度不符，目标版本为 1.30")
        data = path.read_bytes()
    require(len(data) == TARGET_SIZE and digest(data) == TARGET_SHA256, "参照程序版本或 SHA-256 不符")
    return data


def extract_icon(data):
    """Convert the single RT_GROUP_ICON entry to ICO. Only its RT_ICON pixels follow."""
    require(len(data) == TARGET_SIZE and digest(data) == TARGET_SHA256, "提取图标前必须验证 1.30 程序")
    pe = pefile.PE(data=data, fast_load=True)
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_RESOURCE"]])

    def resource(kind, ident):
        (parent,) = [v for v in pe.DIRECTORY_ENTRY_RESOURCE.entries if v.id == kind]
        (item,) = [v for v in parent.directory.entries if v.id == ident]
        (language,) = item.directory.entries
        require(language.id == 1033, "图标资源语言不符")
        record = language.data.struct
        raw = pe.get_data(record.OffsetToData, record.Size)
        require(len(raw) == record.Size, "图标数据不完整")
        return raw

    group = resource(14, 100)
    require(len(group) == 20 and struct.unpack_from("<HHH", group) == (0, 1, 1), "需要单幅图标组")
    size, image_id = struct.unpack_from("<IH", group, 14)
    pixels = resource(3, image_id)
    require(image_id == 1 and size == len(pixels) == 4264, "图标条目不符")
    # GRPICONDIRENTRY has a 16-bit resource ID instead of a 32-bit ICO file offset.
    directory = group[:-2]
    return check_icon(directory + struct.pack("<I", len(directory) + 4) + pixels)


def icon_from_zip(archive):
    require(Path(archive).suffix.lower() == ".zip", "请提供自备的 ISD_v130.zip")
    return extract_icon(reference(archive))
