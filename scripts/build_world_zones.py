#!/usr/bin/env python3
"""Build server/data/catalog/world_zones.json: the open world's zones for roaming world bots
(server/ocserver/world_bots.py).

Sources, all from the client's own data [C data]:
  * tables/zones.tbl: the top-level zones (col 2 parent == -1) of every open-world map (col 3),
    their x/z box (col 4 x min, col 6 z min, col 8 x max, col 10 z max) and their name
    (String_Zones_en, same id: Tear Coast, ...).
  * gameplay.json spawns + creature templates: a zone's hostile wildlife (not NPCs, bosses
    (rank col 3 >= 3) or script templates) gives its level range (10th..90th percentile of the
    creature levels, col 4) and its hunting spots (spawn clusters of at least HUNT_MIN creatures,
    with their median level).
  * NPC spawns (npcs.is_npc) cluster into hubs (towns, camps): quest givers (quests.json
    starters, with the median level of their quests) and vendors (creature_proto col 55 != "0").
    Quest levels widen the zone's level range too.
Every point is kept only when it lies on the map's navmesh (data/navmesh), where the bots walk.

  python3 scripts/build_world_zones.py          (needs tables.bin: $ONHM_ASSETS, as table.py)
"""
import json
import statistics
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'server'))
sys.path.insert(0, str(ROOT / 'scripts'))
from ocserver import navmesh  # noqa: E402
from ocserver.assets import parse_ftable, read_gbmp_zip_entry  # noqa: E402
from ocserver.npcs import is_npc  # noqa: E402
from table import assets  # noqa: E402

CATALOG = ROOT / 'server' / 'data' / 'catalog'
OUT = CATALOG / 'world_zones.json'
# [C data] map_info col 2 == 1 (world maps) that have creature spawns and a navmesh; the
# character-selection scenes (2, 24, 35) and the GM SandBox (9) are left out.
OPEN_MAPS = (1, 4, 6, 7, 13, 20, 23, 30)
HUB_RADIUS = 45.0          # [I] NPCs this close together form one hub
HUB_MIN = 2
HUNT_CELL = 70.0           # [I] wildlife grid cell for hunting spots
HUNT_MIN = 3
SCRIPTED = ('judgment', 'summon_', 'crystal', 'test', 'trigger')


def table(path, name):
    return parse_ftable(read_gbmp_zip_entry(path, f'tables/{name}.tbl'))[1]


def cluster(points, radius):
    """Greedy clusters of (x, y, z, payload): each joins the first cluster whose centre is
    within `radius` (x/z)."""
    out = []
    for p in points:
        for c in out:
            cx, cz = c['sx'] / len(c['items']), c['sz'] / len(c['items'])
            if (p[0] - cx) ** 2 + (p[2] - cz) ** 2 <= radius ** 2:
                break
        else:
            c = {'sx': 0.0, 'sz': 0.0, 'items': []}
            out.append(c)
        c['sx'] += p[0]
        c['sz'] += p[2]
        c['items'].append(p)
    return out


def centre(items):
    """The member nearest to the cluster's mean: a real spawn point, so it is on the ground."""
    mx = sum(p[0] for p in items) / len(items)
    mz = sum(p[2] for p in items) / len(items)
    return min(items, key=lambda p: (p[0] - mx) ** 2 + (p[2] - mz) ** 2)[:3]


def on_mesh(nav, pos):
    if nav is None:
        return tuple(pos)
    hit = nav.find_poly(tuple(pos), reach=6.0, climb=15.0)
    return tuple(round(v, 2) for v in hit[1]) if hit else None


def main():
    tables = assets()
    zones = table(tables, 'zones')
    names = {r['id']: r.get('1', '') for r in table(tables, 'String_Zones_en')}
    data = json.loads((CATALOG / 'gameplay.json').read_text())
    npc_data = json.loads((CATALOG / 'npcs.json').read_text())
    quests = json.loads((CATALOG / 'quests.json').read_text())
    quest_level = {q['id']: q['level'] for q in quests['quests'].values()}
    starters = {int(k): v for k, v in quests['starters'].items()}
    quest_npcs = frozenset(npc_data.get('quest_npcs', ()))
    templates = {r['id']: r for r in data['creatures']}
    nav_index = json.loads((ROOT / 'server/data/navmesh/maps.json').read_text())

    tops = [z for z in zones if z.get('2') == -1 and z.get('3') in OPEN_MAPS and names.get(z['id'])
            and (z.get('8', 0) - z.get('4', 0)) > 0 and (z.get('10', 0) - z.get('6', 0)) > 0]

    def zone_of(map_id, x, z):
        inside = [t for t in tops if t['3'] == map_id and t.get('4', 0) <= x <= t.get('8', 0)
                  and t.get('6', 0) <= z <= t.get('10', 0)]
        # nested boxes: the smallest wins
        return min(inside, key=lambda t: (t['8'] - t['4']) * (t['10'] - t['6']))['id'] if inside else None

    wild, npcs = {}, {}
    for s in data['spawns']:
        t = templates.get(s['entry'])
        if t is None or s['map'] not in OPEN_MAPS:
            continue
        zid = zone_of(s['map'], s['x'], s['z'])
        if zid is None:
            continue
        raw = t.get('raw', {})
        pos = (s['x'], s['y'], s['z'])
        if is_npc(t, quest_npcs):
            given = [quest_level[q] for q in starters.get(t['id'], ()) if q in quest_level]
            vendor = str(raw.get('55', '0') or '0') not in ('0', '')
            if given or vendor:
                npcs.setdefault(zid, []).append((*pos, given, vendor))
            continue
        name = t['name'].lower()
        if int(raw.get('3', 0) or 0) >= 3 or any(w in name for w in SCRIPTED) or int(raw.get('7', 0) or 0) <= 1:
            continue
        level = int(raw.get('4', 1) or 1)
        wild.setdefault(zid, []).append((*pos, level))

    out = []
    for top in sorted(tops, key=lambda t: (t['3'], t['id'])):
        zid, map_id = top['id'], top['3']
        mobs = wild.get(zid, [])
        if len(mobs) < HUNT_MIN:
            continue
        nav = navmesh.NavMesh.load(ROOT / 'server/data/navmesh' / f"{nav_index[str(map_id)]}.onav") \
            if str(map_id) in nav_index else None
        levels = sorted(m[3] for m in mobs)
        qlevels = sorted(q for n in npcs.get(zid, ()) for q in n[3])
        lo = levels[len(levels) // 10]
        hi = levels[(len(levels) * 9) // 10]
        if qlevels:
            lo = min(lo, qlevels[len(qlevels) // 10])
            hi = max(hi, qlevels[(len(qlevels) * 9) // 10])
        lo, hi = max(1, min(lo, 70)), max(1, min(hi, 70))
        cells = {}
        for m in mobs:
            cells.setdefault((int(m[0] // HUNT_CELL), int(m[2] // HUNT_CELL)), []).append(m)
        hunts = []
        for items in cells.values():
            if len(items) < HUNT_MIN:
                continue
            p = on_mesh(nav, centre(items))
            if p is not None:
                hunts.append({'pos': p, 'level': int(statistics.median(i[3] for i in items)), 'count': len(items)})
        hubs = []
        for c in cluster(npcs.get(zid, []), HUB_RADIUS):
            items = c['items']
            if len(items) < HUB_MIN:
                continue
            p = on_mesh(nav, centre(items))
            if p is None:
                continue
            given = [q for i in items for q in i[3]]
            hubs.append({'pos': p, 'quests': len(given), 'vendor': any(i[4] for i in items),
                         'level': int(statistics.median(given)) if given else None})
        if not hunts:
            continue
        out.append({'id': zid, 'name': names[zid], 'map': map_id,
                    'box': [top.get('4', 0), top.get('6', 0), top['8'], top['10']],
                    'levels': [lo, hi], 'creatures': len(mobs),
                    'hubs': sorted(hubs, key=lambda h: -h['quests']), 'hunts': sorted(hunts, key=lambda h: h['level'])})
        print(f"map {map_id:3} zone {zid:4} {names[zid]:28} levels {lo:2}-{hi:2}  "
              f"{len(mobs):4} creatures  {len(hunts):3} hunts  {len(hubs):2} hubs")
    OUT.write_text(json.dumps({'zones': out}, indent=1) + '\n')
    print(f'{len(out)} zones -> {OUT.relative_to(ROOT)}')


if __name__ == '__main__':
    main()
