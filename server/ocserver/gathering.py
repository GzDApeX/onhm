"""Gather nodes: ore and herb static objects near the hero that a hero with the matching
profession gathers into the loot window. Wire layouts and client addresses: protocol/staticobject.py
(create, tap -> gather spell cast, loot routing, SOUpdateState) and protocol/loot.py (0x0304
LootPrizes, 0x0301 pickup, 0x0302 item removed).

Flow: the hero taps a node -> C2S 0x0247 (gather spell, node guid) -> 0x024A SpellStart with the
spell's cast time (cast bar) -> after it, 0x024B SpellGo and 0x0304 LootPrizes for the node (the
client opened the loot route when it sent the cast) -> 0x0301 per pickup puts the stack in the bag
(0x0094) and hides it (0x0302). An emptied node turns "opened" (0x009F state 1, not interactable),
leaves (0x009C) after DEPLETED_SECONDS and a new node of its kind appears near the hero once the
kind's respawn time has passed.

Node kinds [C data] staticobject_proto (column meanings [C] where the client reads the field from
the create packet, StaticObject::LoadFromCreatePacket @0x100145c68; [I data] otherwise):
  132 "Bronze Metal" (col 4 -> String_StaticObject 997): col 1 type 1, col 3 display 132
      (model/scene/build/human/ore_main01_d.bdae), col 12 spell 2 "Gather Mine" (3500 ms),
      col 16 = 120 [I] respawn seconds, col 17 = 300 [I] interaction range in cm.
  139 "Black Flower" (col 4 -> 1182): type 5, display 139 (model/scene/obj/herb_night/
      Herb_Night.bdae), spell 1 "Gather Normal" (2000 ms), cols 16/17 zero.
  The client ships no node -> material table (loot is server data), so what each kind yields and
  which profession it needs is [I] policy, chosen from the recipes that use the material
  (quests.json `recipes` by spell_new col 1 skillset): Bronze Mineral 5192 and Flux 5426 are
  only used by skillset 23 (Primary Foundry 1394), Grenadine 5204 only by 24 (Primary Garment 1392).
  Poor Fur 5199 (skillset 25, leather) has no node model; beasts drop it instead (loot.py).
[I policy] NODES_PER_KIND live nodes per kind whose profession the hero knows, within the creature
spawn radius, placed 8..15 m
from the hero at the hero's height (the client snaps them to the ground, StaticObject::UpdateGround
@0x100146f30); farther than twice the radius they are removed like creatures. A completed gather
raises the profession skill (field 77) like a craft (crafting.SKILL_GAIN, while below the node's
skill + GREY_RANGE).
"""
import logging
import math
import random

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
KINDS = {
    'ore': dict(entry=132, display=132, type=so.TYPE_CAST, spell=GATHER_MINE, range_cm=300, respawn=120,
                name='Bronze Metal', profession=1394, skill=0,
                loot=((5192, 2, 4, 1.0), (5426, 1, 2, 0.6))),       # (entry, min, max, chance) [I]
    'herb': dict(entry=139, display=139, type=so.TYPE_CAST_KNOWN, spell=GATHER_NORMAL, range_cm=0, respawn=120,
                 name='Black Flower', profession=1392, skill=0,
                 loot=((5204, 2, 4, 1.0),)),
}
NODES_PER_KIND = 2              # [I]
PLACE_DISTANCE = (8.0, 15.0)    # [I] metres from the hero
RANGE_SLACK = 3.0               # [I] the client walks into range first; this only rejects stale casts
DEPLETED_SECONDS = 3.0          # [I] an emptied node shows "opened" this long before it leaves
NOT_LEARNED, INVALID_TARGET, OUT_OF_RANGE = spell.NOT_LEARNED, spell.INVALID_TARGET, spell.OUT_OF_RANGE


def roll_node_loot(kind, rng=random):
    """[I] each (entry, min, max, chance) line yields min..max of the item with that chance."""
    return [[entry, rng.randint(low, high)] for entry, low, high, chance in KINDS[kind]['loot']
            if rng.random() < chance]


def is_node_guid(guid):
    return guid >> 32 == so.GUID_HIGH


class Gathering:
    def __init__(self, gameplay, rng=random):
        self.g = gameplay
        self.s = gameplay.s
        self.rng = rng
        self.nodes = {}
        self.serial = 0
        self.respawn_at = {}        # kind -> loop time before which no new node of it appears
        self.timers = set()

    def reset(self):
        for timer in self.timers:
            timer.cancel()
        self.timers.clear()
        self.nodes.clear()
        self.respawn_at.clear()

    def later(self, delay, fn, *args):
        def run():
            self.timers.discard(timer)
            if not self.g.closed and self.s.world_ready:
                fn(*args)
        timer = self.s.server.loop.call_later(delay, run)
        self.timers.add(timer)
        return timer

    # -- nodes --------------------------------------------------------------------
    def add_node(self, kind, pos):
        info = KINDS[kind]
        self.serial += 1
        guid = so.static_guid(self.serial)
        self.nodes[guid] = dict(kind=kind, pos=tuple(pos), loot=None, depleted=False)
        self.s.send(0x0094, so.build_static_object_create(
            guid, info['entry'], info['display'], self.s.map_id, pos, info['type'], info['spell'],
            range_cm=info['range_cm']))
        log.info('%s spawned %s node %#x at %s', self.s.peer, info['name'], guid, pos)
        return guid

    def place(self):
        x, y, z = self.s.hero_pos
        angle = self.rng.uniform(0, 2 * math.pi)
        distance = self.rng.uniform(*PLACE_DISTANCE)
        return (x + distance * math.cos(angle), y, z + distance * math.sin(angle))

    def remove(self, guid):
        if self.nodes.pop(guid, None) is not None:
            self.s.send(0x009c, build_object_remove(guid))

    def refresh(self):
        """Gameplay refresh hook (every 3 s)."""
        pos = self.s.hero_pos
        radius = self.s.cfg.gameplay_spawn_radius
        for guid, node in list(self.nodes.items()):
            if math.dist(pos, node['pos']) > radius * 2:
                self.remove(guid)
        now = self.s.server.loop.time()
        known = self.g.crafting.known()
        for kind in KINDS:
            if KINDS[kind]['profession'] not in known:
                continue
            near = sum(1 for n in self.nodes.values() if n['kind'] == kind and not n['depleted']
                       and math.dist(pos, n['pos']) <= radius)
            if near < NODES_PER_KIND and self.respawn_at.get(kind, 0) <= now:
                self.add_node(kind, self.place())

    # -- gathering ------------------------------------------------------------------
    def check(self, entry, guid):
        node = self.nodes.get(guid)
        if node is None or node['depleted'] or KINDS[node['kind']]['spell'] != entry:
            return INVALID_TARGET, None
        info = KINDS[node['kind']]
        if info['profession'] not in self.g.crafting.known():
            return NOT_LEARNED, node
        reach = max(GATHER_SPELLS[entry]['range'], info['range_cm'] / 100) + RANGE_SLACK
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
            node['loot'] = roll_node_loot(node['kind'], self.rng)
            self.raise_skill(KINDS[node['kind']]['skill'])
        self.open(guid)
        log.info('%s gathered %#x: %s', self.s.peer, guid, node['loot'])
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
        if (node is None or node['loot'] is None or not 0 <= slot < len(node['loot'])
                or node['loot'][slot] is None
                or math.dist(self.s.hero_pos, node['pos']) > KINDS[node['kind']]['range_cm'] / 100 + 10):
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
        node['depleted'] = True
        self.s.send(0x009f, so.build_so_update_state(guid, so.STATE_OPENED))
        self.respawn_at[node['kind']] = self.s.server.loop.time() + KINDS[node['kind']]['respawn']
        self.later(DEPLETED_SECONDS, self.remove, guid)
