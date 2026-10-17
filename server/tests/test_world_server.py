"""End-to-end: emulated client (built from recovered layouts) against the real server."""
import asyncio
import json
import tempfile
import unittest
from pathlib import Path

from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.protocol import messages as msg
from ocserver.protocol.framing import HEADER, HEADER_SIZE, C2SEncoder
from ocserver.protocol.packet import PacketReader, PacketWriter

from test_protocol import sample_logon


async def read_frame(reader: asyncio.StreamReader):
    header = await asyncio.wait_for(reader.readexactly(HEADER_SIZE), 2)
    total, opcode, _ = HEADER.unpack(header)
    return opcode, await reader.readexactly(total - HEADER_SIZE)


class WorldServerTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.cfg = Config(bind_host="127.0.0.1", capture_dir=str(Path(self.tmp.name) / "cap"))
        self.db = Database(":memory:")
        self.server = WorldServer(self.cfg, self.db)
        await self.server.start(port=0)
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.server.port)
        self.enc = C2SEncoder()

    async def asyncTearDown(self):
        self.writer.close()
        await self.writer.wait_closed()
        await self.server.stop()
        self.db.close()
        self.tmp.cleanup()

    def send(self, opcode, payload=b""):
        self.writer.write(self.enc.encode(opcode, payload))

    async def test_ping_pong_echo(self):
        self.send(0x15, PacketWriter().u32(123456).bytes())
        opcode, payload = await read_frame(self.reader)
        self.assertEqual(opcode, 0x16)
        self.assertEqual(PacketReader(payload).u32(), 123456)

    async def test_login_then_empty_character_list(self):
        # Same order as CGameSession::OnConnect -> SendLogon: 0x18 (empty), then 0x04.
        self.send(0x18)
        self.send(0x04, sample_logon("alice").build())
        opcode, payload = await read_frame(self.reader)
        self.assertEqual(opcode, 0x05)
        r = PacketReader(payload)
        self.assertEqual(r.u32(), msg.GERR_OK)
        self.assertEqual(r.u32(), 0)
        self.assertIsNotNone(self.db.get_account("alice"))

        self.send(0x4B)
        opcode, payload = await read_frame(self.reader)
        self.assertEqual(opcode, 0x4C)
        self.assertEqual(PacketReader(payload).u32(), 0)

    async def test_rejects_unknown_account_when_registration_disabled(self):
        self.cfg.auto_register = False
        self.send(0x04, sample_logon("nobody").build())
        opcode, payload = await read_frame(self.reader)
        self.assertEqual(opcode, 0x05)
        self.assertEqual(PacketReader(payload).u32(), msg.GERR_TOKEN_EXPIRED)

    async def test_capture_records_both_directions(self):
        self.send(0x15, PacketWriter().u32(1).bytes())
        await read_frame(self.reader)
        session = next(iter(self.server.sessions))
        lines = [json.loads(l) for l in session.capture.path.read_text().splitlines()]
        self.assertEqual([(l["dir"], l["op"]) for l in lines], [("C2S", "0x0015"), ("S2C", "0x0016")])


if __name__ == "__main__":
    unittest.main()
