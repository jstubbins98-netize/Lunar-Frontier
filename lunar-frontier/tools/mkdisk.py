#!/usr/bin/env python3
"""Build a self-booting 140K Apple II disk image (.dsk, DOS 3.3 sector order).

usage: mkdisk.py boot.bin program.bin out.dsk

The boot sector goes to track 0 / physical sector 0.  The program image
follows in the order the loader reads it: physical sectors
0,2,4..14,1,3..15 on each track, starting at index 1 on track 0.
"""
import sys

TRACKS = 35
SECTORS = 16
ORDER = [0, 2, 4, 6, 8, 10, 12, 14, 1, 3, 5, 7, 9, 11, 13, 15]
# physical sector -> logical (file) sector for DOS-ordered .dsk images
PHYS2LOG = [0, 7, 14, 6, 13, 5, 12, 4, 11, 3, 10, 2, 9, 1, 8, 15]

NSECT_OFS = 0xFD  # boot.s: nsect at $08FD


def main() -> None:
    boot_path, prog_path, out_path = sys.argv[1:4]
    boot = bytearray(open(boot_path, "rb").read())
    prog = open(prog_path, "rb").read()
    if len(boot) != 256:
        sys.exit(f"boot sector must be 256 bytes, got {len(boot)}")

    nsect = (len(prog) + 255) // 256
    if nsect > 0xBF00 // 256 - 0x0C or nsect > 255:
        sys.exit(f"program too large: {nsect} sectors")
    boot[NSECT_OFS] = nsect

    disk = bytearray(TRACKS * SECTORS * 256)

    def put(track: int, phys: int, data: bytes) -> None:
        off = (track * SECTORS + PHYS2LOG[phys]) * 256
        disk[off:off + len(data)] = data

    put(0, 0, boot)
    track, idx = 0, 1
    for s in range(nsect):
        put(track, ORDER[idx], prog[s * 256:(s + 1) * 256])
        idx += 1
        if idx == SECTORS:
            idx = 0
            track += 1
    open(out_path, "wb").write(disk)
    print(f"{out_path}: {len(prog)} bytes, {nsect} sectors, {track + 1} tracks")


if __name__ == "__main__":
    main()
