#!/usr/bin/env python3
"""Print rows of the client's data tables (tables.bin), non-zero columns only.

  python3 scripts/table.py items 5590 5371          rows by id
  python3 scripts/table.py spell_creation --where 43=5590   rows whose column 43 == 5590
  python3 scripts/table.py spell_new --where 3~boot          column 3 contains "boot" (any case)
  python3 scripts/table.py --list                   table names
  python3 scripts/table.py String_Item_en 3370      a string

Assets: $ONHM_ASSETS, else build/ipa/.../ONHMAssets, else the PlayCover app.
"""
import argparse
import os
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'server'))
from ocserver.assets import parse_ftable, read_gbmp_zip_entry  # noqa: E402

CANDIDATES = [ROOT / 'build/ipa/Payload/ONHMClient.app/ONHMAssets',
              ROOT.parent / 'playcover-apps/org.onhm.client.publicb.mobile.app/ONHMAssets']


def assets():
    for path in ([Path(os.environ['ONHM_ASSETS'])] if 'ONHM_ASSETS' in os.environ else []) + CANDIDATES:
        if (path / 'tables.bin').exists():
            return path / 'tables.bin'
    sys.exit('tables.bin not found; set ONHM_ASSETS')


def matches(row, cond):
    if '~' in cond:
        col, text = cond.split('~', 1)
        return text.lower() in str(row.get(col, '')).lower()
    col, value = cond.split('=', 1)
    return str(row.get(col)) == value


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('table', nargs='?')
    p.add_argument('ids', nargs='*', type=int)
    p.add_argument('--where', action='append', default=[], help='COL=VALUE or COL~TEXT (repeatable, all must match)')
    p.add_argument('--limit', type=int, default=20)
    p.add_argument('--list', action='store_true')
    a = p.parse_args()
    path = assets()
    if a.list or not a.table:
        names = [n[7:-4] for n in zipfile.ZipFile(path).namelist() if n.startswith('tables/')]
        print(' '.join(n for n in names if not n.startswith('String_') or n.endswith('_en')))
        return
    types, rows = parse_ftable(read_gbmp_zip_entry(path, f'tables/{a.table}.tbl'))
    if a.ids:
        wanted = set(a.ids)
        rows = [r for r in rows if r['id'] in wanted]
    rows = [r for r in rows if all(matches(r, c) for c in a.where)]
    print(f'# {a.table}: {len(types)} columns ({types}); {len(rows)} matching rows')
    for r in rows[:a.limit]:
        print(r['id'], {k: v for k, v in r.items() if k not in ('id', '0') and v not in (0, '', 0.0)})
    if len(rows) > a.limit:
        print(f'... {len(rows) - a.limit} more (--limit)')


if __name__ == '__main__':
    main()
