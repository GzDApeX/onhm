"""Auction house: exact bytes of 0x0800..0x0811 and two clients listing, bidding, buying out."""
import time
import unittest

from ocserver import auction
from ocserver.protocol import auction as ap, chat, mail as mp
from ocserver.protocol.item import build_item_object_create
from ocserver.protocol.packet import PacketReader

import test_social

LOW = 0xFFFFFFFF


class EncodingTests(unittest.TestCase):
    def test_browse_query_bytes(self):
        # CPageBid::QueryData: level 0..30, category 1, subcategory 2, quality 3, page 2, key 4.
        body = ap.build_query([(2, 0), (3, 30), (11, 1), (12, 2), (4, 3)], sort=4, offset=25)
        self.assertEqual(len(body), 0x3D)
        self.assertEqual(body.hex(),
                         "02000000" "00000000" "03000000" "1e000000" "0b000000" "01000000"
                         "0c000000" "02000000" "04000000" "03000000" "00000000" "00000000"
                         "04000000" "19000000" "19000000" "01")
        q = ap.parse_query(body)
        self.assertEqual(q.conds, [(2, 0), (3, 30), (11, 1), (12, 2), (4, 3)])
        self.assertEqual((q.sort, q.offset, q.count, q.ascending), (4, 25, 25, True))
        self.assertEqual(q.get(ap.C_MAX_LEVEL), 30)

    def test_list_queries_and_single(self):
        # CPageAuctionList::QueryData(0): code 7 + hero low; SendGetAuctionOfID: code 10 + id.
        self.assertEqual(ap.parse_query(ap.build_query([(7, 5)], ascending=False)).conds, [(7, 5)])
        single = bytes.fromhex("0a000000" "2a000000" + "00000000" * 13 + "01")
        q = ap.parse_query(single)
        self.assertEqual((q.conds, q.count, q.ascending), ([(10, 42)], 0, True))

    def test_add_bid_and_ids(self):
        body = ap.build_add((4 << 32) | 9, 2, 10500, 20000, 86400, 3, 1)
        self.assertEqual(body.hex(), "0900000004000000" "02000000" "04290000" "204e0000"
                                     "80510100" "03000000" "01000000")
        self.assertEqual(ap.parse_add(body), ap.AddRequest((4 << 32) | 9, 2, 10500, 20000, 86400, 3, 1))
        self.assertEqual(ap.parse_bid(bytes.fromhex("07000000" "64000000")), (7, 100))
        self.assertEqual(ap.parse_id(bytes.fromhex("07000000")), 7)

    def test_results_and_notice(self):
        self.assertEqual(ap.build_result(ap.OK).hex(), "01000000")
        self.assertEqual(ap.build_result(ap.ALREADY_BID).hex(), "ffffffff")
        self.assertEqual(ap.build_system_msg(ap.NOTE_SOLD, 3370, 0, 4).hex(),
                         "fa010000" "2a0d0000" "00000000" "04000000")

    def test_min_bid_matches_client(self):
        self.assertEqual(ap.min_bid(500, False, 0), 500)           # no bid: the start price
        self.assertEqual(ap.min_bid(500, True, 0), 600)            # +100 beats +10%
        self.assertEqual(ap.min_bid(5000, True, 0), 5500)
        self.assertEqual(ap.min_bid(5000, True, 5200), 5200)       # capped at the buyout
        self.assertEqual(ap.min_bid(0xFFFFFFFF, True, 0), (0xFFFFFFFF * 0x8CCCCCCCD) >> 35)

    def test_row_bytes(self):
        guid = (4 << 32) | 7
        item = build_item_object_create(guid, 5192, 4, 21)[8:]
        row = ap.Row(id=3, entry=5192, count=4, seller_guid=0x20A00000005, start=100, price=150,
                     buyout=1000, duration=86400, seconds_left=3600, bidder_guid=0x20A00000006,
                     seller="Ann", bidder="Bob", item_guid=guid, item_body=item)
        body = ap.build_list(1, [row])
        self.assertEqual(body[:8 + 13 * 4].hex(),
                         "01000000" "01000000"                         # total, rows
                         "03000000" "48140000" "04000000" "05000000"   # id, entry, count, seller
                         "64000000" "96000000" "e8030000" "80510100"   # start, price, buyout, dur
                         "00000000" "100e0000" "06000000"              # [8], seconds left, bidder
                         "00000000" "00000000")                        # [11], [12]
        self.assertEqual(body[60:].hex(), "0300" "416e6e" "0300" "426f62" "00000000"
                         "0700000004000000" + item.hex())
        total, rows = ap.parse_list(body)
        self.assertEqual((total, rows[0].id, rows[0].price, rows[0].seller, rows[0].item_body),
                         (1, 3, 150, "Ann", item))


class AuctionClients(unittest.IsolatedAsyncioTestCase):
    asyncSetUp = test_social.TwoClients.asyncSetUp          # Ann and Bob in the world, in-memory db
    asyncTearDown = test_social.TwoClients.asyncTearDown

    async def money(self, client, value):
        client.chat(chat.SPEAK, f".money {value}")
        await client.until(0x009E)

    async def letters(self, guid):
        return [(m["subject"], m["money"], m["items"]) for m in self.db.list_mail(guid & LOW)]

    async def browse(self, client, conds=()):
        client.send(ap.C_QUERY, ap.build_query(conds))
        return ap.parse_list(await client.until(ap.S_LIST))

    async def list_stack(self, start=100, buyout=1000, count=4):
        stack = self.db.add_item(self.a.guid & LOW, 5192, 10)
        self.a.send(ap.C_ADD, ap.build_add(stack["guid"], count, start, buyout, 86400, 7, 2))
        self.assertEqual(await self.a.until(ap.S_ADD), ap.build_result(ap.OK))
        return stack

    async def test_list_browse_bid_buyout(self):
        a_low, b_low = self.a.guid & LOW, self.b.guid & LOW
        stack = await self.list_stack()
        self.assertEqual([r["count"] for r in self.db.list_items(a_low)], [6])
        total, rows = await self.browse(self.b)
        self.assertEqual(total, 1)
        r = rows[0]
        self.assertEqual((r.entry, r.count, r.start, r.price, r.buyout, r.seller, r.bidder_guid,
                          r.item_guid), (5192, 4, 100, 100, 1000, "Ann", 0, stack["guid"]))
        self.assertTrue(86000 < r.seconds_left <= 86400)
        # Filters: category 7 matches, 8 does not; "Auction list" by seller finds it.
        self.assertEqual((await self.browse(self.b, [(11, 7), (12, 2)]))[0], 1)
        self.assertEqual((await self.browse(self.b, [(11, 8)]))[0], 0)
        self.assertEqual((await self.browse(self.a, [(7, a_low)]))[0], 1)
        # Bob bids the start price.
        await self.money(self.b, 2000)
        self.b.send(ap.C_BID, ap.build_bid(r.id, 100))
        self.assertEqual(await self.b.until(ap.S_BID), ap.build_result(ap.OK))
        self.assertEqual(self.db.get_character(b_low)["money"], 1900)
        self.assertEqual((await self.browse(self.b, [(8, b_low)]))[1][0].price, 100)
        # Again: already the bidder. Ann cannot cancel once there is a bid.
        self.b.send(ap.C_BID, ap.build_bid(r.id, 200))
        self.assertEqual(await self.b.until(ap.S_BID), ap.build_result(ap.ALREADY_BID))
        self.a.send(ap.C_CANCEL_REQ, ap.build_id(r.id))
        self.assertEqual(await self.a.until(ap.S_CANCEL), ap.build_result(ap.FAILED))
        # Bob buys it out: his bid comes back by mail, the item by mail; Ann gets 95%.
        self.b.send(ap.C_BUYOUT, ap.build_id(r.id))
        self.assertEqual(await self.b.until(ap.S_BUYOUT), ap.build_result(ap.OK))
        self.assertEqual(self.db.get_character(b_low)["money"], 900)
        notice = await self.a.until(ap.S_SYSTEM_MSG)
        self.assertEqual(PacketReader(notice).u32(), ap.NOTE_SOLD)
        self.assertEqual(sorted(await self.letters(b_low)),
                         [("BID LOST!", 100, "[]"), ("PURCHASE SUCCESSFUL!", 0, "[[5192, 4]]")])
        self.assertEqual(await self.letters(a_low), [("AUCTION SOLD!", 950, "[]")])
        self.assertEqual(self.db.list_mail(a_low)[0]["returned"], 1)     # no Return button
        self.assertEqual((await self.browse(self.b))[0], 0)

    async def test_refusals_and_cancel(self):
        a_low = self.a.guid & LOW
        stack = self.db.add_item(a_low, 5192, 3)
        for buyout, duration in ((100, 86400), (0, 1000)):          # buyout <= start, bad time
            self.a.send(ap.C_ADD, ap.build_add(stack["guid"], 1, 100, buyout, duration))
            self.assertEqual(await self.a.until(ap.S_ADD), ap.build_result(ap.FAILED))
        self.a.send(ap.C_ADD, ap.build_add((4 << 32) | 999999, 1, 100, 0, 43200))
        self.assertEqual(await self.a.until(ap.S_ADD), ap.build_result(ap.FAILED))
        self.a.send(ap.C_ADD, ap.build_add(stack["guid"], 0, 100, 0, 43200))   # 0 = whole stack
        self.assertEqual(await self.a.until(ap.S_ADD), ap.build_result(ap.OK))
        self.assertEqual(self.db.list_items(a_low), [])
        _, rows = await self.browse(self.a)
        # Own auction: no bid or buyout; Bob without money: refused.
        self.a.send(ap.C_BID, ap.build_bid(rows[0].id, 100))
        self.assertEqual(await self.a.until(ap.S_BID), ap.build_result(ap.FAILED))
        self.b.send(ap.C_BID, ap.build_bid(rows[0].id, 100))
        self.assertEqual(await self.b.until(ap.S_BID), ap.build_result(ap.FAILED))
        self.b.send(ap.C_BUYOUT, ap.build_id(rows[0].id))       # no buyout price
        self.assertEqual(await self.b.until(ap.S_BUYOUT), ap.build_result(ap.FAILED))
        self.a.send(ap.C_CANCEL_REQ, ap.build_id(rows[0].id))
        self.assertEqual(await self.a.until(ap.S_CANCEL), ap.build_result(ap.OK))
        self.assertEqual(await self.letters(a_low), [("AUCTION CANCELED!", 0, "[[5192, 3]]")])

    async def test_outbid_and_expiry(self):
        a_low, b_low = self.a.guid & LOW, self.b.guid & LOW
        await self.list_stack(start=5000, buyout=0, count=1)
        _, rows = await self.browse(self.b)
        aid = rows[0].id
        await self.money(self.b, 20000)
        self.b.send(ap.C_BID, ap.build_bid(aid, 5000))
        self.assertEqual(await self.b.until(ap.S_BID), ap.build_result(ap.OK))
        store = auction.Store(self.db)
        row = store.get(aid)
        self.assertEqual((row["bid"], row["bidder_guid"]), (5000, b_low))
        # Ann (the seller) cannot raise; a raise below 5500 would be refused anyway.
        self.a.send(ap.C_BID, ap.build_bid(aid, 5500))
        self.assertEqual(await self.a.until(ap.S_BID), ap.build_result(ap.FAILED))
        # Expiry with a bidder: Bob wins it, Ann is paid 95%.
        self.assertEqual(auction.expire(self.server, self.db, now=int(time.time()) + 90000), 1)
        self.assertEqual(await self.letters(b_low), [("BID WON!", 0, "[[5192, 1]]")])
        self.assertEqual(await self.letters(a_low), [("AUCTION SOLD!", 4750, "[]")])
        # Expiry without a bidder returns the item.
        await self.list_stack(count=2)
        self.assertEqual(auction.expire(self.server, self.db, now=int(time.time()) + 90000), 1)
        self.assertEqual((await self.letters(a_low))[0], ("AUCTION TIMEOUT!", 0, "[[5192, 2]]"))
        self.assertEqual(store.all(), [])

    async def test_outbid_refunds_previous_bidder(self):
        b_low = self.b.guid & LOW
        await self.list_stack(start=1000, buyout=0, count=1)
        _, rows = await self.browse(self.b)
        aid = rows[0].id
        await self.money(self.b, 1000)
        self.b.send(ap.C_BID, ap.build_bid(aid, 1000))
        self.assertEqual(await self.b.until(ap.S_BID), ap.build_result(ap.OK))
        cid = test_social.Client(self.server.port, "cc")
        await cid.login("Cid")
        try:
            await self.money(cid, 5000)
            cid.send(ap.C_BID, ap.build_bid(aid, 1099))                  # below 1100: refused
            self.assertEqual(await cid.until(ap.S_BID), ap.build_result(ap.FAILED))
            cid.send(ap.C_BID, ap.build_bid(aid, 1100))
            self.assertEqual(await cid.until(ap.S_BID), ap.build_result(ap.OK))
            note = await self.b.until(ap.S_SYSTEM_MSG)
            self.assertEqual(PacketReader(note).u32(), ap.NOTE_OUTBID)
            self.assertEqual(await self.letters(b_low), [("BID LOST!", 1000, "[]")])
            self.assertEqual(self.db.get_character(cid.guid & LOW)["money"], 3900)
            row = auction.Store(self.db).get(aid)
            self.assertEqual((row["bid"], row["bidder_name"]), (1100, "Cid"))
        finally:
            await cid.close()


class HelloTests(unittest.TestCase):
    def test_hello_needs_an_auctioneer_in_range(self):
        sent = []

        class Npcs:
            visible = {1: dict(flags=auction.FLAG_AUCTIONEER), 2: dict(flags=4)}

            def __init__(self, ok):
                self.ok = ok

            def near(self, guid):
                return self.visible[guid] if guid in self.ok else None

        class Session:
            peer = "test"
            gameplay = type("G", (), {})()
            send = staticmethod(lambda op, body=b"": sent.append((op, body)))

        s = Session()
        house = auction.AuctionHouse(s)
        s.gameplay.npcs = Npcs({2})
        house.on_hello()
        self.assertEqual(sent, [])
        s.gameplay.npcs = Npcs({1, 2})
        house.on_hello()
        self.assertEqual(sent, [(ap.S_OPEN, b"")])

    def test_sort_keys_match_the_headers(self):
        self.assertEqual(auction.SORT_KEYS, {4: "quality", 2: "level", 1: "time", 7: "seller",
                                             5: "price"})

    def test_schema_version(self):
        from ocserver.db import Database, SCHEMA
        db = Database(":memory:")
        self.assertEqual(db.conn.execute("PRAGMA user_version").fetchone()[0], len(SCHEMA))
        self.assertEqual(len(SCHEMA), 11)
        db.conn.execute("SELECT id, bid, bidder_guid, category FROM auctions").fetchall()
        db.close()

    def test_failed_insert_releases_the_write_lock(self):
        # 2026-10-19 on the PC: a duplicate character name left the old server's implicit
        # transaction open, and the new server's v10 migration hit "database is locked".
        import sqlite3
        import tempfile
        from pathlib import Path
        from ocserver.db import Database
        with tempfile.TemporaryDirectory() as tmp:
            path = str(Path(tmp) / "db.sqlite3")
            old = Database(path)
            account = old.create_account("x")
            old.create_character(account["id"], "Same", 1, 1)
            with self.assertRaises(sqlite3.IntegrityError):
                old.create_character(account["id"], "same", 1, 1)
            with self.assertRaises(sqlite3.IntegrityError):
                old.create_account("x")
            other = sqlite3.connect(path, timeout=0.2)
            other.execute("CREATE TABLE probe (x)")
            other.commit()
            other.close()
            old.close()


if __name__ == "__main__":
    unittest.main()
