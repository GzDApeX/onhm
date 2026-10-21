"""Add an LC_LOAD_DYLIB command to a thin arm64 Mach-O executable (e.g. ONHMClient).

The new command goes right after the last existing LC_LOAD_DYLIB, so the existing dylib ordinals
(used by the chained fixups) keep their numbers and the new library gets the next one. The commands
after it move down by its size inside the header padding; their contents are file offsets, not
header-relative, so nothing else changes. The padding (end of the commands up to the first section's
file offset) must have room, or the tool stops. The code signature is invalid afterwards: re-sign.

Usage: python3 -I re/tools/insert_load_dylib.py <executable> @executable_path/Frameworks/X.dylib
Running it again with the same path does nothing.
"""
import struct
import sys

MH_MAGIC_64 = 0xFEEDFACF
LC_SEGMENT_64 = 0x19
LC_LOAD_DYLIB = 0xC
LOAD_KINDS = {0xC, 0x80000018, 0x1F, 0x23}  # LOAD, LOAD_WEAK, REEXPORT, LOAD_UPWARD


def main():
    path, dylib = sys.argv[1], sys.argv[2]
    data = bytearray(open(path, "rb").read())
    magic, _cpu, _sub, _ftype, ncmds, sizeofcmds, _flags, _res = struct.unpack_from("<8I", data, 0)
    if magic != MH_MAGIC_64:
        sys.exit("not a thin 64-bit Mach-O")
    header = 32
    first_data = len(data)
    last_load_end = None
    off = header
    for _ in range(ncmds):
        cmd, size = struct.unpack_from("<2I", data, off)
        if cmd in LOAD_KINDS:
            name_off = struct.unpack_from("<I", data, off + 8)[0]
            name = bytes(data[off + name_off:off + size]).split(b"\0")[0].decode()
            if name == dylib:
                print(f"{path}: already loads {dylib}")
                return
            last_load_end = off + size
        if cmd == LC_SEGMENT_64:
            nsects = struct.unpack_from("<I", data, off + 64)[0]
            for i in range(nsects):
                s = off + 72 + 80 * i
                sect_off = struct.unpack_from("<I", data, s + 48)[0]
                sect_size = struct.unpack_from("<Q", data, s + 40)[0]
                flags = struct.unpack_from("<I", data, s + 64)[0]
                if sect_off and sect_size and (flags & 0xFF) not in (0x1, 0xC, 0x12):  # not zerofill
                    first_data = min(first_data, sect_off)
        off += size
    if off != header + sizeofcmds:
        sys.exit("load commands don't add up to sizeofcmds")
    if last_load_end is None:
        sys.exit("no LC_LOAD_DYLIB to insert after")

    name = dylib.encode() + b"\0"
    cmdsize = (24 + len(name) + 7) & ~7
    cmd = struct.pack("<6I", LC_LOAD_DYLIB, cmdsize, 24, 2, 0x10000, 0x10000)
    cmd += name + b"\0" * (cmdsize - 24 - len(name))
    end = header + sizeofcmds
    room = first_data - end
    if room < cmdsize:
        sys.exit(f"only {room} bytes of header padding, need {cmdsize}")
    if any(data[end:end + cmdsize]):
        sys.exit("header padding is not zero")

    data[last_load_end:end + cmdsize] = cmd + data[last_load_end:end]
    struct.pack_into("<2I", data, 16, ncmds + 1, sizeofcmds + cmdsize)
    open(path, "wb").write(data)
    print(f"{path}: added LC_LOAD_DYLIB {dylib} ({cmdsize} bytes, {room - cmdsize} bytes padding left)")


if __name__ == "__main__":
    main()
