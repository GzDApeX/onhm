"""Restart handover: let a new server process take the ports while players stay connected.

Why: when the world TCP connection drops with a hero in the world, the client reconnects at once
(CGameSession::OnDisconnect@100036b2c keeps its ReconnectMgr) and re-runs the web login, which
sends ?action=getconsumedinfo in state 1 (WebSession::InitGetConsumedInfo(..., 1) from
CGameSession::InitSession@1000356e4 and CGameSession::HandleGLLogin@10003cd20). If that HTTP
request fails (the port is closed while the new server boots, ~5 s on the PC),
WebSession::HandleConsumedInfo@100073ac8 gets a non-zero WebSession::GetErrorCode@10007c8cc
(40000 + event error) and, for state 1 only, calls ReturnToLogin(void*)@100255dc4, which reads
Singleton<LGM>::s_instance->+0x258 with no null check (0x100255ddc `ldr x0,[x8,#0x258]`). LGM only
exists on the login screens, so in the world it is null and the client dies with
EXC_BAD_ACCESS at 0x258 (crash 2026-10-19 09:36:23, the moment the PC deploy restarted us). [C]
A successful state-1 reply goes to CGameSession::HandleConsumedInfo@100040828 ->
ReCreateLobbySession/SendGetLobbyInfo and never touches LGM, so the cure is to keep the HTTP port
answering whenever a client can notice the restart.

How: windows/oac.ps1 creates `cfg.handover_file` before starting the new process. The running
server sees it, deletes it, closes its listening sockets (world, auth, admin) and keeps serving
the players already connected. The new process can then bind the same ports (Windows allows it
while the old process still holds accepted connections) and boot; once its ports are up oac.ps1
kills the old process, and the clients' reconnect finds a live HTTP server. The old process also
exits by itself when its last player leaves or after `grace` seconds.
"""
import asyncio
import logging
import os
from pathlib import Path

log = logging.getLogger("ocserver.handover")


class Handover:
    def __init__(self, path: str, world, auth=None, poll: float = 0.5, grace: float = 120.0):
        self.path = Path(path)
        self.world = world
        self.auth = auth
        self.poll = poll
        self.grace = grace
        # A request left over from a run that never answered it (an older server, a crash) must
        # not make this new process hand its ports away as soon as it starts.
        self.path.unlink(missing_ok=True)

    async def wait_for_request(self):
        while not self.path.exists():
            await asyncio.sleep(self.poll)
        self.path.unlink(missing_ok=True)

    async def release_ports(self):
        """Close every listening socket; connected sessions keep running."""
        # Server.close() only closes the listeners. wait_closed() would also wait for every
        # connected client (Python 3.12+), so it is not awaited here.
        self.world.server.close()
        if self.auth is not None:
            await asyncio.get_running_loop().run_in_executor(None, self.auth.stop)
        log.info("handover: listening ports closed, %d session(s) kept until this process exits",
                 len(self.world.sessions))

    async def drain(self):
        """Wait until the kept players leave (or the new server's updater kills us)."""
        deadline = asyncio.get_running_loop().time() + self.grace
        while self.world.sessions and asyncio.get_running_loop().time() < deadline:
            await asyncio.sleep(self.poll)
        log.info("handover: exiting with %d session(s) still connected", len(self.world.sessions))

    async def run(self):
        await self.wait_for_request()
        await self.release_ports()
        await self.drain()


def open_log(path: str):
    """The server's log file (`--log-file`), shared with the process it takes over from.

    The updater used to start us as `cmd /c python ... >> logs_server.out`; cmd opens that file
    without write sharing, so during a handover the new process could not open it and never
    started (seen on the PC 2026-10-19). Python's own open() shares reads and writes, so both
    processes can append. The one-time fallback covers an old cmd-started server still holding
    the file."""
    try:
        return open(path, "a", encoding="utf-8", buffering=1)
    except PermissionError:
        alt = Path(path).with_suffix(f".{os.getpid()}.out")
        f = open(alt, "a", encoding="utf-8", buffering=1)
        f.write(f"{path} is locked by the previous server; logging here instead\n")
        return f
