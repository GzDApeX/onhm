"""Mail: exact bytes of the 0x050E/0x050F layouts and a two-client run (online and offline)."""
import unittest

from ocserver.protocol import chat, mail as mp
from ocserver.protocol.packet import PacketReader, PacketWriter

import test_social

LOW = 0xFFFFFFFF


class EncodingTests(unittest.TestCase):
    def test_write_request_round_trip_and_bytes(self):
        c = mp.MailContent(sender_guid=1, name="Bob", subject="S", body="B", attach_count=1,
                           money=7)
        c.item_guids[0], c.item_counts[0] = 9, 2
        body = mp.build_write_request("Bob", c)
        self.assertEqual(body.hex(), (
            "02000000" "0300" "426f62"                       # sub-op 2, recipient
            "00000000" "00000000" "00000000" "01000000"      # [0] id, [1] type, [0x1c], [2] hero
            "0300" "426f62" "0100" "53" "0100" "42"          # name, subject, body
            "01000000" "00000000" "00000000" "07000000"      # [0x16] count, [0x17], [0x18], [0x19] money
            "00000000" "00000000"                            # [0x1a], [0x1b]
            "09000000" + "00000000" * 4 +                    # [0x1d..0x21] item guid lows
            "02000000" + "ffffffff" * 4 +                    # [0x22..0x26] counts
            "00000000" * 10))                                # [0x27..0x30]
        req = mp.parse_request(body)
        self.assertEqual((req.op, req.recipient, req.hero), (mp.WRITE, "Bob", 1))
        self.assertEqual(req.content, c)

    def test_small_requests(self):
        self.assertEqual(mp.build_list_request(5).hex(), "00000000" "00" "05000000")
        self.assertEqual(mp.parse_request(bytes.fromhex("00000000" "01" "05000000")),
                         mp.Request(mp.LIST, 5, flag=1))
        self.assertEqual(mp.parse_request(bytes.fromhex("01000000" "05000000" "03000000")),
                         mp.Request(mp.READ, 5, 3))
        body = mp.build_take_item_request(5, 3, 0, 5192, 4)
        self.assertEqual(body.hex(), "05000000" "05000000" "03000000" "00000000"
                                     "48140000" "04000000")
        self.assertEqual(mp.parse_request(body), mp.Request(mp.TAKE_ITEM, 5, 3, entry=5192, count=4))

    def test_list_read_and_results(self):
        self.assertEqual(mp.build_list([mp.Entry(3, 0, "Ann", "Hi", 1)]).hex(),
                         "00000000" "01000000" "03000000" "00000000" "0300" "416e6e"
                         "0200" "4869" "01000000" "00000000")
        self.assertEqual(mp.build_read(None).hex(), "01000000" "00100000")
        c = mp.MailContent(id=3, sender_guid=1, name="Ann", attach_count=1, seconds_left=60)
        body = mp.build_read(c, [(5192, 4)])
        self.assertEqual(body[:8].hex(), "01000000" "00000000")
        self.assertEqual(body[-12:].hex(), "00000000" "48140000" "04000000")   # kind 0, entry, count
        self.assertEqual(mp.parse_read(body), (c, [(5192, 4)]))
        self.assertEqual(mp.build_result(mp.TAKE_ITEM, 0, 0, 5192, 3).hex(),
                         "05000000" "00000000" "00000000" "48140000" "03000000")
        self.assertEqual(mp.build_result(mp.WRITE, mp.ERR_NO_CHARACTER).hex(), "02000000" "03500000")


def letter(subject, money=0, items=()):
    c = mp.MailContent(subject=subject, body="body text", money=money, attach_count=len(items))
    for i, (guid, count) in enumerate(items):
        c.item_guids[i], c.item_counts[i] = guid & LOW, count
    return c


class MailClients(unittest.IsolatedAsyncioTestCase):
    asyncSetUp = test_social.TwoClients.asyncSetUp          # Ann and Bob in the world, in-memory db
    asyncTearDown = test_social.TwoClients.asyncTearDown

    async def result(self, client, op):
        while True:
            body = await client.until(0x050F)
            if PacketReader(body).u32() == op:
                return body

    async def test_send_read_take_money_and_items(self):
        a_low, b_low = self.a.guid & LOW, self.b.guid & LOW
        self.a.chat(chat.SPEAK, ".money 500")
        await self.a.until(0x009E)
        stack = self.db.add_item(a_low, 5192, 10)
        self.a.send(0x050E, mp.build_write_request("Bob", letter("Ore", 120, [(stack["guid"], 4)])))
        self.assertEqual(await self.result(self.a, mp.WRITE), mp.build_result(mp.WRITE, 0))
        self.assertEqual([r["count"] for r in self.db.list_items(a_low)], [6])
        self.assertEqual(self.db.get_character(a_low)["money"], 380)
        # Bob is online: the new-mail notice arrives, then his list shows the letter.
        op, entries = mp.parse_list(await self.result(self.b, mp.NEW_MAIL))
        self.assertEqual([(e.type, e.sender, e.subject, e.read) for e in entries],
                         [(0, "Ann", "Ore", 0)])
        mail_id = entries[0].id
        self.b.send(0x050E, mp.build_simple_request(mp.READ, b_low, mail_id))
        content, items = mp.parse_read(await self.result(self.b, mp.READ))
        self.assertEqual((content.id, content.name, content.subject, content.body, content.money,
                          content.attach_count, content.returnable, items),
                         (mail_id, "Ann", "Ore", "body text", 120, 1, 1, [(5192, 4)]))
        self.assertGreater(content.seconds_left, 29 * 86400)
        # Take the money, then the item (the client's take-all request).
        self.b.send(0x050E, mp.build_simple_request(mp.TAKE_MONEY, b_low, mail_id))
        self.assertEqual(await self.result(self.b, mp.TAKE_MONEY),
                         mp.build_result(mp.TAKE_MONEY, 0, mail_id))
        self.assertEqual(self.db.get_character(b_low)["money"], 120)
        self.b.send(0x050E, mp.build_take_item_request(b_low, mail_id, 0, 5192, 4))
        r = PacketReader(await self.b.until(0x0094))
        self.assertEqual(r.u64() >> 32, 4)
        self.assertEqual(await self.result(self.b, mp.TAKE_ITEM),
                         mp.build_result(mp.TAKE_ITEM, 0, 0, 5192, mail_id))
        self.assertEqual([(r["entry_id"], r["count"]) for r in self.db.list_items(b_low)], [(5192, 4)])
        row = self.db.get_mail(b_low, mail_id)
        self.assertEqual((row["money"], row["items"], row["is_read"]), (0, "[]", 1))
        # Delete.
        self.b.send(0x050E, mp.build_simple_request(mp.DELETE, b_low, mail_id))
        self.assertEqual(await self.result(self.b, mp.DELETE), mp.build_result(mp.DELETE, 0))
        self.assertEqual(self.db.list_mail(b_low), [])

    async def test_offline_recipient_and_return(self):
        a_low, b_low = self.a.guid & LOW, self.b.guid & LOW
        await self.b.close()
        self.a.send(0x050E, mp.build_write_request("bob", letter("While away")))
        self.assertEqual(await self.result(self.a, mp.WRITE), mp.build_result(mp.WRITE, 0))
        # Bob comes back and opens the mailbox.
        await self.b.login("Bob")
        self.b.send(0x050E, mp.build_list_request(b_low))
        _, entries = mp.parse_list(await self.result(self.b, mp.LIST))
        self.assertEqual([(e.sender, e.subject) for e in entries], [("Ann", "While away")])
        # Return it: Ann (online) gets it back, marked returned, from Bob.
        self.b.send(0x050E, mp.build_simple_request(mp.RETURN, b_low, entries[0].id))
        _, back = mp.parse_list(await self.result(self.a, mp.NEW_MAIL))
        self.assertEqual([(e.sender, e.subject) for e in back], [("Bob", "While away")])
        self.assertEqual(self.db.get_mail(a_low, back[0].id)["returned"], 1)

    async def test_errors(self):
        self.a.send(0x050E, mp.build_write_request("Nobody", letter("x")))
        self.assertEqual(await self.result(self.a, mp.WRITE),
                         mp.build_result(mp.WRITE, mp.ERR_NO_CHARACTER))
        self.a.send(0x050E, mp.build_write_request("Bob", letter("x", money=1)))
        self.assertEqual(await self.result(self.a, mp.WRITE), mp.build_result(mp.WRITE, mp.ERR_NO_MONEY))
        self.a.send(0x050E, mp.build_write_request("Bob", letter("x", items=[(12345, 1)])))
        self.assertEqual(await self.result(self.a, mp.WRITE), mp.build_result(mp.WRITE, mp.ERR_NOT_SENT))
        self.a.send(0x050E, mp.build_simple_request(mp.READ, self.a.guid & LOW, 999))
        self.assertEqual(await self.result(self.a, mp.READ), mp.build_read(None))


if __name__ == "__main__":
    unittest.main()
