"""The hero's world: creatures around the hero (spawns, respawns, refresh), hits and heals, kills,
XP and corpses; it owns the per-hero combat, spellcast, quest and NPC objects. Wire shapes are cited
in the protocol modules.

[I server policies] starter spell selection, simplified damage/healing, range,
cast timing from spell_new col16, nearby English-name wildlife selection
(NPC templates excluded by data, npcs.py),
level/HP from creature_proto col4/7. These are not full game simulation rules.
Kills grant [I] XP (progression.py), leave a lootable corpse (loot.py) and count for quests (quests.py).
Killed spawn-point creatures come back at their spawn point after creature_proto col 19 seconds
(respawn_seconds); idle ones with a wander radius roam around it, ones with a patrol route walk
it (combat.py, routes from the APK's way_points). Quest-phased creatures (creature_visibleifquest)
show only in the hero's phase (shown()). Recipe casts craft (crafting.py); gather spells at ore/herb nodes gather (gathering.py). Creature aggro/chase/melee and hero death live in combat.py. Hits and heals
send 0x0256 floating numbers (result codes confirmed in Unit::HandleCombatLogString;
no crits, misses or resists yet).
"""
import math
import random
import logging
import re
import time
from pathlib import Path

from . import progression, server_tables
from .npcs import Npcs
from . import dungeon_mode
from .combat import SWING_SECONDS, CreatureAI, creature_damage, damage_curve
from .creature_spells import CreatureSpells
from .loot import Corpses
from .quests import Quests
from .spellcast import SpellCaster
from .spells import AUTO_ATTACK, SpellBook
from .talents import Talents
from .crafting import Crafting
from .gathering import GATHER_SPELLS, Gathering, is_node_guid
from .protocol import character as ch, spell, world
from .protocol.creature import build_creature_create
from .protocol.item import build_object_remove

# [C data] actual IDs/names/class skillsets in spell_new; [I] starter loadout policy.
STARTERS = {1: (5233, 5235, 5238), 2: (5000, 5002, 5012), 3: (5692, 5695, 5706), 4: (5460, 5463, 5470)}
SUPPORTED = {5, *(entry for entries in STARTERS.values() for entry in entries)}
HEALS = {5470}
# [I data] creature_proto col 6 is the creature's reaction to heroes: 0 aggressive (Black Wolf,
# Stone Hand Bandit, Goblin Archer, Lake Crocodile), 1 friendly (every flagged NPC, guards, monks,
# horses, sailors), 2 passive until hit (rabbits, frogs, Surly Chicken, Goblin Miner, Timber
# Wolf, dummies). Hostile spawns used to be picked by English name (wolf|boar|...), which left
# 10k+ shipped rows (goblins, bandits, "Weaver" spiders, undead) unspawned and spawned friendly
# "Tamed Wolf"/"Captured Boar" as enemies. See docs/WORLD_AUDIT.md.
AGGRESSIVE, FRIENDLY, PASSIVE = 0, 1, 2
# [I data] GM/test/script templates: "Elf Test", "cast_born_skill_npc", "Create BOSS Judgement Jail",
# "*Niger_triger", "#play sound"; lower-case identifiers ("lava_fog", "nianbeast") are internal
# names that never got an English name. Dummies keep their "Dummy_Phy" names and still spawn.
SCRIPT_NAME = re.compile(r'^[#*]|\btest\b|test_|_test|judg(e)?ment|tri?gger', re.I)
INTERNAL_NAME = re.compile(r'^[a-z0-9_#]+$')
# [I policy] Training dummies (13 templates, 44 shipped spawns) spawn like wildlife, and refill
# to full HP instead of dying so they can be hit indefinitely. They stay at 0 for a moment first:
# the target bar (DlgHUD::Update @0x10022fd74, frame from fields 7/8) only redraws per frame, so
# an instant refill hid every hit that emptied the bar.
DUMMY = re.compile(r'dummy', re.I)
# [I policy] Dungeon instances also leave out these script helpers (on top of is_script_template)
# (invisible judges, bug pillars, crystals) named like these. Energy balls / cores and the sleeping
# survivors are real parts of their dungeons now (dungeon_scripts.py).
SCRIPTED = re.compile(r'judgment|summon_|crystal$', re.I)
DUMMY_REFILL_SECONDS = 3.0
# [C data] creature_proto col 7 HP reaches 500000 (dummy 4275); keep a sanity cap above that.
MAX_CREATURE_HP = 10_000_000
# [I data] creature_proto col 19 (= col 20 on all but 21 rows) as the respawn time in seconds:
# 180 on 81% of templates, 90 for Prairie Wolf 756, 36000+ for bosses and quest spirits, 1 for
# dummies and scripted NPCs. [I policy] clamped to RESPAWN_RANGE; missing or 0 -> the default.
RESPAWN_DEFAULT_SECONDS = 180.0
RESPAWN_RANGE = (10.0, 86400.0)
MAX_WANDER_RADIUS = 20.0    # [I] sanity cap; creature_spawns col 27 tops out at 20


def respawn_seconds(template):
    value = float((template.get('raw') or {}).get('19') or 0) or RESPAWN_DEFAULT_SECONDS
    return max(RESPAWN_RANGE[0], min(RESPAWN_RANGE[1], value))


def wander_radius(spawn):
    """creature_spawns col 27 when col 7 (movement type) is 1, else 0 (stands still)."""
    if not spawn or spawn.get('move') != 1:
        return 0.0
    radius = float(spawn.get('wander') or 0)
    return max(0.0, min(MAX_WANDER_RADIUS, radius)) if math.isfinite(radius) else 0.0
log = logging.getLogger(__name__)


def load_spell_book(server, raw_spells):
    """skills.json beside gameplay.json (spell_data.py), cached on the server. Without it the
    class kits fall back to the legacy STARTERS prototype."""
    book = getattr(server, 'spell_book', None)
    if book is None:
        cfg = getattr(server, 'cfg', None)
        path = Path(cfg.gameplay_data_path).with_name('skills.json') if cfg else Path('missing')
        book = server.spell_book = SpellBook.load(path, raw_spells)
    return book


def festival(template):
    """[I data] creature_proto col 64: the festival (tables/festival id) a creature belongs to, 0 for
    none. The client never reads the festival table ([C] DatabaseMgr::GetTable<Festival> @0x100b2eba0
    has no callers in code), so which events run is server policy (cfg.active_festivals)."""
    return FESTIVAL_OF.get(template.get('id'), int((template.get('raw') or {}).get('64') or 0))


# [I data] creatures whose festival column is a test row: Smart Amy (514 "Test - No Use") carries the
# Mid-Autumn quiz menu (chat menu 500037), so she stands for Mid Autumn (festival_games.py).
FESTIVAL_OF = {512896: 507}


def reaction(template):
    """creature_proto col 6 (AGGRESSIVE / FRIENDLY / PASSIVE); missing reads as aggressive."""
    return int((template.get('raw') or {}).get('6') or 0)


def is_script_template(template):
    """GM/test/trigger templates that the shipped spawn table still places (see SCRIPT_NAME), and
    invisible (empty-model) helpers without NPC flags. Flagged invisible NPCs stay (tower
    switches on map 23 carry interaction flags)."""
    name = (template.get('name') or '').strip()
    if DUMMY.search(name):
        return False
    if SCRIPT_NAME.search(name) or INTERNAL_NAME.match(name):
        return True
    return bool(template.get('invisible') and not int((template.get('raw') or {}).get('11') or 0))


def active_spawns(data, festivals, extra=()):
    """Spawn rows (plus `extra`: quests.json quest spawns) minus creatures of festivals that are
    not running and script/test templates (shared by wildlife and NPCs)."""
    off = {t['id'] for t in data['creatures']
           if (festival(t) and festival(t) not in festivals) or is_script_template(t)}
    return [r for r in [*data['spawns'], *extra] if r['entry'] not in off]


class Gameplay:
    def __init__(self, session, data):
        self.s = session
        from .quests import load_quest_data
        extra = load_quest_data(session.server).get('spawns', ())
        data = dict(data, spawns=active_spawns(data, set(session.cfg.active_festivals), extra))
        self.spells = {r['id']: r for r in data['spells']}
        self.templates = {r['id']: r for r in data['creatures']}
        self.spawns = data['spawns']
        self.graveyards = data.get('graveyards', [])
        self.skillsets = data.get('class_skillsets', {})
        self.creatures = {}
        self.cooldowns = {}
        self.known = set()
        self.start_spells = frozenset()
        self.tables = server_tables.load_server_tables(session.server)
        self.target = 0
        self.manual_serial = 0x80000000
        self.refresh_timer = None
        self.cast_timer = None
        self.dead_until = {}
        self.casting = False
        self.closed = False
        self.ready_at = 0
        self.npcs = Npcs(session, data)
        self.combat = CreatureAI(self)
        self.creature_spells = CreatureSpells(self)
        self.corpses = Corpses(self)
        self.quests = Quests(self)
        self.book = load_spell_book(session.server, self.spells)
        self.talents = Talents(self)
        self.caster = SpellCaster(self)
        self.crafting = Crafting(self)
        self.gathering = Gathering(self)

    def reset(self):
        for timer in (self.refresh_timer, self.cast_timer):
            if timer:
                timer.cancel()
        self.refresh_timer = self.cast_timer = None
        swings = getattr(self, '_autoattack', None)
        if swings is not None:
            swings.stop(notify=False)                 # map change / logout ends auto attack
        self.creatures.clear()
        self.target = 0
        self.casting = False
        self.dead_until.clear()
        self.ready_at = 0
        self.closed = False
        self.npcs.reset()
        self.combat.reset()
        self.creature_spells.reset()
        self.corpses.reset()
        self.quests.reset()
        self.caster.reset()
        self.crafting.reset()
        self.gathering.reset()
        self.s.travel.reset()

    def close(self):
        self.reset()
        self.closed = True

    def kit(self):
        """[I] Spells the hero knows now: the class kit for its level and talents (spells.py)."""
        klass = self.s.selected_row['class']
        level = self.s.hero_fields.get(ch.F_LEVEL, self.s.selected_row['level'])
        return self.book.kit(klass, level, self.talents.taught_spell_talents()) | self.start_spells

    def kit_order(self):
        """Kit spells in the class's line order (default action bar)."""
        lines = self.book.classes.get(self.s.selected_row['class'], {}).get('lines', ())
        return [r for line in lines for r in line['ranks'] if r in self.known]

    def refresh_kit(self):
        """Level or talent change: teach new ranks/lines (0x0257, which also swaps lower ranks
        on the action bar) and forget what left the kit (0x0258)."""
        if not self.book or not self.s.world_ready:
            return
        new = self.kit()
        for entry in sorted(new - self.known):
            self.s.send(0x0257, spell.build_spell_learn(entry))
        for entry in sorted(self.known - new):
            self.s.send(0x0258, spell.build_spell_forget(entry))
        self.known = new

    def prepare(self):
        guid, klass = self.s.selected_guid, self.s.selected_row['class']
        self.s.db.learn_spell(guid, 5)
        # Spells playercreateinfo gave this hero at creation (Gathering, Auto Shoot, Traveler's
        # Campfire, ...: session._apply_start_kit) stay known next to the class kit. Only heroes
        # created with the start kit have them saved.
        kit = server_tables.player_create(server_tables.load_server_tables(self.s.server),
                                          self.s.selected_row['race'], klass)
        self.start_spells = frozenset(set(kit['spells'] if kit else ()) & set(self.s.db.character_spells(guid, klass))
                                      & set(self.spells))
        items = {r['entry_id'] for r in self.s.db.list_items(guid)}
        saved = self.s.db.character_actions(guid)
        if self.book:
            self.talents.load()
            self.known = self.kit()
            # Bars saved with the older 5000-series kit: same-named spells of the live kit.
            for slot, (entry, kind, extra) in list(saved.items()):
                if kind == 0 and entry and entry not in self.known:
                    mapped = self.book.same_name_in_kit(entry, self.known)
                    if mapped:
                        saved[slot] = (mapped, kind, extra)
                        self.s.db.set_character_action(guid, slot, mapped, kind, extra)
            defaults = [AUTO_ATTACK] + [e for e in self.kit_order() if e != AUTO_ATTACK]
        else:
            for entry in STARTERS.get(klass, ()):
                if entry in self.spells:
                    self.s.db.learn_spell(guid, entry, klass)
            self.known = set(self.s.db.character_spells(guid, klass)) & set(self.spells) & SUPPORTED
            defaults = [5] + [entry for entry in STARTERS.get(klass, ()) if entry in self.known]
        actions = {slot: value for slot, value in saved.items()
                   if value[0] == 0 or (value[0] in self.known if value[1] == 0 else value[0] in items)}
        for slot, entry in enumerate(defaults[:6]):
            if slot not in actions:
                actions[slot] = (entry, 0, 0)
        for slot, entry in enumerate(defaults[1:7], start=6):
            if slot not in actions:
                actions[slot] = (entry, 0, 0)
        items = {r['entry_id'] for r in self.s.db.list_items(guid)}
        actions = {slot: value for slot, value in actions.items()
                   if value[0] == 0 or (value[0] in self.known if value[1] == 0 else value[0] in items)}
        skillsets = self.skillsets.get(str(klass), (0, 0, 0))
        if self.book:
            return spell.build_spell_init(sorted(self.known), actions=actions, skillsets=skillsets,
                                          used=self.talents.used_by_skillset(skillsets),
                                          talents=self.talents.learned)
        return spell.build_spell_init(sorted(self.known), actions=actions, skillsets=skillsets)

    def set_action(self, slot, entry, kind, extra):
        if not 0 <= slot < 42 or kind not in (0, 1) or not 0 <= extra <= 0xffff:
            return False
        if entry and kind == 0 and entry not in self.known:
            return False
        if entry and kind == 1 and entry not in {r['entry_id'] for r in self.s.db.list_items(self.s.selected_guid)}:
            return False
        self.s.db.set_character_action(self.s.selected_guid, slot, entry, kind, extra)
        return True

    def enter(self):
        if self.closed or not self.s.world_ready:
            return
        if self.refresh_timer:
            self.refresh_timer.cancel()
        self.quests.on_enter()
        self.refresh()
        self.combat.start()
        if self.book:
            self.caster.start()
            self.talents.send_points()

    def shown(self, entry):
        """creature_visibleifquest (server_tables.py): is this creature in the hero's phase?"""
        if str(entry) not in self.tables.get('visible_if_quest', {}):
            return True
        return server_tables.visible(self.tables, entry, self.quests.done_quests())

    def refresh(self):
        if self.closed or not self.s.world_ready:
            return
        pos = self.s.hero_pos
        radius = self.s.cfg.gameplay_spawn_radius
        for guid, mob in list(self.creatures.items()):
            if math.dist(pos, mob['pos']) > radius * 2 or (mob.get('ai') is None and not self.shown(mob['entry'])):
                self.s.send(0x009c, build_object_remove(guid))
                del self.creatures[guid]
        nearest = []
        now = time.monotonic()
        instance = getattr(self.s, 'instance', None)
        for row in self.spawns:
            template = self.templates.get(row['entry'])
            npc = self.npcs.is_npc_template(template) and not row.get('hostile') if template else False
            if row['map'] != self.s.map_id or template is None or npc or (
                    instance is not None and SCRIPTED.search(template['name'])) or not self.shown(row['entry']):
                continue
            if row.get('quest') and not any(self.quests.objective_open(q, i) for q, i in
                                            [(row['quest'], row['objective']), *row.get('also', ())]):
                continue                # quest spawns (quests.json): only while an objective is open
            guid = (0x40a << 32) | row['id']
            # dead in this instance, or held back by a dungeon script until its event (dungeon_scripts.py)
            if instance is not None and (guid in instance.dead or guid in getattr(instance, 'held', ())):
                continue
            point = (row['x'], row['y'], row['z'])
            distance = math.dist(pos, point)
            # A killed creature returns once its respawn time passed and its corpse is gone.
            if (distance <= radius and guid not in self.creatures and guid not in self.corpses.corpses
                    and self.dead_until.get(guid, 0) <= now):
                # zone_creature rare spawns are there with their chance; when absent they are
                # treated as dead for one respawn time and rolled again after it [I].
                if not server_tables.rare_spawn_present(self.tables, row['id'], random):
                    self.dead_until[guid] = now + respawn_seconds(template)
                    continue
                nearest.append((distance, row['id'], guid, template, point, row))
        for distance, _, guid, template, point, row in sorted(nearest):
            if len(self.creatures) >= self.s.cfg.gameplay_max_creatures:
                # [I policy] Keep the nearest spawns: a closer one (a respawn next to the hero after
                # a farther spawn took the slot its death freed) replaces the farthest idle natural
                # spawn, compared by spawn point so roaming cannot make them swap back and forth.
                idle = [(math.dist(pos, m['home']), g) for g, m in self.creatures.items()
                        if m.get('spawned') and m.get('ai') is None]
                far, evict = max(idle, default=(0, None))
                if evict is None or far <= distance:
                    break
                self.s.send(0x009c, build_object_remove(evict))
                del self.creatures[evict]
                if self.target == evict:
                    self.target = 0
                if len(self.creatures) >= self.s.cfg.gameplay_max_creatures:
                    break                 # over the limit with script adds (dungeon_scripts.py)
            self.add_creature(template['id'], point, guid, spawn=row)
            if self.dead_until.pop(guid, None) is not None:
                log.info('%s respawned %s (%#x) at %s', self.s.peer, template['name'], guid, point)
        self.npcs.refresh()
        self.quests.refresh()
        self.gathering.refresh()
        self.s.travel.refresh()
        self.refresh_timer = self.s.server.loop.call_later(3, self.refresh)

    @staticmethod
    def is_dummy(mob):
        return bool(DUMMY.search(mob['name']))

    def dummy_entries(self):
        return sorted(entry for entry, t in self.templates.items() if DUMMY.search(t['name']))

    def spawn_dummies(self, radius=8.0):
        """Place one of every dummy template in a circle around the hero. Clears the other
        visible creatures first; ignores the creature limit (a local policy, not a client cap)."""
        entries = self.dummy_entries()
        for guid in list(self.creatures):
            self.s.send(0x009c, build_object_remove(guid))
            del self.creatures[guid]
        self.target = 0
        x, y, z = self.s.hero_pos
        for i, entry in enumerate(entries):
            angle = 2 * math.pi * i / len(entries)
            self.add_creature(entry, (x + radius * math.cos(angle), y, z + radius * math.sin(angle)),
                              ignore_limit=True)
        return entries

    def add_creature(self, entry, pos=None, guid=None, *, replace_farthest=False, ignore_limit=False,
                     spawn=None):
        """`spawn` (a creature_spawns row) makes the creature respawn there after a kill and roam
        around it; GM and dummy spawns have none: they never come back and stand still."""
        if entry not in self.templates:
            raise ValueError('Unknown creature template. Use .mobs <name> to find an ID.')
        limit = self.s.cfg.gameplay_max_creatures
        if limit < 1:
            raise ValueError('Creature spawning is disabled by the local creature limit.')
        if len(self.creatures) >= limit and not ignore_limit:
            if not replace_farthest:
                raise ValueError('Local creature limit reached.')
            # [I policy] Explicit GM spawns take precedence over distant wildlife.
            farthest = max(self.creatures, key=lambda key: math.dist(self.s.hero_pos, self.creatures[key]['pos']))
            self.s.send(0x009c, build_object_remove(farthest))
            del self.creatures[farthest]
            if self.target == farthest:
                self.target = 0
        template = self.templates[entry]
        raw = template['raw']
        level = max(1, min(80, int(raw.get('4', 1))))
        hp = max(20, min(MAX_CREATURE_HP, int(raw.get('7', 100))))
        native = own_level = level
        stats = dungeon_mode.legend_twin(self.s, template) or template  # legend instances
        if stats is not template:                 # the legend twin's own numbers [C data]
            native = level = max(1, min(80, int(stats['raw'].get('4', 1))))
            hp = max(20, min(MAX_CREATURE_HP, int(stats['raw'].get('7', 100))))
        else:
            level, hp = dungeon_mode.creature_stats(self.s, level, hp)
        if pos is None:
            x, y, z = self.s.hero_pos
            pos = (x + 5, y, z)
        if not all(math.isfinite(v) for v in pos):
            raise ValueError('invalid creature location')
        if guid is None:
            self.manual_serial += 1
            guid = (0x40a << 32) | self.manual_serial
        self.creatures[guid] = dict(entry=entry, name=template['name'], pos=pos, hp=hp, max_hp=hp, level=level,
                                    home=pos, wander=wander_radius(spawn),
                                    patrol=server_tables.route(self.tables, (spawn or {}).get('route'),
                                                               self.s.map_id),
                                    respawn=respawn_seconds(template) if spawn else 0.0,
                                    spawned=spawn is not None, passive=reaction(template) == PASSIVE)
        mob = self.creatures[guid]
        mob['rank'] = int(raw.get('3', 0) or 0)
        mob['dmg'] = creature_damage(self.damage_curve(), stats, level, native)
        mob['armor'] = int(stats['raw'].get('22', 0) or 0)       # combat.armor_cut (legend: the twin's)
        swing = stats['raw'].get('12')
        mob['swing'] = max(0.5, int(swing) / 1000) if swing else SWING_SECONDS
        tier = dungeon_mode.legend_tier(self.s)
        if tier:                                  # a legend creature: loot by its own level too
            self.creatures[guid].update(loot_level=own_level, legend=tier)
        if stats is not template:                 # legend quests name the twin (quests.on_kill)
            mob['twin'] = stats['id']
        self.s.send(0x0094, build_creature_create(guid, entry, template['name_id'], self.s.map_id, pos, level, hp, display_id=template.get('display_id', 0)))
        log.info('%s spawned creature entry=%s guid=%#x display=%s map=%s pos=%s',
                 self.s.peer, entry, guid, template.get('display_id', 0), self.s.map_id, pos)
        return guid

    def damage_curve(self):
        curve = getattr(self, '_damage_curve', None)
        if curve is None:
            curve = self._damage_curve = damage_curve(self.templates)
        return curve

    def refill_dummy(self, guid):
        mob = self.creatures.get(guid)
        if self.closed or not self.s.world_ready or mob is None:
            return
        mob['refilling'] = False
        mob['hp'] = mob['max_hp']
        self.s.send(0x009e, world.build_value_update(guid, {ch.F_HP: mob['hp']}))

    def award_kill(self, mob):
        """[I] kill XP (progression.kill_xp); dummies never reach HP 0 so never pay out.
        Persists level+XP, then 0x9E fields 3/57/58 before 0xA1 so HandleGetExp
        @0x100025e74 sees the new level when it plays the level-up effect."""
        level = self.s.hero_fields.get(ch.F_LEVEL, 1)
        party = getattr(self.s, 'party', None)
        shared = party.kill_xp(mob) if party is not None else None   # group split (groups.py)
        amount = shared if shared is not None else progression.kill_xp(mob['level'], level, mob.get('rank', 0))
        amount = amount if level < self.s.level_cap else 0
        from . import hero_buffs
        amount = hero_buffs.scaled(self.s, 'xp', amount)              # Saintly Blessing +50 %...
        return self.grant_xp(amount, f"killed {mob['name']} (level {mob['level']})")

    def grant_xp(self, amount, reason):
        """Add XP (kills, quest rewards) under the level cap; returns the XP actually granted."""
        fields = self.s.hero_fields
        level = fields.get(ch.F_LEVEL, 1)
        cap = self.s.level_cap
        if level >= cap or amount <= 0:
            return 0
        new_level, xp, gained = progression.add_xp(level, fields.get(ch.F_XP, 0), amount, cap)
        self.s.db.set_character_progress(self.s.selected_guid, new_level, xp)
        values = {ch.F_XP: xp, ch.F_REQUIRED_XP: progression.required_xp(new_level, cap)}
        if gained:
            values[ch.F_LEVEL] = new_level
        self.s.gm.set_fields(values)
        self.s.send(0x00a1, world.build_get_exp(amount, level_up=bool(gained)))
        if gained:
            self.s.refresh_hero_stats(refill=True)
            self.on_level_changed()
            self.quests.refresh_givers()     # low-level quest icons may turn available
        log.info('%s %s: +%d XP -> level %d, %d/%d', self.s.peer, reason,
                 amount, new_level, xp, values[ch.F_REQUIRED_XP])
        return amount

    def fail(self, entry, code):
        self.s.send(0x0251, spell.build_spell_failed(ch.wire_guid(self.s.selected_guid), entry, code))
        return False

    def on_level_changed(self):
        """New ranks and talent points for the hero's new level."""
        if self.book:
            self.refresh_kit()
            self.talents.send_points()

    def cast(self, entry, target):
        if self.combat.hero_dead:
            return False
        if self.creature_spells.hero_blocked():
            return self.fail(entry, spell.INTERRUPTED)   # stunned / silenced (creature_spells.py)
        if entry in self.crafting.recipes:
            return self.crafting.cast(entry)          # recipes: crafting.py
        if self.quests.objects.owns(target):
            return self.quests.objects.cast(entry, target)   # quest objects: quest_objects.py
        if entry in GATHER_SPELLS and is_node_guid(target):
            return self.gathering.cast(entry, target)  # gather nodes: gathering.py
        if self.s.travel.is_summon(entry):
            return self.s.travel.cast_summon(entry, target)   # summoning stones: travel.py
        if self.book:
            return self.caster.cast(entry, target)
        if entry not in self.known or entry not in SUPPORTED:
            return self.fail(entry, 0x8005)  # [C] CanCast: unknown spell
        if self.casting or time.monotonic() < self.ready_at:
            return self.fail(entry, 0x8008)  # [C] CanCast: currently casting
        hero = ch.wire_guid(self.s.selected_guid)
        if entry in HEALS:
            if target not in (0, hero):
                return self.fail(entry, 0x800e)
            target, point = hero, self.s.hero_pos
        else:
            target = target or self.target
            mob = self.creatures.get(target)
            if mob is None:
                return self.fail(entry, 0x800e)
            point = mob['pos']
            limit = 6 if entry in (5, 5233, 5235, 5238) else 40
            if math.dist(self.s.hero_pos, point) > limit:
                return self.fail(entry, 0x800a)  # [C] CanCast: target out of range
        row = self.spells[entry]['raw']
        duration = max(0, min(5000, int(row.get('16', 0))))
        visual = self.spells[entry].get('visual_id', 0)
        # [I] spell_new col 39 (f32) as missile speed: 20 Fireball, 30 ranger shots, 0 for
        # melee/area spells (Swift Strike, Shock Wave, Auto Attack).
        speed = float(row.get('39', 0) or 0)
        self.s.send(0x024a, spell.build_spell_start(hero, entry, duration, visual, target, point))
        self.casting = True
        def complete():
            self.cast_timer = None
            self.casting = False
            if self.closed or not self.s.world_ready:
                return
            if entry not in HEALS and target not in self.creatures:
                self.fail(entry, 0x800e)
                return
            self.s.send(0x024b, spell.build_spell_go(hero, entry, visual, target, point, speed))
            # [I] Deliberately simple local combat policy, not reversed spell effect math.
            amount = 10 + 2 * self.s.hero_fields.get(ch.F_LEVEL, 1)
            if entry in HEALS:
                before = self.s.hero_fields.get(ch.F_HP, 100)
                value = min(self.s.hero_fields.get(ch.F_MAX_HP, 100), before + amount)
                self.s.gm.set_fields({ch.F_HP: value})
                self.s.send(0x0256, spell.build_spell_damage_log(
                    hero, hero, entry, spell.DAMAGE_HEAL, value - before, hero))
            else:
                # [I] Apply damage when the projectile arrives (distance / SpellGo missile speed),
                # so the HP drop and floating number line up with the impact instead of the release.
                delay = math.dist(self.s.hero_pos, point) / speed if speed > 0 else 0
                if delay > 0:
                    self.s.server.loop.call_later(min(delay, 3.0), self.hit, entry, target, amount)
                else:
                    self.hit(entry, target, amount)
            self.ready_at = time.monotonic() + .5
        if duration:
            self.cast_timer = self.s.server.loop.call_later(duration / 1000, complete)
        else:
            complete()
        return True

    def heal_hero(self, entry, amount, crit=False, healer=0):
        """Heal the hero and show the green number (0x0256 DAMAGE_HEAL; [U] crit heal code).
        `healer`: the unit shown as the caster (a party bot, bots.py); default the hero."""
        if self.closed or not self.s.world_ready or self.combat.hero_dead:
            return
        hero = ch.wire_guid(self.s.selected_guid)
        from . import hero_buffs
        amount = hero_buffs.scaled(self.s, 'healing_taken', amount)
        before = self.s.hero_fields.get(ch.F_HP, 100)
        value = min(self.s.hero_fields.get(ch.F_MAX_HP, 100), before + amount)
        self.s.gm.set_fields({ch.F_HP: value})
        self.s.send(0x0256, spell.build_spell_damage_log(healer or hero, hero, entry, spell.DAMAGE_HEAL,
                                                         value - before, hero))

    def hit(self, entry, target, amount, result=spell.DAMAGE_HIT, attacker=0, log_damage=True):
        """`attacker`: the unit dealing it (a party bot, bots.py); the log's source stays the
        hero, which the client needs to draw the number. `log_damage` False: the caller already
        showed the number (auto attack's 0x013E swing record, autoattack.py)."""
        mob = self.creatures.get(target)
        if self.closed or not self.s.world_ready or mob is None:
            return
        if mob.get('pvp') is not None:          # a hostile player (pvp.py), not a creature
            from .pvp import struck
            return struck(self.s, mob, entry, amount, result, attacker)
        hero = ch.wire_guid(self.s.selected_guid)
        dummy = DUMMY.search(mob['name'])
        # [C] DlgHUD::Update draws a special frame at HP < 1 that looks like a full bar,
        # so a dummy bottoms out at 1 HP (a sliver), then refills.
        before = mob['hp']
        mob['hp'] = max(1 if dummy else 0, mob['hp'] - amount)
        self.s.send(0x009e, world.build_value_update(target, {ch.F_HP: mob['hp']}))
        # Floating damage number (HandleSpellDamageLog); the hero is the source.
        if log_damage:
            self.s.send(0x0256, spell.build_spell_damage_log(
                attacker or hero, target, entry, result, before - mob['hp'], hero))
        if dummy and mob['hp'] == 1 and not mob.get('refilling'):
            mob['refilling'] = True
            self.s.server.loop.call_later(DUMMY_REFILL_SECONDS, self.refill_dummy, target)
        elif mob['hp'] == 0:
            # The creature becomes a lootable corpse (loot.py); it leaves the live creature list
            # so AI and visibility refresh ignore it, and is removed after its corpse timer.
            # Spawn-point creatures come back after their respawn time; the corpse never outlasts it
            # (refresh also waits for the corpse to go).
            del self.creatures[target]
            delay = mob.get('respawn', 0)
            corpse = self.corpses.on_kill(target, mob, lifetime=delay or None)
            if delay:
                self.dead_until[target] = time.monotonic() + delay
            instance = getattr(self.s, 'instance', None)
            if instance is not None:
                instance.dead.add(target)           # stays dead in this instance (instances.py)
            party = getattr(self.s, 'party', None)
            if party is not None:
                party.share_kill(target, corpse)    # group members' copies die too (groups.py)
            self.award_kill(mob)
            if not attacker:
                self.caster.proc('kill')            # Wrath of Frost (procs.py)
            self.quests.on_kill(mob)
            dungeon_mode.on_kill(self.s, mob)       # last boss: dungeon finished
        else:
            self.combat.on_damaged(target, attacker, before - mob['hp'])
