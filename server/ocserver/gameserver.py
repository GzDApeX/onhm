"""The world server: the asyncio TCP listener that gives every client connection a WorldSession
(session.py), plus the server-wide state the sessions share (game data, item catalog)."""
import asyncio
import logging
import json
from pathlib import Path

from . import auction
from .config import Config
from .db import Database
from .session import WorldSession

log = logging.getLogger("ocserver.world")


class WorldServer:
    def __init__(self, cfg: Config, db: Database):
        self.cfg = cfg
        self.db = db
        self.server: asyncio.base_events.Server | None = None
        self.sessions: set[WorldSession] = set()
        self.loop = None
        catalog = Path(cfg.admin_catalog_dir) / 'items.json'
        gameplay = Path(cfg.gameplay_data_path)
        self.gameplay_data = json.loads(gameplay.read_text()) if cfg.gameplay_enabled and gameplay.exists() else None
        self.item_catalog = ({r['id']: r for r in json.loads(catalog.read_text())}
                             if catalog.exists() else {})

    async def start(self, port: int | None = None):
        self.loop = asyncio.get_running_loop()
        self.server = await asyncio.start_server(
            self._handle, self.cfg.bind_host, self.cfg.game_port if port is None else port)
        for sock in self.server.sockets:
            log.info("world server listening on %s:%d", *sock.getsockname()[:2])
        auction.start(self)     # expire due auctions now, then on a timer
        return self.server

    @property
    def port(self) -> int:
        return self.server.sockets[0].getsockname()[1]

    async def _handle(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter):
        host, port = writer.get_extra_info("peername")[:2]
        peer = f"{host}:{port}"
        session = WorldSession(self, writer, peer)
        self.sessions.add(session)
        log.info("%s connected (capture: %s)", peer, session.capture.path)
        try:
            while data := await reader.read(65536):
                session.feed(data)
                await writer.drain()
        except (ConnectionError, TimeoutError, OSError, ValueError) as exc:
            # a client that drops (reset, broken pipe, Windows' WinError 64/121 semaphore timeout)
            log.warning("%s connection error: %s", peer, exc)
        finally:
            self.sessions.discard(session)
            session.close()
            writer.close()
            log.info("%s disconnected", peer)

    async def stop(self):
        timer = getattr(self, 'auction_timer', None)
        if timer:
            timer.cancel()
        if self.server:
            self.server.close()
            await self.server.wait_closed()
