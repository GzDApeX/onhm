"""Gather nodes: ore (and the few herb/chest) static objects on the game's own gather points, shared
by every hero on the server, gathered into the loot window. Wire layouts and client addresses:
protocol/staticobject.py (create, tap -> gather spell cast, loot routing, SOUpdateState) and
protocol/loot.py (0x0304 LootPrizes, 0x0301 pickup, 0x0302 item removed).

Flow: the hero taps a node -> C2S 0x0247 (gather spell, node guid) -> 0x024A SpellStart with the
spell's cast time (cast bar) -> after it, 0x024B SpellGo and 0x0304 LootPrizes for the node (the
client opened the loot route when it sent the cast) -> 0x0301 per pickup puts the stack in the bag
(0x0094) and hides it (0x0302). An emptied node turns "opened" (0x009F state 1, not interactable)
and leaves (0x009C) after DEPLETED_SECONDS; its kind's respawn time later a new node of the zone's
pool grows on a free point of the same zone.

Data (server_tables.json `gather`, built by game_data.build_gather; [C data] rows, [I data] reading):
  * points: the 1411 staticobject_spawns "Ore_Point" markers (proto 52) with map, zone and position.
  * zones: the APK's zone_object per zones id: a weighted pool of node protos and how many are up at
    once (Tear Coast 71: 80 of its 215 points, Bronze Metal 132 : Marcasite 167 = 21 : 49).
  * kinds: staticobject_proto per pooled proto (col1 type, col3 display, col12 gather spell, col16
    respawn s, col17 range cm), StaticObject::LoadFromCreatePacket @0x100145c68.
  * what a node yields: the APK's loot rows for static objects (loot col2 = 3), e.g. Bronze Metal
    132 -> "qingtong" 2..4 Bronze Mineral 5192 (no Flux: that is a vendor/drop material).
[I policy] Anyone can gather (every start kit has the Gathering spell); a completed gather raises the
profession skill (field 77) like a craft when the hero has a profession (crafting.SKILL_GAIN, while
below GREY_RANGE). Each hero sees the nodes within the creature spawn radius of the hero.
"""
import collections
import logging
import math
import random

from . import server_tables
from .crafting import GREY_RANGE, MAX_SKILL, SKILL_GAIN
from .protocol import character as ch, spell
from .protocol import loot as loot_proto
from .protocol import staticobject as so
from .protocol.item import build_inventory_init, build_item_object_create, build_object_remove
from .quests import F_PROFESSION_SKILL

log = logging.getLogger(__name__)

GATHER_MINE, GATHER_NORMAL = 2, 1           # [C data] spell_new: effect 5 "Open Static Object"
# [C data] spell_new col 16 cast time ms, col 26 visual, col 21 max range (m).
GATHER_SPELLS = {GATHER_NORMAL: dict(cast=2000, visual=13, range=3.6),
                 GATHER_MINE: dict(cast=3500, visual=12, range=5.0)}
POINT_GUID_BASE = 0x100000      # point nodes: static_guid(base + spawn id); `.node` ones count from 1
RANGE_SLACK = 3.0               # [I] the client walks into range first; this only rejects stale casts
DEPLETED_SECONDS = 3.0          # [I] an emptied node shows "opened" this long before it leaves
GM_ALIASES = {'ore': 132, 'herb': 500}
PROFESSIONS = (1392, 1393, 1394)    # [C data] Primary Garment / Leather / Foundry spells
INVALID_TARGET, OUT_OF_RANGE = spell.INVALID_TARGET, spell.OUT_OF_RANGE


def is_node_guid(guid):
    return guid >> 32 == so.GUID_HIGH


def roll_node_loot(tables, entry, rng=random):
    """[[item, count]] from the static object's APK loot features."""
    out = []
    for fid in (tables.get('loot') or {}).get('object', {}).get(str(entry), ()):
        feature = tables['loot_features'].get(str(fid))
        if feature is not None:
            out += [[item, count] for item, count in server_tables.roll_feature(feature, rng)]
    return out


class NodeField:
    """The server's live gather nodes (one per server, shared by every session)."""

    def __init__(self, tables, rng=random):
        data = tables.get('gather') or {}
        self.tables = tables
        self.rng = rng
        self.kinds = {int(k): v for k, v in (data.get('kinds') or {}).items()}
        self.zones = {int(k): v for k, v in (data.get('zones') or {}).items()}
        self.points = {}
        self.by_zone = collections.defaultdict(list)
        for pid, map_id, zone, x, y, z, _facing in data.get('points') or ():
            if zone in self.zones:
                self.points[pid] = dict(map=map_id, zone=zone, pos=(x, y, z))
                self.by_zone[zone].append(pid)
        self.active = {}            # point id -> node
        self.pending = []           # (loop time, zone): a node grows back then
        self.leaving = []           # (loop time, point id): an emptied node goes then
        for zone, info in self.zones.items():
            for _ in range(min(info['max'], len(self.by_zone[zone]))):
                self.grow(zone)

    @classmethod
    def of(cls, server):
        field = getattr(server, 'gather_field', None)
        if field is None:
            field = server.gather_field = cls(server_tables.load_server_tables(server))
        return field

    def grow(self, zone):
        free = [p for p in self.by_zone[zone] if p not in self.active]
        if not free:
            return None
        pool = self.zones[zone]['pool']
        pick = self.rng.random() * sum(w for _, w in pool)
        for entry, weight in pool:
            pick -= weight
            if pick < 0:
                break
        pid = self.rng.choice(free)
        point = self.points[pid]
        node = self.active[pid] = dict(guid=so.static_guid(POINT_GUID_BASE + pid), entry=entry,
                                       map=point['map'], pos=point['pos'], loot=None, depleted=False, point=pid)
        return node

    def tick(self, now):
        for when, pid in [x for x in self.leaving if x[0] <= now]:
            self.leaving.remove((when, pid))
            self.active.pop(pid, None)
        for when, zone in [x for x in self.pending if x[0] <= now]:
            self.pending.remove((when, zone))
            self.grow(zone)

    def near(self, map_id, pos, radius):
        return [n for n in self.active.values() if n['map'] == map_id and math.dist(pos, n['pos']) <= radius]

    def deplete(self, node, now):
        node['depleted'] = True
        if node.get('point') is not None:
            self.leaving.append((now + DEPLETED_SECONDS, node['point']))
            respawn = self.kinds[node['entry']]['respawn']
            self.pending.append((now + respawn, self.points[node['point']]['zone']))


class Gathering:
    def __init__(self, gameplay, rng=random):
        self.g = gameplay
        self.s = gameplay.s
        self.rng = rng
        self.nodes = {}             # guid -> node shown to this hero (field nodes are shared dicts)
        self.serial = 0
        self.timers = set()

    @property
    def field(self):
        return NodeField.of(self.s.server)

    def reset(self):
        for timer in self.timers:
            timer.cancel()
        self.timers.clear()
        self.nodes.clear()

    def later(self, delay, fn, *args):
        def run():
            self.timers.discard(timer)
            if not self.g.closed and self.s.world_ready:
                fn(*args)
        timer = self.s.server.loop.call_later(delay, run)
        self.timers.add(timer)
        return timer

    # -- nodes --------------------------------------------------------------------
    def show(self, node):
        kind = self.field.kinds[node['entry']]
        self.nodes[node['guid']] = node
        self.s.send(0x0094, so.build_static_object_create(
            node['guid'], node['entry'], kind['display'], node['map'], node['pos'], kind['type'], kind['spell'],
            range_cm=kind['range_cm']))

    def add_node(self, entry, pos):
        """A node only this hero sees (`.node`), not on a gather point."""
        if entry not in self.field.kinds:
            raise ValueError(f'no gather node kind {entry}')
        self.serial += 1
        node = dict(guid=so.static_guid(self.serial), entry=entry, map=self.s.map_id, pos=tuple(pos),
                    loot=None, depleted=False, point=None)
        self.show(node)
        log.info('%s placed %s node %#x at %s', self.s.peer, self.field.kinds[entry]['name'], node['guid'], pos)
        return node['guid']

    def remove(self, guid):
        if self.nodes.pop(guid, None) is not None:
            self.s.send(0x009c, build_object_remove(guid))

    def refresh(self):
        """Gameplay refresh hook (every 3 s): show the shared nodes near the hero, drop gone ones."""
        field = self.field
        field.tick(self.s.server.loop.time())
        pos = self.s.hero_pos
        radius = self.s.cfg.gameplay_spawn_radius
        live = {n['guid'] for n in field.active.values()}
        for guid, node in list(self.nodes.items()):
            gone = node['point'] is not None and guid not in live
            if gone or node['map'] != self.s.map_id or math.dist(pos, node['pos']) > radius * 2:
                self.remove(guid)
        for node in field.near(self.s.map_id, pos, radius):
            if node['guid'] not in self.nodes and not node['depleted']:
                self.show(node)

    # -- gathering ------------------------------------------------------------------
    def check(self, entry, guid):
        node = self.nodes.get(guid)
        kind = node and self.field.kinds.get(node['entry'])
        if node is None or node['depleted'] or kind is None or kind['spell'] != entry:
            return INVALID_TARGET, None
        reach = max(GATHER_SPELLS[entry]['range'], kind['range_cm'] / 100) + RANGE_SLACK
        if math.dist(self.s.hero_pos, node['pos']) > reach:
            return OUT_OF_RANGE, node
        return None, node

    def cast(self, entry, guid):
        if self.g.casting:
            return self.g.fail(entry, spell.CASTING)
        code, node = self.check(entry, guid)
        if code:
            log.info('%s gather %d at %#x refused: %#x', self.s.peer, entry, guid, code)
            return self.g.fail(entry, code)
        info = GATHER_SPELLS[entry]
        hero = ch.wire_guid(self.s.selected_guid)
        self.s.send(0x024a, spell.build_spell_start(hero, entry, info['cast'], info['visual'], guid, node['pos']))
        self.g.casting = True

        def complete():
            self.g.casting = False
            self.finish(entry, guid)
        self.later(info['cast'] / 1000, complete)
        return True

    def finish(self, entry, guid):
        code, node = self.check(entry, guid)
        if code:
            log.info('%s gather %d at %#x failed at the end: %#x', self.s.peer, entry, guid, code)
            return self.g.fail(entry, code)
        info = GATHER_SPELLS[entry]
        hero = ch.wire_guid(self.s.selected_guid)
        self.s.send(0x024b, spell.build_spell_go(hero, entry, info['visual'], guid, node['pos']))
        if node['loot'] is None:
            node['loot'] = roll_node_loot(self.field.tables, node['entry'], self.rng)
            if self.g.crafting.known() & set(PROFESSIONS):
                self.raise_skill(0)
        self.open(guid)
        log.info('%s gathered %#x (%d): %s', self.s.peer, guid, node['entry'], node['loot'])
        return True

    def raise_skill(self, required):
        skill = self.g.crafting.skill()
        if skill < min(MAX_SKILL, required + GREY_RANGE):
            skill = min(MAX_SKILL, skill + SKILL_GAIN)
            self.s.db.update_character(self.s.selected_guid, {'profession_skill': skill})
            self.s.selected_row = self.s.db.get_character(self.s.selected_guid)
            self.s.gm.set_fields({F_PROFESSION_SKILL: skill})

    # -- loot window ----------------------------------------------------------------
    def contents(self, node):
        catalog = getattr(self.s.server, 'item_catalog', {})
        return [(entry, (catalog.get(entry) or {}).get('raw') or {}, count) for entry, count in node['loot']]

    def open(self, guid, opening=True):
        node = self.nodes.get(guid)
        if not opening or node is None or node['loot'] is None or node['depleted']:
            return
        # Taken stacks leave gaps while the window is open (the client hides by slot); a fresh
        # open renumbers what is left, as for corpses.
        node['loot'] = [line for line in node['loot'] if line is not None]
        self.s.send(loot_proto.LOOT_PRIZES, loot_proto.build_loot_prizes(guid, 0, self.contents(node)))
        if not node['loot']:
            self.deplete(guid)

    def pickup(self, guid, slot):
        node = self.nodes.get(guid)
        if (node is None or node['loot'] is None or node['depleted'] or not 0 <= slot < len(node['loot'])
                or node['loot'][slot] is None
                or math.dist(self.s.hero_pos, node['pos']) > self.field.kinds[node['entry']]['range_cm'] / 100 + 10):
            return
        entry, count = node['loot'][slot]
        raw = (getattr(self.s.server, 'item_catalog', {}).get(entry) or {}).get('raw') or {}
        try:
            item = self.s.db.add_item(self.s.selected_guid, entry, count)
        except (OverflowError, ValueError) as exc:
            log.info('%s node pickup failed: %s', self.s.peer, exc)
            return
        if not self.s.inventory_initialized:
            self.s.send(0x0ac8, build_inventory_init(ch.wire_guid(self.s.selected_guid)))
            self.s.inventory_initialized = True
        self.s.send(0x0094, build_item_object_create(item['guid'], entry, count, item['slot'], raw=raw))
        node['loot'][slot] = None
        self.s.send(loot_proto.LOOT_ITEM_REMOVE,
                    loot_proto.build_loot_item_remove(guid, slot, ch.wire_guid(self.s.selected_guid)))
        log.info('%s took %d x%d from node %#x', self.s.peer, entry, count, guid)
        self.g.quests.sync_items()
        if all(line is None for line in node['loot']):
            self.deplete(guid)

    def deplete(self, guid):
        node = self.nodes[guid]
        self.s.send(0x009f, so.build_so_update_state(guid, so.STATE_OPENED))
        self.field.deplete(node, self.s.server.loop.time())
        self.later(DEPLETED_SECONDS, self.remove, guid)
