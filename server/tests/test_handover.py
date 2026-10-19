"""Restart handover (ocserver/handover.py): the old process frees its ports but keeps its players,
so a new process can bind and answer the client's reconnect. Without it the reconnect's state-1
getconsumedinfo hits a closed port and the client crashes in ReturnToLogin@100255dc4 (null
Singleton<LGM> + 0x258) - see the module docstring."""
import asyncio
import json
import socket
import tempfile
import unittest
import urllib.request
from unittest import mock
from pathlib import Path

from ocserver.authserver import AuthServer
from ocserver.config import Config
from ocserver.db import Database
from ocserver.gameserver import WorldServer
from ocserver.handover import Handover, open_log

PING = bytes.fromhex("0a0015000a0040e20100")    # C2S 0x0015 Ping, u32 123456
PONG = bytes.fromhex("0a0016000000" "40e20100")  # S2C 0x0016 Pong echoing it


def refused(port: int) -> bool:
    # Windows retries a refused localhost connect for ~2 s before failing.
    try:
        socket.create_connection(("127.0.0.1", port), timeout=10).close()
        return False
    except ConnectionRefusedError:
        return True


class HandoverTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        tmp = Path(self.tmp.name)
        self.request = tmp / "handover.request"
        self.cfg = Config(bind_host="127.0.0.1", capture_dir=str(tmp / "cap"), auth_port=0,
                          admin_enabled=False, handover_file=str(self.request))
        self.db = Database(":memory:")
        self.db.upsert_account_token("test", "tok", 0)
        self.world = WorldServer(self.cfg, self.db)
        await self.world.start(port=0)
        self.auth = AuthServer(self.cfg, self.db, key_path=str(tmp / "none.pem")).start_background()
        self.world_port, self.auth_port = self.world.port, self.auth.address[1]
        self.reader, self.writer = await asyncio.open_connection("127.0.0.1", self.world_port)
        self.new_world = self.new_auth = None

    async def asyncTearDown(self):
        self.writer.close()
        # Windows can't delete the temp dir while a session still has its capture file open.
        for _ in range(200):
            if not self.world.sessions and not (self.new_world and self.new_world.sessions):
                break
            await asyncio.sleep(0.01)
        for auth in (self.auth, self.new_auth):
            if auth is not None:
                auth.stop()
        if self.new_world is not None:
            self.new_world.server.close()
        self.db.close()
        self.tmp.cleanup()

    async def ping(self) -> bytes:
        self.writer.write(PING)
        return await asyncio.wait_for(self.reader.readexactly(len(PONG)), 2)

    async def hand_over(self, handover: Handover) -> asyncio.Task:
        task = asyncio.create_task(handover.run())
        self.request.write_text("x")
        for _ in range(200):
            if not self.request.exists() and refused(self.auth_port):
                return task
            await asyncio.sleep(0.01)
        self.fail("handover request was not answered")

    def get(self, port: int, query: str) -> tuple[int, bytes]:
        url = f"http://127.0.0.1:{port}/ope/iphone_subscription_player.php?{query}"
        with urllib.request.urlopen(url, timeout=2) as r:
            return r.status, r.read()

    async def test_request_frees_ports_and_keeps_players(self):
        self.assertEqual(await self.ping(), PONG)
        task = await self.hand_over(Handover(str(self.request), self.world, self.auth, poll=0.01))
        self.assertTrue(refused(self.world_port))
        self.assertTrue(refused(self.auth_port))
        # The connected player is still served by the old process...
        self.assertEqual(await self.ping(), PONG)
        self.assertFalse(task.done())

        # ...while a new process binds the very same ports and answers the reconnect's
        # state-1 getconsumedinfo (the request that crashed the client when refused).
        self.cfg.auth_port = self.auth_port
        self.new_world = WorldServer(self.cfg, self.db)
        await self.new_world.start(port=self.world_port)
        self.new_auth = AuthServer(self.cfg, self.db, key_path=self.auth.service.key_path)
        self.new_auth.start_background()
        status, body = await asyncio.to_thread(
            self.get, self.auth_port, "action=getconsumedinfo&ggi=51141&user=test")
        self.assertEqual(status, 200)
        reply = json.loads(body)
        self.assertEqual((reply["status"], reply["action"]), ("0", "getconsumedinfo"))
        r2, w2 = await asyncio.open_connection("127.0.0.1", self.world_port)
        w2.write(PING)
        self.assertEqual(await asyncio.wait_for(r2.readexactly(len(PONG)), 2), PONG)
        w2.close()

        # The old process ends once its last player is gone.
        self.writer.close()
        await asyncio.wait_for(task, 2)

    async def test_old_process_exits_after_grace(self):
        handover = Handover(str(self.request), self.world, self.auth, poll=0.01, grace=0.05)
        task = await self.hand_over(handover)
        await asyncio.wait_for(task, 2)
        self.assertEqual(len(self.world.sessions), 1)  # still connected; the process exit drops it

    async def test_stale_request_is_ignored_at_startup(self):
        self.request.write_text("left over")
        handover = Handover(str(self.request), self.world, self.auth, poll=0.01)
        self.assertFalse(self.request.exists())
        task = asyncio.create_task(handover.run())
        await asyncio.sleep(0.05)
        self.assertFalse(task.done())
        self.assertFalse(refused(self.auth_port))
        self.assertEqual(await self.ping(), PONG)
        task.cancel()


class OpenLogTests(unittest.TestCase):
    def test_appends_and_falls_back_when_locked(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "logs_server.out"
            path.write_text("old\n")
            with open_log(str(path)) as f:
                f.write("new\n")
            self.assertEqual(path.read_text(), "old\nnew\n")
            real_open = open
            def locked(p, *a, **k):
                if Path(p) == path:
                    raise PermissionError(13, "in use")
                return real_open(p, *a, **k)
            with mock.patch("builtins.open", locked), mock.patch("os.getpid", return_value=42):
                f = open_log(str(path))
            f.close()
            self.assertEqual((Path(tmp) / "logs_server.42.out").read_text(),
                             f"{path} is locked by the previous server; logging here instead\n")


if __name__ == "__main__":
    unittest.main()
