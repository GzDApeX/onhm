"""World-entry packets.

Shapes **[C]** from the client readers (addresses below); field *meanings* **[U]** and the
overall trigger sequence are INFERRED and NOT verified against the real client.

Reversed from:
  HandleCharacterLoadMap        0x10001f734  -> u64 (skipped), u16 map, f32 x, f32 y, f32 z
  HandleCharacterEnterMapResp   0x10001f21c  -> u64 guid, u32 map, f32 x, f32 y, f32 z
  (both re-checked against the decompile 2026-10-17 after a real-device select: the earlier
   14-byte LoadMap lacked the leading u64, so the client read map 0, which is not in
   map_info.tbl (ids 1..36,100) -> nothing loaded -> client dropped the session)
  HandlePlayerFirstPushToWorld  0x100020f88  -> u8
  HandleObjectCreate            0x100024140  -> u64 guid (type encoded in guid), then by type:
      Unit/Player: LocatableObject::LoadFromCreatePacket 0x100122cc4
                     ( Object base [no fields] + u32, u64, f32×6, u32 )
                   + Unit::LoadFromCreatePacket 0x10014fc68
                     ( u8,u8,u8, u32,u32, u64, u32,u32,u32,u32, u8, u32 )
                   + [Player trailing fields: name/equipment/auras — NOT reversed]

The object-type discriminator is derived from the guid (the handler compares a value extracted
from the guid, e.g. 0x802 / 4), so the exact guid encoding that marks a player hero is UNKNOWN.
build_hero_object_create below is therefore BEST-EFFORT and gated off by default; complete it
capture-driven once the real client is connected.
"""
from .character import F_DISPLAY_ID
from .packet import PacketWriter


# Row ids of tables/map_info.tbl (1..36 and 100). Any other id fails the client's MapInfo lookup
# (map 0 made the device drop the session), so a saved position on another map is not used.
MAP_IDS = frozenset(range(1, 37)) | {100}


def build_load_map(guid: int, map_id: int, x: float, y: float, z: float) -> bytes:
    """0x004D CharacterLoadMap [C shape]: u64 (client skips it; [U] guid), u16 map, f32 x,y,z.
    map_id must be a row of tables/map_info.tbl or the client's MapInfo lookup fails silently."""
    return PacketWriter().u64(guid).u16(map_id).f32(x).f32(y).f32(z).bytes()


def build_enter_map_resp(guid: int, map_id: int, x: float, y: float, z: float) -> bytes:
    """0x004F CharacterEnterMapResp [C shape]: u64 guid, u32 map (compared to the loaded map),
    f32 x, f32 y, f32 z (authority relocation position)."""
    return PacketWriter().u64(guid).u32(map_id).f32(x).f32(y).f32(z).bytes()


def build_first_push_to_world(flag: int = 1) -> bytes:
    """0x0056 PlayerFirstPushToWorld [C shape]: u8. [U] meaning (server sends 1)."""
    return PacketWriter().u8(flag).bytes()


# Counts of the fixed-size blocks in the hero create body, from the client readers.   [C]
UNIT_FIELDS = range(1, 0x20)        # Unit::LoadFromCreatePacket @0x10014fc68: SetU32Value 1..31
PLAYER_FIELDS = range(0x20, 0x51)   # Player::LoadFromCreatePacket @0x100132990: 0x20..0x50
VIP_U32 = 6                         # Player::LoadFromVipInfoPacket @0x10013286c
EQUIP_U32 = 23                      # Player::LoadEquipAppearanceFromPacket @0x100132d50 [I] vt+0x350
ATTR_U32 = 72                       # CharacterAttribute::read @0x10010a1fc
HERO_FLAGS_U8 = 8                   # Hero::LoadFromCreatePacket tail @0x10010b018


def build_hero_object_create(guid: int, map_id: int, x: float, y: float, z: float,
                             name: str, fields: dict[int, int], equip: list[int] | None = None,
                             attributes: bytes | None = None, quests=(), instance: int = 0,
                             facing=(0.0, 0.0, 1.0), guild_name: str = "", title: int = 0) -> bytes:
    """0x0094 ObjectCreate for the hero.

    HandleObjectCreate @0x100024140 -> ObjectServer::SpawnUnit @0x10012f848: a guid with high
    word 0x20a that equals Game::EnterGame's guid reuses the Hero built by 0x44 and calls its
    LoadFromCreatePacket, then ObjectMgr::AddUnit + LandOnGround. Body = the chained readers:
      LocatableObject @0x100122cc4 : u32 map, u64 instance id (+0x108, instances.py), f32 x,y,z,
                                     f32 facing dx,dy,dz (a direction vector), u32
      Unit            @0x10014fc68 : u32 fields[1..31], u8, u8 dead, u8, u32, u32 aura count
      Player          @0x100132990 : str16 name, str16 guild name (+0xe8, drawn under the name),
                                     u32 title (+0x100, guilds.py / titles.py), VIP u32x6, u32 fields[0x20..0x50],
                                     equip u32x23 (vt+0x350 [I]), u32 stand state, u32 native
                                     display id (see below)
      Hero            @0x10010b018 : CharacterAttribute u32x72, u32 quest count, u32, u8x8
    Every client read is bounds-checked, so any tail we get wrong reads as zero. Counts that
    drive loops (auras) are sent explicitly as 0. `quests` lists (entry, log slot, QuestLog body)
    for the quest count loop ([C] each record is u32 entry, u32 slot, then QuestLog::Init
    @0x1000f4218; protocol/quest.py build_quest_log). `fields` maps update-field index ->
    u32 (see character.F_*); unset fields are 0. Values beyond those are [U].
    """
    w = PacketWriter().u64(guid)
    # LocatableObject
    w.u32(map_id).u64(instance).f32(x).f32(y).f32(z).f32(facing[0]).f32(facing[1]).f32(facing[2]).u32(0)
    # Unit
    for i in UNIT_FIELDS:
        w.u32(fields.get(i, 0))
    w.u8(0)          # +0xe0: creature-only "despawn" flag
    w.u8(0)          # dead flag (Unit::IsDead reads +0x578 bit 0)
    w.u8(0)          # vt+400 bool
    w.u32(0)         # +0x3b8
    w.u32(0)         # aura count (defaults to 32 if absent, so always send it)
    # Player
    w.str16(name).str16(guild_name).u32(title)
    for _ in range(VIP_U32):
        w.u32(0)
    for i in PLAYER_FIELDS:
        w.u32(fields.get(i, 0))
    equip = list(equip or [])
    for i in range(EQUIP_U32):      # same block as 0x0315 EquipAppearance (protocol/item.py)
        w.u32(equip[i] if i < len(equip) else 0)
    w.u32(0)         # stand state
    # [C] native body display id: LoadFromCreatePacket @0x100132990 stores (this == field 6) at
    # Player+0x649 and Player::IsModelChanged @0x1001363d0 returns its negation. When "changed",
    # EquipPage::RenderViewModel @0x10020f300 fits the Character panel camera to the hero's
    # bounding box instead of the per-race preset, which drew the body oversized. Not
    # transformed, so the native body is field 6 itself.
    w.u32(fields.get(F_DISPLAY_ID, 0))
    # Hero: CharacterAttribute block (hero_stats.pack_attributes); zeros when not supplied.
    attributes = attributes or bytes(4 * ATTR_U32)
    if len(attributes) != 4 * ATTR_U32:
        raise ValueError('attribute block must be 72 u32')
    w.raw(attributes)
    quests = list(quests)
    w.u32(len(quests))
    for entry, slot, log in quests:
        w.u32(entry).u32(slot).raw(log)
    w.u32(0)         # +0x89e0
    for _ in range(HERO_FLAGS_U8):
        w.u8(0)
    return w.bytes()


def build_value_update(guid: int, values: dict[int, int]) -> bytes:
    """0x009E ObjectValueUpdate [C]. HandleObjectValueUpdate @0x100025fb0: u64 guid (unit if
    (hi & 0xa)==0xa, item if hi==4), then Object::LoadUpdateValueFromPacket @0x1001269d4:
    CBitMask::Init @0x1003d5ae8 = u32 bit_count + ceil(bit_count/32) u32 words, then one u32
    per set bit in ascending field index (Object::SetU32Value)."""
    if not values:
        return PacketWriter().u64(guid).u32(0).bytes()
    nbits = max(values) + 1
    words = [0] * ((nbits + 31) // 32)
    for i in values:
        words[i // 32] |= 1 << (i % 32)
    w = PacketWriter().u64(guid).u32(nbits)
    for x in words:
        w.u32(x)
    for i in sorted(values):
        w.u32(values[i] & 0xFFFFFFFF)
    return w.bytes()


def build_get_exp(xp_gained: int, level_up: bool) -> bytes:
    """0x00A1 GetExp [C] HandleGetExp @0x100025e74: u32 xp gained (floating "+N" if non-zero),
    u8 level-up flag (1 -> hero level-up effect + message)."""
    return PacketWriter().u32(xp_gained).u8(1 if level_up else 0).bytes()
