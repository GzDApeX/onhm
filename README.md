# ONHM local server (prototype)

A self-hosted, local-only server experiment for the ONHM / World of Chaos iOS client
(a community rebuild of Gameloft's Order & Chaos Online), built from static reverse engineering
of the client. **Status: early prototype.** Login works only against an emulated client;
see PROGRESS.md.

## Requirements
- Python 3.11+ (stdlib only)
- For RE work: radare2; optionally Ghidra 12.1 + JDK 21 for REA's decompiler tools

## Run
```sh
scripts/test.sh                       # automated tests
scripts/run_server.sh                 # world 127.0.0.1:7011 + HTTP auth 127.0.0.1:8080
scripts/run_server.sh --host 0.0.0.0  # also reachable from a device on your LAN
python3 server/headless_client.py     # drive the full login flow locally (no device)
```
First run copies `server/config.example.json` to `server/config.json`.
Every connection writes a JSONL capture to `server/logs/captures/`.

`headless_client.py` is a no-device end-to-end client: it does `/auth/login`, verifies the
signed startup policy exactly as the client would, then connects the world socket and runs
Logon → character list. Use it to exercise the server while reversing further packets.
The real iOS client can't run in the Simulator (it's a device/`iphoneos` build); see PATCHING.md
to re-sign + install it on a device.

## Docs
- FINDINGS.md: reverse-engineering evidence (confirmed vs inferred)
- PROTOCOL.md: packet formats
- ARCHITECTURE.md: server design
- PROGRESS.md: milestones and next steps
- ISSUES.md: blockers (start here: the client is locked to remote endpoints)
- PATCHING.md: re-keying your own copy of the client for local play (approved approach)

## RE helpers
```sh
export ONHM_BIN=ipa_extract/Payload/ONHMClient.app/ONHMClient
re/tools/lin.sh 0x10001dbf8                 # linear disassembly of one function
python3 -I re/tools/gen_opcodes.py .        # regenerate opcodes.py from re/data/*.tsv
```

## Windows PC (server host)
```bat
git clone https://github.com/GzDApeX/onhm.git
cd onhm\windows
check_setup.bat                 & rem Python, OpenSSL, IP 192.168.0.26, tests
setup_firewall_ADMIN.bat        & rem once, as Administrator
start_server.bat                & rem or install_autostart_ADMIN.bat to start at boot
update_server.bat               & rem later: stop, git pull, then start again
```
The PC also auto-updates: `C:\OAC_SERVER\deploy\oac.ps1` (scheduled every minute) pulls `main`, runs the
tests in a staging checkout and restarts the server, skipping a commit whose tests fail. So a
`git push` from the Mac is a deploy. `scripts/deploy.sh` pushes and triggers the update immediately
over SSH (host alias `onhm-pc`); `--logs` then follows the PC's server log.

**Admin tools on the PC server** (character editor, item spawner, vanities, bag):
`http://192.168.0.26:8090/admin/items`, `/admin/character`, `/admin/guide`, reachable from any device
on the home network (private-profile firewall only, no password). Settings added to
`config.windows.json` are merged into the PC's `config.json` on every start.
First start copies `server/config.windows.json` to `server/config.json` and
`server/data/ocserver.seed.sqlite3` to `server/data/ocserver.sqlite3`. Both copies stay local
(gitignored), so pulling new code never touches the live character DB.
`server/local_keys/` holds the private policy-signing key the patched app trusts; keep this repo private.
Full setup notes (static IP reservation, time sync, sleep): `docs/WINDOWS_SETUP.md`.
