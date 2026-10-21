"""The black market: a daily auction of 8 rare items, bid in runes = Hero Emblems (economy.py).

Wire layouts [C] (CBlackMarketData, DlgBlackMarket):
C2S 0x0AA2 SendGetBlackMarketGoods -> S2C 0x0AA3 LoadGoodsFromPacket @0x1001899fc: exactly 8 x
    (u8 goods id, u32 item entry, u8 [U], u8 [U], u8 list (0 / else: the dialog's two lists),
    u32 current bid, str16 top bidder), then u32 [U] (seconds left here).
C2S 0x0AA4 SendGetBlackMarketBidList -> S2C 0x0AA5 LoadFromPacketBidList @0x10018a254: u8 n,
    u32 [U], n x (u8 id, u32, u8, u8, u8, u32, u32, str16) [U: field meanings]; sent with n = 0.
C2S 0x0AA6 SendGetBlackMarketGoodsBidderList: u8 goods id -> S2C 0x0AA7 LoadFromPacketBidderList
    @0x10018a770: u8 goods id, u8 n, ... [U]; sent with n = 0.
C2S 0x0AA0 SendBlackMarketBid: u8 goods id, u8 [U], u32 bid, u8 [U] -> S2C 0x0AA1
    HandleBlackMarketBid @0x10002acd0: u8 1 then LoadFromPacketBidSuccess: u8 goods id, u8 [U],
    u32 bid, u8 anonymous (0: the hero's own name is shown as top bidder); or u8 0, u8, u8 (0:
    string 0x20db, else 0x20dd), u8, u8 (2: string 0x823).
S2C 0x0AA9 HandleBlackMarketLostBid @0x10002aec4: u32 item entry ("outbid" notice, string 0x822).
Policy [I]: the goods change every day (UTC): 8 Epic/Legendary gear pieces (items col 5 >= 5),
drawn with the day as the seed; a bid must beat the current one by at least 1 emblem (the first
bid at least the START price); the emblems are taken at once and refunded by mail when outbid.
When the day ends the top bidder gets the item by mail (settled the next time anyone looks).
"""
import logging
import random
import time

from . import economy
from .protocol.packet import PacketReader, PacketWriter

log = logging.getLogger("ocserver.black_market")

GOODS = 8
DAY = 86400
START = 10                 # [I] lowest first bid in emblems
FAIL, FAIL_ANOTHER = 0, 1

TABLE = """
CREATE TABLE IF NOT EXISTS black_market (
    day INTEGER NOT NULL, id INTEGER NOT NULL, entry INTEGER NOT NULL,
    bid INTEGER NOT NULL DEFAULT 0, bidder_guid INTEGER NOT NULL DEFAULT 0,
    bidder_name TEXT NOT NULL DEFAULT '', settled INTEGER NOT NULL DEFAULT 0,
    PRIMARY KEY (day, id)
);
"""


def ensure_table(db):
    with db._lock:
        if not getattr(db, '_bm_table', False):
            db.conn.executescript(TABLE)
            db._bm_table = True


def today(now=None):
    return int((now if now is not None else time.time()) // DAY)


def draw(catalog, day):
    pool = sorted(e for e, rec in catalog.items()
                  if e < 500000 and (rec or {}).get('name') and 'test' not in rec['name'].lower()
                  and int(((rec.get('raw') or {}).get('5')) or 0) >= 5
                  and int(((rec.get('raw') or {}).get('1')) or 0) in (2, 4))
    rng = random.Random(day * 7919)
    return rng.sample(pool, min(GOODS, len(pool)))


class BlackMarket:
    def __init__(self, session):
        self.s = session
        ensure_table(session.db)

    @property
    def db(self):
        return self.s.db

    def goods(self, day=None):
        day = today() if day is None else day
        self.settle(day)
        with self.db._lock, self.db.conn:
            rows = self.db.conn.execute('SELECT * FROM black_market WHERE day = ? ORDER BY id', (day,)).fetchall()
            if not rows:
                for i, entry in enumerate(draw(economy.catalog(self.s.server), day)):
                    self.db.conn.execute('INSERT INTO black_market (day, id, entry) VALUES (?, ?, ?)', (day, i, entry))
                rows = self.db.conn.execute('SELECT * FROM black_market WHERE day = ? ORDER BY id', (day,)).fetchall()
        return rows

    def settle(self, day):
        """Mail every finished day's items to their top bidders."""
        with self.db._lock, self.db.conn:
            done = self.db.conn.execute('SELECT * FROM black_market WHERE day < ? AND settled = 0', (day,)).fetchall()
            self.db.conn.execute('UPDATE black_market SET settled = 1 WHERE day < ? AND settled = 0', (day,))
        for row in done:
            if row['bidder_guid']:
                self.db.add_mail(row['bidder_guid'], 0, 'Black Market', 'You won the auction',
                                 f'Your bid of {row["bid"]} Hero Emblems won.', 0, [(row['entry'], 1)],
                                 int(time.time()) + 30 * DAY)
                log.info('black market: %s won entry %d for %d emblems', row['bidder_name'], row['entry'], row['bid'])

    def on_goods(self, payload=b''):
        if self.s.selected_guid is None:
            return
        rows = self.goods()
        w = PacketWriter()
        for i in range(GOODS):
            row = rows[i] if i < len(rows) else None
            w.u8(i).u32(row['entry'] if row else 0).u8(0).u8(0).u8(i * 2 // GOODS)
            w.u32(row['bid'] if row else 0).str16(row['bidder_name'] if row else '')
        w.u32(int((today() + 1) * DAY - time.time()))
        self.s.send(0x0AA3, w.bytes())

    def on_bid_list(self, payload=b''):
        self.s.send(0x0AA5, PacketWriter().u8(0).u32(int((today() + 1) * DAY - time.time())).bytes())

    def on_bidders(self, payload):
        goods_id = PacketReader(payload).u8()
        self.s.send(0x0AA7, PacketWriter().u8(goods_id).u8(0).bytes())

    def fail(self, why=FAIL):
        self.s.send(0x0AA1, PacketWriter().u8(0).u8(0).u8(why).u8(0).u8(0).bytes())

    def on_bid(self, payload):
        if self.s.selected_guid is None or not self.s.world_ready:
            return
        r = PacketReader(payload)
        goods_id, _x, bid = r.u8(), r.u8(), r.u32()
        day = today()
        rows = self.goods(day)
        row = rows[goods_id] if goods_id < len(rows) else None
        if row is None or bid < max(START, row['bid'] + 1):
            return self.fail()
        me = self.s.selected_guid
        if row['bidder_guid'] == me:
            return self.fail(FAIL_ANOTHER)
        if not economy.spend_emblems(self.s, bid):
            return self.fail()
        with self.db._lock, self.db.conn:
            self.db.conn.execute('UPDATE black_market SET bid = ?, bidder_guid = ?, bidder_name = ? '
                                 'WHERE day = ? AND id = ?', (bid, me, self.s.selected_row['name'], day, goods_id))
        if row['bidder_guid']:
            self.db.add_mail(row['bidder_guid'], 0, 'Black Market', 'You were outbid',
                             'Your Hero Emblems are returned.', 0,
                             [(economy.HERO_EMBLEM, row['bid'])], int(time.time()) + 30 * DAY)
            from .mail import find_session
            loser = find_session(self.s.server, row['bidder_guid'])
            if loser is not None:
                loser.send(0x0AA9, PacketWriter().u32(row['entry']).bytes())
        self.s.send(0x0AA1, PacketWriter().u8(1).u8(goods_id).u8(0).u32(bid).u8(0).bytes())
        log.info('%s bid %d emblems on black market goods %d (entry %d)', self.s.peer, bid, goods_id, row['entry'])


def of(session):
    if getattr(session, '_black_market', None) is None or session._black_market.s is not session:
        session._black_market = BlackMarket(session)
    return session._black_market


def handlers(session) -> dict:
    return {
        0x0AA2: lambda p: of(session).on_goods(p),
        0x0AA4: lambda p: of(session).on_bid_list(p),
        0x0AA6: lambda p: of(session).on_bidders(p),
        0x0AA0: lambda p: of(session).on_bid(p),
    }
