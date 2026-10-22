"""Character packets.

Shapes are CONFIRMED from the client deserializers/builders (addresses below); field
*meanings* are mostly INFERRED and NOT yet verified against the real client, because
no local setup parses a character record (the headless client only counts). Treat the
numeric slot assignments as [U] until a real-client test confirms them.

Reversed from:
  Player::LoadFromCharacterListPacket  0x100131f50  (per-character record in 0x4C)
  Player::LoadFromVipInfoPacket        0x10013286c  (6x u32 sub-block)
  CGameSession::HandleCharacterListResp 0x10001e504 (u32 count; per char: u64 guid + record; trailing u32)
  CGameSession::SendCreateCharacter    0x10001cd60  (0x47 request builder)
  CGameSession::SendSelectCharacter    0x10001cac0  (0x43 request = u64 guid)
  CGameSession::HandleCharacterLoginResp 0x10001e728 (0x44 select response)
"""
from dataclasses import dataclass, field

from .packet import PacketReader, PacketWriter

# Player object guids carry their type in the high 32 bits. [C] ObjectServer::SpawnUnit
# @0x10012f848: hi == 0x20a -> Player (and the hero, when it equals Game::EnterGame's guid);
# 0x40a -> Creature. HandleObjectCreate @0x100024140 requires (hi & 0x0a) == 0x0a for a unit.
# A bare DB id (hi = 0) is never spawned, so the hero never got into the world.
PLAYER_GUID_HIGH = 0x20A


def wire_guid(db_guid: int) -> int:
    return (PLAYER_GUID_HIGH << 32) | (db_guid & 0xFFFFFFFF)


def db_guid(wire: int) -> int:
    return wire & 0xFFFFFFFF


# Update-field indices (Object::m_values, u32 each). [C] from client readers:
#   3 level  (Object::SetU32Value refreshes hero UI on index 3 when value > 4)        [I]
#   4 gender, 5 race   (TextParserImpl::GetRaceString @0x1003a92d8; DlgRaceSelect copies
#                       fields[5] -> race, fields[4] -> gender before SendCreateCharacter)
#   7 hp, 8 max hp     (Unit::InHPCondition @0x100151cec)
#   33 class           (TextParserImpl::GetClassString @0x1003a91f0, values 1..4)
F_LEVEL, F_GENDER, F_RACE, F_HP, F_MAX_HP, F_CLASS = 3, 4, 5, 7, 8, 33
# [C] ChrBasePage::UpdateProperty @0x10019f268 reads m_values+0x28/+0x2c
# for the resource bar: MP normally, Morale for class 1, Vigor for class 3.
# m_values+0xe4/+0xe8 are the current/required XP pair. Original amounts remain [U].
F_RESOURCE, F_MAX_RESOURCE, F_XP, F_REQUIRED_XP = 10, 11, 57, 58
# [C] HandleUpdateMoney @0x10002b184 sets field 0x3b; Hero::GetMoney(0)
# @0x100117268 reads m_values+0xec. Currency denomination/conversion remains [U].
F_MONEY = 59
# [C] Creature::UpdateDisplay @0x100105094 reads m_values+0x18 (field 6),
# stores it at +0x6d8, then LoadModelsAndAnimations @0x100102be4 looks up CreatureDisplayInfo.
F_DISPLAY_ID = 6
# [C] Player::ReloadPlayerModel @0x1001313e0 also builds the player body from field 6. When that
# CreatureDisplayInfo lookup fails (e.g. 0) it falls back to CharacterRace row 0 (Human), column
# 3 + gender, so every player rendered as a human male. [C data] character_race.tbl
# (race -> (col 3 male, col 4 female) display ids):
RACE_DISPLAY_IDS = {0: (1684, 1685), 1: (1688, 1689), 2: (1686, 1687), 3: (1690, 1691),
                    7: (2566, 2619)}


def player_display_id(race: int, gender: int) -> int:
    pair = RACE_DISPLAY_IDS.get(race)
    return pair[gender] if pair and gender in (0, 1) else 0
# Appearance: ChangeOutward::InitCurrentAndNewHeroAppear @0x1000ddaec reads the hero's look from
# fields 5, 4, 34, 35, 36, 37, 79; the 0x47 create request carries 5 appearance bytes from the
# appearance dialog (+0x314..+0x324). Mapped in order to fields 34,35,36,37,79.            [I]
F_APPEARANCE = (34, 35, 36, 37, 79)
# Movement: Player::GetStateVelocity @0x100130abc = field[21] * (1 + field[22]) (run) or
# field[19] * (1 + field[20]) (walk). These four are f32 bit patterns. All-zero = speed 0 =
# the hero cannot move (device, 2026-10-17 18:09).                                         [C]
F_WALK_SPEED, F_WALK_MOD, F_RUN_SPEED, F_RUN_MOD = 19, 20, 21, 22
# [C] Dungeon exhaustion: used / max (DungeonExhausting::Update @0x100308f48 shows "x / y";
# CRandDungeonDlg::Update @0x100393d18 enables a legend Find Group only while used < max).
F_EXHAUSTION, F_MAX_EXHAUSTION = 72, 73


def f32_bits(v: float) -> int:
    import struct
    return struct.unpack("<I", struct.pack("<f", v))[0]

# Per-character record shape after the u64 guid (CONFIRMED widths/order @0x100131f50):
#   str16 name, u32 x11, f32 x3 (position), u32 x28 (display block), VIP u32 x6
# The VIP reader (Player::LoadFromVipInfoPacket @0x10013286c, 6 u32) runs whenever bytes remain
# in the *packet*, so a short record makes the next record parse from the wrong offset.
RECORD_U32_BLOCK1 = 11
RECORD_VIP_U32 = 6
# [C] Display block store order: update-field byte offsets, None = read and discarded
# (0x100132350..0x100132778): one u32 after 0x98 (cursor += 8 @0x1001323d4), four after
# 0xb0 (0x100132454..0x10013252c), and a final flags u32 whose bit 0 clears 0x98
# (@0x100132778, [I] hide helmet), sent as 0. 0x98..0xb0 armour, 0xb8/0xc0/0xc8 weapon
# entries, 0x64..0x70 weapon class/subclass, 0xcc..0xd4 decorations: same meanings as the
# 0x315 equip block (item.equip_block). 0xe4/0xe8/0xd8/0xec are [U].
RECORD_DISPLAY_FIELDS = (0xE4, 0xE8, 0x98, None, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0,
                         None, None, None, None,
                         0xB4, 0xB8, 0xC0, 0xC8, 0xCC, 0xD0, 0xD4, 0xD8,
                         0x64, 0x68, 0x6C, 0x70, 0xEC, None)


@dataclass
class Character:
    guid: int
    name: str
    race: int = 1
    klass: int = 1      # "class" is reserved
    gender: int = 0
    level: int = 1
    map_id: int = 0
    appearance: bytes = b""   # 5 bytes from the create request, see F_APPEARANCE
    display: dict = field(default_factory=dict)  # update-field byte offset -> u32 (equipped gear)


def serialize_list_record(c: Character) -> bytes:
    """One character entry in the 0x4C list: u64 guid + LoadFromCharacterListPacket body.

    Shape is exact; the placement of level/race/class/gender/map in the numeric slots is a
    documented guess ([U]) — enough to not overrun the client's reader, pending verification.
    """
    w = PacketWriter().u64(wire_guid(c.guid)).str16(c.name)
    b1 = [0] * RECORD_U32_BLOCK1
    # Block 1 lands in update fields 4,3,5,33,6,34,35,36,37,79 then LocatableObject+0x1c4 (map),
    # per the store order in Player::LoadFromCharacterListPacket @0x100131f50.            [C]
    b1[0] = c.gender     # field 4
    b1[1] = c.level      # field 3
    b1[2] = c.race       # field 5
    b1[3] = c.klass      # field 33
    b1[4] = player_display_id(c.race, c.gender)  # field 6: body model
    for i, v in enumerate(c.appearance[:5]):  # fields 34,35,36,37,79 (b1 slots 5..9)
        b1[5 + i] = v
    b1[10] = c.map_id    # object map id
    for v in b1:
        w.u32(v)
    # [C] Block 1 starts right after the name; the 3 floats follow it and go to the position
    # setter (vt+0x68, as in CharacterLoginResp) @0x1001322c4..0x10013230c. A leading f32 here
    # shifted every field by one (race read from level: SoReZ showed as race 70, and a level-1
    # character crashed character select).
    w.f32(0.0).f32(0.0).f32(0.0)
    for off in RECORD_DISPLAY_FIELDS:
        w.u32(c.display.get(off, 0) if off is not None else 0)
    for _ in range(RECORD_VIP_U32):      # VIP sub-block
        w.u32(0)
    return w.bytes()


def build_character_list(chars: list[Character]) -> bytes:
    """0x4C CharacterListResp: u32 count; count records; trailing u32 0 (rename flag, CONFIRMED
    the client reads it only when an internal flag is set; sending 0 is always safe)."""
    w = PacketWriter().u32(len(chars))
    for c in chars:
        w.raw(serialize_list_record(c))
    w.u32(0)
    return w.bytes()


def parse_create_request(payload: bytes) -> dict:
    """0x47 CreateCharacter request (CONFIRMED shape @0x10001cd60):
    str16 name, u8 class, u8 gender, u16 race, u8 x5 appearance.
    [C] DlgInputName::RequestCreate @0x100239af0 passes class from the class dialog (+0x3a8),
    then DlgRaceSelect +0x7e0 (= model fields[4], gender) and +0x7d8 (= fields[5], race)."""
    r = PacketReader(payload)
    return {
        "name": r.str16(),
        "klass": r.u8(),
        "gender": r.u8(),
        "race": r.u16(),
        "appearance": [r.u8() for _ in range(5)],
    }


def parse_select_request(payload: bytes) -> int:
    """0x43 SelectCharacter request = u64 guid (CONFIRMED @0x10001cac0) -> DB id."""
    return db_guid(PacketReader(payload).u64())


def build_character_login_resp(code: int, guid: int, map_id: int,
                               x: float, y: float, z: float, name: str) -> bytes:
    """0x44 CharacterLoginResp (select response).

    Re-read from HandleCharacterLoginResp @0x10001e728 (2026-10-17, after a real-device select).
    On code 0x4001 (GERR_OK) it reads: u64 guid, u16 (skipped; [I] map id), f32 x, f32 y, f32 z
    (passed as one vec3 to the Hero vtable+0x68 position setter — the same slot LoadMap uses),
    str16 [I] name; then Game::EnterGame(guid) and SendGetGuildMemberInfo. It does NOT reconnect
    anywhere, so there is no host/port/token in this packet (the old builder's guess was wrong).
    """
    return (PacketWriter()
            .u32(code)          # [C] GError; 0x4001 = OK path
            .u64(wire_guid(guid))  # [C] -> Hero guid, Game::EnterGame
            .u16(map_id)        # [C] read+skipped by this handler
            .f32(x).f32(y).f32(z)  # [C] hero position vec3
            .str16(name)        # [I] hero name
            .bytes())


def parse_logout_request(payload: bytes) -> int:
    """0x45 SendLogoutCharacter @0x10001c9bc / 0x06 SendLogout @0x10001c8d0 [C]: one u64, the
    function's argument ([I] the hero guid) -> DB id."""
    return db_guid(PacketReader(payload).u64())


def build_character_logout_resp() -> bytes:
    """0x46 CharacterLogoutResp [C] empty. HandleCharacterLogoutResp @0x10001fc18 reads nothing:
    it resets client state and, if Game+0x19d is set ([I] a logout was requested), calls
    Game::SetLogoutCharacter @0x1000e40c0 (Game+0x19a = 1, logout screen) -> character select."""
    return b""


def build_logout_resp() -> bytes:
    """0x07 LogoutResp [C] empty. HandleLogoutResp @0x10001fc6c reads nothing: it resets client
    state and calls Game::SetLogout @0x1000e2e54 (Game+0x198 = 1, drops the reconnect manager)."""
    return b""
