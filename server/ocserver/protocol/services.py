"""Wire formats for character services and daily systems (services.py). Little endian.

All layouts [C] from the senders/handlers named below (cached in re/data/dec/); message texts are
the client's string.bin en.bar ids. Meanings marked [I]/[U] where the code does not say.

C2S
  0x0041 SendCharacterRename @0x10001d6f8          u64 guid, str16 name (character select)
  0x0057 SendCharacterPaymentRename @0x10001d888   u64 guid, str16 name (in game, paid)
  0x0A02 SendGetOutwardInfo @0x10003ace0           empty
  0x0A04 SendChangeOutward @0x10003adc8            u32 x8 [I] race, gender, look x5, [U]
  0x0A06 SendEnterOWTracking @0x10003b0c0          empty (sent once the appearance scene is up)
  0x0AB0 SendGetDailyEvent / 0x0AB2 SendGetArenaEvent  empty; their S2C handlers are empty
  0x0ACC SendCheckVIPQuests @0x1000447a8           u64 guid, u8 open the dialog
  0x0ACE SendGetVIPQuestReward @0x1000443a0        u64 guid, u32 quest index
  0x0A5B SendVerifyExchangeCode @0x100044bbc       u64 guid, str16 code (3 s client throttle)
  0x0449 SendShareQuest @0x10003751c               u32, u32 [I] quest id and log slot
  0x044A SendAcceptShareQuest @0x1000373c4         u64 sharer, u32 quest, u8 accepted
         (DlgQuestLog::MsgBoxCallback @0x10029c0a4: button 0x22 -> 1, 0x44 -> 0)
  0x02B5 SendAuraCancel @0x100068f3c               u32 spell
  0x0500 SendStandState @0x100062484               u32 state
  0x050C SendDisableTutorial @0x1000693a4          u32 tutorial, u8 flag (no S2C answer exists)
  0x0513 SendSOS @0x10003f050                      empty ("Auto-Break Away", en.bar 0x31f)
  0x051D SendReportPlayer @0x100042578             str16 name (trimmed), str16 text
  0x0525 SendCharacterOption @0x10005a920          u32 option, u8 on
  0x0508 SendCheckTargetEquip @0x10005b9b0         u64 target guid
  0x0011 SendTrackEvent @0x100042a74/0x100042d24   u32 type, u32 operator, str16, str16
  0x0139 SendPlayerSwitchTarget @0x100020e9c       u32 0
S2C
  0x0042 HandleCharacterRenameRespon @0x100020db0  u32 result: 0 ok (0x6d4 / list refresh),
         else "name already used" (0x6d3; 0x5ba after a migration)
  0x0A01 HandleDailyBonus @0x10002114c             u32 days, then u32 item entry for every
         index i < days and for i == 6 (the day-7 prize); fills DlgDailyBonus (en.bar 0x6cf)
  0x0A03 HandleGetOutwardInfo @0x100029748         ChangeOutward::LoadOWInfoFromNetpack @0x1000dd5bc:
         u32 race price (-> +0x38 and gender +0x3c), u32 look price (+0x40), optional
         u32 'OWP1' 0x3150574f + u32 gender price. The client then opens the appearance scene.
  0x0A05 HandleChangeOutward @0x100029a38          HandleOWChangeFromNetpack @0x1000dd748: u32
         0x500d ok (0x6e6, asks to log out), 0x1002 price error (0x6e7), else 0x6e8
  0x0A5C HandleVerifyExchangeCode @0x100044d84      u32: 0 unknown 0x8bb, 1 expired, 2 not
         started, 3 used, 4 account type, 5 server, 6000 "sent to your mail box" 0x8c1
  0x0ACD HandleCheckVIPQuests @0x1000448e0          u64 guid, u32 n, n x 5 u32 [U], u8 show
  0x0ACF HandleGetVIPQuestReward @0x10004449c       u64 guid, u32 VIP level, u32 points,
         u32 points to next level, u32 quest index (marked rewarded)
  0x045A HandleQuestShared @0x100025a68             DlgQuestLog::ShowShareQuery @0x10029c528:
         u64 sharer, u32 quest, u32 quest level, str16 sharer name, u32 title String_Quest id
  0x0452 HandleQuestShareMsg @0x10006013c           u32 code; 1: (none) "You shared a quest";
         2: str16 name "%s shared a quest with you"; 14: u32 [U]; else u8 self, and when self
         is 0 a str16 name. Codes: 3 accepted, 4 refused, 6 busy, 7/8 can't accept, 9 level,
         10 prior quest, 11 already accepted, 12 finished, 13 log full.
  0x0503 HandleUnitStandState @0x10005ea80          u64 unit, u32 state (Unit::SetStandState)
  0x0509 HandleTargetPlayerDetail @0x100060fb4      u64 target, u32 n, n x (item ObjectCreate
         body: u64 guid + Item::LoadFromCreatePacket), CharacterAttribute (72 u32); DlgWatching
  0x0514 HandleSOSCooldown @0x100060670             u32 cooldown seconds (hero +0x89e0)
  0x051E HandleReportPlayer @0x1000429d8            u32: 0 "Success! Check your Mailbox for GM's
         reply." (0x5ec), 2 "Send failed. The character doesn't exist." (0x2d3)
  0x0144 HandleSwitchTarget @0x100020e28            u64 guid -> Hero::ChangeHeroTarget
"""
import struct

from .packet import PacketReader, PacketWriter

OW_MAGIC = 0x3150574F                 # 'OWP1'
OW_OK, OW_PRICE_ERROR, OW_SERVER_ERROR = 0x500D, 0x1002, 0
CODE_UNKNOWN, CODE_USED, CODE_MAILED = 0, 3, 6000
REPORT_OK, REPORT_NO_CHARACTER = 0, 2
SHARE_SENT, SHARE_INCOMING, SHARE_ACCEPTED, SHARE_REFUSED = 1, 2, 3, 4
SHARE_BUSY, SHARE_CANT, SHARE_LEVEL, SHARE_PRIOR = 6, 7, 9, 10
SHARE_HAS_IT, SHARE_FINISHED, SHARE_LOG_FULL = 11, 12, 13
BONUS_DAYS = 7


def parse_guid_name(payload):
    r = PacketReader(payload)
    return r.u64(), r.str16()


def parse_u32s(payload, n):
    return struct.unpack_from(f'<{n}I', payload)


def parse_accept_share(payload):
    r = PacketReader(payload)
    return r.u64(), r.u32(), bool(r.u8())


def parse_two_strings(payload):
    r = PacketReader(payload)
    return r.str16(), r.str16()


def parse_track_event(payload):
    r = PacketReader(payload)
    return r.u32(), r.u32(), r.str16(), r.str16()


def build_u32(value):
    return PacketWriter().u32(value).bytes()


def build_daily_bonus(days, entries):
    """`entries`: 7 item entries, index 6 the day-7 prize; only i < days and i == 6 are sent."""
    w = PacketWriter().u32(days)
    for i, entry in enumerate(entries[:BONUS_DAYS]):
        if i < days or i == BONUS_DAYS - 1:
            w.u32(entry)
    return w.bytes()


def build_outward_info(race_price, look_price, gender_price):
    return (PacketWriter().u32(race_price).u32(look_price).u32(OW_MAGIC).u32(gender_price).bytes())


def build_vip_quests(guid, quests=(), show=True):
    w = PacketWriter().u64(guid).u32(len(quests))
    for words in quests:
        for v in words:
            w.u32(v)
    return w.u8(1 if show else 0).bytes()


def build_vip_quest_reward(guid, level, points, next_points, index):
    return PacketWriter().u64(guid).u32(level).u32(points).u32(next_points).u32(index).bytes()


def build_quest_shared(sharer, quest_id, level, name, title_id):
    return PacketWriter().u64(sharer).u32(quest_id).u32(level).str16(name).u32(title_id).bytes()


def build_share_msg(code, name=None):
    """0x0452: codes 1 (no body) and 2 (name) as is; others say whose answer it is: name None =
    the receiver themself (self flag 1), else that player."""
    w = PacketWriter().u32(code)
    if code == SHARE_SENT:
        return w.bytes()
    if code == SHARE_INCOMING:
        return w.str16(name or '').bytes()
    if name is None:
        return w.u8(1).bytes()
    return w.u8(0).str16(name).bytes()


def build_stand_state(guid, state):
    return PacketWriter().u64(guid).u32(state).bytes()


def build_target_detail(guid, item_records, attributes):
    """`item_records`: item ObjectCreate payloads (u64 guid + body); `attributes`: 72-u32 block."""
    w = PacketWriter().u64(guid).u32(len(item_records))
    for record in item_records:
        w.raw(record)
    return w.raw(attributes).bytes()


def build_switch_target(guid):
    return PacketWriter().u64(guid).bytes()
