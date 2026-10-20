"""NPC talk (gossip) and vendor packets. Little endian; every field is written explicitly.

Tapping a creature: [C] Hero::StartInteractive @0x1001126f8. Creatures the hero cannot attack
(Unit::CanAttack @0x10014ebec: same team at +0x3b8) branch on the u32 at creature+0x630, which
Creature::LoadFromCreatePacket @0x1001046cc reads from the ObjectCreate body (protocol/creature.py):
  bit 0  gossip  -> C2S 0x0516 SendGossipHello (only when it is the creature's single option)
  bit 2  vendor  -> C2S 0x0324 SendHelloProfiteer
  two or more of gossip/vendor/quest -> DlgTopBar::StartMenuInteractive (client-side choice)
  bit 18 PvP settings dialog, bit 21 C2S 0x0806, bit 25 area-map teleport dialog       [C]
  bits 26..29 class-trainer head icons (Creature::GetHeadIconName @0x100104148)        [C]
DlgBuy::SetVenderGuid @0x1001ecb14 also reads bits 8, 9..11/15, 19, 22, 26..29 for shop types.
[I data] creature_proto col 11 is that flag word: teleporters carry bit 25, auctioneers bit 21,
the 8-template trainer groups bits 26..29, "Merchant1-10" etc. bit 2 (gameplay data, npcs.py).
"""
import struct

from .packet import PacketReader

FLAG_GOSSIP = 1 << 0
FLAG_VENDOR = 1 << 2

# [C] HandleBuyRespon @0x10004f38c / HandleSellRespon @0x10004fb20: 0x6000 plays the success
# sound; any other code plays the failure sound (buy: shows GetErrorMessage(code)).
RESULT_OK = 0x6000
RESULT_FAILED = 0x6001   # [U] generic failure, same code the equip path uses

GOSSIP_KIND_MENU = 1     # [C] HyperlinkCallback: link_menu=N>0 -> (N, 1, current menu id)
GOSSIP_KIND_SCRIPT = 2   # [C] HyperlinkCallback: script ids -> (id, 2, 0)

TAB_LIMIT = 4            # [C] HandleShowMerchandises: 1..4 tabs
ITEM_LIMIT = 0x400       # [C] HandleShowMerchandises: at most 0x400 items over all tabs
CURRENCY_GOLD = 0        # [C] DlgBuy::UpdateItem @0x1001ebfb0: type 0 = gold/silver/copper


def parse_guid(payload: bytes) -> int:
    """[C] SendGossipHello @0x10005ac8c (0x0516), SendGossipBack @0x10005af20 (0x0519),
    SendHelloProfiteer @0x10004b990 (0x0324, 8 bytes outside the nick shop): u64 NPC guid."""
    return PacketReader(payload).u64()


def parse_gossip_choose(payload: bytes) -> tuple[int, int, int, int]:
    """[C] SendGossipChoose @0x10005ad78 (0x0518): u64 NPC guid, u32 link, u32 kind, u32 menu."""
    r = PacketReader(payload)
    return r.u64(), r.u32(), r.u32(), r.u32()


def build_gossip(npc_guid: int, menu_id: int) -> bytes:
    """S2C 0x0517 HandleGossip @0x10005ec30: u64 NPC guid [C], u32 String_Menu id [C] passed to
    DlgNPCChat::SetChat(uint) @0x100281960; 0 closes the dialog [C]."""
    return struct.pack('<QI', npc_guid, menu_id)


def build_merchandise_item(slot: int, entry: int, raw: dict, count: int = 1, prefix=None) -> bytes:
    """One HandleShowMerchandises item: u64 skipped by the reader [C] (sent 0), then the
    Item::LoadFromCreatePacket body (protocol/item.py). The reader rejects a tab with two items
    of the same slot (item+0x20) [C], a pair count > 9 [C], and a u32 after the pairs > 3 [C];
    the pair count and that u32 are 0 here."""
    if not 0 < entry <= 0xffffffff or not 0 < count <= 0xffffffff or not 0 <= slot <= 0xffffffff:
        raise ValueError('invalid merchandise item')
    from .item import prefix_fields
    prefix_id, pairs = prefix_fields(prefix)
    fields = [slot, raw.get('3', entry), prefix_id, entry, 0, raw.get('1', 0), raw.get('2', 0),
              raw.get('5', 0), count] + [0] * 5 + pairs + [0] * 7
    return struct.pack(f'<Q{len(fields)}I', 0, *fields)


def build_merchandise(tabs) -> bytes:
    """S2C 0x0329 HandleShowMerchandises @0x10004eb6c (outside the nick shop):
    u32 tab count 1..4 [C]; per tab: u32 [U] stored at DlgBuy+0x430[tab] (0 here), u32 item
    count [C], u32 currency type [C] (IGM::UpdateGoodsTab @0x1003632c0 -> SetCurrencyType),
    then the items; the packet must end after the last tab [C].
    tabs: list of lists of (entry, raw) items; slots are the item's index within its tab."""
    tabs = list(tabs) or [[]]
    if len(tabs) > TAB_LIMIT or sum(len(t) for t in tabs) > ITEM_LIMIT:
        raise ValueError('too many merchandise tabs/items')
    out = [struct.pack('<I', len(tabs))]
    for items in tabs:
        out.append(struct.pack('<III', 0, len(items), CURRENCY_GOLD))
        out += [build_merchandise_item(slot, entry, raw) for slot, (entry, raw) in enumerate(items)]
    return b''.join(out)


def parse_buy(payload: bytes) -> tuple[int, int, int, int, int]:
    """[C] SendBuyItem @0x10004bf30 (0x0325, 24 bytes): u64 vendor guid, u32 tab, u32 item slot,
    u32 item entry, u32 count. DlgGoodsDesc::onClicked @0x100221e84 passes DlgBuy+0x444 (current
    tab), the goods item's +0x20/+0x24 and count 1."""
    r = PacketReader(payload)
    return r.u64(), r.u32(), r.u32(), r.u32(), r.u32()


def build_buy_respon(code: int = RESULT_OK) -> bytes:
    """S2C 0x0326 HandleBuyRespon: u32 result [C], u8 flag [C] (only picks the 0x601a message)."""
    return struct.pack('<IB', code, 0)


def parse_sell(payload: bytes) -> tuple[int, int, int]:
    """[C] SendSellItem @0x10004c6b4 (0x0327, 20 bytes): u64 vendor guid, i32 bag slot,
    u64 item guid (DlgSell::ExecuteSale @0x1002af06c, one packet per item)."""
    r = PacketReader(payload)
    return r.u64(), r.i32(), r.u64()


def build_sell_respon(code: int = RESULT_OK) -> bytes:
    """S2C 0x0328 HandleSellRespon: u32 result [C]."""
    return struct.pack('<I', code)


def buy_price(raw: dict, count: int = 1) -> int:
    """[C] DlgGoodsDesc::_AdjustPrice @0x100223650: buy price = ItemPrototype+0x20 (items col 8)
    x count, in copper (gold*10000 + silver*100 + copper, DlgGoodsDesc::onClicked)."""
    return int(raw.get('8', 0)) * count


def sell_price(raw: dict, count: int = 1) -> int:
    """[C] _AdjustPrice: sell price = ItemPrototype+0x24 (items col 9) x count, 0 when
    ItemPrototype+0x18 (col 6) bit 0 is set."""
    return 0 if int(raw.get('6', 0)) & 1 else int(raw.get('9', 0)) * count
