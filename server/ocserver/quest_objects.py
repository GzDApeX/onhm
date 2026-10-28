"""Quest objects: the type-6 static objects quest objectives name (Stone piles for "Strengthen the
Wall", the Eristar fires, cages, barrels) and the type-7 ones that give and take quests (boards,
letters, corpses: staticobject_quest_starter/_finisher). Wire layouts: protocol/staticobject.py (create, tap ->
spell cast, loot routing, SOUpdateState), protocol/loot.py and protocol/quest.py.

Data: quests.json `objects` (game_data.build_quest_data): staticobject_proto rows the quests name
(quests.tbl col 59+i) with every staticobject_spawns row of them; what they yield is the APK's
object loot (server_tables `loot.object`), as for gather nodes.

Client [C]: a type-7 object with a giver status (0x0454 answers its 0x0443 like an NPC's,
StaticObject::SetGiverStatus @0x100146b70) sends 0x0442 when tapped (Hero::StartInteractive), so
quests.py serves it as a giver keyed -proto. StaticObject::CanInteractive @0x100146d90 lets a type-6 object be tapped only while
StaticObject::IsHeroQuestRelation @0x100146d4c finds its entry in the hero's static-object quest
objectives (Hero::HasQuestObjective @0x100116e4c, type 0x12), which S2C 0x0450 / 0x0451 add and
remove (quests.py). Tapping it (Hero::StartInteractive @0x1001126f8) casts its proto col 12 spell
when the hero knows it, else uses a bag item whose use spell it is (C2S 0x031B), else nothing.
Gather Normal 1 / Gather Mine 2 are in every start kit; quest spells (2226 "Quest_578_OBJ 1") are
sent by quests.teach_use_spells; item spells come with the quest's source item (6707 Carpent
Toolkit -> 6027).

Flow [I]: the cast (C2S 0x0247 spell + object guid, or 0x031B with the item) shows the spell's
cast bar (spell_new col 16 ms, col 26 visual), then SpellGo. A collect-from object then opens the
loot window (0x0304) with its loot rolled for this hero (quest items only while a quest needs
them); a use objective counts (0x044E) and the object shows "opened" (0x009F) for this hero
until its respawn time (proto col 16 s) has passed. Each hero has its own copy of the objects
(guid 0x12 << 32 | GUID_BASE + spawn id), shown within the creature spawn radius.
"""
import logging
import math
import random

from . import server_tables
from .protocol import character as ch, spell
from .protocol import loot as loot_proto
from .protocol import staticobject as so
from .protocol.item import build_object_remove

log = logging.getLogger(__name__)

GUID_BASE = 0x200000        # between gathering's 0x100000 points and travel's 0x400000 stones
REACH_SLACK = 4.0           # [I] the client walks into range first; this only rejects stale taps
DEFAULT_REACH = 2.0         # [C] range 0 becomes 200 cm (StartAutoInteractive)
MAX_CAST_MS = 10_000
QUEST_OBJECT = 6            # [C] the type CanInteractive asks the quest objectives about
GIVER_REACH = 20.0          # [I] as npcs.INTERACT_RANGE


def load_objects(server):
    from .quests import load_quest_data
    return {int(k): v for k, v in load_quest_data(server).get('objects', {}).items()}


def item_spells(server):
    """{item entry: its use spell (items col 58)} over the item catalog, cached on the server."""
    spells = getattr(server, 'quest_item_spells', None)
    if spells is None:
        catalog = getattr(server, 'item_catalog', {}) or {}
        spells = server.quest_item_spells = {
            entry: int((row.get('raw') or {}).get('58') or 0) for entry, row in catalog.items()
            if int((row.get('raw') or {}).get('58') or 0)}
    return spells


def object_spell(server, quest, obj, i):
    """The spell objective i is done with at object `obj`: quests.tbl col 67+i, else the object's
    own tap spell (proto col 12)."""
    return int(quest.get('object_spells', {}).get(str(i)) or (load_objects(server).get(obj) or {}).get('spell') or 0)


def is_object_guid(guid):
    return guid >> 32 == so.GUID_HIGH and GUID_BASE < guid & 0xffffffff < GUID_BASE * 2


class QuestObjects:
    def __init__(self, gameplay, rng=random):
        self.g = gameplay
        self.s = gameplay.s
        self.rng = rng
        self.kinds = load_objects(self.s.server)
        self.spawns = [dict(id=sid, entry=entry, map=map_id, pos=(x, y, z))
                       for entry, kind in self.kinds.items() for sid, map_id, x, y, z, _ in kind['spawns']]
        self.shown = {}             # guid -> spawn dict
        self.loot = {}              # guid -> [[entry, count] | None] rolled for this hero
        self.used_until = {}        # guid -> loop time the object is closed again
        self.casting = None

    def reset(self):
        self.shown.clear()
        self.loot.clear()
        self.casting = None

    def owns(self, guid):
        return guid in self.shown

    def now(self):
        return self.s.server.loop.time()

    def guid(self, spawn):
        return so.static_guid(GUID_BASE + spawn['id'])

    def state(self, guid):
        return so.STATE_OPENED if self.used_until.get(guid, 0) > self.now() else so.STATE_CLOSED

    def show(self, spawn):
        kind = self.kinds[spawn['entry']]
        guid = self.guid(spawn)
        self.shown[guid] = spawn
        self.s.send(0x0094, so.build_static_object_create(
            guid, spawn['entry'], kind['display'], spawn['map'], spawn['pos'], kind['type'], kind['spell'],
            range_cm=kind['range_cm'], state=self.state(guid)))

    def refresh(self):
        """Gameplay refresh hook (every 3 s): show the quest objects near the hero, close used ones
        whose time is up, drop far ones."""
        if not self.spawns:
            return
        pos = self.s.hero_pos
        radius = self.s.cfg.gameplay_spawn_radius
        now = self.now()
        for guid, until in list(self.used_until.items()):
            if until <= now:
                del self.used_until[guid]
                self.loot.pop(guid, None)
                if guid in self.shown:
                    self.s.send(0x009f, so.build_so_update_state(guid, so.STATE_CLOSED))
        for guid, spawn in list(self.shown.items()):
            if spawn['map'] != self.s.map_id or math.dist(pos, spawn['pos']) > radius * 2:
                del self.shown[guid]
                self.s.send(0x009c, build_object_remove(guid))
        for spawn in self.spawns:
            if (spawn['map'] == self.s.map_id and self.guid(spawn) not in self.shown
                    and math.dist(pos, spawn['pos']) <= radius):
                self.show(spawn)

    # -- quest givers ----------------------------------------------------------------
    def giver(self, guid, near=False):
        """A shown quest-giver object (type 7 boards and letters) as {'entry': -proto, 'pos'}, the
        key quests.json uses for staticobject_quest_starter/_finisher; `near` also checks reach."""
        spawn = self.shown.get(guid)
        if spawn is None or self.kinds[spawn['entry']]['type'] == QUEST_OBJECT:
            return None
        if near and math.dist(self.s.hero_pos, spawn['pos']) > GIVER_REACH:
            log.info('%s quest object %#x out of reach', self.s.peer, guid)
            return None
        return dict(entry=-spawn['entry'], pos=spawn['pos'])

    def givers(self):
        return [(guid, self.giver(guid)) for guid in self.shown if self.giver(guid) is not None]

    # -- using -----------------------------------------------------------------------
    def reach(self, spawn):
        kind = self.kinds[spawn['entry']]
        return (kind['range_cm'] / 100 if kind['range_cm'] else DEFAULT_REACH) + REACH_SLACK

    def check(self, entry, guid):
        """(error code or None, spawn) for a cast of `entry` at quest object `guid`."""
        spawn = self.shown.get(guid)
        quests = self.g.quests
        if spawn is None or self.state(guid) != so.STATE_CLOSED or not quests.object_wanted(spawn['entry']):
            return spell.INVALID_TARGET, spawn
        if entry not in self.spells_for(spawn['entry']):
            return spell.INVALID_TARGET, spawn
        if math.dist(self.s.hero_pos, spawn['pos']) > self.reach(spawn):
            return spell.OUT_OF_RANGE, spawn
        return None, spawn

    def spells_for(self, obj):
        quests = self.g.quests
        return {object_spell(self.s.server, quests.quests[qid], o, i) for qid in quests.active
                for o, i in quests.objects_of(qid).items() if o == obj} | {self.kinds[obj]['spell']}

    def cast(self, entry, guid):
        """C2S 0x0247 (or a quest item's use) at a quest object."""
        if self.g.casting:
            return self.g.fail(entry, spell.CASTING)
        code, spawn = self.check(entry, guid)
        if code:
            log.info('%s quest object cast %d at %#x refused: %#x', self.s.peer, entry, guid, code)
            return self.g.fail(entry, code)
        raw = (self.g.spells.get(entry) or {}).get('raw') or {}
        cast_ms = max(0, min(MAX_CAST_MS, int(raw.get('16') or 0)))
        visual = (self.g.spells.get(entry) or {}).get('visual_id', 0)
        hero = ch.wire_guid(self.s.selected_guid)
        self.s.send(0x024a, spell.build_spell_start(hero, entry, cast_ms, visual, guid, spawn['pos']))
        self.g.casting = True
        self.casting = guid

        def complete():
            self.g.casting = False
            self.casting = None
            if not self.g.closed and self.s.world_ready:
                self.finish(entry, guid, visual)
        if cast_ms:
            self.g.cast_timer = self.s.server.loop.call_later(cast_ms / 1000, complete)
        else:
            complete()
        return True

    def finish(self, entry, guid, visual):
        code, spawn = self.check(entry, guid)
        if code:
            log.info('%s quest object %#x failed at the end: %#x', self.s.peer, guid, code)
            return self.g.fail(entry, code)
        hero = ch.wire_guid(self.s.selected_guid)
        self.s.send(0x024b, spell.build_spell_go(hero, entry, visual, guid, spawn['pos']))
        obj = spawn['entry']
        if self.g.quests.use_object(obj):
            self.close(guid)
            log.info('%s used quest object %d (%#x)', self.s.peer, obj, guid)
            return True
        loot = self.loot.get(guid)
        if loot is None:
            tables = server_tables.load_server_tables(self.s.server)
            loot = self.loot[guid] = self.roll(tables, obj)
        self.open(guid)
        log.info('%s opened quest object %d (%#x): %s', self.s.peer, obj, guid, loot)
        return True

    def roll(self, tables, obj):
        """The object's APK loot rows for this hero (quest items only while needed); an object
        whose rows roll nothing a quest wants still gives one of the wanted items [I], so a tap
        never comes up empty for the quest it is there for."""
        from .quests import goals
        quests = self.g.quests
        out = []
        for fid in (tables.get('loot') or {}).get('object', {}).get(str(obj), ()):
            feature = tables['loot_features'].get(str(fid))
            if feature is not None:
                out += [[e, c] for e, c in server_tables.roll_feature(feature, self.rng, quests.wants_item)]
        wanted = [goal[1] for qid in quests.active for o, i in quests.objects_of(qid).items()
                  if o == obj for goal in [goals(quests.quests[qid])[i]]
                  if goal[0] == 'collect' and quests.wants_item(goal[1])]
        if wanted and not any(e in wanted for e, _ in out):
            out.append([wanted[0], 1])
        return out

    def close(self, guid):
        kind = self.kinds[self.shown[guid]['entry']]
        self.used_until[guid] = self.now() + max(5, kind.get('respawn') or 30)
        self.s.send(0x009f, so.build_so_update_state(guid, so.STATE_OPENED))

    # -- loot window -----------------------------------------------------------------
    def contents(self, guid):
        catalog = getattr(self.s.server, 'item_catalog', {})
        return [(entry, (catalog.get(entry) or {}).get('raw') or {}, count) for entry, count in self.loot[guid]]

    def open(self, guid, opening=True):
        if not opening or self.loot.get(guid) is None or self.state(guid) != so.STATE_CLOSED:
            return
        self.loot[guid] = [line for line in self.loot[guid] if line is not None]
        self.s.send(loot_proto.LOOT_PRIZES, loot_proto.build_loot_prizes(guid, 0, self.contents(guid)))
        if not self.loot[guid]:
            self.close(guid)

    def pickup(self, guid, slot):
        loot = self.loot.get(guid)
        spawn = self.shown.get(guid)
        if (loot is None or spawn is None or not 0 <= slot < len(loot) or loot[slot] is None
                or math.dist(self.s.hero_pos, spawn['pos']) > self.reach(spawn) + 10):
            return
        entry, count = loot[slot]
        if not self.g.quests.give(entry, count):
            return
        loot[slot] = None
        self.s.send(loot_proto.LOOT_ITEM_REMOVE,
                    loot_proto.build_loot_item_remove(guid, slot, ch.wire_guid(self.s.selected_guid)))
        log.info('%s took %d x%d from quest object %#x', self.s.peer, entry, count, guid)
        self.g.quests.sync_items()
        if all(line is None for line in loot):
            self.close(guid)

    # -- quest items -------------------------------------------------------------------
    def use_item(self, row, target):
        """C2S 0x031B of a bag item whose use spell an active quest needs: at a quest object
        (the target, else the nearest wanted one in reach), or a cast objective at the target.
        True when handled."""
        entry = item_spells(self.s.server).get(row['entry_id'])
        quests = self.g.quests
        if entry and self.creates(entry):
            return self.create_item(entry)
        if not entry or entry not in quests.use_spells():
            return False
        guid = target if target in self.shown else None
        if guid is None:
            near = sorted((math.dist(self.s.hero_pos, sp['pos']), g) for g, sp in self.shown.items()
                          if entry in self.spells_for(sp['entry']) and quests.object_wanted(sp['entry'])
                          and math.dist(self.s.hero_pos, sp['pos']) <= self.reach(sp))
            guid = near[0][1] if near else None
        if guid is not None:
            self.cast(entry, guid)
            return True
        return self.cast_at_creature(entry, target)

    def cast_at_creature(self, entry, target):
        """A quest item's spell for a cast objective (Lizard Lasso at a chameleon): cast bar, then
        SpellGo and the count."""
        if self.g.casting:
            return self.g.fail(entry, spell.CASTING)
        hero = ch.wire_guid(self.s.selected_guid)
        target = target or self.g.target
        mob = self.g.creatures.get(target)
        if target and target != hero and mob is None:
            return self.g.fail(entry, spell.INVALID_TARGET)
        point = mob['pos'] if mob else self.s.hero_pos
        raw = (self.g.spells.get(entry) or {}).get('raw') or {}
        cast_ms = max(0, min(MAX_CAST_MS, int(raw.get('16') or 0)))
        visual = (self.g.spells.get(entry) or {}).get('visual_id', 0)
        self.s.send(0x024a, spell.build_spell_start(hero, entry, cast_ms, visual, target or hero, point))
        self.g.casting = True

        def complete():
            self.g.casting = False
            if not self.g.closed and self.s.world_ready:
                self.s.send(0x024b, spell.build_spell_go(hero, entry, visual, target or hero, point))
                self.g.quests.on_cast(entry, target)
        if cast_ms:
            self.g.cast_timer = self.s.server.loop.call_later(cast_ms / 1000, complete)
        else:
            complete()
        return True

    def creates(self, entry):
        """[(item, count)] quest items spell `entry` makes (quests.json `creates`, a "Create Item"
        effect) that an active quest still needs."""
        from .quests import load_quest_data
        made = (load_quest_data(self.s.server).get('creates') or {}).get(str(entry)) or {}
        quests = self.g.quests
        return [(item, count) for item, count in made.get('makes', ())
                if item in quests.quest_items and quests.wants_item(item)]

    def create_item(self, entry):
        """A quest item whose use spell makes another (Note of Lytton 3020 -> Red-Handed Name List
        3019 for "Question the Traitor" 105): cast bar on the hero, then SpellGo and the item."""
        if self.g.casting:
            return self.g.fail(entry, spell.CASTING)
        hero = ch.wire_guid(self.s.selected_guid)
        raw = (self.g.spells.get(entry) or {}).get('raw') or {}
        cast_ms = max(0, min(MAX_CAST_MS, int(raw.get('16') or 0)))
        visual = (self.g.spells.get(entry) or {}).get('visual_id', 0)
        self.s.send(0x024a, spell.build_spell_start(hero, entry, cast_ms, visual, hero, self.s.hero_pos))
        self.g.casting = True

        def complete():
            self.g.casting = False
            if self.g.closed or not self.s.world_ready:
                return
            self.s.send(0x024b, spell.build_spell_go(hero, entry, visual, hero, self.s.hero_pos))
            for item, count in self.creates(entry):
                if self.g.quests.give(item, count):
                    log.info('%s spell %d made quest item %d x%d', self.s.peer, entry, item, count)
            self.g.quests.sync_items()
        if cast_ms:
            self.g.cast_timer = self.s.server.loop.call_later(cast_ms / 1000, complete)
        else:
            complete()
        return True
