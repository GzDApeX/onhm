"""Party ("team") packets (CGameSession::*Team*, Team::*ByPacket, DlgTeam).

Tags: [C] read from the client code at the address given, [I] inferred, [U] unknown.

C2S 0x0406 SendTeamInvite(u64) @0x10007009c      u32 1, u64 target guid                   [C]
           SendTeamInvite(string) @0x100070190   u32 2, str16 target name                 [C]
           (DlgTeam::onClicked @0x100307fa8 invites the selected unit by guid)
C2S 0x0408 SendTeamAccept @0x100070330           u8 accept                                [C]
           (DlgTeam::MessageBoxCallback @0x1003083e0: accept = the "yes" button 0x22; the
           client also sends a decline itself when the inviter is masked, HandleTeamInvite)
C2S 0x040A SendTeamQuit @0x10007041c             empty                                    [C]
C2S 0x040D SendRemoveMember @0x100070680         u64 guid (kick)                          [C]
C2S 0x040E SendAssignLeader @0x10007076c         u64 guid                                 [C]
C2S 0x0404 SendTeamLootMethod @0x100070858       u32 method                               [C]
C2S 0x0405 SendTeamLootQuality @0x100070944      u32 quality                              [C]

S2C 0x0407 TeamInvite @0x100070a78: u64 inviter guid, str16 inviter name -> DlgTeam::SetInvited
    @0x1003082d8 shows "%s invites you to join a team." (string 0x1a5) with yes/no.       [C]
S2C 0x0413 TeamInviteSendSuccess @0x100070a30: empty; "Invite was successfully sent." (0x67a)
S2C 0x0410 TeamCreate @0x100070e48 -> Team::LoadTeamByPacket @0x100147528:
    u64 leader (+0x08), u32 loot method (+0x10), u32 loot quality (+0x14), str16 [U] (+0x18,
    never shown), u32 n, n x member (FUN_100147914). Replaces the whole list.            [C]
S2C 0x0411 TeamUpdate @0x100070f00 -> Team::UpdateTeamByPacket @0x100147cec: u32 mask, then
    bit0 u64 leader ("The team leader has been changed to %s." 0x4d7), bit1 u32 loot method
    (0x4d9), bit2 u32 loot quality (0x4d8, names 0x1fe + quality for 3..6), bit3 u32 n,
    n x {u64 guid, member state (FUN_1001483c8)} (adds unknown guids), bit4 str16.       [C]
S2C 0x040C TeamMemberAdd @0x100070f6c -> Team::LoadMemberByPacket @0x100148948: one member;
    "%s joined this team." (0x4dc).                                                       [C]
S2C 0x040B TeamMemberQuit @0x100070d94: u64 guid, u8 kicked -> Team::Remove @0x1001486e4:
    "%s has been kicked off this team." (0x4da) or "%s has quit this team." (0x4db).    [C]
S2C 0x0412 TeamDisband @0x100070cb0: u8 kicked: "You have been kicked off the team" (0x55b)
    or "Team has been disbanded." (0x572); drops the client's Team (Hero::DisbandTeam).  [C]

Member (FUN_100147914; offsets in the client's member record):
    u64 guid, str16 name (+0x20), u8 race (+0x38) [I], u8 class (+0x39: 1 shows rage, 3 power,
    else mana, DlgTeam::SetMateValue @0x100307ad0) [C], u8 gender (+0x3a) [I], u32 (+0x68) [U],
    u32 (+0x3c) [U], then the member state below.
Member state (the tail of the above; FUN_1001483c8 reads str16 name first):
    u16 map (+0x40, compared with the hero's map), u64 instance (+0x50, compared with the hero's
    LocatableObject +0x108; MapIndicator::DrawTeamMemberInMiniMap @0x1003551c0) [C],
    u8 level (+0x42) [I], u8 hp % (+0x43), u8 power % (+0x44) (used by DlgTeam::UpdateTeamMate
    @0x1003083fc while the mate's unit is not visible) [C], u8 online (+0x45, minimap skips
    offline mates) [C], u32 (+0x48) [U], f32 x, y, z (+0x58/+0x5c/+0x60, minimap dot) [C].
The member list includes the hero itself (the minimap skips the hero's own guid). DlgTeam has
three mate frames, so a team holds four players [I from the UI].
"""
from dataclasses import dataclass

from .packet import PacketReader, PacketWriter

INVITE, MEMBER_QUIT, MEMBER_ADD, CREATE, UPDATE, DISBAND, INVITE_SENT = (
    0x0407, 0x040B, 0x040C, 0x0410, 0x0411, 0x0412, 0x0413)
C_LOOT_METHOD, C_LOOT_QUALITY, C_INVITE, C_ACCEPT, C_QUIT, C_KICK, C_LEADER = (
    0x0404, 0x0405, 0x0406, 0x0408, 0x040A, 0x040D, 0x040E)
BY_GUID, BY_NAME = 1, 2                                # [C] first u32 of 0x0406
U_LEADER, U_LOOT_METHOD, U_LOOT_QUALITY, U_MEMBERS, U_NAME = 1, 2, 4, 8, 16


@dataclass
class Invite:
    guid: int = 0
    name: str = ""


def parse_invite(payload: bytes) -> Invite:
    r = PacketReader(payload)
    if r.u32() == BY_NAME:
        return Invite(name=r.str16())
    return Invite(guid=r.u64())


def parse_accept(payload: bytes) -> bool:
    return bool(PacketReader(payload).u8() & 1)


def parse_guid(payload: bytes) -> int:
    return PacketReader(payload).u64()


def parse_u32(payload: bytes) -> int:
    return PacketReader(payload).u32()


@dataclass
class Member:
    guid: int                  # wire guid
    name: str
    race: int = 0
    klass: int = 0
    gender: int = 0
    level: int = 1
    hp_pct: int = 100
    power_pct: int = 100
    online: bool = True
    map_id: int = 0
    instance: int = 0
    x: float = 0.0
    y: float = 0.0
    z: float = 0.0

    def write_state(self, w: PacketWriter) -> PacketWriter:
        return (w.u16(self.map_id).u64(self.instance).u8(self.level).u8(self.hp_pct)
                .u8(self.power_pct).u8(1 if self.online else 0).u32(0)
                .f32(self.x).f32(self.y).f32(self.z))

    def write(self, w: PacketWriter) -> PacketWriter:
        w.u64(self.guid).str16(self.name).u8(self.race).u8(self.klass).u8(self.gender).u32(0).u32(0)
        return self.write_state(w)


def build_invite(inviter_guid: int, inviter_name: str) -> bytes:
    return PacketWriter().u64(inviter_guid).str16(inviter_name).bytes()


def build_create(leader: int, loot_method: int, loot_quality: int, members) -> bytes:
    w = PacketWriter().u64(leader).u32(loot_method).u32(loot_quality).str16("").u32(len(members))
    for m in members:
        m.write(w)
    return w.bytes()


def build_update(leader=None, loot_method=None, loot_quality=None, members=()) -> bytes:
    mask = ((U_LEADER if leader is not None else 0) | (U_LOOT_METHOD if loot_method is not None else 0)
            | (U_LOOT_QUALITY if loot_quality is not None else 0) | (U_MEMBERS if members else 0))
    w = PacketWriter().u32(mask)
    if leader is not None:
        w.u64(leader)
    if loot_method is not None:
        w.u32(loot_method)
    if loot_quality is not None:
        w.u32(loot_quality)
    if members:
        w.u32(len(members))
        for m in members:
            m.write_state(w.u64(m.guid).str16(m.name))
    return w.bytes()


def build_member_add(member: Member) -> bytes:
    return member.write(PacketWriter()).bytes()


def build_member_quit(guid: int, kicked: bool) -> bytes:
    return PacketWriter().u64(guid).u8(1 if kicked else 0).bytes()


def build_disband(kicked: bool = False) -> bytes:
    return PacketWriter().u8(1 if kicked else 0).bytes()
