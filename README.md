# ONHM local server

A self-hosted, local-only server for the ONHM / World of Chaos iOS client (a community rebuild of
Gameloft's Order & Chaos Online), built from reverse engineering the client. Private repo: it
contains the policy-signing key the patched app trusts (`server/local_keys/`).

**Status:** working on a real iPhone: login, character create/select, enter world, movement,
HUD/skill bar, GM chat commands (`.help`), item spawner and equipping (persisted). Newer and
still settling: the browser character editor, vanities and a first gameplay prototype
(docs/GAMEPLAY.md). Open items are in PROGRESS.md and ISSUES.md.

## Where things run
- **Mac (main machine):** code, tests, reverse engineering (Ghidra/REA, `re/`), app patching.
  Large local-only files stay on the SSD and out of git: `build/`, `dist/`, `ipa_extract/`,
  `re/bin/`, `re/ghidra_proj/`, IPAs and logs.
- **Windows PC `192.168.0.26`:** runs the server and auto-deploys every push to `main` after the
  tests pass. Setup, scripts and troubleshooting: [docs/WINDOWS_SETUP.md](docs/WINDOWS_SETUP.md).
- **Admin tools** (items, vanities, bag, character editor):
  http://192.168.0.26:8090/admin/items, from any device on the home network.

## Everyday loop (Mac)
```sh
scripts/test.sh                       # all server tests
git commit -am "..." && git push      # the PC picks it up within a minute
scripts/deploy.sh [--logs]            # or: push + update the PC now (+ follow its log)
```
Local runs on the Mac (separate config and DB from the PC's):
```sh
scripts/run_server.sh                 # world 127.0.0.1:7011 + HTTP auth 127.0.0.1:8080
scripts/run_server.sh --host 0.0.0.0  # also reachable from a device on your LAN
python3 server/headless_client.py     # drive the full login flow locally (no device)
```
First run copies `server/config.example.json` to `server/config.json` and the seed DB to
`server/data/ocserver.sqlite3` (both git-ignored). Every connection writes a JSONL capture to
`server/logs/captures/`.

`headless_client.py` does `/auth/login`, verifies the signed startup policy exactly as the client
would, then connects the world socket and runs Logon → character list. The real iOS client can't
run in the Simulator (it's an `iphoneos` build); see PATCHING.md to re-sign and install it.

## Requirements
- Python 3.10+ (stdlib only), OpenSSL on PATH
- For RE work: radare2; optionally Ghidra 12.1 + JDK 21 for REA's decompiler tools

## Docs
- FINDINGS.md: reverse-engineering evidence (confirmed vs inferred)
- PROTOCOL.md: packet formats
- ARCHITECTURE.md: server design
- PROGRESS.md: milestones and next steps
- ISSUES.md: blockers
- PATCHING.md: re-keying your own copy of the client for local play
- docs/: Windows host, gameplay, items/vanities, character editor, specs and the Codex hand-off

## RE helpers
```sh
export ONHM_BIN=ipa_extract/Payload/ONHMClient.app/ONHMClient
re/tools/lin.sh 0x10001dbf8                 # linear disassembly of one function
python3 -I re/tools/gen_opcodes.py .        # regenerate opcodes.py from re/data/*.tsv
```
