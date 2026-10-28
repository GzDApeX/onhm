"""Rebuild server/data/catalog/quests.json from the client's tables.bin (game_data.build_quest_data).

  python3 scripts/build_quests.py            # assets as for scripts/table.py
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'scripts'), str(ROOT / 'server')]
import table  # noqa: E402
from ocserver import game_data  # noqa: E402

import json  # noqa: E402

out = ROOT / 'server' / 'data' / 'catalog' / 'quests.json'
tables = out.with_name('server_tables.json')

# npcs.json: gossip chat menus and scripts (names from the APK's scripts table when present).
from ocserver.assets import parse_ftable, read_gbmp_zip_entry  # noqa: E402
apk = ROOT.parent / 'apk-2.5.1' / 'assets' / 'ocdata' / 'tables.bin'
scripts = ({r['id']: r['1'].rsplit('.graphml', 1)[0] for r in parse_ftable(read_gbmp_zip_entry(apk, 'tables/scripts.tbl'))[1]}
           if apk.exists() else {})
spots = json.loads((out.with_name('travel.json')).read_text())['spots']
npcs = game_data.build_npc_data(str(table.assets().parent), scripts, spots)
game_data.write_json(out.with_name('npcs.json'), npcs)
kinds = {}
for s in npcs['gossip_scripts'].values():
    kind = 'teleport' if 'teleport' in s else s.get('kind', 'unknown')
    kinds[kind] = kinds.get(kind, 0) + 1
print(f"{len(npcs['chat_menus'])} chat menus, gossip scripts {kinds} -> {out.with_name('npcs.json')}")

data = game_data.build_quest_data(str(table.assets().parent), json.loads(tables.read_text()) if tables.exists() else None,
                                  npcs['gossip_scripts'], json.loads(out.with_name('gameplay.json').read_text())['creatures'])
game_data.write_json(out, data)
print(f"{len(data['quests'])} quests, {len(data['objects'])} quest objects, {len(data['spawns'])} quest spawns -> {out}")
