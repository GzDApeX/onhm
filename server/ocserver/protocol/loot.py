"""Corpse loot packets.

C2S 0x0300 SendLootBody @0x10004a780: u64 corpse guid, u8 open (1) / close (0).
    Hero::StartInteractive @0x1001126f8 sends it (via PersonalLoot::Interact @0x100051d58) when
    the tapped unit is dead (vtable +0x240 IsDead) and within the hero's interaction range; it
    needs no loot-state flag. Once the personal-loot hello is answered, the four world bosses
    (entries 3832, 3835, 3843, 3844) use that flow (0x0B10/0x0B11, protocol/personal_loot.py) instead.
C2S 0x0301 SendPickupItem @0x10004ab5c: u64 corpse guid, i32 slot.
S2C 0x0304 HandleLootPrizes @0x10004d32c: u64 corpse guid, u32 money, u8 item count (<= 9),
    then per item: u64 skipped, Item::LoadFromCreatePacket body (the same 22-u32 body as vendor
    goods, protocol/npc.py), u32 [U] per-item value (stored beside the item; 0 here). The packet
    is only shown for a guid the client itself asked to open (SendLootBody adds it to its set).
    IGM::SetItems2LootDlg then opens the loot window.
S2C 0x0302 HandleLootItemRemove @0x10004dac4: u64 corpse guid, u32 slot, u64 looter guid ->
    IGM::RemoveLootItem when that corpse's window is open. DlgLoot::removeItem @0x10025da28: slot -1
    clears the money entry, any other slot hides the item with that slot; the pickup sound plays
    only when the looter is the hero [C].
"""
from .npc import build_merchandise_item
from .packet import PacketReader, PacketWriter

LOOT_BODY, PICKUP_ITEM, LOOT_ITEM_REMOVE, LOOT_PRIZES = 0x0300, 0x0301, 0x0302, 0x0304
MAX_ITEMS = 9   # [C] HandleLootPrizes ignores the packet when the count is above 9


def parse_loot_body(payload: bytes) -> tuple[int, bool]:
    r = PacketReader(payload)
    guid = r.u64()
    return guid, bool(r.u8()) if r.remaining() else True


def parse_pickup(payload: bytes) -> tuple[int, int]:
    r = PacketReader(payload)
    return r.u64(), r.i32()


def build_loot_prizes(corpse: int, money: int, items, slots=None) -> bytes:
    """items: list of (entry, raw, count[, prefix]); the slot is the item's index, or slots[i]."""
    items = list(items)
    if len(items) > MAX_ITEMS or not 0 <= money <= 0xffffffff:
        raise ValueError('invalid loot')
    w = PacketWriter().u64(corpse).u32(money).u8(len(items))
    for index, (entry, raw, count, *prefix) in enumerate(items):
        slot = slots[index] if slots is not None else index
        w.raw(build_merchandise_item(slot, entry, raw, count, prefix[0] if prefix else None)).u32(0)
    return w.bytes()


MONEY_SLOT = -1   # [C] DlgLoot::PickMoney sends it; removeItem(-1) clears the money


def build_loot_item_remove(corpse: int, slot: int, looter: int = 0) -> bytes:
    return PacketWriter().u64(corpse).u32(slot & 0xffffffff).u64(looter).bytes()
