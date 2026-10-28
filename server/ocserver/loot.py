"""Creature corpses and their loot. Wire layouts and client addresses: protocol/loot.py.

On a kill the creature stays as a corpse (0x0507 UnitDead marks it dead on the client, which is
all Hero::StartInteractive needs to offer looting), is removed after CORPSE_SECONDS (or its respawn
time when shorter; the respawned creature reuses the guid, gameplay.py), and carries
rolled loot. The iOS client ships no loot tables (creature loot is server data in this game); the
Android 2.5.1 APK does, and server_tables.py rolls them ([C data] rows, [I] how they are applied):
the creature's loot_feature rows for its level, each item by its own chance and count range.
Quest items (a quest's collect objective) only drop while an active quest still needs them.
Gear with item_prefix rows drops with one random prefix ("<item> of the Earth", server_tables.py),
kept in items.prefix and sent in the item body (name id + stat pairs, protocol/item.py).
Money is creature_proto col 53..54 [I data] in copper (combat.py has why: col 14..15, used here
until 2026-10-23, is the swing damage): humanoids carry it (559 of 730 hostile ones), beasts
rarely and critters never, as in WoW; level-10 humanoids 18..42, level 60 778..1369, level 70
1335..2363, the Arcadian Guardians 8000..12000, world bosses 51060..61862. Creatures without loot
rows (198 of the 1309 spawned non-NPC templates: rabbits, dummies, test templates) roll the same
money and a 35% chance of one common item near their level [I].
Group members near the killer share the corpse (groups.py): their copy of the creature dies too
and every copy points at the same `loot` dict, so whoever takes an item or the money first gets
it [I, free for all], except for items the group's loot method rules (group_loot.py).
The four level-70 world bosses the client loots through its personal-loot window
(protocol/personal_loot.py) are the exception: every member's copy rolls its own loot, taken
with that window's claim (personal_loot.py) or, when the client has it off, through 0x0300 as usual.
"""
import logging
import math
import random
import re
import time

from . import server_tables
from .protocol import character as ch
from .protocol import combat as wire
from .protocol import loot as proto
from .protocol import personal_loot as personal_proto
from .protocol.item import build_inventory_init, build_item_object_create, build_object_remove

log = logging.getLogger(__name__)

CORPSE_SECONDS = 60.0     # [I] corpse lifetime
LOOT_RANGE = 10.0         # [I] the client range-checks first; this only rejects stale requests
ITEM_CHANCE = 0.35        # [I] chance of one item per kill
LOOT_RARITIES = (1, 2, 3) # [I] Coarse/Normal/Good (items col 5, catalog.RARITIES)
# [I policy] Poor Fur 5199 (only used by skillset 25 leather recipes; no gather node model fits it)
# drops from beasts for a hero who knows Primary Leather 1393 (quests.json professions 1393 -> 25).
FUR, FUR_PROFESSION, FUR_CHANCE = 5199, 1393, 0.5
BEASTS = re.compile(r'wolf|boar|bear|tiger|lion|crocodile', re.I)


def roll_money(template, rng=random):
    """[I data] creature_proto col 53..54 as the money range (copper), or None when both are 0."""
    raw = (template or {}).get('raw') or {}
    low, high = int(raw.get('53') or 0), int(raw.get('54') or 0)
    return rng.randint(min(low, high), max(low, high)) if high or low else None


LEGEND_TRASH = {60: 'Level 60(legend)', 70: 'Level 70(legend)'}
LEGEND_BOSS = 'Boss all Legend'
# hero class -> its "BOSS <spec> Legend" rows (both specs of the class) [C data names]
LEGEND_CLASS = {1: ('BOSS Battle Legend', 'BOSS Guard Legend'), 2: ('BOSS mage Legend',),
                3: ('BOSS Archer Legend', 'BOSS Assassin Legend'), 4: ('BOSS Divine Legend', 'BOSS Martial Legend')}


def features_named(tables, name):
    return [f for f in (tables.get('loot_features') or {}).values() if f.get('name') == name]


def legend_loot(tables, mob, session, catalog, rng=random, allowed=None, template=None):
    """[(entry, count)] a legend creature adds [C data rows, I how]: trash the APK's
    "Level 60/70(legend)" rows for the dungeon's legend level; bosses (creature_proto col 3 boss
    ranks) every "Boss all Legend" row and one of the killer's class "BOSS <spec> Legend" rows."""
    from .creature_spell_data import BOSS_RANKS
    raw = (template or {}).get('raw') or {}
    rank = int(mob.get('rank', raw.get('3', 0)) or 0)
    if rank in BOSS_RANKS:
        features = features_named(tables, LEGEND_BOSS)
        klass = session.selected_row['class'] if session.selected_row else 0
        specs = [f for name in LEGEND_CLASS.get(klass, ()) for f in features_named(tables, name)]
        if specs:
            features.append(rng.choice(specs))
    else:
        features = features_named(tables, LEGEND_TRASH.get(mob['legend'], LEGEND_TRASH[70]))
    items = [i for f in features for i in server_tables.roll_feature(f, rng, allowed)]
    return [(e, c) for e, c in items if not catalog or e in catalog]


def roll_table_loot(tables, template, level, catalog, rng=random, allowed=None):
    """(money, [(entry, count)]) from the APK loot tables, or None when the creature has no rows.
    Items the client's catalog does not know are dropped; at most proto.MAX_ITEMS stacks."""
    entry = (template or {}).get('id')
    money, items, had_rows = server_tables.roll_creature(tables, entry, level, rng, allowed)
    if not had_rows:
        return None
    items = [(e, c) for e, c in items if not catalog or e in catalog][:proto.MAX_ITEMS]
    table_money = roll_money(template, rng)
    return (money or 0) + (table_money or 0), items


def roll_loot(level, catalog, rng=random, template=None):
    """[I] the template's money (roll_money; level x 3..8 for a creature without a template);
    with ITEM_CHANCE one item whose required level (items col 16) is within 5 levels below the
    creature and whose rarity is common."""
    money = (roll_money(template, rng) or 0) if template else max(1, level) * rng.randint(3, 8)
    items = []
    if catalog and rng.random() < ITEM_CHANCE:
        pool = [e for e, row in catalog.items()
                if (raw := row.get('raw') or {}).get('5') in LOOT_RARITIES
                and max(1, level - 5) <= int(raw.get('16') or 0) <= max(1, level)]
        if pool:
            items.append(rng.choice(sorted(pool)))
    return money, items


class Corpses:
    def __init__(self, gameplay, rng=random):
        self.g = gameplay
        self.s = gameplay.s
        self.rng = rng
        self.corpses = {}

    def reset(self):
        for corpse in self.corpses.values():
            if corpse.get('timer'):
                corpse['timer'].cancel()
        self.corpses = {}

    def on_kill(self, guid, mob, lifetime=None):
        """Keep the dead creature as a lootable corpse instead of removing it, for CORPSE_SECONDS
        or `lifetime` (the creature's respawn time) when that is shorter."""
        self.s.send(wire.UNIT_DEAD, wire.build_unit_dead(guid, mob['pos']))
        seconds = min(CORPSE_SECONDS, lifetime) if lifetime else CORPSE_SECONDS
        timer = self.s.server.loop.call_later(seconds, self.despawn, guid)
        self.corpses[guid] = dict(pos=mob['pos'], name=mob.get('name', ''), timer=timer,
                                  lifetime=seconds, loot=self.roll(guid, mob),
                                  personal=mob.get('entry') in personal_proto.WORLD_BOSSES)
        return self.corpses[guid]

    def roll(self, guid, mob):
        """The corpse's loot dict for this hero (quest items only while their quests need them)."""
        catalog = getattr(self.s.server, 'item_catalog', {})
        level = mob.get('level', 1)
        template = getattr(self.g, 'templates', {}).get(mob.get('entry'))
        quests = getattr(self.g, 'quests', None)
        tables = server_tables.load_server_tables(self.s.server)
        allowed = quests.wants_item if quests is not None else None
        # a legend creature (dungeon_mode.py) rolls its own rows at its own level
        rolled = roll_table_loot(tables, template, mob.get('loot_level', level), catalog, self.rng, allowed)
        twin = getattr(self.g, 'templates', {}).get(mob.get('twin'))
        if twin is not None and quests is not None:   # the twin's quest items (Nacher 3542: Lava Core)
            wanted = lambda e: e in quests.quest_items and quests.wants_item(e)
            quest_drop = roll_table_loot(tables, twin, int(twin['raw'].get('4') or level), catalog, self.rng, wanted)
            quest_items = [st for st in (quest_drop or (0, []))[1] if wanted(st[0])]
            if quest_items:
                money, stacks = rolled or (0, [])
                rolled = money, (stacks + quest_items)[:proto.MAX_ITEMS]
        if mob.get('legend'):
            extra = legend_loot(tables, mob, self.s, catalog, self.rng, allowed, template)
            if extra:
                money, stacks = rolled or (0, [])
                rolled = money, (stacks + extra)[:proto.MAX_ITEMS]
        prefixes = []
        if rolled is not None:
            money, stacks = rolled
            items, counts = [e for e, _ in stacks], [c for _, c in stacks]
            prefixes = [server_tables.roll_prefix(tables, e, self.rng) for e in items]
            source = 'table'
        else:
            money, items = roll_loot(level, catalog, self.rng, template)
            counts = [1] * len(items)
            source = 'invented'
            crafting = getattr(self.g, 'crafting', None)
            if (BEASTS.search(mob.get('name', '')) and crafting is not None and FUR_PROFESSION in crafting.known()
                    and len(items) < proto.MAX_ITEMS and self.rng.random() < FUR_CHANCE):
                items.append(FUR)
                counts.append(1)
        log.info('%s %s (%#x, entry %s, level %d) loot [%s]: money %d, items %s', self.s.peer,
                 mob.get('name', ''), guid, mob.get('entry'), level, source, money,
                 [(e, c, p) if p else (e, c) for e, c, p in zip(items, counts, prefixes + [0] * len(items))])
        return dict(money=money, items=list(items), counts=list(counts), prefixes=prefixes or [0] * len(items))

    def share(self, guid, corpse):
        """A group member killed this creature: our copy dies and shows their corpse's loot."""
        mob = self.g.creatures.pop(guid, None)
        if mob is None or guid in self.corpses or self.g.closed or not self.s.world_ready:
            return
        if self.g.target == guid:
            self.g.target = 0
        self.s.send(wire.UNIT_DEAD, wire.build_unit_dead(guid, mob['pos']))
        timer = self.s.server.loop.call_later(corpse['lifetime'], self.despawn, guid)
        self.corpses[guid] = dict(corpse, pos=mob['pos'], timer=timer)
        if corpse.get('personal'):          # personal loot: every member rolls their own
            self.corpses[guid]['loot'] = self.roll(guid, mob)
        if mob.get('respawn'):
            self.g.dead_until[guid] = time.monotonic() + mob['respawn']

    def despawn(self, guid):
        corpse = self.corpses.pop(guid, None)
        if corpse is None:
            return
        if corpse.get('timer'):
            corpse['timer'].cancel()
        if not self.g.closed and self.s.world_ready:
            self.s.send(0x009c, build_object_remove(guid))

    def _near(self, guid):
        corpse = self.corpses.get(guid)
        if corpse is None or math.dist(self.s.hero_pos, corpse['pos']) > LOOT_RANGE:
            return None
        return corpse

    def _looter(self):
        return ch.wire_guid(self.s.selected_guid)

    def contents(self, corpse):
        catalog = getattr(self.s.server, 'item_catalog', {})
        loot = corpse['loot']
        counts = loot.get('counts') or [1] * len(loot['items'])
        prefixes = loot.get('prefixes') or [0] * len(loot['items'])
        out = []
        for entry, count, prefix in zip(loot['items'], counts, prefixes):
            if entry is not None:
                raw = (catalog.get(entry) or {}).get('raw') or {}
                out.append((entry, raw, count, self._prefix(prefix, raw)))
        return out

    def _prefix(self, prefix, raw):
        return server_tables.prefix_stats(server_tables.load_server_tables(self.s.server), prefix, raw)

    def open(self, guid, opening=True):
        corpse = self._near(guid)
        if not opening or corpse is None:
            return
        # Taken items leave gaps while a window is open (the client removes by slot); a fresh
        # open renumbers what is left, unless group rolls (group_loot.py) hold slot numbers.
        loot = corpse['loot']
        counts = loot.get('counts') or [1] * len(loot['items'])
        prefixes = loot.get('prefixes') or [0] * len(loot['items'])
        if not loot.get('rolls'):
            loot['counts'] = [c for e, c in zip(loot['items'], counts) if e is not None]
            loot['prefixes'] = [p for e, p in zip(loot['items'], prefixes) if e is not None]
            loot['items'] = [e for e in loot['items'] if e is not None]
        from . import group_loot
        group_loot.of(self.s).on_open(guid, corpse)
        slots = [i for i, e in enumerate(loot['items']) if e is not None]
        self.s.send(proto.LOOT_PRIZES, proto.build_loot_prizes(guid, loot['money'], self.contents(corpse),
                                                               slots=slots))

    def give(self, entry, count, prefix=0):
        """Put a looted stack in the bag (0x0094 item create); False when it does not fit."""
        raw = (getattr(self.s.server, 'item_catalog', {}).get(entry) or {}).get('raw') or {}
        try:
            item = self.s.db.add_item(self.s.selected_guid, entry, count, prefix=prefix)
        except (OverflowError, ValueError) as exc:
            log.info('%s loot pickup failed: %s', self.s.peer, exc)
            return False
        if not self.s.inventory_initialized:
            self.s.send(0x0ac8, self.s.inventory_header())
            self.s.inventory_initialized = True
        self.s.send(0x0094, build_item_object_create(item['guid'], entry, count, item['slot'], raw=raw,
                                                     prefix=self._prefix(prefix, raw)))
        return True

    def pickup(self, guid, slot):
        """Slot proto.MONEY_SLOT (-1, DlgLoot::PickMoney) takes the money [C]; other slots outside
        the item list are treated the same way [I]."""
        corpse = self._near(guid)
        if corpse is None:
            return
        npcs = self.g.npcs
        loot = corpse['loot']
        from . import group_loot
        if group_loot.of(self.s).blocks_pickup(guid, corpse, slot):
            return
        if 0 <= slot < len(loot['items']) and loot['items'][slot] is not None:
            entry = loot['items'][slot]
            count = (loot.get('counts') or [1] * len(loot['items']))[slot]
            prefix = (loot.get('prefixes') or [0] * len(loot['items']))[slot]
            if not self.give(entry, count, prefix):
                return
            loot['items'][slot] = None
            self.s.send(proto.LOOT_ITEM_REMOVE, proto.build_loot_item_remove(guid, slot, self._looter()))
            log.info('%s looted entry %d x%d from %#x', self.s.peer, entry, count, guid)
        elif 0 <= slot < len(loot['items']):
            return                                  # a group member took it first
        elif loot['money']:
            npcs.set_money(npcs.money() + loot['money'])
            log.info('%s looted %d money from %#x', self.s.peer, loot['money'], guid)
            loot['money'] = 0
            self.s.send(proto.LOOT_ITEM_REMOVE,
                        proto.build_loot_item_remove(guid, proto.MONEY_SLOT, self._looter()))


def handlers(session) -> dict:
    """C2S loot requests for WorldSession's dispatch table (no-ops without gameplay)."""
    def corpses():
        game = session.gameplay
        return game.corpses if game is not None and session.world_ready else None

    def route(guid):
        """Static-object guids (high word 0x12) are gather nodes (gathering.py)."""
        target = corpses()
        if target is not None and session.gameplay.quests.objects.owns(guid):
            return session.gameplay.quests.objects
        if target is not None and guid >> 32 == 0x12:
            return session.gameplay.gathering
        return target

    def body(payload):
        guid, opening = proto.parse_loot_body(payload)
        target = route(guid)
        if target is not None:
            target.open(guid, opening)

    def pickup(payload):
        guid, slot = proto.parse_pickup(payload)
        target = route(guid)
        if target is not None:
            target.pickup(guid, slot)

    from . import personal_loot
    return {proto.LOOT_BODY: body, proto.PICKUP_ITEM: pickup, **personal_loot.handlers(session)}
