"""Remove android:appComponentFactory from a binary (AXML) AndroidManifest.xml.

The 2.5.1 APK names on.dev.shell.ShellAppFactory there. The shell decrypts the real dex with a
key bound to the original signing certificate, so it can't work once we re-sign; we ship the
decrypted dex as classes.dex instead (ondev_unpack.py) and drop the factory, so Android uses its
default AppComponentFactory.

The attribute's 20-byte record is cut from the <application> start-element chunk; the chunk
size, attribute count, the 1-based id/class/style attribute indexes and the file size are
fixed up. The string pool and resource map are left as they are (an unused string is harmless).
resources.arsc is not touched, so no resource rebuild is needed.

Usage: python3 -I patch_manifest.py <in AndroidManifest.xml> <out>
"""
import struct
import sys

RES_XML_START_ELEMENT = 0x0102
RES_STRING_POOL = 0x0001


def read_pool(data, off):
    _type, hsize, size, count, _styles, flags, strings_start, _ = struct.unpack_from("<HHIIIIII", data, off)
    utf8 = bool(flags & 0x100)
    offs = struct.unpack_from(f"<{count}I", data, off + hsize)
    base = off + strings_start
    out = []
    for o in offs:
        p = base + o
        if utf8:
            n = data[p]; p += 2 if n & 0x80 else 1           # utf-16 length
            n = data[p]; m = n
            if n & 0x80:
                m = ((n & 0x7F) << 8) | data[p + 1]; p += 2
            else:
                p += 1
            out.append(data[p:p + m].decode("utf-8", "replace"))
        else:
            n = struct.unpack_from("<H", data, p)[0]; p += 2
            if n & 0x8000:
                n = ((n & 0x7FFF) << 16) | struct.unpack_from("<H", data, p)[0]; p += 2
            out.append(data[p:p + 2 * n].decode("utf-16le", "replace"))
    return out, size


def element_attributes(data: bytes, element: str) -> list[str]:
    """Attribute names of every <element> start tag."""
    pos, strings, names = 8, None, []
    while pos < len(data):
        ctype, hsize, csize = struct.unpack_from("<HHI", data, pos)
        if ctype == RES_STRING_POOL:
            strings, _ = read_pool(data, pos)
        elif ctype == RES_XML_START_ELEMENT:
            ext = pos + hsize
            _ns, name, astart, asize, acount = struct.unpack_from("<iiHHH", data, ext)
            if strings[name] == element:
                names += [strings[struct.unpack_from("<i", data, ext + astart + i * asize + 4)[0]]
                          for i in range(acount)]
        pos += csize
    return names


def remove_attribute(data: bytes, element: str, attr: str) -> bytes:
    buf = bytearray(data)
    pos = 8
    strings = None
    while pos < len(buf):
        ctype, hsize, csize = struct.unpack_from("<HHI", buf, pos)
        if ctype == RES_STRING_POOL:
            strings, _ = read_pool(bytes(buf), pos)
        elif ctype == RES_XML_START_ELEMENT:
            ext = pos + hsize   # ResXMLTree_attrExt
            _ns, name, astart, asize, acount, id_i, cls_i, sty_i = struct.unpack_from("<iiHHHHHH", buf, ext)
            if strings[name] == element:
                for i in range(acount):
                    a = ext + astart + i * asize
                    if strings[struct.unpack_from("<i", buf, a + 4)[0]] == attr:
                        del buf[a:a + asize]
                        struct.pack_into("<I", buf, pos + 4, csize - asize)
                        fix = [x - 1 if x > i + 1 else (0 if x == i + 1 else x) for x in (id_i, cls_i, sty_i)]
                        struct.pack_into("<HHHH", buf, ext + 12, acount - 1, *fix)
                        struct.pack_into("<I", buf, 4, len(buf))
                        return bytes(buf)
        pos += csize
    raise SystemExit(f"{element}@{attr} not found")


if __name__ == "__main__":
    src = open(sys.argv[1], "rb").read()
    out = remove_attribute(src, "application", "appComponentFactory")
    open(sys.argv[2], "wb").write(out)
    print(f"manifest {len(src)} -> {len(out)} bytes")
