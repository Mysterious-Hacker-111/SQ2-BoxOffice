#!/usr/bin/env python3
"""Rebuild the ELF header hidden by the MP4 header in the challenge file."""

import argparse
import os
import struct
from pathlib import Path


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("video", nargs="?", default="ctfchallennge.mp4")
    parser.add_argument("output", nargs="?", default="yeti_recovered")
    args = parser.parse_args()

    video = Path(args.video)
    output = Path(args.output)
    data = video.read_bytes()
    phoff = len(data) - 7144
    if phoff < 64 or len(data) < 7208:
        raise SystemExit("file is too small for the embedded game")

    phdr = struct.unpack_from("<IIQQQQQQ", data, phoff)
    p_type, p_flags, p_offset, p_vaddr, _p_paddr, p_filesz, p_memsz, p_align = phdr
    if (p_type, p_flags, p_offset, p_vaddr, p_filesz, p_memsz, p_align) != (
        1, 5, 0, 0x400000, len(data), len(data), 0x1000
    ):
        raise SystemExit("embedded ELF program header did not match")

    entry = 0x400000 + phoff + 56
    if data[entry - 0x400000:entry - 0x400000 + 3] != b"\x48\x31\xed":
        raise SystemExit("embedded game entry point did not match")

    ident = b"\x7fELF\x02\x01\x01" + b"\0" * 9
    header = struct.pack(
        "<16sHHIQQQIHHHHHH",
        ident, 2, 62, 1, entry, phoff, 0, 0, 64, 56, 1, 0, 0, 0
    )
    output.write_bytes(header + data[64:])
    os.chmod(output, 0o755)
    print("recovered game:", output)


if __name__ == "__main__":
    main()
