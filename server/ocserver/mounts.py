"""Mounts: riding permits and skills, mount bonds, mounting up and down.

Data: mounts.json (content_data.py, server/data/catalog). The chain the vendors sell [C data,
npcs.json sell programs 110..116]: a Riding Permit (item 7518.., teaches 6995 "Riding Permit for
Humans"), then the race's Riding Skill manuals (7461.., need the permit / the rank below; each
teaches the race skill rank and "Any Riding Skill" of that rank), then a Bond (7485 "Bond: Brown
Horse" needs Riding Skill I and teaches the mount spell 6978). Temporary bonds (item subclass 2)
cast their mount spell directly.

Wire:
  C2S 0x031B use item: mount items (class 14, items col 19/20 required spells, col 58 spell);
      learning sends 0x0257 SpellLearn through Gameplay.refresh_kit (the learned spells join the
      hero's kit, so they stay in SpellInit after a relog).
  C2S 0x0247 cast of a mount spell: 0x024a SpellStart (spell_new col 16, 2-3 s), then 0x024b
      SpellGo and S2C 0x0900 RideOnMount.
  [C] S2C 0x0900 HandleRideOnMount @0x1000210e4: u64 unit, then Unit::ReceiveMountPacket
      @0x10015156c reads five u32 into the unit's mount record (+0xb0): +0 mount id (looked up in
      mountprototype, model/texture/sound), then +4, +8, +0x10, +0xc [U] (sent as 0); then the
      unit's RideOnMount (vfunc +0xb0): Hero::RideOnMount @0x10011b658 also shows the mount's own
      skill (mountprototype col 4, MountPrototype+0x38) on the shortcut bar.
  [C] C2S 0x0903 Hero::RideDownMount @0x10011b768 (empty): the dismount button; the client has
      already dismounted itself. S2C 0x0901 HandleRideDownMount @0x1000214b4: u64 unit -> the
      unit's RideDownMount (vfunc +0xb8).
  Speed: Player::GetStateVelocity = field 21 x (1 + field 22) [C] (protocol/character.py); the
      mount spell's aura 52 "MOUNT: Speedup" base is the percentage added to field 22 [I].
Policy [I]: no mounting in combat or inside a dungeon instance; casting another spell,
attacking, dying or changing map dismounts; casting the mount spell again dismounts. Players who
see the hero get 0x0900/0x0901 (visibility.relay); a player who walks up later sees it on foot [U].
"""
import json
import logging
import struct
from pathlib import Path

from .protocol import character as ch, spell as wire

log = logging.getLogger(__name__)

RIDE_ON, RIDE_DOWN, C2S_RIDE_DOWN = 0x0900, 0x0901, 0x0903
LOAD_MAP = 0x004d
CATALOG = Path(__file__).resolve().parents[1] / 'data' / 'catalog' / 'mounts.json'


def load(server):
    data = getattr(server, 'mount_data', None)
    if data is None:
        raw = json.loads(CATALOG.read_text()) if CATALOG.exists() else {}
        data = {k: {int(i): v for i, v in raw.get(k, {}).items()} for k in ('mounts', 'riding', 'learn', 'items')}
        server.mount_data = data
    return data


def build_ride_on(unit, mount_id):
    return struct.pack('<QIIIII', unit, mount_id, 0, 0, 0, 0)


def build_ride_down(unit):
    return struct.pack('<Q', unit)


def f32(bits):
    return struct.unpack('<f', struct.pack('<I', bits & 0xffffffff))[0]


class Mounts:
    def __init__(self, session):
        self.s = session
        self.data = load(session.server)
        self.mounted = None            # mount spell id while riding
        self.run_mod = 0               # field 22 bits before mounting
        self.timer = None

    # -- what the hero knows -------------------------------------------------------------------
    def spell_ids(self):
        return set(self.data['mounts']) | set(self.data['riding'])

    def known(self):
        if self.s.selected_guid is None:
            return set()
        # the class column: the start kit (playercreateinfo) already saves the race's riding permit
        klass = self.s.selected_row['class'] if self.s.selected_row else 0
        return set(self.s.db.character_spells(self.s.selected_guid, klass)) & self.spell_ids()

    def name(self, spell_id):
        row = self.data['mounts'].get(spell_id) or self.data['riding'].get(spell_id) or {}
        return row.get('name') or f'spell {spell_id}'

    def hero(self):
        return ch.wire_guid(self.s.selected_guid)

    # -- items --------------------------------------------------------------------------------
    def use_item(self, row):
        """True when the item is a mount item (used or refused here)."""
        item = self.data['items'].get(row['entry_id'])
        if item is None:
            return False
        known = self.known()
        missing = [r for r in item['requires'] if r not in known]
        if missing:
            self.s.party.system(f"Requires {self.name(missing[0])}.")
            return True
        if item['spell'] in self.data['mounts']:                 # temporary bond: ride at once
            self.cast(item['spell'], learned=True)
            return True
        new = [t for t in self.data['learn'].get(item['spell'], ()) if t not in known]
        if not new:
            self.s.party.system("You already know this.")
            return True
        from .item_service import delete_bag_item
        delete_bag_item(self.s.server, self.s.db, self.s.selected_guid, row['guid'], row['slot'], 1)
        self.teach(new)
        return True

    def teach(self, spells, announce=True):
        for spell_id in spells:
            self.s.db.learn_spell(self.s.selected_guid, spell_id)
        game = self.s.gameplay
        if game is not None and game.book:
            game.refresh_kit()                                   # 0x0257 for each new spell
        else:                                                    # no spell book data: just teach
            for spell_id in spells:
                self.s.send(0x0257, wire.build_spell_learn(spell_id))
            if game is not None:
                game.known |= set(spells)
        for spell_id in spells if announce else ():
            self.s.party.system(f"You have learned {self.name(spell_id)}.")
        log.info('%s learned mount spells %s', self.s.peer, spells)

    # -- casting ------------------------------------------------------------------------------
    def fail(self, spell_id, code):
        self.s.send(0x0251, wire.build_spell_failed(self.hero(), spell_id, code))

    def cast(self, spell_id, learned=False):
        game = self.s.gameplay
        mount = self.data['mounts'][spell_id]
        if not learned and spell_id not in self.known():
            return self.fail(spell_id, wire.NOT_LEARNED)
        if self.mounted == spell_id:
            return self.dismount()
        if game is not None and (game.combat.hero_dead or game.casting):
            return self.fail(spell_id, wire.CASTING)
        from .consumables import in_combat
        if game is not None and in_combat(game):
            self.s.party.system("You can't mount while in combat.")
            return self.fail(spell_id, wire.INTERRUPTED)
        if getattr(self.s, 'instance', None) is not None:
            self.s.party.system("You can't mount here.")
            return self.fail(spell_id, wire.INTERRUPTED)
        if self.mounted:
            self.dismount()
        hero, pos = self.hero(), self.s.hero_pos
        self.s.send(0x024a, wire.build_spell_start(hero, spell_id, mount['cast'], 0, hero, pos))
        if game is not None:
            game.casting = True

        def done():
            self.timer = None
            if game is not None:
                game.casting = False
            if not self.s.world_ready or (game is not None and (game.closed or game.combat.hero_dead)):
                return
            self.s.send(0x024b, wire.build_spell_go(hero, spell_id, 0, hero, self.s.hero_pos))
            self.ride(spell_id)
        if mount['cast'] > 0:
            self.timer = self.s.server.loop.call_later(mount['cast'] / 1000, done)
        else:
            done()

    def ride(self, spell_id):
        mount = self.data['mounts'][spell_id]
        self.mounted = spell_id
        self.run_mod = self.s.hero_fields.get(ch.F_RUN_MOD, 0)
        self.send_both(RIDE_ON, build_ride_on(self.hero(), mount['mount']))
        self.s.gm.set_fields({ch.F_RUN_MOD: ch.f32_bits(f32(self.run_mod) + mount['speed'] / 100)})
        log.info('%s mounted %s (+%d%% speed)', self.s.peer, mount['name'], mount['speed'])

    def dismount(self, notify=True):
        if self.timer is not None:                               # a mount cast in progress
            self.timer.cancel()
            self.timer = None
            if self.s.gameplay is not None:
                self.s.gameplay.casting = False
        if self.mounted is None:
            return
        self.mounted = None
        if notify and self.s.world_ready and self.s.selected_guid is not None:
            self.send_both(RIDE_DOWN, build_ride_down(self.hero()))
            self.s.gm.set_fields({ch.F_RUN_MOD: self.run_mod})
        else:
            self.s.hero_fields[ch.F_RUN_MOD] = self.run_mod
        log.info('%s dismounted', self.s.peer)

    def send_both(self, opcode, payload):
        self.s.send(opcode, payload)
        from .visibility import Visibility
        Visibility.of(self.s.server).relay(self.s, opcode, payload)


def of(session):
    m = getattr(session, '_mounts', None)
    if m is None:
        m = session._mounts = Mounts(session)
    return m


def handlers(session, current) -> dict:
    """Wraps use item / spell cast / start attack and session.send; adds C2S 0x0903. The mount and
    riding spells the hero learned join its kit (Gameplay.kit)."""
    prev_031b = current[0x031B]
    prev_0247 = current[0x0247]
    prev_0137 = current[0x0137]
    mounts = of(session)
    game = session.gameplay
    if game is not None:
        kit = game.kit
        game.kit = lambda: kit() | mounts.known()
        died = game.combat.hero_died

        def hero_died(*args, **kwargs):
            mounts.dismount()
            return died(*args, **kwargs)
        game.combat.hero_died = hero_died
    send = session.send

    def sending(opcode, payload=b''):
        if opcode == LOAD_MAP and mounts.mounted:              # map change, select: the client resets
            mounts.dismount(notify=False)
        send(opcode, payload)
    session.send = sending
    close = session.close

    def closing():
        mounts.dismount(notify=False)
        close()
    session.close = closing

    def in_world():
        return session.gameplay is not None and session.world_ready and session.selected_guid is not None

    def on_use_item(payload):
        if in_world():
            from .crafting import parse_use_item
            slot, guid, *_ = parse_use_item(payload)
            row = next((r for r in session.db.list_items(session.selected_guid)
                        if r['slot'] == slot and r['guid'] == guid), None)
            if row is not None and mounts.use_item(row):
                return
        prev_031b(payload)

    def on_cast(payload):
        if in_world() and len(payload) >= 4:
            spell_id = struct.unpack_from('<I', payload)[0]
            if spell_id in mounts.data['mounts']:
                mounts.cast(spell_id)
                return
            mounts.dismount()
        prev_0247(payload)

    def on_attack(payload):
        if in_world():
            mounts.dismount()
        prev_0137(payload)

    def on_ride_down(payload):
        if in_world():
            mounts.dismount()

    return {0x031B: on_use_item, 0x0247: on_cast, 0x0137: on_attack, C2S_RIDE_DOWN: on_ride_down}
