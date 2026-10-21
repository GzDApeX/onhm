"""Hero Emblems as the rune price, the account shop balance, Nick's shop, VIP, the gift bag and
the personal-loot hello. Wire layouts below are [C] from the client functions cited.

No runes (owner rule, 2026-10-20: no pay-to-win). Whatever the client prices in runes (rune
stones, DlgStore::s_heroStone) is paid in Hero Emblems, item 10946, one emblem per rune [I],
taken from the bag. Emblems come as loot and from their packages (10948 / 10949 / 517056 /
517057). Account gold (0x0033) stays 0 (menu_replies.py).

The rune balance the client checks before a rune-priced request (DlgStorageBox::DoUpgradeStorage,
DlgBuy's Nick tab) is DlgStore::s_heroStone. Only replies to the client's own requests set it:
0x0071 HandleAccountShop @0x100032338 (needs the request's sequence number), the web
getconsumedinfo reply and 0x0023 RuneStoneCount (only through a callback the store dialog
registers). The client asks 0x0070 RequestAccountShop @0x100031fb4 on the character list
(action 2, domain 1) and from the chat sticker panel (domain 2), so the balance is the emblem
count of the selected character, or on the character list the largest count among the
account's characters [I] (the server still charges the hero that buys).

0x0070 C2S: u32 1, u32 sequence, u32 action (2 query, 1 buy), u32 domain (1 character slots,
  2 chat stickers), u32 argument, str16 token (<= 32 bytes).
0x0071 S2C: u32 1, u32 sequence, u32 action, u32 domain, u32 argument, u32 status (< 7; 0 ok),
  i32 rune balance (>= 0), u32 character slots (3..6; 5 - slots are shown locked), u32 [U] (>= 1),
  str16 token (echoed), u32 n, n x u32 (the packet must end there).

Nick's shop (Nick, creature 2612 = 0xa34; or the HUD's shop button):
  C2S 0x0A57 SendHelloNick @0x10004bba8: u32 'NKP1' (0x4e4b5031), u32 3 (vendor guid 0).
  C2S 0x0324 SendHelloProfiteer @0x10004b990 at Nick: u64 guid, u32 'NKP1', u32 3 (16 bytes;
      8 bytes at any other vendor, npcs.py), and RefreshNickShopQuote @0x10004bd08 the same
      with guid 0 after a failed buy.
  S2C 0x0329 HandleShowMerchandises @0x10004eb6c in Nick mode: exactly 4 tabs, each u32 [U],
      u32 n, u32 currency (5 = runes), items as at a vendor (protocol/npc.py), then the quote
      FUN_100054a18: u32 'NKP1', u32 3, u32 n (= all items), i32 quote id (>= 1), n x 11 u32
      (tab, item slot, entry, currency 5, count, price, 1, 0..1 [U], 0, 0, 0).
  C2S 0x0325 SendBuyItem @0x10004bf30 in Nick mode (48 bytes): u64 0, u32 tab, u32 slot,
      u32 entry, u32 count, u32 'NKP1', u32 3, u32 currency, u32 count, u32 price, u32 quote id.
      Answered 0x0326 like a vendor buy.
  0x032C SendNickBuyItem / 0x032E SendNickBuyConfirmation have no caller in the client; their
      replies 0x032D (u32, u32) and 0x032F (u32, u8) only advance the read cursor.

VIP (character list): C2S 0x0058 SendSubscribeVIP @0x100043fd0: u32 type (1 week card, 2 month
  card: DlgVIPDesc::SetVIPType @0x100321588, strings 0x86f..0x872), u64 character guid.
  S2C 0x0AC9 HandleSubscribeVIP @0x1000440cc: u32 result (1 ok, 2 "not enough runes" opens the
  store), u32 [U], u64 guid, then Player::LoadFromVipInfoPacket's 6 u32 [U]; index 6 zero shows
  "You become a VIP", non-zero "VIP renew success" (DlgCreatePlayer::GetPlayerVipInfo).
Gift bag: C2S 0x005B SendRequestReceiveGiftBag (u64 character guid, DlgCreatePlayer). S2C 0x005C
  HandleReceiveGiftBag @0x100045170 (no payload) says "First charge gift box has been sent to your
  mailbox". There are no top-ups here, so every account gets it once [I].

Personal loot (an iOS-only window, docs/APK_2.5.1.md): C2S 0x0B10 SendPersonalLoot
  @0x100051520: u8 version (5, after 10 s unanswered 4), u8 type (0 hello, 1..7 corpse requests),
  u64, u64, u32 request id, u32, u64, u16, u8 language, u8 0. S2C 0x0B11 PersonalLoot::Receive
  @0x100052a68 / parser FUN_100053110: u8 version, u8 type, u8 status (<= 15), u8 (<= 1),
  u8 (<= 2), u64 corpse, u64 offer, u8 (<= 2), u8 (<= 1), u32 request id, u32, u8 (<= 3), u8 (<= 1),
  u8, u8, u32, u32, u16 n (<= 64), n x 17 bytes; version 5 adds u8, u8, u8 (<= 5), u8 (<= 2),
  u8 (= 1), u32 (= 30), u8 (0: no catalog). A hello answered with a non-zero status leaves the
  feature off (PersonalLoot::Enabled false: every corpse uses 0x0300 SendLootBody) and stops the
  retries [I: the server has no personal-loot offers].
"""
import logging
import struct
import time

from .protocol import character as ch
from .protocol import npc as npc_proto
from .protocol.item import BAG_START, BAG_END, build_item_count, build_item_object_create
from .protocol.packet import PacketReader, PacketWriter

log = logging.getLogger("ocserver.economy")

HERO_EMBLEM = 10946
EMBLEM_SOURCES = (10948, 10949, 517056, 517057)   # packages/chests of Hero Emblems
NICK_ENTRY = 0xA34
NKP1, NKP_VERSION = 0x4E4B5031, 3
RUNES = 5                     # [C] currency type the client draws as runes
CHARACTER_SLOTS = 5           # every slot unlocked (authserver.py getconsumedinfo says 5 too)
GIFT_BAG = [(10948, 1)]       # [I] one Package of Hero Emblems, once per account

# [I] Nick's stock and emblem prices: gem tools, the two lowest gem tiers, the VIP pets.
NICK_TABS = (
    [(10078, 5), (10079, 5)],
    [(e, 3) for e in range(9969, 9979)],
    [(e, 8) for e in range(9979, 9989)],
    [(e, 20) for e in (516855, 516856, 516857, 516858, 516859, 516860, 516861, 516862)],
)
VIP_PRICE = {1: 30, 2: 100}   # [I] emblems for the week / month card
VIP_DAYS = {1: 7, 2: 30}      # [C] strings 0x871 / 0x872

TABLES = """
CREATE TABLE IF NOT EXISTS character_vip (
    character_guid INTEGER PRIMARY KEY REFERENCES characters(guid),
    type INTEGER NOT NULL, expires_at INTEGER NOT NULL, renewals INTEGER NOT NULL DEFAULT 0
);
CREATE TABLE IF NOT EXISTS account_gift_bag (
    account_id INTEGER PRIMARY KEY REFERENCES accounts(id), claimed_at INTEGER NOT NULL
);
"""


def ensure_tables(db):
    with db._lock:
        if not getattr(db, '_economy_tables', False):
            db.conn.executescript(TABLES)
            db._economy_tables = True


def catalog(server):
    return getattr(server, 'item_catalog', {}) or {}


def raw_of(server, entry):
    return (catalog(server).get(entry) or {}).get('raw') or {}


def max_stack(server, entry):
    return max(1, int(raw_of(server, entry).get('25') or 1))


# -- bag helpers (usable without a session: character_guid + db) ------------------------
def count_in_bag(db, character_guid, entry):
    return sum(r['count'] for r in db.list_items(character_guid)
               if r['entry_id'] == entry and BAG_START <= r['slot'] < BAG_END)


def take_from_bag(db, character_guid, entry, count, session=None):
    """Remove `count` of `entry` from the bag, smallest stacks first. All or nothing.
    A world session gets the client's 0x031C / 0x009C updates."""
    from .item_service import delete_bag_item
    if count <= 0:
        return True
    if count_in_bag(db, character_guid, entry) < count:
        return False
    rows = sorted((r for r in db.list_items(character_guid)
                   if r['entry_id'] == entry and BAG_START <= r['slot'] < BAG_END),
                  key=lambda r: (r['count'], r['slot']))
    left = count
    for row in rows:
        take = min(row['count'], left)
        if session is not None and session.world_ready:
            delete_bag_item(session.server, db, character_guid, row['guid'], row['slot'], take)
        else:
            db.delete_bag_item(character_guid, row['guid'], row['slot'], take)
        left -= take
        if not left:
            break
    return True


def give(session, entry, count, character_guid=None):
    """Put `count` of `entry` in the bag, topping up stacks first (0x031C) and then new stacks
    (0x0094). Returns the count that did not fit. Works offline with character_guid."""
    db = session.db if session is not None else None
    guid = character_guid if character_guid is not None else session.selected_guid
    top = max_stack(session.server, entry)
    left = count
    with db._lock:
        for row in db.list_items(guid):
            if left and row['entry_id'] == entry and BAG_START <= row['slot'] < BAG_END and row['count'] < top:
                add = min(top - row['count'], left)
                with db.conn:
                    db.conn.execute('UPDATE items SET count = ? WHERE guid = ?', (row['count'] + add, row['guid']))
                left -= add
                if session is not None and session.world_ready and session.selected_guid == guid:
                    session.send(0x031C, build_item_count(row['slot'], row['guid'], row['count'] + add))
    while left:
        n = min(top, left)
        try:
            item = db.add_item(guid, entry, n)
        except (OverflowError, ValueError) as exc:
            log.info('give %d x%d to %d stopped: %s', entry, left, guid, exc)
            break
        left -= n
        if session is not None and session.world_ready and session.selected_guid == guid:
            if not session.inventory_initialized:
                session.send(0x0ac8, session.inventory_header())
                session.inventory_initialized = True
            session.send(0x0094, build_item_object_create(item['guid'], entry, n, item['slot'],
                                                         raw=raw_of(session.server, entry)))
    return left


# -- emblems -------------------------------------------------------------------------------
def emblems(session, character_guid=None):
    guid = character_guid if character_guid is not None else session.selected_guid
    return count_in_bag(session.db, guid, HERO_EMBLEM) if guid is not None else 0


def spend_emblems(session, n, character_guid=None):
    """Take n Hero Emblems from the hero's bag (all or nothing). True when paid."""
    guid = character_guid if character_guid is not None else session.selected_guid
    if guid is None:
        return False
    paid = take_from_bag(session.db, guid, HERO_EMBLEM, n,
                         session if character_guid in (None, session.selected_guid) else None)
    log.info('%s %s %d Hero Emblems (character %d)', session.peer, 'spent' if paid else 'lacks', n, guid)
    return paid


def account_balance(session):
    if session.selected_guid is not None:
        return emblems(session)
    if session.account is None:
        return 0
    return max((emblems(session, r['guid']) for r in session.db.list_characters(session.account['id'])),
               default=0)


# -- account shop --------------------------------------------------------------------------
def parse_account_shop(payload):
    r = PacketReader(payload)
    marker, seq, action, domain, arg = r.u32(), r.u32(), r.u32(), r.u32(), r.u32()
    token = r.str16() if r.remaining() >= 2 else ''
    return marker, seq, action, domain, arg, token


def build_account_shop(seq, action, domain, arg, status, balance, token, ids=()):
    token = (token or '').encode('utf8')[:32].ljust(32, b'0').decode('utf8', 'replace')
    w = (PacketWriter().u32(1).u32(seq).u32(action).u32(domain).u32(arg).u32(status)
         .i32(max(0, min(balance, 0x7fffffff))).u32(CHARACTER_SLOTS).u32(1).str16(token).u32(len(ids)))
    for i in ids:
        w.u32(i)
    return w.bytes()


# -- Nick's shop ---------------------------------------------------------------------------
def nick_stock(server):
    """4 tabs of (entry, raw, price) that exist in this item catalog."""
    cat = catalog(server)
    return [[(e, (cat[e].get('raw') or {}), price) for e, price in tab if e in cat] for tab in NICK_TABS]


def build_nick_merchandise(tabs, quote_id):
    out = [struct.pack('<I', len(tabs))]
    quotes = []
    for t, items in enumerate(tabs):
        out.append(struct.pack('<III', 0, len(items), RUNES))
        for slot, (entry, raw, price) in enumerate(items):
            out.append(npc_proto.build_merchandise_item(slot, entry, raw, 1))
            quotes.append((t, slot, entry, RUNES, 1, price, 1, 0, 0, 0, 0))
    out.append(struct.pack('<IIIi', NKP1, NKP_VERSION, len(quotes), quote_id))
    out += [struct.pack('<11I', *q) for q in quotes]
    return b''.join(out)


def parse_nick_buy(payload):
    vendor, tab, slot, entry, count, magic, version, currency, qcount, price, quote = \
        struct.unpack_from('<Q10I', payload)
    return dict(vendor=vendor, tab=tab, slot=slot, entry=entry, count=count, magic=magic,
                version=version, currency=currency, qcount=qcount, price=price, quote=quote)


# -- personal loot -------------------------------------------------------------------------
def parse_personal_loot(payload):
    version, kind = payload[0], payload[1]
    (request_id,) = struct.unpack_from('<I', payload, 18) if len(payload) >= 22 else (0,)
    return version, kind, request_id


def build_personal_loot_reply(version, kind, request_id, status=1):
    body = struct.pack('<5BQQ2BII4BIIH', version, kind, status, 0, 0, 0, 0, 0, 0, request_id, 0,
                       0, 0, 0, 0, 0, 0, 0)
    if version == 5:
        body += struct.pack('<5BIB', 0, 0, 0, 0, 1, 30, 0)
    return body


class Economy:
    def __init__(self, session):
        self.s = session
        self.quote_id = 0
        self.nick_open = False
        ensure_tables(session.db)

    # 0x0070
    def on_account_shop(self, payload):
        if self.s.account is None:
            return
        _marker, seq, action, domain, arg, token = parse_account_shop(payload)
        status = 0
        if domain == 2 and action == 1:
            status = 1      # [I] chat sticker purchases are not offered
        self.s.send(0x0071, build_account_shop(seq, action, domain, arg, status,
                                               account_balance(self.s), token))
        log.info('%s account shop action %d domain %d arg %d -> status %d, %d emblems', self.s.peer,
                 action, domain, arg, status, account_balance(self.s))

    # 0x0A57 / 0x0324 (Nick mode)
    def open_nick(self):
        if self.s.selected_guid is None or not self.s.world_ready:
            return
        self.quote_id += 1
        self.nick_open = True
        self.s.send(0x0329, build_nick_merchandise(nick_stock(self.s.server), self.quote_id))

    def on_nick_buy(self, payload):
        if self.s.selected_guid is None or not self.s.world_ready:
            return
        req = parse_nick_buy(payload)
        tabs = nick_stock(self.s.server)
        goods = tabs[req['tab']] if req['tab'] < len(tabs) else []
        ok = (self.nick_open and req['quote'] == self.quote_id and req['magic'] == NKP1
              and req['slot'] < len(goods) and goods[req['slot']][0] == req['entry']
              and req['count'] == 1 and req['price'] == goods[req['slot']][2])
        if not ok:
            log.info('%s Nick buy rejected: %s', self.s.peer, req)
            return self.s.send(0x0326, npc_proto.build_buy_respon(npc_proto.RESULT_FAILED))
        entry, _raw, price = goods[req['slot']]
        if self.s.db.next_free_slot(self.s.selected_guid) is None or not spend_emblems(self.s, price):
            return self.s.send(0x0326, npc_proto.build_buy_respon(npc_proto.RESULT_FAILED))
        give(self.s, entry, 1)
        self.s.send(0x0326, npc_proto.build_buy_respon(npc_proto.RESULT_OK))
        log.info('%s bought entry %d from Nick for %d Hero Emblems', self.s.peer, entry, price)

    # 0x0058
    def on_subscribe_vip(self, payload):
        if self.s.account is None:
            return
        r = PacketReader(payload)
        kind, guid = r.u32(), r.u64()
        row = self.s.db.get_character(ch.db_guid(guid))
        if row is None or row['account_id'] != self.s.account['id'] or kind not in VIP_PRICE:
            return
        cguid = row['guid']
        if not spend_emblems(self.s, VIP_PRICE[kind], cguid):
            return self.s.send(0x0AC9, PacketWriter().u32(2).u32(0).bytes())
        now = int(time.time())
        db = self.s.db
        with db._lock, db.conn:
            old = db.conn.execute('SELECT * FROM character_vip WHERE character_guid = ?', (cguid,)).fetchone()
            start = max(now, old['expires_at']) if old is not None else now
            renewals = old['renewals'] + 1 if old is not None else 0
            expires = start + VIP_DAYS[kind] * 86400
            db.conn.execute('INSERT OR REPLACE INTO character_vip VALUES (?, ?, ?, ?)',
                            (cguid, kind, expires, renewals))
        days = (expires - now + 86399) // 86400
        # [U] the six VIP words; the 6th selects the "renew" message (DlgCreatePlayer).
        self.s.send(0x0AC9, PacketWriter().u32(1).u32(0).u64(guid).u32(kind).u32(days).u32(0)
                    .u32(0).u32(0).u32(1 if renewals else 0).bytes())
        log.info('%s VIP %d for %s: %d days left', self.s.peer, kind, row['name'], days)

    # 0x005B
    def on_gift_bag(self, payload):
        if self.s.account is None:
            return
        guid = PacketReader(payload).u64()
        row = self.s.db.get_character(ch.db_guid(guid))
        if row is None or row['account_id'] != self.s.account['id']:
            return
        db = self.s.db
        with db._lock, db.conn:
            if db.conn.execute('SELECT 1 FROM account_gift_bag WHERE account_id = ?',
                               (self.s.account['id'],)).fetchone():
                return log.info('%s gift bag already claimed', self.s.peer)
            db.conn.execute('INSERT INTO account_gift_bag VALUES (?, ?)', (self.s.account['id'], int(time.time())))
        db.add_mail(row['guid'], 0, 'Order & Chaos', 'Gift box', 'A gift for your adventures.', 0,
                    list(GIFT_BAG), int(time.time()) + 30 * 86400)
        self.s.send(0x005C)
        log.info('%s gift bag mailed to %s', self.s.peer, row['name'])

    # 0x0B10
    def on_personal_loot(self, payload):
        if len(payload) < 2:
            return
        version, kind, request_id = parse_personal_loot(payload)
        if kind == 0 and version in (4, 5):
            self.s.send(0x0B11, build_personal_loot_reply(version, kind, request_id))


def of(session):
    if getattr(session, '_economy', None) is None:
        session._economy = Economy(session)
    return session._economy


def handlers(session, previous) -> dict:
    """`previous`: the dispatch table so far (0x0324/0x0325 stay npcs.py's at other vendors)."""
    vendor_open, vendor_buy = previous.get(0x0324), previous.get(0x0325)

    def hello_profiteer(payload):
        if len(payload) >= 16 and struct.unpack_from('<I', payload, 8)[0] == NKP1:
            return of(session).open_nick()
        of(session).nick_open = False
        if vendor_open is not None:
            vendor_open(payload)

    def buy(payload):
        if len(payload) >= 48 and struct.unpack_from('<I', payload, 24)[0] == NKP1:
            return of(session).on_nick_buy(payload)
        if vendor_buy is not None:
            vendor_buy(payload)

    return {
        0x0070: lambda p: of(session).on_account_shop(p),
        0x0A57: lambda p: of(session).open_nick(),
        0x0324: hello_profiteer,
        0x0325: buy,
        0x032C: lambda p: session.send(0x032D, struct.pack('<II', npc_proto.RESULT_FAILED, 0)),
        0x032E: lambda p: session.send(0x032F, struct.pack('<IB', npc_proto.RESULT_FAILED, 0)),
        0x0058: lambda p: of(session).on_subscribe_vip(p),
        0x005B: lambda p: of(session).on_gift_bag(p),
        0x0B10: lambda p: of(session).on_personal_loot(p),
    }
