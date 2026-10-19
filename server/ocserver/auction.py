"""Auction house: list items from the bag, browse, bid, buy out, cancel, expire (wire: protocol/auction.py).

Policy, [I] unless noted:
- Listing takes the stack (or the part of it the client asked for) out of the bag like mail
  attachments do (0x009C/0x031C) and keeps (entry, count) with the item's guid. There is no
  deposit: the client has no field or text for one [C].
- A sale pays the seller the price minus a 5% commission ([C data] String_Mail 516 "5%
  commission is deducted automatically").
- Payouts and returns go by mail from "Auction House" (mail.py): the seller's money, the item to
  the winner/buyer, the item back on expiry or cancel, an outbid bidder's money back. The letter
  texts follow String_Mail 504..509/514..519 (the client's own auction letters, which use system
  mail types whose parameter format is [U]); they are sent as ordinary letters with Return
  disabled. The client agrees on the route: "Purchase successful, please check your mailbox."
  (0x523) [C].
- Expiry: an auction past its time goes to its highest bidder, else back to the seller. Checked
  when the server starts, every EXPIRY_TICK seconds after, and before every query.
- Bidding on your own auction, or buying it out, is refused (result 0).
- The price of an accepted bid comes from the request; it must be at least protocol min_bid and
  at most the buyout; a bid that reaches the buyout buys the item.
"""
import logging
import time

from . import mail
from .item_service import delete_bag_item
from .protocol import auction as ap
from .protocol import character as ch
from .protocol import mail as mp
from .protocol.item import BAG_START, BAG_END, build_item_object_create

log = logging.getLogger("ocserver.auction")

HOUSE = "Auction House"                     # [C data] String_Mail 503
CUT_PERCENT = 5                             # [C data] String_Mail 516
MAX_LISTINGS = 50                           # per seller
EXPIRY_TICK = 30.0
FLAG_AUCTIONEER = 1 << 21                   # [C] creature+0x630 bit 21 -> C2S 0x0806
MONEY_MAX = 0xFFFFFFFF
# Browse sort keys -> column: CPageBid::onClicked gives the five headers keys 4, 2, 1, 7, 5 left
# to right [C]; the headers read Quality, Level, Remaining time, Auctioneer, Present price
# (seen in game 2026-10-19).
SORT_KEYS = {1: "time", 2: "level", 4: "quality", 5: "price", 7: "seller"}

SCHEMA = """
CREATE TABLE auctions (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    seller_guid INTEGER NOT NULL, seller_name TEXT NOT NULL,
    item_guid INTEGER NOT NULL, entry INTEGER NOT NULL, count INTEGER NOT NULL,
    start_price INTEGER NOT NULL, buyout INTEGER NOT NULL DEFAULT 0,
    bid INTEGER NOT NULL DEFAULT 0, bidder_guid INTEGER NOT NULL DEFAULT 0,
    bidder_name TEXT NOT NULL DEFAULT '',
    duration INTEGER NOT NULL, category INTEGER NOT NULL DEFAULT 0,
    subcategory INTEGER NOT NULL DEFAULT 0,
    created_at INTEGER NOT NULL, expires_at INTEGER NOT NULL
);
CREATE INDEX auctions_seller ON auctions(seller_guid);
CREATE INDEX auctions_expires ON auctions(expires_at);
"""


def money_text(copper):
    g, rest = divmod(int(copper), 10000)
    s, c = divmod(rest, 100)
    return " ".join(f"{v}{u}" for v, u in ((g, "g"), (s, "s"), (c, "c")) if v) or "0c"


def item_raw(server, entry):
    return (getattr(server, "item_catalog", {}).get(entry) or {}).get("raw") or {}


def item_name(server, entry):
    return (getattr(server, "item_catalog", {}).get(entry) or {}).get("name") or f"item {entry}"


def find_session(server, guid):
    return mail.find_session(server, guid)


# -- storage ------------------------------------------------------------------------------
class Store:
    """SQL for the auctions table (schema v10, db.py)."""

    def __init__(self, db):
        self.db = db

    def _q(self, sql, args=()):
        with self.db._lock:
            return self.db.conn.execute(sql, args).fetchall()

    def get(self, auction_id):
        rows = self._q("SELECT * FROM auctions WHERE id = ?", (auction_id,))
        return rows[0] if rows else None

    def all(self):
        return self._q("SELECT * FROM auctions ORDER BY id")

    def due(self, now):
        return self._q("SELECT * FROM auctions WHERE expires_at <= ? ORDER BY id", (now,))

    def count_seller(self, guid):
        return self._q("SELECT COUNT(*) FROM auctions WHERE seller_guid = ?", (guid,))[0][0]

    def add(self, seller_guid, seller_name, item_guid, entry, count, start, buyout, duration,
            category, subcategory, now):
        with self.db._lock, self.db.conn:
            return self.db.conn.execute(
                "INSERT INTO auctions (seller_guid, seller_name, item_guid, entry, count, "
                "start_price, buyout, duration, category, subcategory, created_at, expires_at) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)",
                (seller_guid, seller_name, item_guid, entry, count, start, buyout, duration,
                 category, subcategory, now, now + duration)).lastrowid

    def set_bid(self, auction_id, old_bidder, bid, bidder_guid, bidder_name):
        """Compare-and-set on the previous bidder so two bids cannot both win."""
        with self.db._lock, self.db.conn:
            return self.db.conn.execute(
                "UPDATE auctions SET bid = ?, bidder_guid = ?, bidder_name = ? "
                "WHERE id = ? AND bidder_guid = ?",
                (bid, bidder_guid, bidder_name, auction_id, old_bidder)).rowcount > 0

    def remove(self, auction_id):
        with self.db._lock, self.db.conn:
            return self.db.conn.execute("DELETE FROM auctions WHERE id = ?",
                                        (auction_id,)).rowcount > 0


# -- mail and notices ---------------------------------------------------------------------
def send_letter(server, db, owner_guid, subject, body, money=0, items=()):
    """A letter from the Auction House; Return is disabled (returned = 1)."""
    if db.find_character(owner_guid) is None:
        log.warning("auction letter %r to missing character %#x dropped (money %d items %s)",
                    subject, owner_guid, money, list(items))
        return None
    mail_id = db.add_mail(owner_guid, 0, HOUSE, subject, body, money, [list(i) for i in items],
                          int(time.time()) + mail.LIFETIME)
    db.update_mail(mail_id, returned=1)
    other = find_session(server, owner_guid)
    if other is not None:
        other.send(0x050F, mp.build_list(mail.entries(db, owner_guid), mp.NEW_MAIL))
    return mail_id


def notice(server, guid, kind, entry, count):
    other = find_session(server, guid)
    if other is not None:
        name_id = int(item_raw(server, entry).get("3", entry))
        other.send(ap.S_SYSTEM_MSG, ap.build_system_msg(kind, name_id, 0, count))


def label(server, row):
    name = item_name(server, row["entry"])
    return f"{name} x{row['count']}" if row["count"] > 1 else name


def refund_bidder(server, db, row, by=None):
    """Give the current bidder their money back (outbid or bought out by `by`)."""
    if not row["bidder_guid"]:
        return
    send_letter(server, db, row["bidder_guid"], "BID LOST!",
                f"Sorry!\n\nYour bid on {label(server, row)} has failed.\n\nAnother player put "
                f"in a higher bid. Your {money_text(row['bid'])} is attached.\n\n"
                "Thank you for your business.", money=row["bid"])
    if row["bidder_guid"] != by:
        notice(server, row["bidder_guid"], ap.NOTE_OUTBID, row["entry"], row["count"])


def settle_sale(server, db, row, buyer_guid, price, bought_out):
    """Item to the buyer, money minus the cut to the seller; the auction is already removed."""
    what = label(server, row)
    send_letter(server, db, buyer_guid, "PURCHASE SUCCESSFUL!" if bought_out else "BID WON!",
                f"Congratulations!\n\nYou bought {what} for {money_text(price)}.\n\n"
                "Please check the attachment to get the items.\n\nThank you for your business.",
                items=[(row["entry"], row["count"])])
    paid = price - price * CUT_PERCENT // 100
    send_letter(server, db, row["seller_guid"], "AUCTION SOLD!",
                f"Congratulations!\n\nYour {what} has been sold for {money_text(price)}.\n\n"
                f"Please check the attachment to get your money: {money_text(paid)}.\n\n"
                f"({CUT_PERCENT}% commission is deducted automatically.)\n\n"
                "Thank you for your business.", money=paid)
    notice(server, row["seller_guid"], ap.NOTE_SOLD, row["entry"], row["count"])
    log.info("auction %d %s sold to %#x for %d (seller gets %d)", row["id"], what, buyer_guid,
             price, paid)


def return_item(server, db, row, subject, why):
    send_letter(server, db, row["seller_guid"], subject,
                f"Your auction for {label(server, row)} {why}\n\nPlease check the attachment "
                "to get it back. You can auction it again.\n\nThank you for your business.",
                items=[(row["entry"], row["count"])])


def expire(server, db, now=None):
    """Finish every auction past its time. Returns how many were finished."""
    now = int(time.time()) if now is None else now
    store, done = Store(db), 0
    for row in store.due(now):
        if not store.remove(row["id"]):
            continue
        done += 1
        if row["bidder_guid"]:
            settle_sale(server, db, row, row["bidder_guid"], row["bid"], bought_out=False)
        else:
            return_item(server, db, row, "AUCTION TIMEOUT!", "has failed.\n\nIt's out of date.")
            log.info("auction %d expired unsold; returned to %#x", row["id"], row["seller_guid"])
    return done


def start(server):
    """Run expiry now (server start) and every EXPIRY_TICK seconds."""
    def tick():
        try:
            expire(server, server.db)
        except Exception:
            log.exception("auction expiry failed")
        server.auction_timer = server.loop.call_later(EXPIRY_TICK, tick)
    tick()


# -- queries ------------------------------------------------------------------------------
def matches(server, row, q, now):
    raw = item_raw(server, row["entry"])
    level, quality = int(raw.get("16", 0) or 0), int(raw.get("5", 0) or 0)
    for code, value in q.conds:
        if code == ap.C_ID and row["id"] != value:
            return False
        if code == ap.C_SELLER and row["seller_guid"] & 0xFFFFFFFF != value:
            return False
        if code == ap.C_BIDDER and row["bidder_guid"] & 0xFFFFFFFF != value:
            return False
        if code == ap.C_MIN_LEVEL and value and level < value:
            return False
        if code == ap.C_MAX_LEVEL and value and level > value:
            return False
        if code == ap.C_QUALITY and quality != value:
            return False
        if code == ap.C_CATEGORY and row["category"] != value:
            return False
        if code == ap.C_SUBCATEGORY and row["subcategory"] != value:
            return False
    return row["expires_at"] > now


def sort_value(server, row):
    def by(key):
        raw = item_raw(server, row["entry"])
        return {"time": row["expires_at"], "level": int(raw.get("16", 0) or 0),
                "quality": int(raw.get("5", 0) or 0), "seller": row["seller_name"].lower(),
                "price": row["bid"] or row["start_price"]}[key]
    return by


def to_row(server, row, now):
    raw = item_raw(server, row["entry"])
    body = build_item_object_create(row["item_guid"], row["entry"], row["count"], BAG_START,
                                    raw=raw)[8:]
    return ap.Row(id=row["id"], entry=row["entry"], count=row["count"],
                  seller_guid=row["seller_guid"], start=row["start_price"],
                  price=row["bid"] or row["start_price"], buyout=row["buyout"],
                  duration=row["duration"], seconds_left=row["expires_at"] - now,
                  bidder_guid=row["bidder_guid"], seller=row["seller_name"],
                  bidder=row["bidder_name"], item_guid=row["item_guid"], item_body=body)


def search(server, db, q, now=None):
    """(total matches, rows for this page)."""
    now = int(time.time()) if now is None else now
    hits = [r for r in Store(db).all() if matches(server, r, q, now)]
    key = SORT_KEYS.get(q.sort)
    if key:
        hits.sort(key=lambda r: (sort_value(server, r)(key), r["id"]), reverse=not q.ascending)
    count = max(0, min(q.count, ap.PAGE))
    return len(hits), [to_row(server, r, now) for r in hits[q.offset:q.offset + count]]


# -- the session side ---------------------------------------------------------------------
class AuctionHouse:
    def __init__(self, session):
        self.s = session

    @property
    def guid(self):
        return self.s.selected_guid

    @property
    def name(self):
        return self.s.selected_row["name"] if self.s.selected_row else ""

    def money(self):
        return self.s.hero_fields.get(ch.F_MONEY, 0)

    def set_money(self, value):
        game = self.s.gameplay
        if game is not None and getattr(game, "npcs", None) is not None:
            game.npcs.set_money(value)
        else:
            self.s.db.update_character(self.guid, {"money": value})
            self.s.gm.set_fields({ch.F_MONEY: value})

    def near_auctioneer(self):
        game = self.s.gameplay
        npcs = getattr(game, "npcs", None) if game is not None else None
        if npcs is None:
            return False
        return any(n["flags"] & FLAG_AUCTIONEER and npcs.near(g) is not None
                   for g, n in list(npcs.visible.items()))

    # -- requests ------------------------------------------------------------------------
    def on_hello(self, payload=b""):
        if self.near_auctioneer():
            self.s.send(ap.S_OPEN)
        else:
            log.info("%s auction hello with no auctioneer in range", self.s.peer)

    def on_query(self, payload):
        q = ap.parse_query(payload)
        expire(self.s.server, self.s.db)
        total, rows = search(self.s.server, self.s.db, q)
        self.s.send(ap.S_LIST, ap.build_list(total, rows))

    def on_add(self, payload):
        req = ap.parse_add(payload)
        code = self.add(req)
        self.s.send(ap.S_ADD, ap.build_result(code))

    def add(self, req):
        store = Store(self.s.db)
        bag = {r["guid"]: r for r in self.s.db.list_items(self.guid)
               if BAG_START <= r["slot"] < BAG_END}
        row = bag.get(req.item_guid)
        if row is None:
            # [I] tolerate a guid sent with only its low word
            row = next((r for g, r in bag.items() if g & 0xFFFFFFFF == req.item_guid & 0xFFFFFFFF),
                       None)
        count = req.count if 0 < req.count <= (row["count"] if row else 0) else (row["count"] if row else 0)
        problem = (
            "item not in the bag" if row is None else
            "bad start price" if not 0 < req.start <= MONEY_MAX else
            "buyout not above start" if req.buyout and req.buyout <= req.start else
            "bad duration" if req.duration not in ap.DURATIONS else
            "too many listings" if store.count_seller(self.guid) >= MAX_LISTINGS else None)
        if problem:
            log.info("%s auction add refused: %s (%s)", self.s.peer, problem, req)
            return ap.FAILED
        status, result = delete_bag_item(self.s.server, self.s.db, self.guid, row["guid"],
                                         row["slot"], count)
        if status != 200:
            log.info("%s auction add: %s", self.s.peer, result.get("error"))
            return ap.FAILED
        now = int(time.time())
        auction_id = store.add(self.guid, self.name, row["guid"], row["entry_id"], count,
                               req.start, req.buyout, req.duration, req.category,
                               req.subcategory, now)
        log.info("%s auction %d listed %s x%d start %d buyout %d for %d h", self.s.peer,
                 auction_id, row["entry_id"], count, req.start, req.buyout, req.duration // 3600)
        return ap.OK

    def on_cancel(self, payload):
        auction_id = ap.parse_id(payload)
        store = Store(self.s.db)
        row = store.get(auction_id)
        if row is None or row["seller_guid"] != self.guid or row["bidder_guid"]:
            return self.s.send(ap.S_CANCEL, ap.build_result(ap.FAILED))
        if store.remove(auction_id):
            return_item(self.s.server, self.s.db, row, "AUCTION CANCELED!", "has been canceled.")
            log.info("%s auction %d cancelled", self.s.peer, auction_id)
            return self.s.send(ap.S_CANCEL, ap.build_result(ap.OK))
        self.s.send(ap.S_CANCEL, ap.build_result(ap.FAILED))

    def on_bid(self, payload):
        auction_id, amount = ap.parse_bid(payload)
        self.s.send(ap.S_BID, ap.build_result(self.bid(auction_id, amount)))

    def bid(self, auction_id, amount):
        store = Store(self.s.db)
        row = store.get(auction_id)
        now = int(time.time())
        if row is None or row["expires_at"] <= now or row["seller_guid"] == self.guid:
            return ap.FAILED
        if row["bidder_guid"] == self.guid:
            return ap.ALREADY_BID
        price = row["bid"] or row["start_price"]
        need = ap.min_bid(price, bool(row["bidder_guid"]), row["buyout"])
        if amount < need or amount > self.money():
            log.info("%s auction %d bid %d refused (min %d, money %d)", self.s.peer, auction_id,
                     amount, need, self.money())
            return ap.FAILED
        if row["buyout"] and amount >= row["buyout"]:
            return self.buyout(auction_id)
        if not store.set_bid(auction_id, row["bidder_guid"], amount, self.guid, self.name):
            return ap.FAILED
        self.set_money(self.money() - amount)
        refund_bidder(self.s.server, self.s.db, row)
        log.info("%s auction %d bid %d", self.s.peer, auction_id, amount)
        return ap.OK

    def on_buyout(self, payload):
        self.s.send(ap.S_BUYOUT, ap.build_result(self.buyout(ap.parse_id(payload))))

    def buyout(self, auction_id):
        store = Store(self.s.db)
        row = store.get(auction_id)
        if (row is None or row["expires_at"] <= int(time.time()) or not row["buyout"]
                or row["seller_guid"] == self.guid or row["buyout"] > self.money()):
            return ap.FAILED
        if not store.remove(auction_id):
            return ap.FAILED
        self.set_money(self.money() - row["buyout"])
        refund_bidder(self.s.server, self.s.db, row, by=self.guid)
        settle_sale(self.s.server, self.s.db, row, self.guid, row["buyout"], bought_out=True)
        return ap.OK


def handlers(session) -> dict:
    """C2S 0x0800..0x0804 and 0x0806 for WorldSession's dispatch table (only in the world)."""
    house = AuctionHouse(session)

    def guard(fn):
        def run(payload):
            if session.world_ready and session.selected_guid is not None:
                fn(payload)
        return run
    return {ap.C_QUERY: guard(house.on_query), ap.C_ADD: guard(house.on_add),
            ap.C_CANCEL_REQ: guard(house.on_cancel), ap.C_BID: guard(house.on_bid),
            ap.C_BUYOUT: guard(house.on_buyout), ap.C_HELLO: guard(house.on_hello)}
