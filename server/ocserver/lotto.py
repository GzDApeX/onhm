"""Lucky chests (the store's lotto boxes). Wire layouts [C]:

C2S 0x088D SendGetLottoList -> S2C 0x088E CStoreLotto::UpdateLottoList @0x1002d5138: u8 [U] (the
    free-chance hint flag), u32 n (<= 3), per chest: u8 [U] (1), u32 seconds until the free open
    (0 = free now), u32 currency (5 runes, else gold: QuestionOpenLottoBox's prompts 0x633/0x634),
    u32 price.
C2S 0x0893 SendGetAllLottoItemList -> S2C 0x0894 UpdateAllLottoItemList @0x1002d537c: u32 n (<= 3),
    per chest u32 m, m x u32 item entry (the prizes it shows).
C2S 0x088F SendOpenLottoBox: u32 chest, u32 currency, u32 price (0 for the free open)
    -> S2C 0x0890 CStoreLotto::HandleOpenLottoBox @0x1002d57bc: u32 code (0x6000 ok, 0x6010 not
    enough runes, 0x6004 "information not consistent", the client asks for the list again),
    u32 prize entry (0: "you did not win anything"), u32 count, u8 ask (1: "Do you want this item?"
    and the answer comes as 0x0891).
C2S 0x0891 SendAcceptLottoItem: u8 accept, u32 chest -> S2C 0x0892 HandleAcceptLottoItem
    @0x1002d6740: u32 code (0x6000 "you have refused", 0x601d "sent to your bag", 0x6004/0x601e
    "sent to you by mail"), u32 entry.
C2S 0x0895 SendClickedLottoHL (the free-chance hint was seen): no reply.
Policy [I]: three chests priced in runes = Hero Emblems (economy.py): 5, 20 and 50 emblems; each
opens free once a day (the client's own "once every day" hint; a countdown on every chest). A chest gives one item of its
quality (2 / 4 / 5: Normal, Superior, Epic) at the hero's level or below, gear or a gem; a win goes
to the bag (to the mailbox when the bag is full) without the keep-or-drop question.
"""
import logging
import random
import time

from . import economy
from .protocol import character as ch
from .protocol.packet import PacketReader, PacketWriter

log = logging.getLogger("ocserver.lotto")

RUNES = 5
CHESTS = ((5, 2), (20, 4), (50, 5))      # (emblem price, prize quality) [I]
DAY = 86400
SHOWN = 12                                # prizes listed per chest [I]
OK, NOT_CONSISTENT, NOT_ENOUGH = 0x6000, 0x6004, 0x6010
TO_BAG, TO_MAIL = 0x601D, 0x601E

TABLE = """
CREATE TABLE IF NOT EXISTS character_lotto (
    character_guid INTEGER NOT NULL REFERENCES characters(guid), chest INTEGER NOT NULL,
    free_day INTEGER NOT NULL, PRIMARY KEY (character_guid, chest)
);
"""


def ensure_table(db):
    with db._lock:
        if not getattr(db, '_lotto_table', False):
            db.conn.executescript(TABLE)
            db._lotto_table = True


def today(now=None):
    return int((now if now is not None else time.time()) // DAY)


def prize_pool(catalog, quality, level):
    pool = []
    for entry, rec in catalog.items():
        raw = (rec or {}).get('raw') or {}
        name = (rec or {}).get('name') or ''
        if not name or 'test' in name.lower() or entry >= 500000:
            continue
        cls = int(raw.get('1') or 0)
        need = int(raw.get('16') or 0)
        if int(raw.get('5') or 0) == quality and cls in (2, 3, 4) and need <= level and need >= level - 10:
            pool.append(entry)
    return sorted(pool)


class Lotto:
    def __init__(self, session, rng=random):
        self.s = session
        self.rng = rng
        ensure_table(session.db)

    def level(self):
        row = self.s.selected_row
        return self.s.hero_fields.get(ch.F_LEVEL) or (row['level'] if row is not None else 1)

    def free_in(self, chest, now=None):
        with self.s.db._lock:
            row = self.s.db.conn.execute('SELECT free_day FROM character_lotto WHERE character_guid = ? '
                                         'AND chest = ?', (self.s.selected_guid, chest)).fetchone()
        now = now if now is not None else time.time()
        if row is None or row[0] < today(now):
            return 0
        return int((today(now) + 1) * DAY - now)

    def pools(self):
        cat = economy.catalog(self.s.server)
        level = max(1, int(self.level() or 1))
        return [prize_pool(cat, quality, level) for _price, quality in CHESTS]

    def on_list(self, payload=b''):
        if self.s.selected_guid is None:
            from .protocol import menus
            return self.s.send(0x088E, menus.build_lotto_list())
        waits = [self.free_in(i) for i in range(len(CHESTS))]
        w = PacketWriter().u8(1 if 0 in waits else 0).u32(len(CHESTS))
        for wait, (price, _q) in zip(waits, CHESTS):
            w.u8(1).u32(wait).u32(RUNES).u32(price)
        self.s.send(0x088E, w.bytes())

    def on_all_items(self, payload=b''):
        if self.s.selected_guid is None:
            return
        w = PacketWriter().u32(len(CHESTS))
        for pool in self.pools():
            step = max(1, len(pool) // SHOWN)
            shown = pool[::step][:SHOWN]
            w.u32(len(shown))
            for e in shown:
                w.u32(e)
        self.s.send(0x0894, w.bytes())

    def reply_open(self, code, entry=0, count=0):
        self.s.send(0x0890, PacketWriter().u32(code).u32(entry).u32(count).u8(0).bytes())

    def on_open(self, payload):
        if self.s.selected_guid is None or not self.s.world_ready:
            return
        r = PacketReader(payload)
        chest, currency, price = r.u32(), r.u32(), r.u32()
        if chest >= len(CHESTS) or currency != RUNES:
            return self.reply_open(NOT_CONSISTENT)
        free = price == 0 and self.free_in(chest) == 0
        if not free and price != CHESTS[chest][0]:
            return self.reply_open(NOT_CONSISTENT)
        pool = self.pools()[chest]
        if not pool:
            return self.reply_open(NOT_CONSISTENT)
        if free:
            with self.s.db._lock, self.s.db.conn:
                self.s.db.conn.execute('INSERT OR REPLACE INTO character_lotto VALUES (?, ?, ?)',
                                       (self.s.selected_guid, chest, today()))
        elif not economy.spend_emblems(self.s, price):
            return self.reply_open(NOT_ENOUGH)
        entry = self.rng.choice(pool)
        if economy.give(self.s, entry, 1):
            self.s.db.add_mail(self.s.selected_guid, 0, 'Lucky Chest', 'Your prize',
                               'Your bag was full, so your prize came by mail.', 0, [(entry, 1)],
                               int(time.time()) + 30 * DAY)
        self.reply_open(OK, entry, 1)
        log.info('%s opened lucky chest %d (%s) and won entry %d', self.s.peer, chest,
                 'free' if free else f'{price} emblems', entry)

    def on_accept(self, payload):
        r = PacketReader(payload)
        _accept, _chest = r.u8(), r.u32()
        # Prizes are given at once (ask = 0), so there is nothing pending to keep or drop.
        self.s.send(0x0892, PacketWriter().u32(OK).u32(0).bytes())


def of(session):
    if getattr(session, '_lotto', None) is None or session._lotto.s is not session:
        session._lotto = Lotto(session)
    return session._lotto


def handlers(session) -> dict:
    return {
        0x088D: lambda p: of(session).on_list(p),
        0x0893: lambda p: of(session).on_all_items(p),
        0x088F: lambda p: of(session).on_open(p),
        0x0891: lambda p: of(session).on_accept(p),
        0x0895: lambda p: None,
    }
