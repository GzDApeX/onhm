"""Content checker: can every quest be offered, done and turned in on this server, and do vendors,
portals, dungeon entrances and creature loot lead somewhere real?

  python3 scripts/check_content.py                       # summary + problems on stdout
  python3 scripts/check_content.py --out docs/CONTENT_CHECK.md
  python3 scripts/check_content.py --quest 578 --quest 8 # one quest's full trace

It reads only the server's own data (server/data/catalog/*.json, navmesh/maps.json) and the
server's code paths for what spawns (gameplay.active_spawns, npcs.is_npc, ...), so it checks what
the running server would do. With the client's tables.bin found (as for scripts/table.py) it also
knows map_info, the maps the client can load. A quest is OK when:
  * it is offered (quests.supported) to some class/race (quests.for_hero masks) at a level the
    cap allows, by a giver NPC spawned on a reachable map (or started by an obtainable item);
  * its previous quest (col 122) exists, is itself OK and is open to the same classes/races;
  * every objective can be done: kill objectives' creatures spawn as hostiles on a reachable map;
    collect objectives' items drop from a spawned creature's loot rows at its level, come from a
    gather node, a quest object, a vendor, the quest's source item, another quest's reward, a
    recipe or a start kit; use objectives' quest objects are placed on a reachable map; cast
    objectives' spells are castable (class kit, the source item's use spell, or a quest spell
    quests.teach_use_spells sends);
  * its turn-in NPC is spawned on a reachable map and visible while the quest is in the log
    (creature_visibleifquest);
  * its reward items exist in the item catalog.
Reachable maps: the start maps of player_create, then everything area triggers, teleporters (bus
stops), dungeon entrances (instances.DUNGEONS), the dungeon queue and the arena lead to.
"""
import argparse
import collections
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'server'), str(ROOT / 'scripts')]

from ocserver import gameplay as gp  # noqa: E402
from ocserver.game_data import SANDBOX  # noqa: E402
from ocserver import npcs as npc_mod  # noqa: E402
from ocserver import quests as qmod  # noqa: E402
from ocserver.arena import ARENA_MAPS  # noqa: E402
from ocserver.dungeon_queue import TABLE as QUEUE  # noqa: E402
from ocserver.instances import DUNGEONS  # noqa: E402
from ocserver.loot import LEGEND_BOSS, LEGEND_CLASS, LEGEND_TRASH  # noqa: E402
from ocserver.protocol import npc as npc_proto  # noqa: E402
from ocserver.travel import FLAG_TELEPORTER, GOSSIP_SCRIPTS, TravelData  # noqa: E402

CATALOG = ROOT / 'server' / 'data' / 'catalog'
# Why the quests still broken stay so (looked into; shown in the report next to the checker's own
# findings). Update when one is fixed.
KNOWN = {
    1218: 'the Energy Cores are adds the Mechanical Pyramid bosses call in (gameplay.SCRIPTED keeps '
          'the placed ones out of instances); they drop the cores once the boss fights summon them',
}
CLASSES = {1: 'warrior', 2: 'mage', 3: 'ranger', 4: 'monk'}
OK, WARN, FAIL = 'ok', 'warn', 'fail'


def load(name):
    return json.loads((CATALOG / name).read_text())


def client_maps():
    """map_info ids from the client's tables.bin, or None without the assets."""
    try:
        import table
        from ocserver.assets import parse_ftable, read_gbmp_zip_entry
        path = table.assets()
        return {r['id']: r for r in parse_ftable(read_gbmp_zip_entry(path, 'tables/map_info.tbl'))[1]}
    except (SystemExit, Exception):
        return None


class Content:
    def __init__(self):
        self.game = load('gameplay.json')
        self.qdata = qmod.with_events(load('quests.json'))
        self.npc_data = load('npcs.json')
        self.tables = load('server_tables.json')
        self.travel_raw = load('travel.json')
        self.travel = TravelData(self.travel_raw)
        self.items = {r['id']: r for r in load('items.json')}
        self.skills = load('skills.json')
        self.navmesh = {int(k): v for k, v in json.loads((ROOT / 'server' / 'data' / 'navmesh' / 'maps.json').read_text()).items()}
        self.map_info = client_maps()
        self.templates = {t['id']: t for t in self.game['creatures']}
        self.quests = {int(k): v for k, v in self.qdata['quests'].items()}
        self.starters = collections.defaultdict(list)
        for npc, qs in self.qdata['starters'].items():
            for q in qs:
                self.starters[q].append(int(npc))
        self.finishers = collections.defaultdict(list)
        for npc, qs in self.qdata['finishers'].items():
            for q in qs:
                self.finishers[q].append(int(npc))
        self.item_starts = {int(k): v for k, v in self.qdata.get('item_starts', {}).items()}
        self.objects = {int(k): v for k, v in self.qdata.get('objects', {}).items()}
        self.phases = self.tables.get('visible_if_quest', {})
        self._spawns()
        self.reachable = self._reachable()
        self._sources()

    # -- what spawns where ------------------------------------------------------------
    def _spawns(self):
        """Hostile and NPC spawns as Gameplay/Npcs build them. Festival creatures are counted
        apart (they spawn only while their festival runs)."""
        quest_npcs = frozenset(self.npc_data.get('quest_npcs', ()))
        self.npc_templates = {e for e, t in self.templates.items() if npc_mod.is_npc(t, quest_npcs)}
        extra = self.qdata.get('spawns', ())
        every = gp.active_spawns(self.game, {gp.festival(t) for t in self.templates.values() if gp.festival(t)}, extra)
        normal = {r['id'] for r in gp.active_spawns(self.game, set(), extra)}
        self.quest_spawned = {r['entry'] for r in extra}
        self.hostile_copies = {r['entry'] for r in extra if r.get('hostile')}
        self.spawn_maps = collections.defaultdict(set)       # entry -> maps (normal spawns)
        self.festival_maps = collections.defaultdict(set)
        dungeon = set(DUNGEONS)
        for row in every:
            t = self.templates.get(row['entry'])
            if t is None:
                continue
            if row['map'] in dungeon and gp.SCRIPTED.search(t['name']) and row['entry'] not in self.npc_templates:
                continue                                        # left out inside instances
            (self.spawn_maps if row['id'] in normal else self.festival_maps)[row['entry']].add(row['map'])
        # bosses and adds the dungeon scripts put in (dungeon_bosses.py: Mechanical Origin...)
        from ocserver import dungeon_bosses
        for d in dungeon_bosses.ALL:
            for entry in {e for b in d.bosses for e in b.entries} | set(d.final):
                if entry in self.templates:
                    self.spawn_maps[entry] |= set(d.maps)
        # legend twins (game_data.build_quest_data, dungeon_mode.legend_twin): an unspawned template
        # named like a lower-level one spawned in a dungeon is met there in legend mode
        by_name = collections.defaultdict(set)
        for e, maps in self.spawn_maps.items():
            if e in self.templates and maps & dungeon:
                by_name[self.templates[e]['name']].add(e)
        level = lambda e: int(self.templates[e]['raw'].get('4') or 0)
        self.twin_maps = {e: {m for o in by_name.get(t['name'], ()) if level(o) < level(e)
                              for m in self.spawn_maps[o] & dungeon}
                          for e, t in self.templates.items() if not self.spawn_maps.get(e, set()) - {SANDBOX} and t.get('name')}
        self.twin_maps = {e: m for e, m in self.twin_maps.items() if m}

    def _reachable(self):
        start = {kit['map'] for kit in self.tables.get('player_create', {}).values()} or {1}
        spots = self.travel.spots
        edges = collections.defaultdict(set)
        for trigs in self.travel.triggers.values():
            for t in trigs:
                if t.get('spot') in spots:
                    edges[t['map']].add(spots[t['spot']]['map'])
                if t.get('dungeon'):
                    edges[t['map']].add(t['dungeon'])
        for d in DUNGEONS.values():
            if d.portal:
                edges[d.parent].add(d.map_id)
            edges[d.map_id].add(d.parent)
        self.teleporter_maps = {m for e in self.npc_templates if int(self.templates[e]['raw'].get('11') or 0) & FLAG_TELEPORTER
                                for m in self.spawn_maps.get(e, ())}
        bus = {s['map'] for s in spots.values() if s.get('bus')}
        for m in self.teleporter_maps:
            edges[m] |= bus
        for e, scripts in GOSSIP_SCRIPTS.items():
            for m in self.spawn_maps.get(e, ()):
                edges[m] |= {spots[s]['map'] for s in scripts.values() if s in spots}
        self._gossip()
        for e, spots_ in self.gossip_teleports.items():
            for m in self.spawn_maps.get(e, ()):
                edges[m] |= {spots[s]['map'] for s in spots_ if s in spots}
        anywhere = {m for m, _ in QUEUE} | set(ARENA_MAPS)
        seen, todo = set(start), list(start)
        while todo:
            m = todo.pop()
            for n in edges[m] | anywhere:
                if n not in seen:
                    seen.add(n)
                    todo.append(n)
        self.edges = edges
        return seen

    def _gossip(self):
        """Per NPC entry: the gossip scripts its chat menus (root and every menu its links open)
        run (npcs.py / gossip_scripts.py)."""
        chats = {int(k): v for k, v in self.npc_data.get('chat_menus', {}).items()}
        scripts = {int(k): v for k, v in self.npc_data.get('gossip_scripts', {}).items()}
        self.gossip = collections.defaultdict(list)
        self.gossip_teleports = collections.defaultdict(set)
        for e in self.npc_templates:
            todo, seen = [int(self.templates[e]['raw'].get('56') or 0)], set()
            while todo:
                chat = todo.pop()
                if chat in seen or chat not in chats:
                    continue
                seen.add(chat)
                todo += [n for n in chats[chat][2] if n]
                for sid in chats[chat][1]:
                    info = scripts.get(sid)
                    if info:
                        self.gossip[e].append(info)
                        if 'teleport' in info:
                            self.gossip_teleports[e].add(info['teleport'])

    def gossip_for(self, qid, kinds):
        """NPC entries (spawned somewhere reachable) with a gossip script of `kinds` for quest qid."""
        return sorted(e for e, infos in self.gossip.items() for i in infos
                      if i.get('kind') in kinds and qid in i.get('quests', ()) and self.maps_ok(self.spawn_maps.get(e, ())))

    def maps_ok(self, maps):
        return {m for m in maps if m in self.reachable}

    # -- where items come from ------------------------------------------------------------
    def _sources(self):
        src = collections.defaultdict(set)
        lf = self.tables.get('loot_features', {})
        self.loot_level_problems = []
        for entry, fids in self.tables.get('loot', {}).get('creature', {}).items():
            entry = int(entry)
            maps = self.maps_ok(self.spawn_maps.get(entry, ()))
            festival = not maps and self.maps_ok(self.festival_maps.get(entry, ()))
            legend = not maps and not festival and self.maps_ok(self.twin_maps.get(entry, ()))
            maps = maps or festival or legend
            if not maps or (entry in self.npc_templates and entry not in self.hostile_copies):
                continue
            t = self.templates.get(entry)
            level = max(1, min(80, int(t['raw'].get('4', 1)))) if t else 1
            hits = [lf[str(f)] for f in fids if str(f) in lf
                    and (not any(lf[str(f)]['levels']) or lf[str(f)]['levels'][0] <= level <= (lf[str(f)]['levels'][1] or level))]
            if not hits:
                bands = sorted({tuple(lf[str(f)]['levels']) for f in fids if str(f) in lf})
                self.loot_level_problems.append((entry, t['name'] if t else '?', level, bands, sorted(maps)))
            for f in hits:
                for item, chance, *_ in f['items']:
                    src[item].add(f'drop {entry} {t["name"] if t else ""} ({chance:g}%)' + (' [festival]' if festival else '')
                                  + (' [legend twin]' if legend else ''))
        gather = self.tables.get('gather', {})
        live = {p for z in gather.get('zones', {}).values() if z['map'] in self.reachable for p, _ in z['pool']}
        for obj in live:
            for fid in self.tables['loot'].get('object', {}).get(str(obj), ()):
                for item, *_ in lf.get(str(fid), {}).get('items', ()):
                    src[item].add(f'gather node {obj}')
        for obj, kind in self.objects.items():
            if self.maps_ok({s[1] for s in kind['spawns']}):
                for fid in self.tables['loot'].get('object', {}).get(str(obj), ()):
                    for item, *_ in lf.get(str(fid), {}).get('items', ()):
                        src[item].add(f'quest object {obj}')
        programs = self.npc_data.get('sell_programs', {})
        self.vendor_problems = []
        for e in sorted(self.npc_templates):
            raw = self.templates[e]['raw']
            if not int(raw.get('11') or 0) & npc_proto.FLAG_VENDOR or not self.maps_ok(self.spawn_maps.get(e, ())):
                continue
            ids = [int(p) for p in str(raw.get('55', '')).split(',') if p.strip().isdigit() and int(p) > 0]
            stock = [i for p in ids for i in programs.get(str(p), [])]
            missing = sorted({i for i in stock if i not in self.items})
            if not ids or not stock or missing:
                self.vendor_problems.append((e, self.templates[e]['name'], ids, len(stock), missing))
            for i in stock:
                if i in self.items:
                    src[i].add(f'vendor {e}')
        for q in self.quests.values():
            for pair in q['rewards'] + q['choices']:
                if pair:
                    src[pair[0]].add(f'reward of quest {q["id"]}')
            for key in ('source', 'provided'):
                if q.get(key):
                    src[q[key][0]].add(f'{key} item of quest {q["id"]}')
        for info in self.qdata.get('creates', {}).values():
            for item, _ in info['makes']:
                src[item].add(f'made by using item {info["item"]}')
        for r in self.qdata.get('recipes', {}).values():
            src[r['product']].add('recipe')
        for kit in self.tables.get('player_create', {}).values():
            for item, _ in kit['items']:
                src[item].add('start kit')
        from ocserver import festival_games as fg
        for box, fids in self.tables.get('loot', {}).get('item', {}).items():
            raw = (self.items.get(int(box)) or {}).get('raw') or {}
            name = (self.items.get(int(box)) or {}).get('name') or ''
            opens = int(box) in fg.BOXES or (int(raw.get('1') or 0) == fg.BOX_CLASS and int(box) not in fg.CLOSED_BOXES
                                            and 'charge' not in name.lower())        # festival_games.is_box
            for fid in fids:
                for item, *_ in lf.get(str(fid), {}).get('items', ()):
                    src[item].add(f'opened from item {box}' + ('' if opens else ' [not served]'))
        for item, (festivals, _chance, *_rest) in {**fg.DROPS, **fg.ANY_KILL_DROPS}.items():
            src[item].add(f'festival drop ({", ".join(map(str, festivals))})')
        self.item_sources = src

    def obtainable(self, item, quest=None):
        """Sources of an item that a hero can actually use for this quest."""
        out = set()
        for s in self.item_sources.get(item, ()):
            if s.startswith('reward of quest ') and quest is not None and int(s.split()[-1]) == quest:
                continue
            if s.endswith('[not served]'):
                continue
            out.add(s)
        return out

    # -- quests ---------------------------------------------------------------------------
    def npc_where(self, npc):
        """(maps, reachable maps, is a giver) of an NPC entry, or of a giver static object
        (negative keys: -proto, quest_objects.py)."""
        if npc < 0:
            maps = {s[1] for s in (self.objects.get(-npc) or {}).get('spawns', ())}
            return sorted(maps), sorted(self.maps_ok(maps)), -npc in self.objects
        maps = self.spawn_maps.get(npc, set())
        return sorted(maps), sorted(self.maps_ok(maps)), npc in self.npc_templates

    def unused(self, qid):
        """A quest the table keeps but the game never hands out (game_data: no giver, starting item
        or turn-in row, or an untitled / "(deleted)" / "(cancel)" one)."""
        return bool(self.quests[qid].get('unused'))

    def classes(self, q):
        mask = q.get('classes', 0)
        return {c for c in CLASSES if not mask or mask >> c & 1}

    def races(self, q):
        mask = q.get('races', 0)
        races = {int(k.split('/')[0]) for k in self.tables.get('player_create', {})} or {0, 1, 2, 3}
        return {r for r in races if not mask or mask >> r & 1}

    def class_spells(self, klass):
        return {r for line in (self.skills.get('classes', {}).get(str(klass)) or {}).get('lines', ())
                for r in line['ranks']}

    def titles(self):
        """String_Quest_en titles when the client tables are found, else {}."""
        try:
            import table
            from ocserver.assets import parse_ftable, read_gbmp_zip_entry
            rows = parse_ftable(read_gbmp_zip_entry(table.assets(), 'tables/String_Quest_en.tbl'))[1]
            return {r['id']: r['1'] for r in rows}
        except (SystemExit, Exception):
            return {}

    def check_quest(self, qid, memo):
        if qid in memo:
            return memo[qid]
        memo[qid] = ('fail', ['chain loops back to itself'], [])     # cycle guard
        q = self.quests[qid]
        fails, warns, notes = [], [], []
        if q.get('event'):
            notes.append('counted by a game event (quests.EVENT_QUESTS: arena matches / legend final bosses)')
        if q.get('other'):
            fails.append('objective the server cannot count (arena matches): not offered')
        elif not qmod.supported(q):
            fails.append('two objective kinds on one index: not offered')
        classes, races = self.classes(q), self.races(q)
        if not classes:
            fails.append(f'class mask {q["classes"]} matches no class')
        if not races:
            fails.append(f'race mask {q["races"]} matches no race')
        if q['min_level'] > self.game.get('level_cap', 70):
            fails.append(f'min level {q["min_level"]} above the level cap')
        # giver
        givers = self.starters.get(qid, [])
        start_item = self.item_starts.get(qid)
        ok_giver = []
        for g in givers:
            maps, ok, is_npc = self.npc_where(g)
            if not is_npc:
                warns.append(f'giver {g} is not an NPC template')
            elif ok:
                ok_giver.append(g)
            elif maps:
                warns.append(f'giver {g} only on unreachable maps {maps}')
            phase = self.phases.get(str(g))
            if phase and ok:
                after, until = phase
                if until and (until == q['prev'] or until in self.chain(qid)[1:]):
                    fails.append(f'giver {g} hides after quest {until}, which comes before this one')
        if start_item:
            srcs = self.obtainable(start_item)
            fins = [f for f in self.finishers.get(qid, []) if self.npc_where(f)[1]]
            if srcs and fins:
                ok_giver.append(f'item {start_item}')
            elif not srcs:
                warns.append(f'starting item {start_item} has no source')
        if not ok_giver and any(self.festival_maps.get(g) for g in givers):
            warns.append(f'festival quest: giver {givers} spawns only while its festival runs')
            ok_giver.append('festival')
        if not ok_giver:
            fails.append('no giver: ' + (f'NPCs {givers} not spawned on a reachable map' if givers else
                                         'no creature_quest_starter row' + (f' and item {start_item} unobtainable' if start_item else '')))
        # turn-in
        ok_fin = []
        for f in self.finishers.get(qid, []):
            maps, ok, is_npc = self.npc_where(f)
            phase = self.phases.get(str(f))
            if phase:
                after, until = phase
                if after == qid:
                    fails.append(f'turn-in {f} only appears after this quest is turned in')
                    continue
                if until and until in self.chain(qid)[1:]:
                    fails.append(f'turn-in {f} hides after quest {until}, which comes before this one')
                    continue
            if is_npc and ok:
                ok_fin.append(f)
        if not ok_fin and any(self.festival_maps.get(f) for f in self.finishers.get(qid, [])):
            ok_fin.append('festival')
        if not ok_fin:
            fins = self.finishers.get(qid, [])
            fails.append(f'no turn-in: NPCs {fins} not spawned on a reachable map' if fins else 'no turn-in NPC (no creature_quest_finisher row)')
        # chain
        if q['prev']:
            if q['prev'] not in self.quests:
                fails.append(f'previous quest {q["prev"]} does not exist')
            else:
                status, _, _ = self.check_quest(q['prev'], memo)
                prev = self.quests[q['prev']]
                if status == FAIL:
                    fails.append(f'previous quest {q["prev"]} cannot be done')
                lost = classes - self.classes(prev)
                if lost and lost != classes:
                    notes.append('class quest through its chain: previous quest %d is closed to %s'
                                 % (q['prev'], ', '.join(CLASSES[c] for c in sorted(lost))))
                elif lost:
                    fails.append(f'previous quest {q["prev"]} is open to none of this quest\'s classes')
                if not races & self.races(prev):
                    fails.append(f'previous quest {q["prev"]} is open to none of this quest\'s races')
        # objectives
        for i, goal in enumerate(qmod.goals(q) or ()):
            if goal is None:
                continue
            kind, entry, need = goal
            if kind == 'kill':
                ents = qmod.creatures(q, i)
                where = {e: self.maps_ok(self.spawn_maps.get(e, ())) for e in ents}
                hostile = [e for e in ents if where[e] and (e not in self.npc_templates or e in self.hostile_copies)]
                twins = {e: self.maps_ok(self.twin_maps.get(e, ())) for e in ents}
                if hostile:
                    notes.append(f'kill {need} x {"/".join(map(str, ents))}: maps {sorted(set().union(*where.values()))}')
                elif any(twins.values()):
                    notes.append(f'kill {need} x {"/".join(map(str, ents))}: legend twin, in a legend run of '
                                 f'maps {sorted(set().union(*twins.values()))}')
                elif any(self.festival_maps.get(e) for e in ents):
                    warns.append(f'kill {need} x {ents}: festival creature only')
                elif self.gossip_for(qid, ('hostile', 'summon')):
                    notes.append(f'kill {need} x {ents}: an NPC turns hostile / calls them (gossip '
                                 f'{self.gossip_for(qid, ("hostile", "summon"))})')
                elif any(where[e] for e in ents):
                    fails.append(f'kill {need} x {ents}: spawned only as a friendly NPC')
                else:
                    fails.append(f'kill {need} x {ents} ({self.name(ents[0])}): not spawned')
            elif kind == 'collect':
                srcs = self.obtainable(entry, qid)
                givers = self.gossip_for(qid, ('give',) + (('talk',) if need == 1 else ()))
                if givers:
                    srcs = srcs | {f'gossip of NPC {givers}'}
                if self.gossip_for(qid, ('hostile', 'summon')):
                    srcs = srcs | {f'drop of a creature gossip calls'}
                if entry not in self.items:
                    fails.append(f'collect {need} x item {entry}: not in the item catalog')
                elif srcs:
                    notes.append(f'collect {need} x {entry}: ' + ', '.join(sorted(srcs)[:4]) + (' ...' if len(srcs) > 4 else ''))
                else:
                    fails.append(f'collect {need} x {entry} ({self.items[entry]["name"]}): no drop, node, object, vendor or reward gives it')
            elif kind == 'trigger':
                kind_ = self.objects.get(entry)
                maps = {s[1] for s in kind_['spawns']} if kind_ else set()
                if not kind_:
                    fails.append(f'use object {entry}: no staticobject_proto row')
                elif not maps:
                    fails.append(f'use object {entry} ({kind_["name"] or "unnamed"}): never placed (no staticobject_spawns row)')
                elif not self.maps_ok(maps):
                    fails.append(f'use object {entry}: only on unreachable maps {sorted(maps)}')
                else:
                    notes.append(f'use object {entry} x {need}: maps {sorted(maps)}')
            elif kind == 'cast':
                src = q.get('source')
                use = (self.items.get(src[0], {}).get('raw') or {}).get('58') if src else None
                if use == entry:
                    notes.append(f'cast {entry} x {need} with the source item {src[0]}')
                elif entry in set().union(*(self.class_spells(c) for c in classes)):
                    notes.append(f'cast class spell {entry} x {need}')
                else:
                    notes.append(f'cast {entry} x {need}: taught while the quest is in the log')
        for obj in {int(v) for v in q.get('collect_from', {}).values()}:
            kind_ = self.objects.get(obj)
            if not kind_ or not self.maps_ok({s[1] for s in kind_['spawns']}):
                warns.append(f'collect-from object {obj} not placed on a reachable map')
        # rewards
        for pair in q['rewards'] + q['choices']:
            if pair and pair[0] not in self.items and str(pair[0]) not in self.qdata.get('learn', {}):
                fails.append(f'reward item {pair[0]} not in the item catalog')
        status = FAIL if fails else WARN if warns else OK
        memo[qid] = (status, fails + warns, notes)
        return memo[qid]

    def chain(self, qid):
        out, seen = [], set()
        while qid and qid in self.quests and qid not in seen:
            seen.add(qid)
            out.append(qid)
            qid = self.quests[qid]['prev']
        return out

    def name(self, entry):
        t = self.templates.get(entry)
        return t['name'] if t else '?'

    # -- world ----------------------------------------------------------------------------
    def check_travel(self):
        problems = []
        loaded = set(self.map_info) if self.map_info else set(self.navmesh)
        for trigs in self.travel.triggers.values():
            for t in trigs:
                if t.get('dungeon'):
                    continue
                spot = self.travel.spots.get(t.get('spot'))
                if spot is None:
                    problems.append(f'trigger {t["id"]} {t["name"]} (map {t["map"]}): no teleport spot')
                elif spot['map'] not in loaded:
                    problems.append(f'trigger {t["id"]} {t["name"]}: spot {t["spot"]} on map {spot["map"]}, not a loadable map')
                elif t['map'] not in self.reachable:
                    problems.append(f'trigger {t["id"]} {t["name"]}: on unreachable map {t["map"]}')
        for sid, spot in self.travel.spots.items():
            if spot['map'] not in loaded:
                problems.append(f'teleport spot {sid} {spot["name"]}: map {spot["map"]} not loadable')
            if spot.get('bus') and spot['map'] not in self.navmesh:
                problems.append(f'bus stop {sid} {spot["name"]}: map {spot["map"]} has no navmesh (creatures cannot path)')
        for a, b, _ in self.travel_raw['routes']:
            for stop in (a, b):
                if stop not in self.travel.spots:
                    problems.append(f'bus route {a}-{b}: stop {stop} missing')
        if not self.teleporter_maps:
            problems.append('no teleporter NPC (flag 0x2000000) is spawned anywhere')
        for maps in self.travel.stones.values():
            for s in maps:
                if s['map'] not in loaded:
                    problems.append(f'summoning stone {s["id"]}: map {s["map"]} not loadable')
        return problems

    def check_dungeons(self):
        rows, problems = [], []
        loaded = set(self.map_info) if self.map_info else set(self.navmesh)
        queue = {m for m, _ in QUEUE}
        for d in sorted(DUNGEONS.values(), key=lambda d: d.map_id):
            ways = []
            trig = [t for ts in self.travel.triggers.values() for t in ts
                    if (self.travel.spots.get(t.get('spot')) or {}).get('map') == d.map_id or t.get('dungeon') == d.map_id]
            if trig:
                ways.append('trigger ' + ', '.join(f'{t["id"]}@{t["map"]}' for t in trig))
            if d.map_id in queue:
                ways.append('queue')
            issues = []
            if d.map_id not in loaded:
                issues.append('map not loadable')
            if d.map_id not in self.navmesh:
                issues.append('no navmesh (bots and pathing walk straight)')
            if d.parent not in self.reachable:
                issues.append(f'parent map {d.parent} unreachable')
            if not ways:
                issues.append('no way in but the GM command' if not d.portal else 'no entrance')
            creatures = [e for e, m in self.spawn_maps.items() if d.map_id in m and e not in self.npc_templates]
            if not creatures:
                issues.append('no creatures spawn inside')
            rows.append((d.map_id, d.name, d.min_level, '; '.join(ways) or '-', len(creatures), '; '.join(issues) or 'ok'))
            if issues and d.portal:
                problems.append(f'{d.name} ({d.map_id}): ' + '; '.join(issues))
        return rows, problems

    def check_legend_loot(self):
        names = {f.get('name') for f in self.tables.get('loot_features', {}).values()}
        wanted = set(LEGEND_TRASH.values()) | {LEGEND_BOSS} | {n for v in LEGEND_CLASS.values() for n in v}
        return sorted(wanted - names)


def run(args):
    c = Content()
    memo = {}
    results = {qid: c.check_quest(qid, memo) for qid in sorted(c.quests)}
    if args.quest:
        for qid in args.quest:
            status, problems, notes = results[qid]
            q = c.quests[qid]
            print(f'quest {qid} [{status}] level {q["min_level"]}/{q["level"]} prev {q["prev"]} '
                  f'givers {c.starters.get(qid)} turn-in {c.finishers.get(qid)}')
            for line in problems:
                print('  !', line)
            for line in notes:
                print('  -', line)
        return 0
    import re
    unused = {q for q in results if c.unused(q)}
    cut = sorted(q for q in unused if c.quests[q].get('cut'))
    results = {q: r for q, r in results.items() if q not in unused}
    counts = collections.Counter(s for s, _, _ in results.values())
    root_fail = {q: r for q, r in results.items() if r[0] == FAIL
                 and not any(p.startswith('previous quest') and 'cannot be done' in p for p in r[1])}
    blocked = {q: r for q, r in results.items() if r[0] == FAIL and q not in root_fail}
    why = collections.Counter()
    for _, problems, _ in root_fail.values():
        for p in problems:
            if 'cannot be done' not in p:
                why[re.sub(r'\[[\d, ]*\]|\d+', 'N', p.split(':')[0].split(' (')[0])] += 1
    travel = c.check_travel()
    dungeon_rows, dungeon_problems = c.check_dungeons()
    legend_missing = c.check_legend_loot()
    out = []
    w = out.append
    w('# Content check')
    w('')
    w('Generated by `python3 scripts/check_content.py --out docs/CONTENT_CHECK.md` from the server data '
      '(server/data/catalog, navmesh/maps.json) and the server code that decides what spawns; rerun after '
      'data or spawn changes. Column meanings: game_data.quest_from_row, quest_objects.py.')
    w('')
    w(f'Map info from the client tables: {"yes" if c.map_info else "no (navmesh maps only)"}. '
      f'Reachable maps: {", ".join(map(str, sorted(c.reachable)))}.')
    w('')
    w('## Quests')
    w('')
    w(f'{len(results) + len(unused)} quests in quests.tbl; {len(unused)} are not in the game (no giver, starting item '
      f'or turn-in row, untitled / "(deleted)" / "(cancel)", or cut: givers or turn-in NPCs placed nowhere, '
      f'{len(cut)} quests: {", ".join(map(str, cut))}; the server does not offer them). Of the other {len(results)}: '
      f'**{counts[OK]} ok**, {counts[WARN]} ok with warnings, '
      f'**{len(root_fail)} broken**, {len(blocked)} blocked only by a broken earlier quest.')
    w('')
    if why:
        w('Problems of the broken quests (a quest can have several):')
        w('')
        for reason, n in why.most_common():
            w(f'- {n} x {reason}')
        w('')
    w('### Broken quests')
    w('')
    w('| quest | title | level | problems | why |')
    w('|---|---|---|---|---|')
    titles = c.titles()
    for qid, (status, problems, _) in root_fail.items():
        q = c.quests[qid]
        w(f'| {qid} | {titles.get(q["title"], q["title"])} | {q["min_level"]} | {"; ".join(problems)} | {KNOWN.get(qid, "")} |')
    w('')
    if blocked:
        w('### Blocked by a broken earlier quest')
        w('')
        w(', '.join(f'{q} (after {c.quests[q]["prev"]})' for q in blocked))
        w('')
    warned = {q: r for q, r in results.items() if r[0] == WARN}
    if warned:
        w('### Warnings')
        w('')
        for qid, (_, problems, _) in warned.items():
            w(f'- {qid}: {"; ".join(problems)}')
        w('')
    w('## Vendors')
    w('')
    if c.vendor_problems:
        w('| npc | name | programs | items | missing from catalog |')
        w('|---|---|---|---|---|')
        for e, name, ids, n, missing in c.vendor_problems:
            w(f'| {e} | {name} | {ids or "none"} | {n} | {missing[:12]}{" ..." if len(missing) > 12 else ""} |')
    else:
        w('Every spawned vendor sells only catalog items.')
    w('')
    w('## Travel')
    w('')
    w('\n'.join(f'- {p}' for p in travel) if travel else 'Every trigger, teleport spot, bus route and summoning stone leads to a loadable map.')
    w('')
    w('## Dungeons')
    w('')
    w('| map | name | level | ways in | creature templates | status |')
    w('|---|---|---|---|---|---|')
    for row in dungeon_rows:
        w('| ' + ' | '.join(map(str, row)) + ' |')
    w('')
    w('## Creature loot levels')
    w('')
    w(f'Legend loot rows missing: {legend_missing or "none"}.')
    w('')
    if c.loot_level_problems:
        w(f'{len(c.loot_level_problems)} spawned creatures have APK loot rows but none for their level '
          '(creature_proto col 4): they fall back to the invented roll.')
        w('')
        w('| creature | name | level | row level bands | maps |')
        w('|---|---|---|---|---|')
        for e, name, level, bands, maps in c.loot_level_problems:
            w(f'| {e} | {name} | {level} | {bands} | {maps} |')
    else:
        w('Every spawned creature with loot rows has rows for its level.')
    w('')
    text = '\n'.join(out)
    print(f'{len(results)} quests in the game ({len(unused)} unused): {counts[OK]} ok, {counts[WARN]} warnings, {len(root_fail)} broken, '
          f'{len(blocked)} blocked; vendors {len(c.vendor_problems)}, travel {len(travel)}, '
          f'dungeons {len(dungeon_problems)}, loot levels {len(c.loot_level_problems)}, legend rows missing {len(legend_missing)}')
    if not args.out:
        print(text)
    unused_line = 'Not in the game: ' + ', '.join(map(str, sorted(unused)))
    if args.out:
        Path(args.out).write_text(text + '\n' + unused_line + '\n')
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--out', help='write the markdown report here')
    parser.add_argument('--quest', type=int, action='append', help='trace one quest (repeatable)')
    return run(parser.parse_args())


if __name__ == '__main__':
    sys.exit(main())
