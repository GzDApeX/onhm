#!/usr/bin/env python3
"""List the names inside a gameswf UI file (IGM.swf, LGM.swf, store.swf) and diff two of them.

  python3 -I scripts/swf_names.py <pack UI.bin> <name in pack>                       one file
  python3 -I scripts/swf_names.py <UI.bin A> <name A> <UI.bin B> <name B>           A vs B
Names: exported symbols (ExportAssets), frame labels, instance names (PlaceObject2/3) and
texts of DefineEditText. Read-only.
"""
import struct
import sys
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from apk_compare import entries, read_entry  # noqa: E402


def cstr(b, p):
    e = b.index(b'\0', p)
    return b[p:e].decode('utf-8', 'replace'), e + 1


def tags(body, out, depth=0):
    p = 0
    while p + 2 <= len(body):
        code_len, = struct.unpack_from('<H', body, p)
        code, ln = code_len >> 6, code_len & 0x3f
        p += 2
        if ln == 0x3f:
            ln, = struct.unpack_from('<I', body, p)
            p += 4
        t = body[p:p + ln]
        p += ln
        if code == 0:
            break
        if code == 56:  # ExportAssets
            n, = struct.unpack_from('<H', t, 0)
            q = 2
            for _ in range(n):
                q += 2
                s, q = cstr(t, q)
                out.add(('export', s))
        elif code == 43:  # FrameLabel
            out.add(('label', cstr(t, 0)[0]))
        elif code == 39:  # DefineSprite: id, frames, nested tags
            tags(t[4:], out, depth + 1)
        elif code in (26, 70):  # PlaceObject2/3 with a name
            flags = t[0]
            q = 1
            if code == 70:
                flags3 = t[1]
                q = 2
            q += 2  # depth
            if code == 70 and (flags3 & 0x08 or (flags3 & 0x10 and flags & 0x02)):
                if flags3 & 0x08:
                    _, q = cstr(t, q)  # class name
            if flags & 0x02:
                q += 2
            if flags & 0x20 and (flags & 0x04 or flags & 0x08 or flags & 0x10):
                continue  # matrix/cxform/ratio before the name need bit parsing; skip
            if flags & 0x20 and not (flags & 0x04 or flags & 0x08 or flags & 0x10):
                try:
                    out.add(('instance', cstr(t, q)[0]))
                except ValueError:
                    pass
        elif code == 37:  # DefineEditText: variable name is the last string
            try:
                out.add(('edittext', t.rstrip(b'\0').rsplit(b'\0', 1)[-1].decode('utf-8', 'replace')))
            except Exception:
                pass


def names(pack, name):
    e = {k.lower(): v for k, v in entries(pack).items()}
    data = read_entry(pack, e[name.lower()].filename, e[name.lower()])
    sig = data[:3]
    body = zlib.decompress(data[8:]) if sig == b'CWS' else data[8:]
    nbits = body[0] >> 3
    rect = (5 + 4 * nbits + 7) // 8
    out = set()
    tags(body[rect + 4:], out)
    return out


def main():
    a = names(sys.argv[1], sys.argv[2])
    if len(sys.argv) < 5:
        for k, v in sorted(a):
            print(k, v)
        return
    b = names(sys.argv[3], sys.argv[4])
    print(f'A {len(a)} names, B {len(b)} names')
    for title, s in (('only in A', a - b), ('only in B', b - a)):
        print(f'## {title}: {len(s)}')
        for k, v in sorted(s):
            print(f'  {k:9} {v}')


if __name__ == '__main__':
    main()
