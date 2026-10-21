"""The client's dungeon queue (DlgRandDungeon / CRandDungeon), answered at once: with party bots
(bots.py) the group is always complete, so a queue pops straight away and you enter with your bots.

Wire [C] (decompiles in re/data/dec, CGameSession @0x10003b1a8.. / 0x100029b08..):
  C2S 0x0A07 SendRandDungeonJoinQueue: u32 DungeonQueueType, u32 DungeonSpecificMap (an index
      into the client's 18-entry table below, CRandDungeon::GetDunInfoGivenSpecMap @0x10039144c).
  S2C 0x0A0A HandleRandDungeonQueueResult: u32 error (non-zero shows string 0x70c and stops),
      u32 estimated wait in seconds (shown with string 0x70b), queue state -> 1.
  S2C 0x0A0B HandleRandDungeonEnterMapConfirm: u32 the hero's role (s_randDungeon+0x88; the
      "Found a group! Your role is" box, DlgSelRanDungeonProf::_InitText @0x1002abe78, picks its
      text by it: 0 tank, 1 healer, 2 dps; ::Show offers tank to class 1 and healer to class 4),
      opens the "enter the dungeon?" box (ShowMsgBox 1).
  C2S 0x0A0C SendRandDungeonEnterMapConfirmResp: u8 accept (CRandDungeon::MsgBoxCallback).
  C2S 0x0A0D SendRandDungeonQuitQueue (empty) -> S2C 0x0A0E HandleRandDungeonQuitQueueResp:
      u32 result (0 ok, shows 0x70d "left the queue"; 2 also accepted quietly).
  The 18 entries (static table @0x100d158b8, 8 x u32 each: 2, index, String_Map name id, map id,
  legend min level, ...): even = normal, odd = "legend" (min level 60 or 70 in the table):
  Knahswahs 14, Swamp Eye 15, Eristar 17, Sailen Lower City 18, Palace 19, Eidolon 22,
  Mechanical Pyramid 25, Mechanical Dungeon 26, Insane Arcadian 29.
Policy [I]: a specific entry enters that dungeon (instances.DUNGEONS level gate plus the legend
level); anything else picks the highest normal entry the hero's level allows. The pop comes
POP_SECONDS after joining; legend entries switch the group to legend mode (dungeon_mode.py).
"""
import logging
import struct

from .protocol import character as ch

log = logging.getLogger(__name__)

JOIN, SEL_PROF_RESP, CONFIRM_RESP, QUIT = 0x0A07, 0x0A09, 0x0A0C, 0x0A0D
RESULT, CONFIRM, QUIT_RESP = 0x0A0A, 0x0A0B, 0x0A0E
POP_SECONDS = 2.0
# (map id, legend min level) per DungeonSpecificMap index [C data] @0x100d158b8
TABLE = [(14, 0), (14, 60), (15, 0), (15, 60), (17, 0), (17, 60), (18, 0), (18, 60), (19, 0), (19, 60),
         (22, 0), (22, 60), (25, 0), (25, 70), (26, 0), (26, 70), (29, 0), (29, 0)]
ERR_LEVEL = 1


def build_result(error, wait=0):
    return struct.pack('<II', error, wait)


ROLE_TANK, ROLE_HEALER, ROLE_DPS = 0, 1, 2
ROLE_OF_CLASS = {1: ROLE_TANK, 4: ROLE_HEALER}      # [I] warriors tank, monks heal, others dps


def build_confirm(role):
    return struct.pack('<I', role)


def build_quit_resp(result=0):
    return struct.pack('<I', result)


class DungeonQueue:
    def __init__(self, session):
        self.s = session
        self.pending = None          # (index, map id) waiting for the hero's yes
        self.timer = None

    def level(self):
        return self.s.hero_fields.get(ch.F_LEVEL, self.s.selected_row['level'])

    def resolve(self, spec):
        from .instances import DUNGEONS
        level = self.level()
        if 0 <= spec < len(TABLE):
            map_id, legend = TABLE[spec]
            d = DUNGEONS.get(map_id)
            return (spec, map_id) if d and level >= max(d.min_level, legend) else None
        usable = [(DUNGEONS[m].min_level, i, m) for i, (m, legend) in enumerate(TABLE)
                  if not legend and m in DUNGEONS and DUNGEONS[m].min_level <= level]
        return max(usable)[1:] if usable else None

    def on_join(self, payload):
        if len(payload) < 8 or self.s.selected_guid is None:
            return
        kind, spec = struct.unpack_from('<Ii', payload)
        choice = self.resolve(spec)
        if choice is None:
            log.info('%s dungeon queue %d/%d refused (level %d)', self.s.peer, kind, spec, self.level())
            return self.s.send(RESULT, build_result(ERR_LEVEL))
        self.cancel()
        self.pending = choice
        self.s.send(RESULT, build_result(0, int(POP_SECONDS)))
        self.timer = self.s.server.loop.call_later(POP_SECONDS, self.pop)
        log.info('%s queued for dungeon %d (entry %d)', self.s.peer, choice[1], choice[0])

    def pop(self):
        self.timer = None
        if self.pending and self.s.world_ready:
            klass = self.s.selected_row['class'] if self.s.selected_row else 0
            self.s.send(CONFIRM, build_confirm(ROLE_OF_CLASS.get(klass, ROLE_DPS)))

    def on_confirm(self, payload):
        accept = bool(payload[:1] and payload[0])
        choice, self.pending = self.pending, None
        if choice is None:
            return
        if not accept:
            return self.s.send(QUIT_RESP, build_quit_resp(0))
        from .instances import DUNGEONS
        from . import dungeon_mode
        dungeon = DUNGEONS[choice[1]]
        legend = bool(TABLE[choice[0]][1])
        if legend != dungeon_mode.chosen(self.s):          # a legend entry plays legend mode
            dungeon_mode.set_mode(self.s, legend)
            self.s.send(dungeon_mode.MODE, dungeon_mode.build_mode(legend))
        self.s.queued_spec = choice[0]                     # its reward when the dungeon is cleared
        log.info('%s enters %s from the queue', self.s.peer, dungeon.name)
        self.s.travel.go(dungeon.map_id, dungeon.inside)

    def on_quit(self, payload=b''):
        self.cancel()
        self.s.send(QUIT_RESP, build_quit_resp(0))

    def cancel(self):
        if self.timer is not None:
            self.timer.cancel()
            self.timer = None
        self.pending = None
