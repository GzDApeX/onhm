"""Item ObjectCreate (0x94), little endian, all fixed fields explicitly supplied.

[C] HandleObjectCreate @0x100024140: u64 guid, high word 4 -> item.
[C] Item::LoadFromCreatePacket @0x10011c638 body, offsets below exclude guid:
  0  u32 slot -> item+0x20
  4  u32 name string id -> +0x50 (GetNameWithPrefix @0x10011ca74)
  8  u32 prefix string id -> +0x54; zero = no prefix [C]
 12  u32 entry -> +0x24 (GetProto @0x10011ccec template lookup)
 16 u32 -> +0x28; [U], zero
 20..28 u32 x3 -> +0x2c,+0x30,+0x34; [C] prototype columns 1,2,5
    copied by LoadFromItemProto @0x10011c4d8; semantic labels [U]
 32  u32 count -> update field 3 [C] HandleItemUpdateCount @0x10004e860
 36..48 u32 x4 -> update fields 4..7; meanings [U], zero
 52  u32 -> +0xa4; meaning [U], zero
 56  u32 pair count -> +0x58; [C] controls u32-pair loop, zero
 60..84 u32 x7 -> +0xa8,+0xac,+0xb8,+0xb0,+0xbc,+0xb4,+0xc0: +0xa8 [U] zero, then the three gem
    sockets (state, colour) [C] (socket_fields; gems.py)
[C] AddItemToSlot @0x100120e94 accepts slots <465.
[C] IsBagSlot @0x100120aa8 identifies inventory slots 21..140; bank and gem slots follow (below).
[I] Use that inventory range as server capacity; unlock state is not yet modelled.
"""
import struct

BAG_START = 21
BAG_END = 141
# [C] FindFreeInventorySubSlot's base slots @0x100d101bc: bank 142, gem bag 243, gem bank 364;
# AddItemToSlot accepts slots < 465. Bank 142..242, gem bag 243..363, gem bank 364..464.
BANK_START, GEM_BAG_START, GEM_BANK_START, SLOT_LIMIT = 142, 243, 364, 465
SOCKETS = 3   # [C] CGemEmbed::_ResetItemSlotShow walks item+0xac..+0xb4 (state) / +0xb8..+0xc0 (colour)
# Equipment slots 0..19 [C]: HandleItemSwapSlot @0x10004e1c4 plays the equip sound for <0x14 <-> 21..140.
EQUIP_START = 0
EQUIP_END = 20


MAX_STAT_PAIRS = 9   # [C] HandleShowMerchandises rejects more; the same body as ObjectCreate


def prefix_fields(prefix):
    """(prefix name id, [u32 pair count, type, value, ...]) for an item body. `prefix` is None or
    (String_Item id, [(stat type, value), ...]) from server_tables.prefix_stats. [C] the name id
    goes to item+0x54 (Item::GetNameWithPrefix @0x10011ca74 splices the item name into it); the
    pairs go to item+0x58/+0x5c and Item::GetDesc @0x10011e274 adds each (type, value) to the
    prototype's stat lines of that type (Item::LoadFromCreatePacket @0x10011c638)."""
    if not prefix:
        return 0, [0]
    name_id, pairs = prefix
    pairs = list(pairs)[:MAX_STAT_PAIRS]
    return name_id, [len(pairs)] + [v for pair in pairs for v in pair]


def default_sockets(entry, raw):
    """[I policy] gear (col 1 = 2/4) of quality 2 or better: 3 sockets coloured by entry, all open
    (owner's rule 2026-10-28: every socket unlocked, inlay and removal free)."""
    raw = raw or {}
    if int(raw.get('1') or 0) not in (2, 4) or int(raw.get('5') or 0) < 2:
        return None
    return [(0, (entry + i) % 3 + 1) for i in range(SOCKETS)]


def socket_fields(sockets):
    """The 7 u32 after the stat pairs: +0xa8 [U] (0), then per socket (state, colour) as
    LoadFromCreatePacket stores them (+0xac/+0xb8, +0xb0/+0xbc, +0xb4/+0xc0) [C].
    `sockets` is None or 3 (state, colour) pairs, state 1 = locked, 0 = open, else the embedded
    gem's entry [C] (CGemEmbed::_SendUnlockSlot / _SendEmbed / _SendRemoveGem); colour 1..3 is
    the gem colour (items col 115) a socket takes [C _SendEmbed: proto+0x20c]."""
    out = [0]
    for state, colour in (list(sockets or ()) + [(0, 0)] * SOCKETS)[:SOCKETS]:
        out += [state, colour]
    return out


def storage_slot(slot):
    """Equipment, bag, bank, gem bag or gem bank (slot 20 and 141 are neither) [C]."""
    return EQUIP_START <= slot < EQUIP_END or BAG_START <= slot < BAG_END or BANK_START <= slot < SLOT_LIMIT


def build_item_object_create(guid, entry_id, count, slot, name_id=None, raw=None, prefix=None, sockets=None):
    if guid >> 32 != 4 or not 0 < (guid & 0xffffffff):
        raise ValueError('item guid must have high word 4 and a positive serial')
    if not storage_slot(slot):
        raise ValueError('not an inventory or equipment slot')
    if not 0 < entry_id <= 0xffffffff or not 0 < count <= 0xffffffff:
        raise ValueError('entry/count outside u32 range')
    raw = raw or {}
    if name_id is None:
        # [C] LoadFromItemProto: name from prototype+0xc, not necessarily entry ID.
        name_id = raw.get('3', entry_id)
    prefix_id, pairs = prefix_fields(prefix)
    fields = [slot, name_id, prefix_id, entry_id, 0,
              raw.get('1', 0), raw.get('2', 0), raw.get('5', 0)]
    if sockets is None:
        sockets = default_sockets(entry_id, raw)
    fields += [count] + [0] * 5 + pairs + socket_fields(sockets)
    return struct.pack(f'<Q{len(fields)}I', guid, *fields)


def build_inventory_init(hero_guid, sizes=(BAG_END - BAG_START, 0, 0, 0)):
    """0x0ac8: [C] HandleGetItemStorage @0x10002b0ac reads hero guid, then
    ItemStorage::LoadFromCreatePacket @0x100121498 reads u32 x4 capacity
    fields (+0xef8 bag, +0xefc gem bag, +0xf00 bank, +0xf04 gem bank), u32 item count,
    item records. [C] FindFreeInventorySubSlot @0x100120dd0 uses them as capacities and the
    bag UI shows bag / 12 pages. Sizes come from storage.py (the storage_upgrade table).
    Zero records here; individual 0x94s follow.
    This is sent before replay so CleanStorage cannot erase newly created items.
    """
    if hero_guid >> 32 != 0x20a:
        raise ValueError('expected hero guid')
    return struct.pack('<Q5I', hero_guid, *sizes, 0)


# ---------------------------------------------------------------- equipping
# Prototype columns (tables/items.tbl, catalog "raw") used by the client:
#   col 1 -> item+0x2c class; Item::CanEquip @0x10011cdf8 requires class 2..4         [C]
#   col 2 -> subclass (staff = 11)                                                     [I]
#   col 11 -> inventory type, passed to ItemStorage::GetEquipSlotByType @0x100121020  [C]
#            (callers read proto+0x2c of the template struct; Lava-Doom Staff has 15 -> slot 13,
#             matching the slot the device requested)
INV_TYPE_TO_SLOT = {  # ItemStorage::GetValidEquipSlotByType @0x100121144 (first choice)      [C]
    1: 0, 2: 1, 3: 2, 4: 3, 5: 4, 0x11: 4, 6: 5, 7: 6, 8: 7, 9: 8, 10: 10,
    0xB: 0xD, 0xF: 0xD, 0x12: 0xD, 0xC: 0xE, 0x13: 0xE, 0xD: 0xF, 0x15: 0xF, 0xE: 0xC,
    0x17: 0x10, 0x18: 0x11, 0x19: 0x12, 0x1A: 0x13,
}
SECOND_SLOT = {8: 9, 10: 11}   # rings / trinkets: second slot if the first is taken [C]
MAIN_HAND_SLOT, OFF_HAND_SLOT = 0xD, 0xE
# [C data] inventory types (items col 11): 0xB one-hand, 0xF two-hand (great swords, staves,
# polearms), 0x12 main hand, 0x13 off hand (shields, off-hand weapons, totems). The client's
# ItemStorage::CanEquipItem @0x100121018 is a stub, so the server enforces [I]: a two-hander
# leaves the off hand empty, and a one-hand weapon may also go in the off hand.
INV_ONE_HAND, INV_TWO_HAND = 0xB, 0xF


def is_two_handed(raw: dict) -> bool:
    return int(raw.get("11", 0) or 0) == INV_TWO_HAND


def valid_slots(raw: dict) -> set[int]:
    """Equipment slots this item may sit in."""
    slot = INV_TYPE_TO_SLOT.get(int(raw.get("11", 0) or 0))
    if slot is None:
        return set()
    out = {slot}
    if slot in SECOND_SLOT:
        out.add(SECOND_SLOT[slot])
    if int(raw.get("11", 0) or 0) == INV_ONE_HAND:
        out.add(OFF_HAND_SLOT)
    return out


def equip_slot_for(raw: dict, occupied: set[int]) -> int | None:
    """Destination for an auto-equip (client sends dst = -1)."""
    slot = INV_TYPE_TO_SLOT.get(int(raw.get("11", 0)))
    if slot is None:
        return None
    if slot in occupied and SECOND_SLOT.get(slot) is not None and SECOND_SLOT[slot] not in occupied:
        return SECOND_SLOT[slot]
    return slot


def can_equip(raw: dict) -> bool:
    return 2 <= int(raw.get("1", 0)) <= 4


def parse_equip_item(payload: bytes) -> tuple[int, int, int, int]:
    """C2S 0x0319 CGameSession::SendEquipItem(int src, u64 guid, bool, int dst) [C signature,
    bytes match the device capture]: i32 src slot, u64 item guid, u8 flag, i32 dst (-1 = auto)."""
    src, guid, flag, dst = struct.unpack_from('<iQBi', payload)
    return src, guid, flag, dst


def parse_swap_item(payload: bytes) -> tuple[int, int]:
    """C2S 0x0313 CGameSession::SendSwapItem(int, int) [C signature]: i32 src, i32 dst."""
    return struct.unpack_from('<ii', payload)


def build_item_swap_slot(guid_a: int, slot_a: int, guid_b: int, slot_b: int) -> bytes:
    """S2C 0x0314 HandleItemSwapSlot @0x10004e1c4 [C]: u64 guid at slot A, u32 slot A,
    u64 guid currently at slot B (0 if empty), u32 slot B. The client checks both guids
    against its own storage before ItemStorage::SwapItem."""
    return struct.pack('<QIQI', guid_a, slot_a, guid_b, slot_b)


# Equip display block = Player::LoadEquipAppearanceFromPacket @0x100132d50: 23 u32 written to
# these update-field byte offsets, in this order [C]:
EQUIP_BLOCK_OFFSETS = (0x98, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0x64, 0x68, 0xC0,
                       0x6C, 0x70, 0xC8, 0x74, 0x78, 0xCC, 0xD0, 0xD4, 0xD8, 0xE0, 0xDC)
# Weapon slots 13/14/15 [C] Player::GetWeaponTypeName @0x100131dfc: entry id at 0xb8+8k,
# class at 0x64+8k (compared as class<<16), subclass at 0x68+8k (low 16 bits).
WEAPON_SLOT_FIELDS = {13: (0xB8, 0x64, 0x68), 14: (0xC0, 0x6C, 0x70), 15: (0xC8, 0x74, 0x78)}
# [C] ReloadPlayerModel @0x1001313e0 copies update bytes 0x98..0xb4 to
# GenerateApperance's struct+0x14..0x30. GenerateApperance @0x100090a78 calls
# ChangeEqInBody with inventory types 1/3/5/6/7/8 using struct offsets
# 0x14/0x18/0x20/0x24/0x28/0x2c. GetEquipSlotByType @0x100121020 maps
# those types to slots 0/2/4/5/6/7 respectively. This is NOT slot*4.
# [C] ReloadPlayerModel @0x1001313e0 copies bytes 0xcc/0xd0/0xd4
# to appearance+0x4c/+0x50/+0x54, consumed by ChangeDecoration calls
# in GenerateApperance @0x100090a78. Types 23..25 -> slots 16..18
# per GetEquipSlotByType @0x100121020. Slot 19's effect mapping stays [U].
DECORATION_SLOT_FIELDS = {16: 0xCC, 17: 0xD0, 18: 0xD4}
ARMOUR_SLOT_FIELDS = {0: 0x98, 2: 0x9C, 4: 0xA4, 5: 0xA8, 6: 0xAC, 7: 0xB0}
# [U] Remaining display bytes 0xa0/0xb4 (waist/back association): keep zero.


def equip_block(equipped: dict[int, tuple[int, dict]]) -> list[int]:
    """equipped: slot -> (entry_id, raw proto). Returns the 23 u32 display values."""
    by_off = {}
    for slot, (entry, raw) in equipped.items():
        if slot in ARMOUR_SLOT_FIELDS:
            by_off[ARMOUR_SLOT_FIELDS[slot]] = entry
        if slot in DECORATION_SLOT_FIELDS:
            by_off[DECORATION_SLOT_FIELDS[slot]] = entry
        f = WEAPON_SLOT_FIELDS.get(slot)
        if f:
            by_off[f[0]] = entry
            by_off[f[1]] = int(raw.get("1", 0))
            by_off[f[2]] = int(raw.get("2", 0))
    return [by_off.get(off, 0) for off in EQUIP_BLOCK_OFFSETS]


STATS_U32 = 72   # CharacterAttribute::read @0x10010a1fc (Hero::LoadFromCharacterStatsPacket thunk)


def _stats_block(attributes: bytes | None) -> bytes:
    if attributes is None:
        return bytes(4 * STATS_U32)
    if len(attributes) != 4 * STATS_U32:
        raise ValueError('attribute block must be 72 u32')
    return attributes


def build_equip_appearance(player_guid: int, block: list[int], attributes: bytes | None = None) -> bytes:
    """S2C 0x0315 HandleEquipAppearance @0x10004e358 [C]: u64 player guid, equip block (23 u32),
    then for the hero a CharacterAttribute stats block (72 u32, hero_stats.pack_attributes)."""
    return struct.pack('<Q23I', player_guid, *block) + _stats_block(attributes)


def build_equip_respon(code: int = 0x6000, attributes: bytes | None = None) -> bytes:
    """S2C 0x031A HandleEquipRespon @0x10004e77c [C]: u32 code; 0x6000 = OK and is followed by a
    stats block; other codes show an error (0x6025/0x6026 have specific strings)."""
    body = struct.pack('<I', code)
    return body + (_stats_block(attributes) if code == 0x6000 else b"")


def parse_destroy_item(payload):
    """[C] C2S 0x0318 SendDestoryItem @0x10004b418: u64 guid, i32 slot, u32 count."""
    from .packet import PacketReader
    reader = PacketReader(payload)
    return reader.u64(), reader.i32(), reader.u32()


def build_item_count(slot, guid, count):
    """[C] S2C 0x031c HandleItemUpdateCount @0x10004e860: u32 slot, u64 guid, u32 remaining."""
    return struct.pack('<IQI', slot, guid, count)


def build_object_remove(guid):
    """[C] S2C 0x009c HandleObjectRemove @0x100024400: u64 guid; hi=4 removes an item."""
    return struct.pack('<Q', guid)
