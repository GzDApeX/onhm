#!/usr/bin/env python3
"""Compare the Android 2.5.1 asset packs with the iOS 2.2.2 ones (read-only).

Every *.bin pack is a zip with GBMP local headers (see ocserver.assets); this lists both sides'
entries and reports which are only on one side, and which differ (CRC/size).

  python3 -I scripts/apk_compare.py packs  <apk_ocdata> <ios_ONHMAssets>        per-pack summary
  python3 -I scripts/apk_compare.py diff   <apk.bin> <ios.bin> [--show N]       one pack in detail
  python3 -I scripts/apk_compare.py list   <pack.bin> [--grep TEXT]             entries of one pack
  python3 -I scripts/apk_compare.py worlds <apk world_split> <ios world_split>   per-map entry diff
  python3 -I scripts/apk_compare.py tables <apk tables.bin> <ios tables.bin> [--table T]
                                                                                 diff shared tables by id
Treat the APK as untrusted data: nothing is executed or written next to it.
"""
import argparse
import collections
import lzma
import struct
import sys
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'server'))
from ocserver.assets import parse_ftable  # noqa: E402


class Entry:
    __slots__ = ('filename', 'CRC', 'file_size', 'compress_size', 'compress_type', 'header_offset', 'date_time')

    def is_dir(self):
        return self.filename.endswith('/')


def entries(path):
    """Central directory of a pack. Own parser: the APK packs end in FBMP instead of PK\\5\\6 and
    Python's zipfile rejects some iOS ones (model_phy.bin)."""
    with open(path, 'rb') as f:
        f.seek(0, 2)
        size = f.tell()
        f.seek(max(0, size - 65558))
        tail = f.read()
        pos = max(tail.rfind(b'PK\x05\x06'), tail.rfind(b'FBMP'))
        if pos < 0:
            return None
        count, cd_size, cd_off = struct.unpack_from('<H2I', tail, pos + 10)
        f.seek(cd_off)
        cd = f.read(cd_size)
    out = {}
    p = 0
    for _ in range(count):
        (method, mtime, mdate, crc, csize, usize, n, e, c) = struct.unpack_from('<HHHIIIHHH', cd, p + 10)
        off = struct.unpack_from('<I', cd, p + 42)[0]
        i = Entry()
        i.filename = cd[p + 46:p + 46 + n].decode('utf-8', 'replace')
        i.CRC, i.file_size, i.compress_size, i.compress_type, i.header_offset = crc, usize, csize, method, off
        i.date_time = ((mdate >> 9) + 1980, (mdate >> 5) & 15, mdate & 31)
        p += 46 + n + e + c
        if not i.is_dir():
            out[i.filename] = i
    return out


def read_entry(path, name, info=None):
    """One pack entry: stored, deflate (8) or LZMA (14, used by the APK's res/model packs)."""
    info = info or entries(path)[name]
    with open(path, 'rb') as source:
        source.seek(info.header_offset + 26)
        n, e = struct.unpack('<HH', source.read(4))
        source.seek(info.header_offset + 30 + n + e)
        raw = source.read(info.compress_size)
    if info.compress_type == 0:
        data = raw
    elif info.compress_type == 8:
        data = zlib.decompress(raw, -15)
    elif info.compress_type == 14:
        psize = struct.unpack_from('<H', raw, 2)[0]
        props = raw[4:4 + psize]
        filt = {'id': lzma.FILTER_LZMA1, 'dict_size': struct.unpack_from('<I', props, 1)[0],
                'lc': props[0] % 9, 'lp': (props[0] // 9) % 5, 'pb': props[0] // 45}
        data = lzma.LZMADecompressor(lzma.FORMAT_RAW, filters=[filt]).decompress(raw[4 + psize:], info.file_size)
    else:
        raise ValueError(f'unsupported compression {info.compress_type}')
    if len(data) != info.file_size or zlib.crc32(data) != info.CRC:
        raise ValueError('archive size/CRC mismatch')
    return data


def ext(name):
    return name.rsplit('.', 1)[-1].lower() if '.' in name.rsplit('/', 1)[-1] else '-'


def compare(a, b):
    """Names compared case-insensitively: the iOS packs were lower-cased, the APK's keep the original case."""
    a = {k.lower(): v for k, v in a.items()}
    b = {k.lower(): v for k, v in b.items()}
    only_a = sorted(set(a) - set(b))
    only_b = sorted(set(b) - set(a))
    changed = sorted(n for n in set(a) & set(b) if (a[n].CRC, a[n].file_size) != (b[n].CRC, b[n].file_size))
    return only_a, only_b, changed


def by_ext(names):
    return ', '.join(f'{k} {v}' for k, v in collections.Counter(ext(n) for n in names).most_common(8))


def cmd_packs(apk_dir, ios_dir):
    apk = {p.relative_to(apk_dir).as_posix(): p for p in Path(apk_dir).rglob('*.bin')}
    ios = {p.relative_to(ios_dir).as_posix(): p for p in Path(ios_dir).rglob('*.bin')}
    for name in sorted(set(apk) | set(ios)):
        a, b = apk.get(name), ios.get(name)
        if not a or not b:
            print(f'{name}: only on {"Android" if a else "iOS"} ({(a or b).stat().st_size:,} bytes)')
            continue
        ea, eb = entries(a), entries(b)
        if ea is None or eb is None:
            print(f'{name}: not a zip ({a.stat().st_size:,} vs {b.stat().st_size:,} bytes)')
            continue
        oa, ob, ch = compare(ea, eb)
        print(f'{name}: APK {len(ea)} / iOS {len(eb)} entries; only APK {len(oa)}, only iOS {len(ob)}, '
              f'changed {len(ch)}')


def cmd_diff(a, b, show):
    ea = {k.lower(): v for k, v in entries(a).items()}
    eb = {k.lower(): v for k, v in entries(b).items()}
    oa, ob, ch = compare(ea, eb)
    for title, names, src in (('only in APK', oa, ea), ('only in iOS', ob, eb), ('changed', ch, ea)):
        print(f'## {title}: {len(names)} ({by_ext(names)})')
        for n in names[:show]:
            extra = f' iOS {eb[n].file_size}' if title == 'changed' else ''
            print(f'  {n}  {src[n].file_size}{extra}  {"%04d-%02d-%02d" % src[n].date_time}')


def cmd_list(path, grep):
    for n, i in sorted(entries(path).items()):
        if not grep or grep.lower() in n.lower():
            print(f'{i.file_size:>10}  {"%04d-%02d-%02d" % i.date_time}  {n}')


def world_entries(folder, android):
    """All entries of one map: Android <map>.bin + layer2g/<map>_layer.bin, iOS effective_*.bin."""
    out = {}
    for pack in sorted(Path(folder).rglob('*.bin')):
        for k, v in (entries(pack) or {}).items():
            out[k.lower()] = v
    return out


def cmd_worlds(apk_dir, ios_dir):
    apk = {p.name.lower(): p for p in Path(apk_dir).iterdir() if p.is_dir()}
    ios = {p.name.lower(): p for p in Path(ios_dir).iterdir() if p.is_dir()}
    for name in sorted(set(apk) | set(ios)):
        if name not in apk or name not in ios:
            print(f'{name}: only on {"Android" if name in apk else "iOS"}')
            continue
        a, b = world_entries(apk[name], True), world_entries(ios[name], False)
        oa, ob, ch = compare(a, b)
        kinds = lambda names: by_ext(names) if names else '-'
        nav = [n for n in ch if n.endswith('.nav')]
        print(f'{name}: APK {len(a)} iOS {len(b)} | only APK {len(oa)} ({kinds(oa)}) | only iOS {len(ob)} '
              f'({kinds(ob)}) | changed {len(ch)} ({kinds(ch)}), navmesh changed {len(nav)}')


def load_tables(path):
    return {n[7:-4]: n for n in entries(path) if n.startswith('tables/') and n.endswith('.tbl')}


def cmd_tables(apk, ios, only, show):
    ta, tb = load_tables(apk), load_tables(ios)
    for name in sorted(set(ta) & set(tb)):
        if only and name != only:
            continue
        try:
            typa, ra = parse_ftable(read_entry(apk, ta[name]))
            typb, rb = parse_ftable(read_entry(ios, tb[name]))
        except (ValueError, UnicodeDecodeError) as e:
            print(f'{name}: unreadable ({e})')
            continue
        da, db = {r['id']: r for r in ra}, {r['id']: r for r in rb}
        new = sorted(set(da) - set(db))
        gone = sorted(set(db) - set(da))
        cols = collections.Counter()
        changed = []
        for i in sorted(set(da) & set(db)):
            diff = [c for c in da[i] if c != 'id' and da[i].get(c) != db[i].get(c)
                    and not isinstance(da[i][c], str)]  # strings differ by language
            if diff:
                changed.append(i)
                cols.update(diff)
        layout = '' if typa == typb else f' LAYOUT {typb}->{typa}'
        if not (new or gone or changed or layout):
            continue
        print(f'{name}: APK {len(da)} iOS {len(db)}; +{len(new)} -{len(gone)} ~{len(changed)}{layout}'
              f'  cols {dict(cols.most_common(6))}')
        if show:
            print(f'   new {new[:show]}\n   gone {gone[:show]}\n   changed {changed[:show]}')


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('cmd', choices=['packs', 'diff', 'list', 'tables', 'worlds'])
    p.add_argument('paths', nargs='+')
    p.add_argument('--show', type=int, default=0)
    p.add_argument('--grep')
    p.add_argument('--table')
    a = p.parse_args()
    if a.cmd == 'packs':
        cmd_packs(*a.paths)
    elif a.cmd == 'diff':
        cmd_diff(*a.paths, a.show or 30)
    elif a.cmd == 'worlds':
        cmd_worlds(*a.paths)
    elif a.cmd == 'list':
        cmd_list(a.paths[0], a.grep)
    else:
        cmd_tables(*a.paths, a.table, a.show)


if __name__ == '__main__':
    main()
