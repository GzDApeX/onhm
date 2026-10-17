# Codex: the server now runs on the Windows laptop (read before anything else)

As of 2026-10-17 20:00 the ONHM local server moved from the Mac to this Windows laptop.
This file **overrides** any instruction in `CODEX_HANDOFF.md` or the specs that says the server
IP is `192.168.0.215` or that the server runs on the Mac.

## The new setup
| What | Value |
|---|---|
| Server host | Windows laptop **DESKTOP-QATP1EB** (also the user's NAS) |
| Server IP | **`192.168.0.26`** (Wi-Fi, MAC `5C:B4:7E:37:C9:1D`, Virgin Media Hub 5 router `192.168.0.1`) |
| Ports | TCP **7011** (world), **8080** (auth + web API + admin) |
| Phone (client) | iPhone at `192.168.0.153`, app `testing-192.168.0.26.ipa` (installed with Sideloadly) |
| Old Mac server | `192.168.0.215`, **stopped**. Its code/data copy is now stale; don't use it as a reference for live state |
| Project root here | this folder (`onhm-server-bundle/`): `server/`, `docs/`, `reference/`, `*.bat` |

`server/config.json` already has `"advertise_host": "192.168.0.26"` and
`"auth_bind_host": "192.168.0.26"`. **Keep them exactly that.** The app has 13 strings with
`192.168.0.26` baked in (auth URL, web-API URL ×5, world host ×4 across the client's 4
endpoint-whitelist rows). If this PC's IP changes, login and world connect stop working.

## Run / restart / logs (Windows)
- Start: `start_server.bat` (or the scheduled task: `schtasks /Run /TN "ONHM Server"`)
- Stop: `stop_server.bat`
- After any code change: stop, then start.
- Server log: `logs_server.out` (next to the .bat files). Per-connection packet captures:
  `server\logs\captures\*.jsonl` (every frame, both directions, hex). These are your oracle for
  what the device actually sent.
- Tests (run each file separately; one binds the LAN IP):
  `cd server` then `for %f in (tests\test_*.py) do python -m unittest discover -s tests -p %~nxf`
  (or just run `check_setup.bat`).
- Admin item spawner: `http://127.0.0.1:8080/admin/items` (loopback only, by design).
- OpenSSL: found automatically (PATH, Git for Windows, or `C:\Program Files\OpenSSL-Win64`), or
  via env var `ONHM_OPENSSL`. The startup policy is signed with `server\local_keys\policy_ec_private.pem`.
  **Never regenerate that key**: the app trusts only its public half.
- Clock: the signed policy is valid ±60 s around now, so Windows time sync must stay on.

## Data
- `server\data\ocserver.sqlite3`: accounts, characters (SoReZ, level 70), items (inventory +
  equipped slots 0..19). Snapshot taken from the Mac at the move. Back it up (copy while the
  server is stopped) before schema migrations.
- `server\data\catalog\`: extracted item catalog (`items.json`) + icons for the admin page.
  The raw game assets (`tables.bin`, `icons.bin`, the IPA) are **not** on this PC. Tests that need
  them are skipped, which is expected.

## What you can and cannot do here
- **Can:** all server work: Python code in `server\ocserver\`, tests, admin pages, DB.
- **Cannot here (Mac-only, ask the user):**
  - decompiling new client functions (the Ghidra project and the binary are on the Mac). Use
    `reference\re_data\dec_*.c`, `reference\re_data\symbols_text.txt` and the opcode tables
    first. If you need a function that isn't decompiled, name its address and ask the user
    to run it on the Mac.
  - rebuilding the iOS app (for example for a new server IP):
    `python3 -I re/tools/rebuild_for_ip.py <ip>` then
    `python3 -I scripts/repackage_utf8.py ~/Downloads/testing-<ip>.ipa` on the Mac, then
    Sideloadly. It retargets the known-working build; never rebuild from the original binary plus
    `patch_spec.json` alone, because that misses extra endpoint rows and the resource patch.
- **Never:** contact `*.worldofchaos.is` or any third-party server; invent packet layouts (cite the
  client address, tag [C]/[I]/[U], send unknowns as 0, send loop counts explicitly).

## Where the work stands
Read `docs/CODEX_HANDOFF.md` for the protocol tables and open tasks. IP lines there are
superseded by this file. Current priorities:
1. **Armour not rendering on the model.** Equip/persist works; the display fields for slots 0..7
   are the open question (hypothesis: slot k → update-field byte `0x98 + 4k`, in
   `item.equip_block()`). Details in the handoff.
2. **Character editor** (`docs/CODEX_CHARACTER_EDITOR_SPEC.md`). Some of it may already exist from
   your Mac session: check `server\ocserver\` and `tests\test_character_editor.py`.
3. Then (ask the user): loading-screen model look, class spells on the skill bar, XP bar,
   NPCs/monsters.

## If the device can't connect
1. `ipconfig` on this PC must show `192.168.0.26`.
2. `netstat -ano | findstr ":7011 :8080"` must show LISTENING.
3. The firewall rules must exist (`setup_firewall_ADMIN.bat`) and the network profile must be **Private**.
4. `logs_server.out`: is there a `TCP connect from 192.168.0.153`? If not, it's a network
   problem; if yes, read the following lines.
5. The phone must be running the `.26` build of the app, not the old `testing.ipa`.
