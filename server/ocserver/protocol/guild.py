"""Guild packets (0x0856..0x0876, 0x0232). Guild ids and member guids are u32 (the low word of
the character guid, Hero+8); Hero+0x2b40 holds the guild id and every C2S request but create and
the invite answer ends with it [C].

C2S (CGameSession::Send*) [C]:
  0x0856 SendAddGuild @0x100039318      str16 name, u64 DlgGuildCreate+0x2d8 [I: the Guild Stone's
                                        item guid], u32 Hero+0x18->+0xc [U]
  0x0858 SendQuitGuild @0x10003954c     u32 hero guid, u32 guild
  0x085A SendGuildInvite @0x10003964c   u32 1 [U], str16 name, u32 guild
  0x085C SendGuildInviteRecv @0x100039844  u32 a, u32 b, u8 accept: GuildInviteQuestion
                                        @0x100363e24 echoes the invite's two u32s swapped
                                        (GuildInviteData +0x34, +0x30)
  0x088C SendGuildInviteRespon @0x10003999c  u32, u32, u32 error (0xa013 when the hero is gone)
  0x0860 SendGuildKick @0x100039ae8     u32 member, u32 guild
  0x0862 SendGuildRise @0x100039be4     u32 member, u32 new rank, u32 guild
                                        (DlgGuildInteractor::onClicked: rank + 1 demotes)
  0x0864 SendGuildChangeRemark @0x100039d44  u32 member, str16 remark, u32 guild
  0x0866 SendGetGuildInfo / 0x0868 SendGetGuildMemberInfo   empty
  0x086A SendGuildChangeTitle @0x10003a118  u32 rank, str16 rank title, u32 guild
  0x086C SendGuildChangeTip @0x100039f38    str16 notice, u32 guild

S2C (CGameSession::Handle*) [C]:
  0x0857 HandleAddGuild @0x100026878    i32: > 0 guild id ("Guild created successfully", 0x347;
                                        sets field 0x42), -3 "name already in use" (0x516), else
                                        "Guild creation failed" (0x346); closes DlgGuildCreate
  0x0859 HandleQuitGuild @0x10002696c   i32: non-zero clears field 0x42 and the guild (left)
  0x085B HandleGuildInvite @0x100026a04  i32 code, str16 name (INVITE_*)
  0x085D HandleGuildInviteRecv @0x100026c88  str16 inviter, str16 guild, u32 a (must be non-zero),
                                        u32 b -> IGM::ReceiveGuildInviteInfo, "%s invites you to
                                        join %s." (0x34a)
  0x085E HandleGuildInviteRecvInvitor   str16 name, u32 ok (0 -> "Inviting [%s] ... failed.",
                                        else the client asks for the member list)
  0x085F HandleGuildInviteRecvReceiver  u32 ok (non-zero -> member list request)
  0x0861 HandleGuildKick @0x1000271cc   u32 non-zero: "You have been kicked out of the guild."
  0x0863 HandleGuildRise @0x1000272c4   str16, u32, u32 [U]; refreshes the member list
  0x0865 HandleGuildChangeRemark        str16: the remark of the member DlgGuildInteractor shows
  0x0867 / 0x0869 HandleGetGuildInfo @0x1000275a8  u32 has-guild; then UnpackGuildInfo; 0x0869
                                        adds u32 member count + UnpackGuildMemberInfo each
  0x086B / 0x086D (title / notice changed)  u32, ignored
  0x086E..0x0873, 0x0876 HandleGuildMsg @0x100027830  u32, str16 a, str16 b, str16 c, u32 rank:
                                        a line in the Guild chat channel (MSG_*), then a member
                                        list refresh while the guild window is open
  0x0232 HandlePlayerChangeGuild @0x1000261b8  u64 player guid, str16 guild name: Player+0xe8,
                                        the name drawn under the hero's (same field as the
                                        ObjectCreate's second str16, Player::LoadFromCreatePacket)

UnpackGuildInfo @0x10002b87c into GuildInformation (Hero+0x2b40): u32 id, str16 name, 11 x u32
[U], 4 x (str16 rank title, u32 [U], u32 [U]) (empty title -> the client's 0x32b..0x32e "Guild
Master", "Administrator", "Member", "New Member"), u32 member count (+0xd0), str16 notice (+0xd8,
DlgGuildManage::SetInfo).
UnpackGuildMemberInfo @0x10002be1c into GMember_Info_Client (0x58 bytes): str16 remark (+0x18),
u32 rank (+0x30: 0 master, 1 administrator, 2 member, 3 new), str16 name (+0x00), u8 level (+0x35,
gud_InfoRow::SetInfo), u16 map (+0x36), f32 x, y, z (+0x48..+0x50; DlgGuildList::onClicked looks
up the zone from map, x and z), u8 [U] (+0x34), u32 [U] (+0x38), u8 online (+0x3c), u8 gender
(+0x3d, "he"/"she"), u32 guid (+0x40, matched against Hero+8), u8 class (+0x44, 1..4).
"""
import struct
from dataclasses import dataclass, field

from .packet import PacketReader, PacketWriter

MASTER, ADMIN, MEMBER, NEW_MEMBER = range(4)
RANK_NAMES = ("Guild Master", "Administrator", "Member", "New Member")   # client 0x32b..0x32e

CREATE_NAME_TAKEN = -3          # [C] 0x516; any other value <= 0 -> 0x346
CREATE_FAILED = 0

# [C] HandleGuildInvite codes -> string.bin en.bar
INVITE_SENT = 1                 # 0x34e 'You have invited [%s] to join "%s".'
INVITE_PENDING = 0x61           # 0x34f 'Player [%s] has been invited already.'
INVITE_FULL = 0x62              # 0x350 'Your guild is full.'
INVITE_NO_PLAYER = 0x63         # 0x351 'Player [%s] does not exist.'
INVITE_HAS_GUILD = 0x64         # 0x352 'Player [%s] has already joined a guild.'
INVITE_OFFLINE = 0x65           # 0x353 'Player [%s] is offline.'
INVITE_SAME_GUILD = 0x66        # 0x542 'Player [%s] has already joined your guild.'

# [C] HandleGuildMsg opcodes and their texts (string.bin)
MSG_JOINED = 0x086E             # 0x543 '%s has joined the guild.'
MSG_MASTER = 0x086F             # 0x544 'The guild master has been changed to %s.'
MSG_RANK = 0x0870               # 0x545 '<b>'s rank has been changed to <c>.' (c empty: rank name)
MSG_KICKED = 0x0871             # 0x546 '%s has been kicked out of the guild.'
MSG_LEFT = 0x0872               # 0x547 '%s has left the guild.'
MSG_NOTICE = 0x0873             # 0x548 'Guild Notice: %s'
MSG_DISMISSED = 0x0876          # 0x67c 'Your guild was dismissed.'

INFO_U32 = 11


@dataclass
class MemberInfo:
    guid: int
    name: str
    rank: int
    level: int = 1
    klass: int = 0
    gender: int = 0
    online: bool = False
    map_id: int = 0
    pos: tuple = (0.0, 0.0, 0.0)
    remark: str = ""


@dataclass
class GuildInfo:
    id: int
    name: str
    titles: list = field(default_factory=lambda: [""] * 4)
    notice: str = ""
    members: list = field(default_factory=list)


def _guild(w: PacketWriter, g: GuildInfo) -> PacketWriter:
    w.u32(g.id).str16(g.name)
    for _ in range(INFO_U32):
        w.u32(0)
    for title in (list(g.titles) + [""] * 4)[:4]:
        w.str16(title).u32(0).u32(0)
    return w.u32(len(g.members)).str16(g.notice)


def _member(w: PacketWriter, m: MemberInfo) -> PacketWriter:
    x, y, z = m.pos
    return (w.str16(m.remark).u32(m.rank).str16(m.name).u8(min(m.level, 255)).u16(m.map_id)
            .f32(x).f32(y).f32(z).u8(0).u32(0).u8(1 if m.online else 0).u8(m.gender)
            .u32(m.guid & 0xFFFFFFFF).u8(m.klass))


def build_guild_info(g: GuildInfo | None, with_members: bool) -> bytes:
    """0x0867 (with_members False) / 0x0869 (True). None = no guild (u32 0)."""
    if g is None:
        return PacketWriter().u32(0).bytes()
    w = _guild(PacketWriter().u32(1), g)
    if with_members:
        w.u32(len(g.members))
        for m in g.members:
            _member(w, m)
    return w.bytes()


def build_add_guild(result: int) -> bytes:
    return PacketWriter().i32(result).bytes()


def build_quit_guild(ok: bool = True) -> bytes:
    return PacketWriter().i32(1 if ok else 0).bytes()


def build_invite_result(code: int, name: str) -> bytes:
    return PacketWriter().i32(code).str16(name).bytes()


def build_invite_recv(inviter: str, guild: str, inviter_guid: int, guild_id: int) -> bytes:
    """0x085D to the invitee: a = the inviter's guid, b = the guild id [I]; the answer 0x085C
    comes back as (b, a, accept)."""
    return PacketWriter().str16(inviter).str16(guild).u32(inviter_guid & 0xFFFFFFFF).u32(guild_id).bytes()


def build_invitor_result(name: str, ok: bool) -> bytes:
    return PacketWriter().str16(name).u32(1 if ok else 0).bytes()


def build_receiver_result(ok: bool) -> bytes:
    return PacketWriter().u32(1 if ok else 0).bytes()


def build_kicked() -> bytes:
    return PacketWriter().u32(1).bytes()


def build_rise(name: str, guid: int, rank: int) -> bytes:
    return PacketWriter().str16(name).u32(guid & 0xFFFFFFFF).u32(rank).bytes()


def build_remark(remark: str) -> bytes:
    return PacketWriter().str16(remark).bytes()


def build_ack() -> bytes:
    """0x086B / 0x086D: one u32 the client skips."""
    return PacketWriter().u32(0).bytes()


def build_guild_msg(a: str = "", b: str = "", c: str = "", rank: int = 0) -> bytes:
    return PacketWriter().u32(0).str16(a).str16(b).str16(c).u32(rank).bytes()


def build_player_change_guild(player_guid: int, guild_name: str) -> bytes:
    """0x0232: the guild name under a player's name ("" clears it)."""
    return PacketWriter().u64(player_guid).str16(guild_name).bytes()


# -- C2S --------------------------------------------------------------------------
def parse_add_guild(payload: bytes):
    r = PacketReader(payload)
    name = r.str16()
    stone = r.u64() if r.remaining() >= 8 else 0
    return name, stone


def parse_invite(payload: bytes) -> str:
    r = PacketReader(payload)
    r.u32()
    return r.str16()


def parse_invite_answer(payload: bytes):
    """0x085C -> (guild id, inviter guid, accept)."""
    a, b = struct.unpack_from('<II', payload)
    return a, b, bool(payload[8]) if len(payload) > 8 else False


def parse_invite_respon(payload: bytes):
    """0x088C -> (guild id, inviter guid, error)."""
    return struct.unpack_from('<III', payload)


def parse_member(payload: bytes) -> int:
    return struct.unpack_from('<I', payload)[0]


def parse_rise(payload: bytes):
    return struct.unpack_from('<II', payload)


def parse_u32_str(payload: bytes):
    """0x0864 remark / 0x086A rank title: u32, str16."""
    r = PacketReader(payload)
    return r.u32(), r.str16()


def parse_str(payload: bytes) -> str:
    return PacketReader(payload).str16()
