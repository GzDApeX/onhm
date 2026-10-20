"""Party bots: server-controlled players that join the hero's group, follow and (combat, next
step) fight beside them. Design ideas from AzerothCore's mod-playerbots (via 0xVe1L/the-lab:
pick a slot by role -> class -> level, bots are teleported to their master) and BloogBot (one
combat routine per class on a shared core); no code is taken from either.

How the client sees a bot [C]:
  * ObjectServer::SpawnUnit @0x10012f848: a 0x0094 whose guid has high word 0x20a and is not the
    hero's own builds a new Player and runs the same LoadFromCreatePacket chain as the hero, so a
    bot is sent with world.build_hero_object_create (the Hero-only tail is simply not read).
  * Moves: 0x0096 ObjectUpdatePosition (protocol/combat.build_creature_move), as for creatures.
  * Group: a bot is a groups.Member, so the party frames, invites and kill sharing just work.

Policy [I]:
  * `.bot add <warrior|mage|ranger|monk> [name]` (GM) makes a bot of the master's level and race
    with its class's start kit worn; `.bot remove [name|all]`, `.bot list`. At most
    groups.MAX_MEMBERS - 1 bots; they live only while the master is logged in.
  * Bots stand in a fan behind the master (FORMATION) and walk to their spot at run speed once the
    master is more than FOLLOW_SLACK from it, checked every TICK seconds. After a map change or
    dungeon entry they appear beside the master again.
"""
import logging
import math

from . import groups as gr
from . import server_tables
from .protocol import character as ch, world
from .protocol import item as it
from .protocol.combat import build_creature_move
from .protocol import team as tp

log = logging.getLogger(__name__)

BOT_LOW_BASE = 0x7E000000           # [I] bot guids: 0x20a << 32 | BOT_LOW_BASE + n (no DB row)
CLASSES = {'warrior': 1, 'mage': 2, 'ranger': 3, 'monk': 4}
NAMES = {1: ('Brannoc', 'Hilde', 'Torvald'), 2: ('Elowen', 'Mirabel', 'Quill'),
         3: ('Fenna', 'Ashby', 'Rook'), 4: ('Oswin', 'Sera', 'Tamsin')}
TICK = 0.5
FOLLOW_SLACK = 2.5                  # metres off its spot before a bot walks
FORMATION = ((-2.5, -2.0), (2.5, -2.0), (0.0, -4.0))    # (right, forward) metres per bot slot
HP_PER_LEVEL = 60                   # [I] until bot stats use hero_stats


def bot_guid(serial):
    return (0x20a << 32) | (BOT_LOW_BASE + serial)


def is_bot_guid(guid):
    return guid >> 32 == 0x20a and guid & 0xffffffff >= BOT_LOW_BASE


class Bot(gr.Member):
    def __init__(self, master, serial, klass, name):
        self.master = master                # WorldSession
        self.guid = bot_guid(serial)
        self.name = name
        self.klass = klass
        row = master.selected_row
        self.race, self.gender = row['race'], (serial % 2)
        self.level = master.hero_fields.get(ch.F_LEVEL, row['level'])
        self.max_hp = self.hp = HP_PER_LEVEL * self.level + 100
        self.slot = 0
        self.pos = tuple(master.hero_pos)
        self.map_id = master.map_id
        self.shown = False

    # -- groups.Member ------------------------------------------------------------
    @property
    def online(self):
        return self.master is not None and self.master.world_ready

    def info(self):
        x, y, z = self.pos
        return tp.Member(self.guid, self.name, race=self.race, klass=self.klass, gender=self.gender,
                         level=self.level, hp_pct=max(0, min(100, round(100 * self.hp / self.max_hp))),
                         power_pct=100, online=self.online, map_id=self.map_id or 0,
                         instance=gr.instance_id(self.master) if self.master else 0, x=x, y=y, z=z)

    def same_place(self, other):
        return (self.online and other.online and isinstance(other, gr.PlayerMember)
                and other.s is self.master and math.dist(self.pos, other.s.hero_pos) <= gr.SHARE_RANGE)

    # -- the client's view --------------------------------------------------------
    def equipment(self):
        kit = server_tables.player_create(server_tables.load_server_tables(self.master.server),
                                          self.race, self.klass) or {}
        catalog = getattr(self.master.server, 'item_catalog', {})
        worn = {}
        for entry, _count in kit.get('items', ()):
            raw = (catalog.get(entry) or {}).get('raw') or {}
            if not it.can_equip(raw):
                continue
            slot = it.equip_slot_for(raw, set(worn))
            if slot is not None:
                worn[slot] = (entry, raw)
        return it.equip_block(worn)

    def fields(self):
        f = {ch.F_LEVEL: self.level, ch.F_GENDER: self.gender, ch.F_RACE: self.race,
             ch.F_CLASS: self.klass, ch.F_DISPLAY_ID: ch.player_display_id(self.race, self.gender),
             ch.F_HP: self.hp, ch.F_MAX_HP: self.max_hp, ch.F_RESOURCE: 100, ch.F_MAX_RESOURCE: 100,
             ch.F_WALK_SPEED: ch.f32_bits(self.master.cfg.walk_speed),
             ch.F_RUN_SPEED: ch.f32_bits(self.master.cfg.run_speed)}
        return f

    def show(self):
        s = self.master
        self.map_id = s.map_id
        s.send(0x0094, world.build_hero_object_create(
            self.guid, s.map_id, *self.pos, name=self.name, fields=self.fields(), equip=self.equipment(),
            instance=gr.instance_id(s)))
        self.shown = True

    def hide(self):
        if self.shown and self.online:
            self.master.send(0x009c, it.build_object_remove(self.guid))
        self.shown = False

    def spot(self):
        """Where this bot should stand: its FORMATION slot behind the master's facing [I]."""
        s = self.master
        x, y, z = s.hero_pos
        fx, fz = getattr(s, 'hero_facing', (0.0, 1.0))
        right, forward = FORMATION[self.slot % len(FORMATION)]
        # right-hand vector of facing (fx, fz) is (fz, -fx)
        return (x + right * fz + forward * fx, y, z - right * fx + forward * fz)

    def follow(self):
        if not (self.online and self.shown) or self.master.map_id != self.map_id:
            return
        dest = self.spot()
        if math.dist(self.pos, dest) <= FOLLOW_SLACK:
            return
        if math.dist(self.pos, dest) > 60:          # far behind (teleport, fell off): catch up
            self.pos = dest
            return self.show()
        speed = self.master.cfg.run_speed
        self.master.send(0x0096, build_creature_move(self.guid, self.pos, dest, speed))
        self.pos = dest


class Bots:
    """Server-wide: every master's bots and the follow ticker."""

    def __init__(self, server):
        self.server = server
        self.by_master = {}         # master wire guid -> [Bot]
        self.serial = 0
        self.timer = None

    @staticmethod
    def of(server):
        bots = getattr(server, 'bots', None)
        if bots is None:
            bots = server.bots = Bots(server)
        return bots

    def mine(self, session):
        return self.by_master.get(ch.wire_guid(session.selected_guid), [])

    def add(self, session, klass, name=None):
        groups = gr.Groups.of(self.server)
        me = ch.wire_guid(session.selected_guid)
        group = groups.group_of(me)
        if group is None:
            leader = session.party.me()
            group = gr.Group(leader)
            groups.by_member[leader.guid] = group
            session.party.member = leader
        elif group.leader != me:
            raise ValueError('only the group leader can add bots')
        if group.full():
            raise ValueError('your group is full')
        taken = {b.name for b in self.mine(session)}
        name = name or next((n for n in NAMES[klass] if n not in taken), f'Bot{self.serial + 1}')
        if any(m.name.lower() == name.lower() for m in group.members.values()):
            raise ValueError(f'{name} is already in your group')
        self.serial += 1
        bot = Bot(session, self.serial, klass, name)
        bot.slot = len(self.mine(session))
        bot.pos = bot.spot()
        self.by_master.setdefault(me, []).append(bot)
        bot.show()
        groups.add(group, bot)
        self._start()
        log.info('%s added bot %s (class %d, level %d)', session.peer, name, klass, bot.level)
        return bot

    def remove(self, session, bot):
        bot.hide()
        gr.Groups.of(self.server).remove(bot.guid)
        mine = self.mine(session)
        if bot in mine:
            mine.remove(bot)
        for i, b in enumerate(mine):
            b.slot = i
        log.info('%s removed bot %s', session.peer, bot.name)

    def remove_all(self, session):
        for bot in list(self.mine(session)):
            self.remove(session, bot)
        self.by_master.pop(ch.wire_guid(session.selected_guid), None)

    def entered(self, session):
        """Master entered a map (login, map change, dungeon): bots appear at their spots."""
        for bot in self.mine(session):
            bot.master = session
            bot.pos = bot.spot()
            bot.show()

    def _start(self):
        loop = getattr(self.server, 'loop', None)
        if self.timer is None and loop is not None and self.by_master:
            self.timer = loop.call_later(TICK, self.tick)

    def tick(self):
        self.timer = None
        for bots in list(self.by_master.values()):
            for bot in bots:
                try:
                    bot.follow()
                except Exception:                       # one bad bot must not stop the rest
                    log.exception('bot %s follow failed', bot.name)
        self._start()
