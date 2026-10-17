# ONHM local server: Windows bundle

A self-contained copy of the local server for the user's ONHM iOS client, with the game data
it needs, the user's saved character/items, and every doc written so far. Hand this whole folder
to Codex on the Windows laptop.

```
START_HERE.md               this file
windows/start_server.bat            run the server (logs to logs_server.out next to this file)
stop_server.bat             stop it
check_setup.bat             read-only checks: Python, OpenSSL, IP, tests
setup_firewall_ADMIN.bat    open TCP 7011 + 8080 on the private network   (run as Administrator)
install_autostart_ADMIN.bat start at boot via Task Scheduler              (run as Administrator)
server/                     the server (Python 3 stdlib only)
  config.json               live config; advertise_host/auth_bind_host = 192.168.0.26 (this laptop)
  local_keys/               PRIVATE policy-signing key the app trusts. Keep it private; don't regenerate it
  data/ocserver.sqlite3     the user's account, character "SoReZ" (lvl 70) and items (snapshot)
  data/catalog/             item list + icons for the admin item spawner
  tests/                    unit tests
docs/                       CODEX_NEW_SERVER.md (read first), CODEX_HANDOFF.md, specs, ITEM_PACKET.md
reference/                  reverse-engineering notes from the Mac: decompiled C (re_data/*.c),
                            symbol table, opcode tables, Ghidra scripts, project notes
```

## Part 1: for the human (one-time setup)

1. **This laptop must keep the IP `192.168.0.26`** (DESKTOP-QATP1EB, Wi-Fi MAC
   `5C:B4:7E:37:C9:1D`). The phone app `testing-192.168.0.26.ipa` (built on the Mac, install
   with Sideloadly) has that address baked in. In the Virgin Hub 5, reserve `192.168.0.26` for
   that MAC (Advanced settings → DHCP → reserved IP) so it never changes. If you ever switch the
   laptop to Ethernet its IP/MAC changes: rebuild the app on the Mac with
   `python3 -I re/tools/rebuild_for_ip.py <new-ip>` + `scripts/repackage_utf8.py`.
2. **Install Python 3.10+** from python.org. Tick **"Add python.exe to PATH"** and, for autostart,
   **"Install for all users"**.
3. **OpenSSL:** if Git for Windows is installed, nothing to do (it's found automatically).
   Otherwise install "Win64 OpenSSL Light", or set the env var `ONHM_OPENSSL` to an `openssl.exe`.
4. Run **`setup_firewall_ADMIN.bat`** as Administrator, and set the network profile to **Private**.
5. Run **`check_setup.bat`**: Python, OpenSSL and `192.168.0.26` should all show, and the tests
   say OK.
6. Make sure Windows **time sync** is on (Settings → Time → "Set time automatically"). Login breaks
   if this PC's clock is more than ~1 minute off the phone's.
7. Power settings: **Sleep = Never** (and disable "turn off network adapter to save power").
8. Start with **`start_server.bat`**, or run **`install_autostart_ADMIN.bat`** once to start at
   every boot.
9. Install **`testing-192.168.0.26.ipa`** on the phone with Sideloadly (same as before). The old
   `testing.ipa` points at the Mac (`192.168.0.215`) and won't reach this laptop.

Admin tools (items, vanities, character editor): `http://192.168.0.26:8081/admin/items`, from this PC or any device on the home network.

## Part 2: for Codex

You are continuing an existing project. Read in this order:
0. `docs/CODEX_NEW_SERVER.md`: **the server now runs HERE at 192.168.0.26**; this overrides
   any 192.168.0.215 / "server on the Mac" notes elsewhere.
1. `docs/CODEX_HANDOFF.md`: rules, what works on the device, all reversed packet layouts,
   open tasks (armour rendering first, then the character editor).
2. `docs/CODEX_CHARACTER_EDITOR_SPEC.md`, `docs/CODEX_ITEM_SPAWNER_SPEC.md`, `docs/ITEM_PACKET.md`.
3. `reference/` as needed (`re_data/dec_*.c` are Ghidra decompiles of the client functions
   cited in the code; `symbols_text.txt` maps every client function to its address;
   `opcodes_s2c.tsv` / `opcodes_c2s.tsv` map opcodes to handlers/builders).

Windows-specific notes:
- **No client binary or Ghidra project here.** The IPA, Ghidra project and iPhone tooling stay
  on the Mac. You can work from the decompiles in `reference/re_data/`. If you need a function
  that isn't decompiled there, write down the address in your summary and ask the user to run
  it on the Mac (`docs/CODEX_HANDOFF.md`, Tooling notes), rather than guessing a layout.
- Run tests per file (`check_setup.bat` does this). One test binds the LAN IP and fails if this
  PC isn't on `192.168.0.26`.
- Restart after code changes: `stop_server.bat` then `start_server.bat`
  (or `schtasks /Run /TN "ONHM Server"`).
- Live logs: `logs_server.out` (in this folder). Packet captures: `server/logs/captures/*.jsonl`.
- Do not change `local_keys/` or the IP settings in `config.json` (192.168.0.26 is baked into the app).
- If you also keep working on the Mac copy, you have two diverging copies. Treat this folder as
  the main copy from now on, or ask the user which one is authoritative.

## Known state at bundle time (2026-10-17)
- Working on the device: login, character create/select, enter world (High Forest),
  movement, HUD/skill bar, GM chat commands (`.help`), item spawner, equipping weapons
  (persisted).
- Open: armour doesn't render (lead in the handoff), character editor, char-select/loading model
  look, class spells on the skill bar, XP bar, NPCs/monsters.
