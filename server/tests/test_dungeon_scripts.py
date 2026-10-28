"""Dungeon boss and event scripts (dungeon_scripts.py engine, dungeon_bosses.py content): one test
class per dungeon of the field guide, driven tick by tick on the real creature templates."""
import json
import math
import struct
import time
import unittest
from pathlib import Path

from ocserver import dungeon_bosses as db, dungeon_scripts as ds_mod, instances
from ocserver.protocol import character as ch
import test_quests as tq
from test_combat import AlwaysHit

CATALOG = Path(__file__).resolve().parents[1] / 'data/catalog'
_WORLD = None


def world():
    global _WORLD
    if _WORLD is None:
        d = json.loads((CATALOG / 'gameplay.json').read_text())
        _WORLD = dict(spells=d['spells'], creatures=d['creatures'], spawns=d['spawns'], class_skillsets={})
    return _WORLD


class EngineTests(unittest.TestCase):
    def test_mods_scale_swing_and_haste(self):
        mob = dict(dmg=(100, 120), hp=1000, max_hp=1000)
        ds_mod.set_mod(mob, 'frenzy', dealt=1.5, haste=1.5)
        self.assertEqual(mob['dmg'], (150, 180))
        self.assertAlmostEqual(mob['swing_scale'], 1 / 1.5)
        ds_mod.clear_mod(mob, 'frenzy')
        self.assertEqual(mob['dmg'], (100, 120))
        self.assertNotIn('swing_scale', mob)

    def test_incoming_taken_floor_absorb(self):
        class S:
            pass
        ds = ds_mod.DungeonScripts.__new__(ds_mod.DungeonScripts)
        mob = dict(hp=1000, max_hp=1000)
        ds_mod.set_mod(mob, 'shield', taken=0.5)
        self.assertEqual(ds.incoming(1, mob, 100), 50)
        ds_mod.set_mod(mob, 'immortal', taken=1.0, floor=0.95)
        self.assertEqual(ds.incoming(1, mob, 400), 50)            # never below 95 %
        mob['mods'] = {}
        ds_mod.set_mod(mob, 'magic shield', absorb=70)
        self.assertEqual(ds.incoming(1, mob, 50), 0)
        self.assertEqual(ds.incoming(1, mob, 50), 30)             # 20 left in the pool
        self.assertNotIn('magic shield', mob['mods'])
        ds_mod.set_mod(mob, 'physical', taken_melee=0.2)
        self.assertEqual(ds.incoming(1, mob, 100, entry=5), 20)  # auto attack
        self.assertEqual(ds.incoming(1, mob, 100, entry=9999), 100)

    def test_segment_distance(self):
        self.assertAlmostEqual(ds_mod.seg_dist((0, 0, 5), (0, 0, 0), (10, 0, 0)), 5)
        self.assertAlmostEqual(ds_mod.seg_dist((15, 0, 0), (0, 0, 0), (10, 0, 0)), 5)

    def test_every_guide_dungeon_has_a_script(self):
        maps = set(db.DUNGEONS)
        for m in (14, 15, 16, 17, 18, 19, 22, 25, 26, 29, 31, 32, 33, 34, 100):
            self.assertIn(m, maps)
            self.assertIn(m, instances.DUNGEONS)
        self.assertTrue(all(d.final for d in db.ALL))


@unittest.skipUnless((CATALOG / 'gameplay.json').exists(), 'catalog absent')
class EntriesTests(unittest.TestCase):
    def test_script_entries_and_spells_exist(self):
        w = world()
        templates = {c['id'] for c in w['creatures']}
        spells = {s['id'] for s in w['spells']}
        self.assertFalse([e for e in db.BOSSES if e not in templates])
        for b in db.BOSSES.values():
            for p in b.phases:
                for a in p.abilities:
                    for sid in (a.spell if isinstance(a.spell, tuple) else (a.spell,)):
                        self.assertTrue(sid == 0 or sid in spells, (a.name, sid))


@unittest.skipUnless((CATALOG / 'gameplay.json').exists(), 'catalog absent')
class DungeonCase(tq.QuestFlowTests):
    givers = []
    test_offer_accept_kill_turn_in = None
    test_low_level_list_and_relog_restores_log = None
    world_data = staticmethod(world)
    MAP = 14
    legend = False

    async def asyncSetUp(self):
        await super().asyncSetUp()
        g = self.game
        if g.combat.timer:
            g.combat.timer.cancel()
            g.combat.timer = None
        s = self.session
        dungeon = instances.DUNGEONS[self.MAP]
        self.inst = instances.Instances.of(self.server).instance_for(s, dungeon)
        self.inst.legend = self.legend
        self.inst.players.add(s)
        s.instance = self.inst
        s.map_id = self.MAP
        s.hero_pos = dungeon.inside
        g.creatures.clear()
        g.spawns = []
        s.hero_fields[ch.F_MAX_HP] = s.hero_fields[ch.F_HP] = 10 ** 7
        self.ds = ds_mod.scripts_of(s)
        self.ds.rng = AlwaysHit()
        g.creature_spells.rng = AlwaysHit()
        self.now = time.monotonic()
        self.run = self.ds.run()
        self.run.rng = AlwaysHit()
        self.run.entered(s)

    # -- driving ------------------------------------------------------------------------------
    def tick(self, seconds=0.5, n=1):
        for _ in range(n):
            self.now += seconds
            self.session.hero_fields[ch.F_HP] = 10 ** 7          # the hero never dies here
            self.ds.tick(self.now)

    def flush(self, rounds=4):
        """Run every pending instance timer now (and the ones they start)."""
        for _ in range(rounds):
            self.session.hero_fields[ch.F_HP] = 10 ** 7
            self.run.timers = [(0.0, fn) for _, fn in self.run.timers]
            self.ds.tick(self.now)

    def spawn(self, entry, pos=None, fight=True):
        pos = pos or self.session.hero_pos
        guid = self.game.add_creature(entry, pos, ignore_limit=True)
        if fight:
            self.game.combat.aggro(guid, pack=False)
        return guid

    def kill(self, guid):
        mob = self.game.creatures[guid]
        mob.pop('mods', None)
        self.game.hit(5, guid, mob['hp'])

    def set_hp(self, guid, frac):
        mob = self.game.creatures[guid]
        mob['hp'] = max(1, int(frac * mob['max_hp']))

    def fight(self, guid):
        return self.ds.fights.get(guid)

    def guid_of(self, entry):
        return next((g for g, m in self.game.creatures.items() if m['entry'] == entry and m['hp'] > 0), None)

    def give(self, entry, spell):
        """A bag item whose use spell (items col 58) is `spell`."""
        self.server.item_catalog[entry] = dict(id=entry, name=f'Item {entry}', raw={'3': 900, '5': 2, '58': spell})
        self.server.__dict__.pop('quest_item_spells', None)
        return self.db.add_item(self.session.selected_guid, entry, 1)

    async def use_item(self, row, target=0):
        self.send(0x31b, struct.pack('<iQIQfff', row['slot'], row['guid'], 1, target, 0, 0, 0))
        return await self.frames()

    async def tap(self, obj):
        self.session.hero_pos = obj.pos                             # the client walks into reach first
        self.send(0x0247, struct.pack('<IQ', obj.spell, obj.guid))
        return await self.frames()

    @staticmethod
    def said(frames, text):
        return any(op == 0x0421 and text.encode() in body for op, body in frames)

    def event(self, key):
        ev = self.run.events.get(key)
        return ev and ev['guid']

    async def notices(self):
        out = []
        for op, body in await self.frames():
            if op == 0x0421:
                n = struct.unpack_from('<H', body, len(body) - 6 - 0)[0] if False else None
                out.append(body)
        return b'\n'.join(out)


class KnahswahsTests(DungeonCase):
    MAP = 14

    async def test_refresh_survives_script_adds_over_the_creature_limit(self):
        limit = self.session.cfg.gameplay_max_creatures
        for i in range(limit + 3):                                 # adds summoned past the limit
            self.ds.summon(db.PUPPET, self.session.hero_pos, aggro=False)
        x, y, z = self.session.hero_pos
        self.game.spawns = [dict(id=9, entry=db.BONE_GOLEM, map=14, x=x + 1, y=y, z=z, move=0, wander=0)]
        self.game.refresh()                                       # used to raise "limit reached"
        self.assertIsNotNone(self.game.refresh_timer)
        self.game.refresh_timer.cancel()

    async def test_executioner_armour_then_cyclone_then_reaping(self):
        guid = self.spawn(db.EXECUTIONER)
        self.tick()
        self.assertIn(guid, self.ds.fights)
        self.tick(0.5, 7)                                        # 3.5 s: Osseous Blade Armor
        self.assertIn('bone armor', self.game.creatures[guid]['mods'])
        frames = await self.frames()
        self.assertTrue(any(op == 0x0421 and b'Fear death!' in body for op, body in frames))
        self.tick(0.5, 16)                                       # 11.5 s: Cyclone Slash winds up
        frames = await self.frames()
        self.assertTrue(any(op == 0x0421 and b'Cyclone Slash!' in body for op, body in frames))
        self.assertTrue(any(op == 0x024a and struct.unpack_from('<I', body, 8)[0] == 2675 for op, body in frames))

    async def test_ariel_detonates_at_ten_percent_and_the_kill_counts(self):
        guid = self.spawn(db.ARIEL)
        self.tick()
        self.set_hp(guid, 0.09)
        self.tick()
        self.assertEqual(self.game.creatures[guid]['cast']['spell'].name, 'Detonation')
        self.tick(0.5, 18)
        self.assertNotIn(guid, self.game.creatures)
        self.assertEqual(self.run.counts.get(db.ARIEL), 1)

    async def test_gate_opens_after_both_then_cosmo_phases(self):
        self.kill(self.spawn(db.EXECUTIONER))
        self.assertFalse(self.run.flags.get('gate'))
        self.kill(self.spawn(db.ARIEL))
        self.assertTrue(self.run.flags.get('gate'))
        self.flush()
        cosmo = self.event('cosmo')
        self.assertIn(cosmo, self.game.creatures)
        self.game.combat.aggro(cosmo)
        self.tick()
        self.set_hp(cosmo, 0.7)
        self.tick()
        self.assertIn('demon', self.game.creatures[cosmo]['mods'])
        self.tick(0.5, 7)                                         # 3 s into phase 2: a puppet
        fight = self.fight(cosmo)
        self.assertEqual(len(fight.living('puppet')), 1)
        self.set_hp(cosmo, 0.6)
        before = self.game.creatures[cosmo]['hp']
        self.tick(0.5, 20)                                        # Give me your power!
        self.assertGreater(self.game.creatures[cosmo]['hp'], before)
        self.assertEqual(fight.living('puppet'), [])
        self.set_hp(cosmo, 0.2)
        self.tick(0.5, 4)
        mods = self.game.creatures[cosmo]['mods']
        self.assertNotIn('demon', mods)
        self.assertEqual(mods['shield']['taken'], 0.5)
        self.kill(cosmo)
        self.assertTrue(self.inst.finished)

    async def test_bone_golem_breaks_in_two(self):
        self.kill(self.spawn(db.BONE_GOLEM))
        self.assertEqual(sum(m['entry'] == db.INFERIOR_BONE_GOLEM for m in self.game.creatures.values()), 2)


class RelicsKeyTests(DungeonCase):
    MAP = 15

    async def test_escort_ritual_waves_bosses_and_the_end(self):
        self.assertTrue(self.run.alive('tharrath'))
        self.session.hero_pos = db.THARRATH_START
        self.tick()
        self.assertEqual(self.run.flags['stage'], 'escort')
        self.run.escorts['tharrath']['path'] = [db.RITUAL_SITE]   # skip the walk
        self.tick()
        self.assertEqual(self.run.flags['stage'], 'waves')
        for block, boss in enumerate((2619, 2620, 2621)):
            for _ in range(6):
                self.flush(1)
                for guid in [g for g, m in self.game.creatures.items() if m.get('wave')]:
                    self.kill(guid)
            self.assertEqual(self.run.flags['stage'], 'boss')
            self.flush()
            guid = self.event(f'boss{block}')
            self.assertEqual(self.game.creatures[guid]['entry'], boss)
            self.kill(guid)
            self.flush(1)
        self.assertEqual(self.run.flags['stage'], 'done')
        self.assertTrue(self.inst.finished)

    async def test_hathraad_splits_and_kermode_frenzy(self):
        h = self.spawn(2619)
        self.tick()
        self.set_hp(h, 0.7)
        self.tick()
        self.assertEqual(len(self.fight(h).living('mirror')), 2)
        k = self.spawn(2620)
        self.tick()
        self.set_hp(k, 0.25)
        self.tick()
        self.assertEqual(self.game.creatures[k]['mods']['frenzy']['dealt'], 1.5)
        self.tick(0.5, 8)                                        # 4 s: Soul Growl silences
        self.assertTrue(self.game.creature_spells.hero_blocked())

    async def test_unpulled_waves_kill_tharrath_and_the_ritual_restarts(self):
        self.session.hero_pos = db.THARRATH_START
        self.tick()
        self.run.escorts['tharrath']['path'] = [db.RITUAL_SITE]
        self.tick()
        self.session.hero_pos = (0.0, 0.0, 0.0)                  # nobody guards him
        self.flush(1)
        tharrath = self.run.mob(self.session, 'tharrath')
        for guid, m in self.game.creatures.items():
            if m.get('wave'):
                m['pos'] = tharrath['pos']
                m['dmg'] = (10 ** 6, 10 ** 6)
        self.run.flags['hurt_at'] = 0
        self.tick(2.5)
        self.assertEqual(self.run.flags['stage'], 'failed')
        self.flush(1)
        self.assertTrue(self.run.alive('tharrath'))


class RelicsKeyLegendTests(DungeonCase):
    MAP = 16

    async def test_legend_map_uses_legend_tharrath_and_roar_first(self):
        self.assertEqual(self.run.events['tharrath']['entry'], 2662)
        k = self.spawn(2654)
        self.tick()
        self.tick(0.5, 8)
        self.assertTrue(self.game.creature_spells.hero_cc_until > time.monotonic())   # Deafening Roar


class EristarTests(DungeonCase):
    MAP = 17

    async def test_barstikar_fearless_until_the_others_fall(self):
        b = self.spawn(db.BARSTIKAR)
        self.tick()
        self.assertIn('fearless', self.game.creatures[b]['mods'])
        for e in (db.ANSURUI, db.ULTANJIN, db.GINDULAR):
            self.kill(self.spawn(e))
        self.assertNotIn('fearless', self.game.creatures[b]['mods'])

    async def test_khaphichelur_stages_one_and_end(self):
        k = self.spawn(db.KHAPH)
        self.tick()
        self.assertIn('anti-cheat', self.game.creatures[k]['mods'])
        self.set_hp(k, 0.55)
        self.tick(0.5, 6)
        self.assertTrue(self.fight(k).living('summoner'))        # energy stage: Wind Summoners
        self.set_hp(k, 0.19)
        self.tick()
        self.assertTrue(self.run.alive('one'))
        self.set_hp(k, 0.09)
        self.tick(0.5, 3)
        self.assertEqual(self.game.creatures[k]['cast']['spell'].name, 'End')
        self.tick(0.5, 22)
        self.assertNotIn(k, self.game.creatures)
        self.assertTrue(self.inst.finished)


class LowerCityTests(DungeonCase):
    MAP = 18

    async def test_titehelm_sons_and_the_gate_to_kha_anata(self):
        guid = self.ds_kha = self.run.spawned(db.KHA_ANATA)
        self.assertIn(guid, self.inst.held)
        t = self.spawn(db.TITEHELM)
        self.tick(0.5, 14)
        sons = self.fight(t).living('son')
        self.assertEqual(len(sons), 1)
        self.game.creatures[sons[0]]['pos'] = self.session.hero_pos
        self.tick()
        self.assertEqual(self.fight(t).living('son'), [])         # blew up
        self.set_hp(t, 0.2)
        self.tick()
        self.assertIn('frenzy', self.game.creatures[t]['mods'])
        self.kill(t)
        self.flush(1)
        self.assertNotIn(guid, self.inst.held)

    async def test_kha_anata_waits_for_the_vines_then_copies(self):
        self.run.flags['kha_released'] = True
        self.inst.held.clear()
        kha = self.game.add_creature(db.KHA_ANATA, self.session.hero_pos, self.run.spawned(db.KHA_ANATA),
                                     ignore_limit=True)
        self.tick()
        self.assertEqual(self.game.creatures[kha]['mods']['vines']['taken'], 0.0)
        for v in db.VINES:
            self.kill(self.spawn(v))
        self.flush(1)
        self.assertTrue(self.run.flags.get('kha_awake'))
        self.tick()
        self.set_hp(kha, 0.7)
        self.tick()
        self.assertEqual(len(self.fight(kha).living('copy')), 3)
        copy = self.fight(kha).living('copy')[0]
        self.game.hit(5, copy, 100)
        self.assertNotIn(copy, self.game.creatures)
        self.set_hp(kha, 0.15)
        self.tick(0.5, 4)
        self.assertIn('magic shield', self.game.creatures[kha]['mods'])


class LowerCityLegendTests(DungeonCase):
    MAP = 18
    legend = True

    async def test_ninth_gate_bonus_after_a_boss(self):
        self.kill(self.spawn(db.TITEHELM))
        self.flush()
        self.assertIn(self.run.events['ninth']['entry'], db.NINTH_BOSSES)


class PalaceTests(DungeonCase):
    MAP = 19

    async def test_circle_waves_sacharist_oblations(self):
        self.session.hero_pos = db.GUIDEPOSTS
        self.tick()
        self.assertTrue(self.run.flags['circle'])
        s = self.spawn(db.SACHARIST)
        self.tick(0.5, 26)                                       # 12 s: Ancient Sacrifice
        fight = self.fight(s)
        obs = fight.living('oblation')
        self.assertEqual(len(obs), 2)
        self.game.creatures[obs[0]]['pos'] = self.game.creatures[s]['pos']
        self.tick()
        self.assertEqual(fight.state['consecrated'], 1)
        self.kill(s)
        self.flush(1)
        self.assertIn(self.event('crethiyum'), self.game.creatures)

    async def test_crethiyum_ball_sayiddy_ancestors_zargis(self):
        c = self.spawn(db.CRETHIYUM)
        self.tick()
        self.fight(c).next['Energy Ball'] = self.now
        self.tick(0.5, 12)
        self.assertIn('well', self.game.creatures[c]['mods'])
        ball = self.fight(c).living('ball')[0]
        self.kill(ball)
        self.assertNotIn('well', self.game.creatures[c]['mods'])
        self.kill(c)
        self.assertTrue(self.run.alive('sayiddy'))
        self.session.hero_pos = db.WELL
        self.tick()
        self.run.escorts['sayiddy']['path'] = [db.SEAL]
        self.tick()
        self.flush()
        ancestors = [self.event(f'ancestor{i}') for i in range(3)]
        self.assertTrue(all(a in self.game.creatures for a in ancestors))
        for a in ancestors:
            self.kill(a)
        self.flush()
        z = self.event('zargis')
        self.game.combat.aggro(z)
        self.tick(0.5, 32)
        self.assertGreaterEqual(self.fight(z).state.get('endless', 0), 1)
        self.kill(z)
        self.assertTrue(self.inst.finished)


class EidolonTests(DungeonCase):
    MAP = 22

    async def test_twenty_five_sleepers_wake_the_guardian(self):
        healique = self.run.spawned(db.HEALIQUE)
        self.assertIn(healique, self.inst.held)
        for i in range(25):
            self.kill(self.spawn(db.SURVIVORS[i % 4], fight=False))
        self.assertEqual(sum(m['entry'] in db.NIGHTMARES for m in self.game.creatures.values()), 25)
        self.flush(1)
        self.assertNotIn(healique, self.inst.held)

    async def test_wethvive_lethargy_punishes_standing_still(self):
        w = self.spawn(db.WETHVIVE)
        self.tick(0.5, 9)
        before = self.session.hero_fields[ch.F_HP]
        self.tick(0.5, 8)
        self.assertLess(self.session.hero_fields[ch.F_HP], before)

    async def test_nacher_memory_shields_him_until_it_dies(self):
        n = self.spawn(db.NACHER)
        self.tick()
        self.set_hp(n, 0.44)
        self.tick()
        self.assertEqual(self.game.creatures[n]['mods']['sweet dream']['taken'], 0.0)
        memory = self.fight(n).living('memory')[0]
        self.kill(memory)
        self.tick()
        self.assertNotIn('sweet dream', self.game.creatures[n]['mods'])
        self.set_hp(n, 0.19)
        self.tick(0.5, 4)
        self.assertTrue(self.fight(n).living('incubus'))


class ZigguratTests(DungeonCase):
    MAP = 25

    async def test_protectors_open_one_door_patridon_takes_bug_kills(self):
        for e in db.PROTECTORS:
            self.kill(self.spawn(e))
        self.assertEqual(self.run.flags['door'], 'right')        # AlwaysHit: random() = 0.99
        self.flush(1)
        self.assertNotIn(self.run.spawned(db.X11A), self.inst.held)
        self.assertIn(self.run.spawned(db.PATRIDON), self.inst.held)
        p = self.spawn(db.PATRIDON)
        self.tick()
        mob = self.game.creatures[p]
        self.assertEqual(mob['hp'], round(0.6 * mob['max_hp']))
        self.game.hit(5, p, 1000)
        self.assertEqual(mob['hp'], round(0.6 * mob['max_hp']))  # immortal
        self.tick(0.5, 6)
        bug = self.fight(p).living('bug')[0]
        self.kill(bug)
        self.tick()
        self.assertEqual(mob['hp'], round(0.6 * mob['max_hp']) - round(0.04 * mob['max_hp']))
        self.set_hp(p, 0.19)
        self.tick()
        self.assertNotIn('immortal', mob['mods'])
        self.kill(p)
        self.flush(1)
        self.assertNotIn(self.run.spawned(db.CORE), self.inst.held)

    async def test_core_entity_heals_unless_interrupted(self):
        core = self.spawn(db.CORE)
        self.tick()
        self.set_hp(core, 0.5)
        self.tick(0.5, 8)                                         # the 75/50 % Earthquakes first
        self.fight(core).next['Core Energy Entity'] = self.now
        self.tick(0.5, 2)
        entity = self.fight(core).living('entity')[0]
        before = self.game.creatures[core]['hp']
        self.tick(0.5, 16)
        self.assertGreater(self.game.creatures[core]['hp'], before)


class AbyssTests(DungeonCase):
    MAP = 26

    async def test_queens_guards_call_ilystin_then_the_origin(self):
        self.run.flags['gears_done'] = True
        for _ in range(db.QUEEN_KILLS):
            self.kill(self.spawn(db.QUEEN_GUARDS[0]))
        self.flush(1)
        i = self.event('ilystin')
        self.assertIn(i, self.game.creatures)
        self.game.combat.aggro(i)
        self.tick(0.5, 13)
        self.assertTrue(self.fight(i).living('bomber'))
        self.kill(i)
        self.run.flags['switches'] = {o.spawn for o in db.SWITCHES[1:]}
        await self.tap(db.SWITCHES[0])
        self.flush(1)
        self.assertIn(self.event('origin'), self.game.creatures)


class ArcadianTests(DungeonCase):
    MAP = 29

    async def test_lendoerl_leads_to_arkolian_then_turns(self):
        self.session.hero_pos = db.LENDOERL_START
        self.tick()
        self.assertEqual(self.run.flags['stage'], 'guardians')
        for e in db.GUARDIANS:
            self.kill(self.spawn(e))
        self.run.escorts['lendoerl']['path'] = [db.LAIR]
        self.tick()
        self.flush(1)
        self.assertNotIn(self.run.spawned(db.ARKOLIAN), self.inst.held)
        a = self.spawn(db.ARKOLIAN)
        self.tick()
        self.set_hp(a, 0.2)
        self.tick(0.5, 8)
        self.assertTrue(self.fight(a).living('adherent'))
        self.kill(a)
        self.flush()
        lend = self.event('lendoerl_boss')
        self.assertEqual(self.game.creatures[lend]['entry'], db.LENDOERL)
        self.kill(lend)
        self.assertTrue(self.inst.finished)


class RuinTests(DungeonCase):
    MAP = 32

    async def test_brand_contract_stacks_and_swords(self):
        b = self.spawn(db.BRAND)
        self.tick(0.5, 14)
        self.assertEqual(self.fight(b).state['contract'], 1)
        self.set_hp(b, 0.7)
        self.tick()
        self.assertEqual(len(self.fight(b).living('sword')), 4)


class FateTests(DungeonCase):
    MAP = 33

    async def test_ryton_chase_raises_sydell_then_ned(self):
        self.session.hero_pos = db.RYTON_33
        self.tick()
        for g in [g for g, m in self.game.creatures.items() if m.get('pack')]:
            self.kill(g)
        self.flush(1)
        self.assertNotIn(self.run.spawned(db.SYDELL), self.inst.held)
        self.kill(self.spawn(db.SYDELL))
        for g in [g for g, m in self.game.creatures.items() if m.get('pack')]:
            self.kill(g)
        self.flush(1)
        self.assertNotIn(self.run.spawned(db.NED), self.inst.held)


class KhalinTests(DungeonCase):
    MAP = 34

    async def test_lords_one_at_a_time_then_gunnar(self):
        self.session.hero_pos = db.MYRST
        self.tick()
        seen = []
        for i in range(4):
            self.flush(2)
            g = self.event(f'lord{i}')
            seen.append(self.game.creatures[g]['entry'])
            self.kill(g)
        self.assertEqual(sorted(seen), sorted((db.SHADOW_PRINCE, db.USNEMOR, db.JAMNYSAE, db.GALAND)))
        self.flush(2)
        self.assertEqual(self.game.creatures[self.event('lord4')]['entry'], db.GUNNAR_KHALIN)


class TrialsTests(DungeonCase):
    MAP = 31

    async def test_an_amulet_opens_its_trial(self):
        row = self.give(10219, 12019)                                 # Amulet of Earth
        frames = await self.use_item(row)
        self.assertTrue(self.said(frames, 'The trial door opens.'))
        t = self.event('trial-guard')
        self.assertEqual(self.game.creatures[t]['entry'], 4414)
        self.game.combat.aggro(t)
        self.tick()
        self.assertEqual(len(self.fight(t).living()), 3)            # Minders

    async def test_water_amulet_brings_cython_and_pytric(self):
        from ocserver.bots import Bots
        row = self.give(10214, 12018)                                 # Amulet of Water
        await self.use_item(row)
        names = sorted(b.name for b in Bots.of(self.server).mine(self.session))
        self.assertEqual(names, ['Cython', 'Pytric'])
        boss = self.event('trial-healer')
        self.assertEqual(self.game.creatures[boss]['entry'], db.WATER_ELEMENTAL)
        self.game.combat.aggro(boss)
        self.tick()
        self.kill(boss)
        self.assertEqual(Bots.of(self.server).mine(self.session), [])

    async def test_darkness_amulet_plays_the_corruptor_ritual(self):
        corruptor = self.run.spawned(db.CORRUPTOR)
        self.assertIn(corruptor, self.inst.held)
        await self.use_item(self.give(10216, 12013))
        self.flush(2)
        self.assertNotIn(corruptor, self.inst.held)


class EristarPathTests(DungeonCase):
    MAP = 17

    async def test_the_death_way_contaminates_the_mind(self):
        self.session.hero_pos = db.DEATH_WAY[0]
        self.tick()
        self.assertTrue(self.said(await self.frames(), 'bottomless abyss'))
        self.tick()
        self.assertFalse(self.said(await self.frames(), 'bottomless abyss'))   # once per visit


class LamiytTests(DungeonCase):
    MAP = 22
    legend = True

    async def test_the_sigil_on_wethvive_calls_lamiyt(self):
        w = self.run.spawn('wethvive', db.WETHVIVE, self.session.hero_pos)
        frames = await self.use_item(self.give(8387, db.SIGIL_SPELL), w)
        self.assertNotIn(w, self.game.creatures)
        lam = self.event('lamiyt')
        self.assertEqual(self.game.creatures[lam]['entry'], db.LAMIYT)
        self.tick()
        fight = self.fight(lam)
        for kind in ('angry', 'greedy', 'betrayal', 'desire'):
            self.ds.rng.choice = lambda seq, k=kind: k if k in seq else seq[0]
            db.demon_fire(fight, [])
            self.tick(1.0, 10)
        self.assertTrue(fight.state['curses'])
        self.kill(lam)
        self.assertNotIn(self.run.spawned(db.NACHER), self.inst.held)

    async def test_not_in_normal_mode(self):
        self.inst.legend = False
        w = self.run.spawn('wethvive', db.WETHVIVE, self.session.hero_pos)
        frames = await self.use_item(self.give(8387, db.SIGIL_SPELL), w)
        self.assertTrue(self.said(frames, 'You are not in Legend Mode.'))
        self.assertIn(w, self.game.creatures)


class QiuYuelanTests(DungeonCase):
    MAP = 29
    legend = True

    async def test_the_scanner_calls_qiu_yuelan_stances_forms_and_evil(self):
        self.session.hero_pos = db.QIU_SPOT
        await self.use_item(self.give(10420, db.SCANNER_SPELL))
        q = self.event('qiu')
        self.assertEqual(self.game.creatures[q]['entry'], db.QIU)
        self.tick(0.5, 2)
        self.assertIn(self.fight(q).state['stance'], db.STANCES)
        self.set_hp(q, 0.79)
        self.tick()
        self.assertEqual(sorted(self.game.creatures[g]['entry'] for g in self.fight(q).living('form')),
                         list(db.QIU_FORMS))
        self.set_hp(q, 0.29)
        self.tick(0.5, 3)
        self.assertIn('evil', self.game.creatures[q]['mods'])
        self.kill(q)
        self.assertEqual(self.fight(q), None)


class AbyssPuzzleTests(DungeonCase):
    MAP = 26

    async def test_gears_and_guards_call_the_queen_switches_wake_the_origin(self):
        self.assertTrue(any(self.run.flags['gears']))
        self.run.flags['gears'] = [3, 3, 0, 0]                      # one pull of lever 2 (gears 1+2) left
        frames = await self.tap(db.LEVERS[1])
        self.assertTrue(self.said(frames, 'The gears lock into place.'))
        self.assertTrue(any(op == 0x009f for op, _ in frames))      # levers shown opened
        for _ in range(db.QUEEN_KILLS):
            self.kill(self.spawn(db.QUEEN_GUARDS[0]))
        self.flush(1)
        ilystin = self.event('ilystin')
        self.assertIn(ilystin, self.game.creatures)
        self.assertTrue(self.said(await self.tap(db.SWITCHES[0]), 'does not respond'))
        self.kill(ilystin)
        await self.tap(db.SWITCHES[0])
        await self.tap(db.SWITCHES[1])
        self.flush(1)
        self.assertIn(self.event('origin'), self.game.creatures)


class PirateTests(DungeonCase):
    MAP = 100

    async def test_captain_pounding_glow_marks_the_ground(self):
        c = self.spawn(503411)
        self.tick(0.5, 11)
        self.assertEqual(self.game.creatures[c]['cast']['spell'].name, 'Pounding Glow')
        self.assertTrue(self.game.creature_spells.zones)


if __name__ == '__main__':
    unittest.main()
