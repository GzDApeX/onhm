#!/usr/bin/env python3
"""Extract the client's per-world Detour navmeshes into server/data/navmesh (see
server/ocserver/navmesh.py for the format and navmesh_build.py for the source layout).

  python3 -I scripts/extract_navmesh.py                 every map_info world that has creature spawns
  python3 -I scripts/extract_navmesh.py land1 city      just these worlds
  python3 -I scripts/extract_navmesh.py --all           every world with navmesh tiles

Assets: $ONHM_ASSETS, else build/ipa/.../ONHMAssets, else the PlayCover app. Rewrites
server/data/navmesh/<world>.onav and maps.json (map_info id -> world). Takes a few minutes.
"""
import argparse
import json
import os
from pathlib import Path
import sys
import zipfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'server'))
from ocserver.assets import parse_ftable, read_gbmp_zip_entry  # noqa: E402
from ocserver import navmesh_build  # noqa: E402

CANDIDATES = [ROOT / 'build/ipa/Payload/ONHMClient.app/ONHMAssets',
              ROOT.parent / 'playcover-apps/org.onhm.client.publicb.mobile.app/ONHMAssets']
OUT = ROOT / 'server/data/navmesh'


def assets():
    for path in ([Path(os.environ['ONHM_ASSETS'])] if 'ONHM_ASSETS' in os.environ else []) + CANDIDATES:
        if (path / 'tables.bin').exists():
            return path
    sys.exit('tables.bin not found; set ONHM_ASSETS')


def table(root, name):
    return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', f'tables/{name}.tbl'))[1]


def world_tiles(root, world):
    path = root / 'world_split' / world / 'effective_pc_base.bin'
    if not path.exists():
        return []
    prefix = f'world/{world}/navmesh/'
    with zipfile.ZipFile(path) as z:
        return [navmesh_build.parse_tile(z.read(n)) for n in z.namelist()
                if n.startswith(prefix) and n.endswith('.nav')]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('worlds', nargs='*')
    ap.add_argument('--all', action='store_true')
    a = ap.parse_args()
    root = assets()
    # [C data] map_info col 13 = 'world/<name>.wld'; creature_spawns col 2 = map id.
    worlds = {}
    for r in table(root, 'map_info'):
        name = (r.get('13') or '').removeprefix('world/').removesuffix('.wld')
        if name:
            worlds[r['id']] = name
    spawn_maps = {r['2'] for r in table(root, 'creature_spawns')}
    wanted = a.worlds or sorted({w for m, w in worlds.items() if a.all or m in spawn_maps})
    OUT.mkdir(parents=True, exist_ok=True)
    for world in wanted:
        tiles = world_tiles(root, world)
        if not tiles:
            print(f'{world}: no navmesh tiles')
            continue
        blob = navmesh_build.build(tiles)
        packed = navmesh_build.compress(blob)
        (OUT / f'{world}.onav').write_bytes(packed)
        print(f'{world}: {len(tiles)} tiles, {sum(len(t["polys"]) for t in tiles)} polygons, '
              f'{len(packed) / 1e6:.2f} MB', flush=True)
    present = {p.stem for p in OUT.glob('*.onav')}
    index = {str(m): w for m, w in sorted(worlds.items()) if w in present}
    (OUT / 'maps.json').write_text(json.dumps(index, indent=1) + '\n')
    print(f'maps.json: {len(index)} maps')


if __name__ == '__main__':
    main()
