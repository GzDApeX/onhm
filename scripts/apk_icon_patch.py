#!/usr/bin/env python3
"""Build patched copies of the iOS icons.bin + tables.bin that restore icons blank on iOS.

131 itemdisplayinfo rows (col 5) and 26 spell_new rows (col 10) have an empty icon name on iOS,
while the APK 2.5.1 tables name an icon that only the APK's icons.bin has (VIP pets and cards,
Dragon Boat festival zongzi, summer certificates, O&C knowledge cards, festival gift bags, VIP
mounts, fashion). Vendors, quests and the APK loot tables hand these items out, so they show
blank icons in the client today.

  python3 -I scripts/apk_icon_patch.py <apk ocdata> <iOS ONHMAssets> <out dir>

Writes <out>/icons.bin, <out>/tables.bin and <out>/ONHMAssetManifest.json (the bundle's manifest
with those two entries' bytes/sha256 updated; the manifest sits next to ONHMAssets). Nothing in
the app bundle is touched. Icons are upscaled 50x50 -> 100x100 with macOS `sips` to match the
iOS icon size. Table strings are length-prefixed with no NUL; new names are appended after the
last string of the table and the empty refs repointed. The client lower-cases icon lookups, so
the PNGs are stored under lower-case names like every other iOS icon.
"""
import argparse
import hashlib
import json
import shutil
import struct
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'server'))
from apk_compare import entries, read_entry  # noqa: E402
from ocserver.assets import parse_ftable  # noqa: E402

TARGETS = (('itemdisplayinfo', 5), ('spell_new', 10))  # table, icon column


def table(pack, name):
    e = entries(pack)
    return read_entry(pack, f'tables/{name}.tbl', e[f'tables/{name}.tbl'])


def patch_table(blob, col, names):
    """names: row id -> icon name for rows whose icon is empty. Returns the new blob."""
    _, cols, ids, ta, data, stride, _ = struct.unpack_from('<7I', blob, 12)
    types = blob[ta:ta + cols].decode('ascii')
    assert types[col] == 's'
    pos = sum({'s': 6, 'c': 1, 'h': 2}.get(t, 4) for t in types[:col])
    out = bytearray(blob)
    for i in range(struct.unpack_from('<I', blob, 12)[0]):
        rid = struct.unpack_from('<I', blob, ids + i * 4)[0]
        if rid not in names:
            continue
        ref = data + i * stride + pos
        _, length = struct.unpack_from('<IH', blob, ref)
        assert length == 0, rid
        raw = names[rid].encode('utf-8')
        struct.pack_into('<IH', out, ref, len(out), len(raw))
        out += raw
    return bytes(out)


def rezip(src, dst, replace, add):
    """Copy zip src to dst in the same order, replacing/adding entries (name -> bytes)."""
    with zipfile.ZipFile(dst, 'w') as z:
        for info in sorted(entries(src).values(), key=lambda i: i.header_offset):
            data = replace.get(info.filename)
            if data is None:
                data = read_entry(src, info.filename, info)
            zi = zipfile.ZipInfo(info.filename, date_time=(1980, 1, 1, 0, 0, 0))
            zi.compress_type = zipfile.ZIP_DEFLATED if info.compress_type == 8 else zipfile.ZIP_STORED
            z.writestr(zi, data)
        for name, data in add.items():
            zi = zipfile.ZipInfo(name, date_time=(1980, 1, 1, 0, 0, 0))
            zi.compress_type = zipfile.ZIP_STORED
            z.writestr(zi, data)
    restamp(src, dst)


def restamp(src, dst):
    """The client's packs carry "GBMP" instead of "PK\\3\\4" on every local file header and the
    client refuses a pack without it ("资源准备失败", resource preparation failed, seen in
    testing_v0.4). zipfile writes PK, so copy the source's magic onto each local header."""
    with open(src, 'rb') as f:
        magic = f.read(4)
    if magic == b'PK\x03\x04':
        return
    with zipfile.ZipFile(dst) as z:
        offsets = [i.header_offset for i in z.infolist()]
    with open(dst, 'r+b') as f:
        for off in offsets:
            f.seek(off)
            assert f.read(4) == b'PK\x03\x04', off
            f.seek(off)
            f.write(magic)


def upscale(png, tmp):
    p = Path(tmp) / 'icon.png'
    p.write_bytes(png)
    subprocess.run(['sips', '-z', '100', '100', str(p)], check=True, capture_output=True)
    return p.read_bytes()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('apk_ocdata', type=Path)
    ap.add_argument('ios_assets', type=Path)
    ap.add_argument('out', type=Path)
    a = ap.parse_args()
    apk_tables, ios_tables = a.apk_ocdata / 'tables.bin', a.ios_assets / 'tables.bin'
    apk_icons, ios_icons = a.apk_ocdata / 'icons.bin', a.ios_assets / 'icons.bin'
    a.out.mkdir(parents=True, exist_ok=True)

    apk_icon = {k.lower().rsplit('/', 1)[1]: (k, v) for k, v in entries(apk_icons).items()}
    ios_icon = {k.lower().rsplit('/', 1)[1] for k in entries(ios_icons)}
    new_tables, needed = {}, {}
    for name, col in TARGETS:
        apk_rows = {r['id']: r for r in parse_ftable(table(apk_tables, name))[1]}
        blob = table(ios_tables, name)
        fix = {}
        for r in parse_ftable(blob)[1]:
            src = apk_rows.get(r['id'])
            icon = src and src[str(col)]
            if r[str(col)] == '' and icon and (icon.lower() in apk_icon or icon.lower() in ios_icon):
                fix[r['id']] = icon
                if icon.lower() not in ios_icon:
                    needed[icon.lower()] = apk_icon[icon.lower()]
        new_tables[f'tables/{name}.tbl'] = patch_table(blob, col, fix)
        print(f'{name}: {len(fix)} rows get an icon')

    add = {}
    with tempfile.TemporaryDirectory() as tmp:
        for low, (path, info) in sorted(needed.items()):
            add[path.lower()] = upscale(read_entry(apk_icons, path, info), tmp)
    print(f'icons added: {len(add)}')

    rezip(ios_tables, a.out / 'tables.bin', new_tables, {})
    rezip(ios_icons, a.out / 'icons.bin', {}, add)
    for name, blob in new_tables.items():  # round-trip check
        parse_ftable(read_entry(a.out / 'tables.bin', name, entries(a.out / 'tables.bin')[name]))

    manifest = a.ios_assets.parent / 'ONHMAssetManifest.json'
    if manifest.exists():
        m = json.loads(manifest.read_text())
        for f in m['files']:
            if f['path'] in ('icons.bin', 'tables.bin'):
                data = (a.out / f['path']).read_bytes()
                f['bytes'], f['sha256'] = len(data), hashlib.sha256(data).hexdigest()
        (a.out / 'ONHMAssetManifest.json').write_text(json.dumps(m, indent=2, sort_keys=True) + '\n')
    for f in ('icons.bin', 'tables.bin'):
        print(f, (a.ios_assets / f).stat().st_size, '->', (a.out / f).stat().st_size)


if __name__ == '__main__':
    if not shutil.which('sips'):
        sys.exit('needs macOS sips')
    main()
