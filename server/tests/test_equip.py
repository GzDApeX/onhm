"""Equipping: C2S 0x0319/0x0313 -> S2C 0x0314 swap, 0x0315 appearance, 0x031A result.
Layouts reversed from the client (protocol/item.py docstrings); device case: Lava-Doom Staff."""
import asyncio
import struct
import tempfile
import unittest
from pathlib import Path

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import item as it
from ocserver.protocol.framing import HEADER, HEADER_SIZE, C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_protocol import sample_logon

STAFF = 8367
STAFF_RAW = {"1": 2, "2": 11, "11": 15}       # catalog values for Lava-Doom Staff


async def read_frame(reader):
    header = await asyncio.wait_for(reader.readexactly(HEADER_SIZE), 2)
    total, opcode, _ = HEADER.unpack(header)
    return opcode, await reader.readexactly(total - HEADER_SIZE)


class EquipEncoding(unittest.TestCase):
    def test_parse_device_equip_request(self):
        dev = bytes.fromhex("150000000100000004000000010d000000")   # captured 18:38
        self.assertEqual(it.parse_equip_item(dev), (21, (4 << 32) | 1, 1, 13))
        dev_auto = bytes.fromhex("15000000010000000400000001ffffffff")
        self.assertEqual(it.parse_equip_item(dev_auto)[3], -1)

    def test_staff_goes_to_slot_13(self):
        self.assertEqual(it.equip_slot_for(STAFF_RAW, set()), 13)
        self.assertTrue(it.can_equip(STAFF_RAW))
        self.assertFalse(it.can_equip({"1": 9}))           # book

    def test_equip_block_weapon_fields(self):
        block = it.equip_block({13: (STAFF, STAFF_RAW)})
        offs = it.EQUIP_BLOCK_OFFSETS
        self.assertEqual(block[offs.index(0xB8)], STAFF)
        self.assertEqual(block[offs.index(0x64)], 2)
        self.assertEqual(block[offs.index(0x68)], 11)
        self.assertEqual(len(block), 23)

    def test_full_armour_block_uses_client_body_part_order(self):
        # [C] ReloadPlayerModel @0x1001313e0 -> GenerateApperance @0x100090a78.
        # Its ChangeEqInBody calls identify the inventory types; see dec_armour_parts.c.
        entries = {0: 101, 2: 102, 4: 104, 5: 105, 6: 106, 7: 107}
        block = it.equip_block({slot: (entry, {}) for slot, entry in entries.items()})
        expected = {0x98: 101, 0x9c: 102, 0xa4: 104, 0xa8: 105, 0xac: 106, 0xb0: 107}
        self.assertEqual(block, [expected.get(offset, 0) for offset in it.EQUIP_BLOCK_OFFSETS])
        # Shoulder slot 2 belongs at 0x9c, NOT 0xa0 (slot*4 would be wrong).
        self.assertEqual(block[it.EQUIP_BLOCK_OFFSETS.index(0xa0)], 0)

    def test_armour_and_weapon_coexist_without_changing_packet_shape(self):
        block = it.equip_block({0: (101, {}), 4: (104, {}), 13: (STAFF, STAFF_RAW)})
        self.assertEqual(block[it.EQUIP_BLOCK_OFFSETS.index(0xb8)], STAFF)
        self.assertEqual(block[it.EQUIP_BLOCK_OFFSETS.index(0xa4)], 104)
        self.assertEqual(block[it.EQUIP_BLOCK_OFFSETS.index(0x98)], 101)
        payload = it.build_equip_appearance(0x20a00000001, block)
        self.assertEqual(len(payload), 8 + 23 * 4 + 72 * 4)
        self.assertEqual(struct.unpack_from('<23I', payload, 8), tuple(block))
        self.assertEqual(payload[-72 * 4:], bytes(72 * 4))

    def test_swap_and_respon_layout(self):
        self.assertEqual(it.build_item_swap_slot(7, 21, 0, 13), struct.pack('<QIQI', 7, 21, 0, 13))
        r = it.build_equip_respon()
        self.assertEqual(struct.unpack_from('<I', r)[0], 0x6000)
        self.assertEqual(len(r), 4 + 4 * 72)


class EquipEndToEnd(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.cfg = Config(bind_host="127.0.0.1", capture_dir=str(Path(self.tmp.name) / "cap"))
        self.db = Database(":memory:")
        self.server = WorldServer(self.cfg, self.db)
        self.server.item_catalog = {STAFF: {"id": STAFF, "raw": STAFF_RAW}}
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.server.port)
        self.enc = C2SEncoder()
        self.send(0x04, sample_logon("eq").build())
        await read_frame(self.reader)
        req = PacketWriter().str16("Mage").u8(2).u8(0).u16(0).u8(1).u8(2).u8(3).u8(4).u8(5).bytes()
        self.send(0x47, req)
        await read_frame(self.reader)
        _, body = await read_frame(self.reader)
        r = PacketReader(body); r.u32(); self.guid = r.u64()
        self.item = self.db.add_item(self.guid & 0xFFFFFFFF, STAFF)
        self.send(0x43, PacketWriter().u64(self.guid).bytes())
        await read_frame(self.reader); await read_frame(self.reader)
        self.send(0x4E)
        while (await read_frame(self.reader))[0] != 0x56:
            pass

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    async def test_auto_equip_staff(self):
        self.send(0x319, struct.pack('<iQBi', self.item["slot"], self.item["guid"], 1, -1))
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x314)
        self.assertEqual(struct.unpack('<QIQI', body), (self.item["guid"], 21, 0, 13))
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x315)
        block = struct.unpack_from('<23I', body, 8)
        self.assertEqual(block[it.EQUIP_BLOCK_OFFSETS.index(0xB8)], STAFF)
        op, body = await read_frame(self.reader)
        self.assertEqual((op, struct.unpack_from('<I', body)[0]), (0x31A, 0x6000))
        self.assertEqual(self.db.list_items(self.guid & 0xFFFFFFFF)[0]["slot"], 13)

    async def test_armour_equip_updates_appearance_and_saved_gear(self):
        raw = {'1': 4, '2': 1, '11': 1}
        self.server.item_catalog[101] = {'id': 101, 'raw': raw}
        helmet = self.db.add_item(self.guid & 0xffffffff, 101)
        self.send(0x319, struct.pack('<iQBi', helmet['slot'], helmet['guid'], 1, -1))
        self.assertEqual((await read_frame(self.reader))[0], 0x314)
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x315)
        self.assertEqual(struct.unpack_from('<I', body, 8)[0], 101)  # update byte 0x98
        self.assertEqual((await read_frame(self.reader))[0], 0x31a)
        saved = next(r for r in self.db.list_items(self.guid & 0xffffffff) if r['guid'] == helmet['guid'])
        self.assertEqual(saved['slot'], 0)
        # Login uses this same DB-derived block, so the mapping survives reconnects.
        session = next(iter(self.server.sessions))
        self.assertEqual(session._equip_block()[0], 101)

    async def test_unequip_back_to_bag(self):
        self.send(0x319, struct.pack('<iQBi', 21, self.item["guid"], 1, 13))
        for _ in range(3):
            await read_frame(self.reader)
        self.send(0x319, struct.pack('<iQBi', 13, self.item["guid"], 1, -1))
        op, body = await read_frame(self.reader)
        self.assertEqual(op, 0x314)
        self.assertEqual(struct.unpack('<QIQI', body)[3], 21)


if __name__ == "__main__":
    unittest.main()
