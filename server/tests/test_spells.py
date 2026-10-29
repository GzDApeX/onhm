"""Class spell kits, the data-driven caster and talents (spells.py, spellcast.py, talents.py)."""
import asyncio
import json
from pathlib import Path
import struct
import tempfile
import unittest

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import spell as wire
from ocserver.protocol.framing import C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter
from ocserver.spells import SpellBook, rank_level
from test_gameplay import read_frame
from test_protocol import sample_logon

WOLF = 756
STRIKE, STRIKE2, MEND, CLEAVE, POWER = 900, 901, 910, 920, 930
SKILLSETS = [114, 115, 116]


def effect(affect, type, base, aura=0, radius=0.0, misc=0):
    return dict(affect=affect, radius=radius, aura=aura, type=type, school=1, base=base, rand=0, misc=misc)


def skills():
    """One class: Strike (2 ranks, melee, 6 s cooldown), Mend (heal), Cleave (taught by talent 2,
    5 m area around the caster). Talent 1's rank spell adds +5 flat damage to mask 1 (Strike)."""
    def spell(sid, name, line, rank=1, effects=(), **kw):
        row = dict(id=sid, name=name, rank=rank, line=line, cast=0, cooldown=0, gcd=1000, target=1,
                   power=1, cost=0, range=0.0, speed=0.0, visual=3, mask=0, effects=list(effects))
        row.update(kw)
        return row
    spells = [spell(STRIKE, 'Strike', STRIKE, effects=[1], cooldown=6000, mask=1),
              spell(STRIKE2, 'Strike', STRIKE, rank=2, effects=[2], cooldown=6000, mask=1),
              spell(MEND, 'Mend', MEND, effects=[3], target=4),
              spell(CLEAVE, 'Cleave', CLEAVE, effects=[4], target=0),
              spell(POWER, 'Power', POWER, effects=[5], target=0, mask=1)]
    lines = [dict(line=STRIKE, tree=114, talent=0, ranks=[STRIKE, STRIKE2]),
             dict(line=MEND, tree=114, talent=0, ranks=[MEND]),
             dict(line=CLEAVE, tree=114, talent=2, ranks=[CLEAVE])]
    return dict(spells={str(s['id']): s for s in spells},
                effects={'1': effect(2, 1, 10), '2': effect(2, 1, 20), '3': effect(1, 3, 15),
                         '4': effect(4, 1, 7, radius=5.0), '5': effect(1, 8, 5, aura=1, misc=11)},
                talents=[dict(id=1, tree=114, tier=1, column=1, req=0, prereq=[], max_rank=1, ranks=[POWER], name='Power'),
                         dict(id=2, tree=114, tier=2, column=1, req=1, prereq=[1], max_rank=1, ranks=[CLEAVE], name='Cleave')],
                classes={str(k): dict(trees=[114, 115], skillsets=SKILLSETS, lines=lines) for k in range(5)})


def world():
    return dict(spells=[dict(id=5, name='Auto Attack', visual_id=1, raw={'16': 0})],
                creatures=[dict(id=WOLF, name='Prairie Wolf', name_id=WOLF, display_id=WOLF, raw={'4': 1, '7': 30})],
                spawns=[], class_skillsets={str(k): SKILLSETS for k in range(5)})


class FixedRng:
    """No crits, lowest roll."""
    def random(self):
        return 0.99

    def randint(self, a, b):
        return a


class BuilderTests(unittest.TestCase):
    def test_talent_block_and_spell_init_exact(self):
        # [C] _LoadTalent @0x10006949c: (u32 skillset, u32 used) x3, u32 n, n x (u32 id, u32 rank).
        block = wire.build_talent_block(SKILLSETS, (2, 0, 0), {7: 1, 3: 2})
        self.assertEqual(block, struct.pack('<6I', 114, 2, 115, 0, 116, 0) + struct.pack('<5I', 2, 3, 2, 7, 1))
        init = wire.build_spell_init([5, STRIKE], skillsets=SKILLSETS, used=(2, 0, 0), talents={7: 1, 3: 2})
        self.assertEqual(init[:10], struct.pack('<HII', 2, 5, STRIKE))
        self.assertEqual(init[10:10 + len(block)], block)
        self.assertRaises(ValueError, wire.build_talent_block, (1, 2))

    def test_cooldown_aura_learn_exact(self):
        # [C] 0x024f @0x10006cfa4: kind 2 = u32 ms; kinds 0/1 = id, remaining, duration, spell, item.
        self.assertEqual(wire.build_spell_cooldown(wire.CD_GLOBAL, 0, 1000), struct.pack('<II', 2, 1000))
        self.assertEqual(wire.build_spell_cooldown(wire.CD_SPELL, STRIKE, 6000),
                         struct.pack('<6I', 0, STRIKE, 6000, 6000, STRIKE, 0))
        self.assertEqual(wire.build_remove_cooldown(1, 44), struct.pack('<II', 1, 44))
        self.assertEqual(wire.build_spell_learn(STRIKE), struct.pack('<I', STRIKE))
        self.assertEqual(wire.build_spell_forget(STRIKE), struct.pack('<I', STRIKE))
        self.assertEqual(wire.build_spell_interrupt(7, STRIKE), struct.pack('<QII', 7, STRIKE, 0))
        # [C] 0x02b6 @0x10006d23c / Unit::LoadAndAddAura; 0x02b8 @0x10006d2bc.
        self.assertEqual(wire.build_aura_add(88, 7, STRIKE, 3, 5000, 6000, True, 2),
                         struct.pack('<QQIIiiBI', 88, 7, STRIKE, 3, 5000, 6000, 1, 2))
        self.assertEqual(wire.build_aura_remove(88, STRIKE, 3, 7), struct.pack('<QQII', 7, 88, STRIKE, 3))
        self.assertEqual(wire.build_talent_active_resp(2, 1, 1), struct.pack('<IIi', 2, 1, 1))

    def test_spell_go_hit_list(self):
        target = struct.pack('<IQfff', 1, 88, 1., 2., 3.)
        head = struct.pack('<QIIf', 7, 13, 45, 0.) + target
        self.assertEqual(wire.build_spell_go(7, 13, 45, 88, (1., 2., 3.), hits=[88, 89]),
                         head + b'\2' + struct.pack('<QQ', 88, 89) + b'\0')
        self.assertEqual(wire.build_spell_go(7, 13, 45, 88, (1., 2., 3.), hits=[]), head + b'\0\0')


class KitTests(unittest.TestCase):
    def test_rank_levels_and_talent_lines(self):
        self.assertEqual([rank_level(r, 4) for r in (1, 2, 3, 4)], [1, 24, 47, 70])
        self.assertEqual(rank_level(1, 1), 1)
        book = SpellBook(skills())
        self.assertEqual(book.kit(1, 1), {5, STRIKE, MEND})
        self.assertEqual(book.kit(1, 70), {5, STRIKE2, MEND})
        self.assertEqual(book.kit(1, 10, talents={2}), {5, STRIKE, MEND, CLEAVE})
        self.assertFalse(SpellBook())
        strike = book.get(STRIKE)
        self.assertEqual((strike.cooldown, strike.effects[0].base, strike.needs_enemy), (6000, 10, True))
        self.assertTrue(book.get(MEND).friendly)


class SpellFlowTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        root = Path(self.temp.name)
        (root / 'skills.json').write_text(json.dumps(skills()))
        self.cfg = Config(gameplay_enabled=True, gameplay_data_path=str(root / 'gameplay.json'),
                          admin_catalog_dir=self.temp.name, capture_dir=str(root / 'captures'))
        self.db = Database(':memory:')
        self.server = WorldServer(self.cfg, self.db)
        self.server.gameplay_data = world()
        self.server.item_catalog = {}
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection('127.0.0.1', self.server.port)
        self.enc = C2SEncoder()
        self.send(4, sample_logon('spells').build())
        await read_frame(self.reader)
        self.send(0x47, PacketWriter().str16('Hero').u8(1).u8(0).u16(0).raw(bytes(5)).bytes())
        await read_frame(self.reader)
        _, body = await read_frame(self.reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        self.spell_init = await self.enter_world()

    async def enter_world(self):
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader); await read_frame(self.reader)
        self.send(0x4e)
        spell_init = None
        while True:
            op, body = await read_frame(self.reader)
            if op == 0x246:
                spell_init = body
            if op == 0x56:
                break
        self.session = next(iter(self.server.sessions))
        self.game = self.session.gameplay
        if self.game.refresh_timer:
            self.game.refresh_timer.cancel()
        self.game.combat.timer and self.game.combat.timer.cancel()
        self.game.caster.rng = FixedRng()
        self.game.spawns = []
        await self.frames()
        return spell_init

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await asyncio.sleep(0)
        await self.server.stop()
        self.db.close()
        self.temp.cleanup()

    def send(self, op, payload=b''):
        self.writer.write(self.enc.encode(op, payload))

    def gm(self, text):
        self.send(0x420, PacketWriter().u32(3).u64(0).str16(text).str16('').bytes())

    async def frames(self):
        self.send(0x15, struct.pack('<I', 77))
        out = []
        while True:
            op, body = await read_frame(self.reader)
            if op == 0x16:
                return out
            out.append((op, body))

    async def wolf(self, dx=2.0):
        x, y, z = self.session.hero_pos
        guid = self.game.add_creature(WOLF, (x + dx, y, z))
        await self.frames()
        return guid

    def test_kit_in_spell_init(self):
        r = PacketReader(self.spell_init)
        self.assertEqual([r.u32() for _ in range(r.u16())], [5, STRIKE, MEND])
        self.assertEqual(r.raw(28), wire.build_talent_block(SKILLSETS))

    def power(self, spell_id):
        from ocserver.spellcast import power_bonus
        spell = self.game.book.get(spell_id)
        return power_bonus(spell, spell.effects[0], self.game.caster.attributes())

    async def test_strike_damage_cooldowns_and_talents(self):
        wolf = await self.wolf()
        self.send(0x247, struct.pack('<IQ', STRIKE, wolf))
        frames = await self.frames()
        ops = [op for op, _ in frames]
        self.assertEqual(ops[:4], [0x24a, 0x24f, 0x24b, 0x24f])        # start, GCD from the press, go, cooldown
        go = dict(frames)[0x24b]
        self.assertEqual(go[-10:], b'\1' + struct.pack('<Q', wolf) + b'\0')       # one hit, no misses
        cooldowns = [b for op, b in frames if op == 0x24f]
        self.assertEqual(cooldowns, [wire.build_spell_cooldown(wire.CD_GLOBAL, 0, 1000),
                                     wire.build_spell_cooldown(wire.CD_SPELL, STRIKE, 6000)])
        log = [b for op, b in frames if op == 0x256]
        dealt = first_hit = struct.unpack('<QQIiiQ', log[0])[4]
        # 10 from the spell + the hero's spell power x 1.5 s / 3.5 s (spellcast.power_bonus)
        bonus = self.power(STRIKE)
        self.assertEqual(struct.unpack('<QQIiiQ', log[0])[1:5], (wolf, STRIKE, wire.DAMAGE_HIT, round(10 + bonus)))
        self.assertEqual(self.game.creatures[wolf]['hp'], 30 - dealt)

        # On cooldown: "Spell is not ready".
        self.game.ready_at = 0
        self.send(0x247, struct.pack('<IQ', STRIKE, wolf))
        failed = [b for op, b in await self.frames() if op == 0x251]
        self.assertEqual(struct.unpack('<QII', failed[0])[2], wire.NOT_READY)

        # Level 12: three talent points (field 65).
        self.gm('.level 12')
        frames = await self.frames()
        self.assertIn(struct.pack('<I', 3), [b[-4:] for op, b in frames if op == 0x9e])
        self.assertEqual(self.session.hero_fields[65], 3)

        # Cleave needs a point in the tree and Power at max rank first: refused, nothing sent.
        self.send(0x293, struct.pack('<II', 2, 1))
        self.assertNotIn(0x294, [op for op, _ in await self.frames()])
        self.send(0x293, struct.pack('<II', 1, 1))
        frames = await self.frames()
        self.assertEqual(dict(frames)[0x294], wire.build_talent_active_resp(1, 1, 1))
        self.send(0x293, struct.pack('<II', 2, 1))
        frames = await self.frames()
        self.assertEqual(dict(frames)[0x294], wire.build_talent_active_resp(2, 1, 1))
        self.assertEqual(dict(frames)[0x257], wire.build_spell_learn(CLEAVE))
        self.assertEqual(self.session.hero_fields[65], 1)
        self.assertEqual(self.db.character_talents(self.guid & 0xffffffff), {1: 1, 2: 1})

        # Power's modifier (+5 flat, mask 1) applies to Strike once the cooldown is over.
        self.game.caster.cooldowns.clear()
        self.game.ready_at = 0
        self.send(0x247, struct.pack('<IQ', STRIKE, wolf))
        log = [b for op, b in await self.frames() if op == 0x256]
        # the talent's +5 on top of the spell's 10 and the spell-power share at this point
        # (capped by what the wolf has left after the first hit)
        self.assertEqual(struct.unpack('<QQIiiQ', log[0])[4], min(round(10 + 5 + self.power(STRIKE)), 30 - first_hit))

        # Relog: the talents come back in SpellInit with their tree's used points.
        self.send(0x45, struct.pack('<Q', self.guid))
        while (await read_frame(self.reader))[0] != 0x46:
            pass
        spell_init = await self.enter_world()
        r = PacketReader(spell_init)
        self.assertEqual([r.u32() for _ in range(r.u16())], [5, STRIKE, MEND, CLEAVE])
        self.assertEqual(r.raw(44), wire.build_talent_block(SKILLSETS, (2, 0, 0), {1: 1, 2: 1}))

        # Reset: 0x0296 with an empty block, points back, Cleave forgotten.
        self.gm('.talentreset')
        frames = await self.frames()
        self.assertEqual(dict(frames)[0x296], wire.build_talent_block(SKILLSETS))
        self.assertEqual(dict(frames)[0x258], wire.build_spell_forget(CLEAVE))
        self.assertEqual(self.session.hero_fields[65], 3)

    async def test_heal_and_area(self):
        f = self.session.hero_fields
        f[7] = f[8] - 20 if f.get(8, 0) > 20 else 1
        before = f[7]
        self.send(0x247, struct.pack('<IQ', MEND, 0))
        log = [b for op, b in await self.frames() if op == 0x256]
        healed = round(15 + self.power(MEND))
        self.assertEqual(struct.unpack('<QQIiiQ', log[0])[2:5], (MEND, wire.DAMAGE_HEAL, min(healed, f[8] - before)))
        # Cleave (once taught) hits every creature within 5 m of the caster, not the far one.
        self.game.known.add(CLEAVE)
        near, near2, far = await self.wolf(2), await self.wolf(4), await self.wolf(9)
        self.game.ready_at = 0
        self.send(0x247, struct.pack('<IQ', CLEAVE, 0))
        hit = {struct.unpack('<QQIiiQ', b)[1] for op, b in await self.frames() if op == 0x256}
        self.assertEqual(hit, {near, near2})


if __name__ == '__main__':
    unittest.main()
