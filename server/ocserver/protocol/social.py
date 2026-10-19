"""Friends / ignore list packets (DlgFriendList, Hero::Social*).

Tags: [C] read from the client code at the address given, [I] inferred, [U] unknown.

C2S 0x051F SendSocialAdd @0x10005b00c        u32 1, u64 guid, u8 is_friend           [C]
           SendSocialAddByName @0x10005b1d0  u32 2, str16 name, u8 is_friend         [C]
           (DlgFriendList::MsgBoxCallBack_AddFriend @0x10021cd78 adds back by name)
C2S 0x0520 SendSocialDel @0x10005b434        u64 guid, u8 is_friend                  [C]
C2S 0x051B SendSocialSameGsFriendsExtendDataUpdate @0x10005b52c   empty              [C]

An entry (tag_ItemData) as the client reads it, shared by 0x0522/0x0523/0x051A:
    u64 guid, str16 name, u8 online (item+0x20, "Offline" when 0, tag_Item::SetText
    @0x10021b7a8); if online & 1: u32 gs id, str16 gs name, and when that gs id equals the
    packet's own gs id the 13-byte extend data follows.                             [C]
Extend data, tag_ItemData::LoadExtendDataFromPacket @0x10021c8f8:
    u8 level (+0x42, the "Lv %d"), u8 race (+0x43) [I], u8 class (+0x44) [I], u16 map,
    f32 x, f32 y (zone name = ZoneMgr::GetCurTopZoneNameFromMap(map, x, y)),
    u8 gender (+0x45, row of the race/class name tables) [I].                       [C]

S2C 0x0522 SocialUpdate @0x10005ecf8 (clears both lists first):
    u32 gs id, str16 gs name, u32 n, n x friend entry, u32 m, m x {u64 guid, str16 name}
    (the second list is the ignore list: Hero::SocialAddPlayer(.., false)).        [C]
S2C 0x0523 SocialAddResp @0x10005f8ec:
    u8 is_friend; friend: u32 gs id, str16 gs name, then the friend entry;
    ignore: u64 guid, str16 name.                                                    [C]
S2C 0x0524 SocialDelResp @0x10005fe30: u8 is_friend, u64 guid.                     [C]
S2C 0x051A SocialPlayerOnlineStatus @0x10005f300:
    u64 guid, u8 online, str16 name; online: u32 gs id, str16 gs name, u32 gs id,
    str16 gs name, extend data when the two ids match.                              [C]
S2C 0x051C SocialSameGsFriendsExtendDataUpdateResp @0x10005fefc:
    u32 n, n x {u64 guid, extend data}.                                              [C]
S2C 0x0A77 AddFriendMsg @0x10005f724: u32 [U, skipped], str16 name, u32 [U, skipped];
    opens "%s has added you as a friend. Do you want to add %s as your friend?" (string
    0x76c), whose yes sends SendSocialAddByName(name, true).                        [C]
"""
from dataclasses import dataclass

from .packet import PacketReader, PacketWriter

ADD_BY_GUID, ADD_BY_NAME = 1, 2     # [C] first u32 of 0x051F


@dataclass
class SocialAdd:
    is_friend: bool
    guid: int = 0
    name: str = ""


def parse_social_add(payload: bytes) -> SocialAdd:
    r = PacketReader(payload)
    mode = r.u32()
    if mode == ADD_BY_NAME:
        name = r.str16()
        return SocialAdd(bool(r.u8() & 1), name=name)
    guid = r.u64()
    return SocialAdd(bool(r.u8() & 1), guid=guid)


def parse_social_del(payload: bytes) -> tuple[int, bool]:
    r = PacketReader(payload)
    return r.u64(), bool(r.u8() & 1)


@dataclass
class Extend:
    level: int
    race: int
    klass: int
    map_id: int
    x: float
    y: float
    gender: int

    def write(self, w: PacketWriter) -> PacketWriter:
        return (w.u8(self.level).u8(self.race).u8(self.klass).u16(self.map_id)
                .f32(self.x).f32(self.y).u8(self.gender))


@dataclass
class Entry:
    guid: int                    # wire guid (0x20A << 32 | db guid)
    name: str
    extend: Extend | None = None   # None = offline


def _write_entry(w: PacketWriter, e: Entry, gs_id: int, gs_name: str):
    w.u64(e.guid).str16(e.name).u8(1 if e.extend else 0)
    if e.extend:
        e.extend.write(w.u32(gs_id).str16(gs_name))


def build_social_update(gs_id: int, gs_name: str, friends, ignored) -> bytes:
    w = PacketWriter().u32(gs_id).str16(gs_name).u32(len(friends))
    for e in friends:
        _write_entry(w, e, gs_id, gs_name)
    w.u32(len(ignored))
    for e in ignored:
        w.u64(e.guid).str16(e.name)
    return w.bytes()


def build_social_add_resp(is_friend: bool, entry: Entry, gs_id: int, gs_name: str) -> bytes:
    w = PacketWriter().u8(1 if is_friend else 0)
    if not is_friend:
        return w.u64(entry.guid).str16(entry.name).bytes()
    _write_entry(w.u32(gs_id).str16(gs_name), entry, gs_id, gs_name)
    return w.bytes()


def build_social_del_resp(is_friend: bool, guid: int) -> bytes:
    return PacketWriter().u8(1 if is_friend else 0).u64(guid).bytes()


def build_online_status(entry: Entry, gs_id: int, gs_name: str) -> bytes:
    w = PacketWriter().u64(entry.guid).u8(1 if entry.extend else 0).str16(entry.name)
    if entry.extend:
        entry.extend.write(w.u32(gs_id).str16(gs_name).u32(gs_id).str16(gs_name))
    return w.bytes()


def build_extend_update(entries) -> bytes:
    w = PacketWriter().u32(len(entries))
    for e in entries:
        e.extend.write(w.u64(e.guid))
    return w.bytes()


def build_add_friend_msg(name: str) -> bytes:
    return PacketWriter().u32(0).str16(name).u32(0).bytes()
