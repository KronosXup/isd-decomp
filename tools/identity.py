"""Preserve native outputs. Set only the five build-identity fields in a new copy."""

import struct
import uuid

import pefile
from shared import require

STAMP = 0x54A95AEA
GUID = uuid.UUID("1cdc9fbb-f435-4fd8-a96b-111f6286e133")
AGE = 514


def uint(value):
    return struct.pack("<I", value)


def positions(pe):
    (debug,) = pe.DIRECTORY_ENTRY_DEBUG
    rsds = debug.struct.PointerToRawData
    require(
        debug.struct.Type == 2
        and debug.struct.SizeOfData == 86
        and pe.get_offset_from_rva(debug.struct.AddressOfRawData) == rsds,
        "invalid CodeView directory",
    )
    return (
        ("COFF.TimeDateStamp", pe.FILE_HEADER.get_file_offset() + 4, 4),
        ("Debug.TimeDateStamp", debug.struct.get_file_offset() + 4, 4),
        ("CodeView.GUID", rsds + 4, 16),
        ("CodeView.Age", rsds + 20, 4),
        ("OptionalHeader.CheckSum", pe.OPTIONAL_HEADER.get_file_offset() + 64, 4),
    )


def restore(image):
    pe = pefile.PE(data=image)
    fields = positions(pe)
    out = bytearray(image)
    for (_, offset, size), data in zip(
        fields[:4], (uint(STAMP), uint(STAMP), GUID.bytes_le, uint(AGE)), strict=True
    ):
        out[offset : offset + size] = data
    check = pefile.PE(data=bytes(out), fast_load=True).generate_checksum()
    out[fields[-1][1] : fields[-1][1] + 4] = uint(check)
    return bytes(out)
