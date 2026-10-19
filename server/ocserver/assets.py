"""Read-only GBMP/FTABLE extraction; [C] string refs are absolute u32 + u16 length.

Name ID column 3 is [C] Item::LoadFromItemProto @0x10011c4d8.
Numeric widths: u/k/i/f=4 bytes, c=1, h=2; s=6.
Other numeric columns retain numeric labels.
"""
import argparse
import json
import logging
from pathlib import Path
import re
import struct
import zipfile
import zlib

log = logging.getLogger(__name__)
ICON_NAME = re.compile(r'[A-Za-z0-9_-]+\.png\Z')


def read_gbmp_zip_entry(path, name):
    with zipfile.ZipFile(path) as archive, open(path, 'rb') as source:
        info = archive.getinfo(name)
        source.seek(info.header_offset)
        header = source.read(30)
        if len(header) != 30 or header[:4] not in (b'GBMP', b'PK\x03\x04'):
            raise ValueError('invalid archive header')
        n, e = struct.unpack_from('<HH', header, 26)
        source.seek(info.header_offset + 30 + n + e)
        data = source.read(info.compress_size)
        if info.compress_type == 8:
            data = zlib.decompress(data, -15)
        elif info.compress_type != 0:
            raise ValueError('unsupported compression')
        if len(data) != info.file_size or zlib.crc32(data) != info.CRC:
            raise ValueError('archive size/CRC mismatch')
        return data


def parse_ftable(blob):
    if len(blob) < 40 or blob[:6] != b'FTABLE':
        raise ValueError('invalid FTABLE')
    count, cols, ids, ta, data, stride, pool = struct.unpack_from('<7I', blob, 12)
    types = blob[ta:ta + cols].decode('ascii')
    if len(types) != cols or any(t not in 'ufksich' for t in types):
        raise ValueError('unsupported types')
    # Empty tables (the APK's way_tracks, map_hook_script) are written with stride 0.
    if count and sum({'s': 6, 'c': 1, 'h': 2}.get(t, 4) for t in types) != stride:
        raise ValueError('stride mismatch')
    if ids + count * 4 > len(blob) or data + count * stride > len(blob) or pool > len(blob):
        raise ValueError('truncated table')
    rows = []
    for i in range(count):
        row = {'id': struct.unpack_from('<I', blob, ids + i * 4)[0]}
        pos = data + i * stride
        for col, kind in enumerate(types):
            if kind == 's':
                offset, length = struct.unpack_from('<IH', blob, pos)
                if offset < pool or offset + length > len(blob):
                    raise ValueError('invalid string reference')
                value = blob[offset:offset + length].rstrip(b'\0').decode('utf-8')
                pos += 6
            else:
                fmt = {'f': '<f', 'i': '<i', 'c': '<B', 'h': '<H'}.get(kind, '<I')
                value = struct.unpack_from(fmt, blob, pos)[0]
                pos += struct.calcsize(fmt)
            row[str(col)] = value
        rows.append(row)
    return types, rows


def build_item_catalog(assets_dir):
    root = Path(assets_dir)
    def table(name):
        return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    names = {r['id']: r['1'] for r in table('String_Item_en')}
    displays = {r['id']: r for r in table('itemdisplayinfo')}
    with zipfile.ZipFile(root / 'icons.bin') as archive:
        icons = set(archive.namelist())
    catalog = []
    for row in table('items'):
        icon = next((v for v in displays.get(row['id'], {}).values()
                     if isinstance(v, str) and ICON_NAME.fullmatch(v)
                     and 'ui/icons/item/' + v in icons), None)
        catalog.append(dict(id=row['id'], name=names.get(row['3'], ''), icon=icon,
                            raw={k: v for k, v in row.items() if k != 'id'}))
    log.info('%d items; %d missing names; %d missing icons', len(catalog),
             sum(not r['name'] for r in catalog), sum(not r['icon'] for r in catalog))
    return catalog


def build_character_options(assets_dir):
    """[C data] Race names join character_race col5 -> String_Character_en.
    Class IDs and native names match _GetAllowableClassString @0x100342d80.
    """
    from .catalog import CLASSES
    root = Path(assets_dir)
    def table(name):
        return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    names = {r['id']: r['1'] for r in table('String_Character_en')}
    return dict(races=[dict(id=r['id'], name=names.get(r['5'], str(r['id'])))
                       for r in table('character_race')],
                classes=[dict(id=r['id'], name=CLASSES.get(r['id'], str(r['id'])))
                         for r in table('character_class')])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', required=True)
    parser.add_argument('--out', required=True)
    args = parser.parse_args()
    logging.basicConfig(level=logging.INFO)
    catalog = build_item_catalog(args.assets)
    out = Path(args.out)
    (out / 'icons').mkdir(parents=True, exist_ok=True)
    for name in sorted({r['icon'] for r in catalog if r['icon']}):
        (out / 'icons' / name).write_bytes(read_gbmp_zip_entry(
            Path(args.assets) / 'icons.bin', 'ui/icons/item/' + name))
    temporary = out / 'items.json.tmp'
    temporary.write_text(json.dumps(catalog, ensure_ascii=False, allow_nan=False))
    temporary.replace(out / 'items.json')
    (out / 'character_options.json').write_text(json.dumps(build_character_options(args.assets)))


if __name__ == '__main__':
    main()
