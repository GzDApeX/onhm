# Server architecture

## Language choice
Python 3 (stdlib only: `asyncio`, `sqlite3`, `unittest`). Reasons: no .NET SDK on this Mac, Python is
already installed, and the bottleneck right now is iterating on unknown packet layouts, not throughput.
A single local player needs nothing faster. The protocol layer is isolated, so a later port to C#
stays possible.

## Layout
```
server/ocserver/
  protocol/packet.py     PacketReader/PacketWriter (INetPacket-compatible primitives)
  protocol/framing.py    6-byte header codec, incremental FrameDecoder, client-side encoder for tests
  protocol/opcodes.py    GENERATED from re/data/*.tsv by re/tools/gen_opcodes.py
  protocol/messages.py   per-message parse/build, each tagged confirmed/inferred with addresses
  session.py             WorldSession: dispatch by opcode, JSONL capture of every frame
  gameserver.py          asyncio TCP listener (default 127.0.0.1:7011)
  db.py                  SQLite with PRAGMA user_version migrations
  config.py              JSON config -> dataclass
server/tests/            unit + end-to-end tests (emulated client built from recovered layouts)
re/tools/                r2 helpers and table extractors; re/data/ holds their output
```

## Components (status)
| Component | Status |
|---|---|
| Network/framing | Done (tested) |
| World login (Logon/LoginResp, heartbeat) | Done against emulated client; **not tested with the real client** |
| Character list | Empty list only |
| Auth (HTTPS `/auth/login`, signed policy) | Not started; blocked on the client-redirect decision (ISSUES.md #1) |
| Character create/select, world entry | Not started |
| Movement, NPCs, combat, inventory, quests | Not started |
| Admin/config | JSON config + `--create-account` |

## Design rules
- Unknown packets are logged and captured, never guessed at in replies.
- Every handler cites the client function it was derived from.
- Bind to localhost by default; LAN only with `--host 0.0.0.0` (logs a warning).
- `auto_register` / `accept_any_token` are local single-player conveniences; turn them off before
  exposing the port.
