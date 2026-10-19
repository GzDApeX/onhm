"""Auction house packets (DlgAuction: CPageBid browse, CPageAuction sell, CPageAuctionList lists).

Tags: [C] read from the client code at the address given, [I] inferred, [U] unknown.

Opening: tapping a creature whose flag word (creature+0x630) has bit 21 sends C2S 0x0806 with no
payload (Hero::StartInteractive @0x1001126f8). S2C 0x0811 (empty) is the answer:
HandleAuctionRequest @0x1000267b8 reads nothing, checks that the hero's target is a creature with
bit 21 and shows DlgAuction for it.                                                          [C]
DlgAuction::ShowPage @0x1001c272c: page 0 "Bid" (browse, CPageBid), 1 "Auction" (sell,
CPageAuction), 2 "Bid list" (CPageAuctionList::QueryData(1)), 3 "Auction list"
(QueryData(0)); tab names are CStringManager 0x354..0x357.                                   [C]

C2S
  0x0800 query, 61 bytes (CGameSession::SendGetAuctionOfTypeOrderByType @0x1000387dc writes its
         15 u32 arguments in order, then a u8): six (code, value) condition pairs (words 0..11),
         u32 sort key, u32 offset, u32 count, u8 ascending.                                  [C]
    codes: 2 min level, 3 max level, 11 category, 12 subcategory, 4 quality (CPageBid::QueryData
    @0x10037f700: code 2 is always sent, with 0 when no minimum; 3/11/12/4 only when set),
    7 seller guid low / 8 bidder guid low (CPageAuctionList::QueryData @0x10037ab30: "Auction
    list" / "Bid list"), 10 auction id (SendGetAuctionOfID @0x100038298, and the refresh after
    a bid, AuctionSingleResp @0x1001c42d0), 0 unused.                                       [C]
    Level and quality are compared with item columns 16 and 5 [I]; category/subcategory with
    the pair the client sent when it listed the item [I].
    Sort keys from the browse column headers (CPageBid::onClicked): 4, 2, 1, 7, 5 for the five
    headers left to right, 0 none; the u8 flips on a second tap of the same header and is 1
    by default [C]. Which column each key names is [I] (SORT_KEYS).
    offset = (page - 1) * 25, count = 25 [C].
  0x0801 add (SendAddNewAuction @0x100038d90, from CPageAuction::onClicked @0x1003779c4):
         u64 item guid, u32 count (at least 1), u32 start price (gold*10000 + silver*100),
         u32 buyout (0 = none; the client refuses one <= start: "If you put in a fixed price, it
         must be larger than the current bid." 0x520), u32 duration in seconds (43200 /
         86400 / 172800 for "12 H" / "24 H" / "48 H", CAuctionTimeData), u32 category,
         u32 subcategory (AUCTION::CAuctionCategory::GetCategoryByItem).                    [C]
         There is no deposit field.                                                         [C]
  0x0802 cancel (SendCancelAuction @0x10003903c): u32 auction id                            [C]
  0x0803 bid (SendBidAuction @0x100039130): u32 auction id, u32 amount. The client offers
         exactly the minimum bid (DlgAuction::BidItem @0x1001c3f04): the start price with no
         bid yet, else max(floor(bid * 1.1), bid + 100) capped at the buyout.               [C]
  0x0804 buyout (SendBNAuction @0x100039224): u32 auction id                                [C]

S2C
  0x080C list (HandleGetAuction @0x100026440): u32 total matches (the page count, and
         "Found no matching items" 0x5dc when 0), u32 n (rows here, the client keeps <= 25),
         n x row (UnpackAuctionInfo @0x10002b1dc, Auction struct stride 0x70):              [C]
           u32 x13, str16, str16, u32, u64 item guid, item body (the 0x0094 ObjectCreate body
           without its guid: ItemStorage::CreateItemByPacket's vfunc +0x18,
           protocol/item.py)                                                                [C]
         row words: [0] auction id [C] (FixedBuyItem/BidItem match on it); [5] current price,
         the bid or the start price [C] (CItemAuctionList::UpdateUI shows it, BidItem raises
         it); [6] buyout, 0 = none ("You cannot buy it with a fixed price." 0x524) [C];
         [9] seconds left [C] (CSubItemRemainTime); [10] non-zero when someone has bid [C]
         (bid price colour, BidItem's raise); here the bidder's guid low [I].
         [1] entry, [2] count, [3] seller guid low, [4] start price, [7] duration [I];
         [8], [11], [12] [U] 0. Strings: seller name, bidder name [I]; trailing u32 [U] 0.
  0x080D add result, 0x080E cancel result, 0x080F bid result, 0x0810 buyout result: one i32.
         > 0 success ("Auction successful." 0x528, "Auction cancellation successful." 0x52c,
         "Bid successful." 0x52a then a code-10 query for the row, "Purchase successful."
         0x52b); for bid/buyout 0 = "Auction data has been updated." 0x525, bid -1 = "You have
         already bid on this item." 0x20a4; cancel <= 0 = "Someone has bid on this item;
         auction cannot be canceled." 0x5be. Add <= 0 shows nothing.                        [C]
  0x080B system notice (HandleAHSystemMsg @0x100060d54): u32 kind, u32 item name string id,
         u32 prefix string id (Item::GetNameWithPrefix(int, int)), u32 count (" x %d" when
         non-zero). 0x1f9 "%s bid failed." (0x557), 0x1fa "%s has been auctioned
         successfully." (0x556); shown as a system chat line.                               [C]
"""
from dataclasses import dataclass, field

from .packet import PacketReader, PacketWriter

PAGE = 25                                   # [C] 0x19 rows per query, rows past 0x18 ignored
DURATIONS = (43200, 86400, 172800)          # [C] 12 / 24 / 48 hours
COND_PAIRS = 6

C_MIN_LEVEL, C_MAX_LEVEL, C_QUALITY = 2, 3, 4
C_SELLER, C_BIDDER, C_ID = 7, 8, 10
C_CATEGORY, C_SUBCATEGORY = 11, 12

OK, FAILED, ALREADY_BID = 1, 0, -1          # [C] result codes (> 0 success)
NOTE_OUTBID, NOTE_SOLD = 0x1F9, 0x1FA       # [C] 0x080B kinds

S_SYSTEM_MSG, S_LIST, S_ADD, S_CANCEL, S_BID, S_BUYOUT, S_OPEN = (
    0x080B, 0x080C, 0x080D, 0x080E, 0x080F, 0x0810, 0x0811)
C_QUERY, C_ADD, C_CANCEL_REQ, C_BID, C_BUYOUT, C_HELLO = 0x0800, 0x0801, 0x0802, 0x0803, 0x0804, 0x0806


def min_bid(price, has_bid, buyout):
    """[C] DlgAuction::BidItem @0x1001c3f04: the amount the client offers."""
    if not has_bid:
        return price
    raised = max((price * 0x8CCCCCCCD) >> 35, price + 100)   # bid * 1.1, at least +1 silver
    return min(raised, buyout) if buyout else raised


# -- C2S ----------------------------------------------------------------------------------
@dataclass
class Query:
    conds: list                             # [(code, value)] with code != 0
    sort: int = 0
    offset: int = 0
    count: int = PAGE
    ascending: bool = True

    def get(self, code, default=None):
        return next((v for c, v in self.conds if c == code), default)


def parse_query(payload: bytes) -> Query:
    r = PacketReader(payload)
    words = [r.u32() for _ in range(COND_PAIRS * 2)]
    conds = [(words[i], words[i + 1]) for i in range(0, len(words), 2) if words[i]]
    return Query(conds, r.u32(), r.u32(), r.u32(), bool(r.u8()))


def build_query(conds=(), sort=0, offset=0, count=PAGE, ascending=True) -> bytes:
    words = [w for pair in conds for w in pair]
    words += [0] * (COND_PAIRS * 2 - len(words))
    w = PacketWriter()
    for v in words + [sort, offset, count]:
        w.u32(v & 0xFFFFFFFF)
    return w.u8(int(ascending)).bytes()


@dataclass
class AddRequest:
    item_guid: int
    count: int
    start: int
    buyout: int
    duration: int
    category: int
    subcategory: int


def parse_add(payload: bytes) -> AddRequest:
    r = PacketReader(payload)
    return AddRequest(r.u64(), *(r.u32() for _ in range(6)))


def build_add(item_guid, count, start, buyout, duration, category=0, subcategory=0) -> bytes:
    return PacketWriter().u64(item_guid).u32(count).u32(start).u32(buyout).u32(duration) \
        .u32(category).u32(subcategory).bytes()


def parse_id(payload: bytes) -> int:
    return PacketReader(payload).u32()


def build_id(auction_id) -> bytes:
    return PacketWriter().u32(auction_id).bytes()


def build_bid(auction_id, amount) -> bytes:
    return PacketWriter().u32(auction_id).u32(amount).bytes()


def parse_bid(payload: bytes) -> tuple[int, int]:
    r = PacketReader(payload)
    return r.u32(), r.u32()


# -- S2C ----------------------------------------------------------------------------------
@dataclass
class Row:
    id: int
    entry: int
    count: int
    seller_guid: int
    start: int
    price: int                              # current bid, or the start price
    buyout: int
    duration: int
    seconds_left: int
    bidder_guid: int = 0
    seller: str = ""
    bidder: str = ""
    item_guid: int = 0
    item_body: bytes = b""                  # protocol/item.py ObjectCreate body without guid
    words_u: list = field(default_factory=lambda: [0, 0, 0])   # [8], [11], [12] [U]
    tail: int = 0                           # [U]

    def words(self):
        w8, w11, w12 = self.words_u
        return [self.id, self.entry, self.count, self.seller_guid & 0xFFFFFFFF, self.start,
                self.price, self.buyout, self.duration, w8, max(0, self.seconds_left),
                self.bidder_guid & 0xFFFFFFFF, w11, w12]


def build_list(total, rows) -> bytes:
    w = PacketWriter().u32(total).u32(len(rows))
    for row in rows:
        for v in row.words():
            w.u32(v & 0xFFFFFFFF)
        w.str16(row.seller).str16(row.bidder).u32(row.tail).u64(row.item_guid).raw(row.item_body)
    return w.bytes()


ITEM_BODY = 88                              # protocol/item.py: 22 u32 after the guid


def parse_list(body: bytes):
    r = PacketReader(body)
    total, n = r.u32(), r.u32()
    rows = []
    for _ in range(n):
        words = [r.u32() for _ in range(13)]
        row = Row(id=words[0], entry=words[1], count=words[2], seller_guid=words[3],
                  start=words[4], price=words[5], buyout=words[6], duration=words[7],
                  seconds_left=words[9], bidder_guid=words[10],
                  words_u=[words[8], words[11], words[12]])
        row.seller, row.bidder, row.tail = r.str16(), r.str16(), r.u32()
        row.item_guid, row.item_body = r.u64(), r.raw(ITEM_BODY)
        rows.append(row)
    return total, rows


def build_result(code: int) -> bytes:
    return PacketWriter().i32(code).bytes()


def build_system_msg(kind, name_id, prefix_id=0, count=0) -> bytes:
    return PacketWriter().u32(kind).u32(name_id).u32(prefix_id).u32(count).bytes()
