# ONHM server

A self-hosted game server for the ONHM / World of Chaos 2.2.2 iOS client (a community rebuild of
Gameloft's Order & Chaos Online, level cap 70), rebuilt from the client by reverse engineering.
Private repo: it holds the policy-signing key the patched client trusts (`server/local_keys/`).

**Status:** the whole game runs: classes, talents, spells and auto attack, quests (every quest in
the game is completable), dungeons with scripted bosses and a legend mode, the dungeon finder,
party bots that tank, heal and fight, loot, gear, gems and item sets, crafting and gathering,
mounts, guilds, mail, trade, the auction house, arena and duels, festivals and their mini-games,
and players seeing each other. Rule: **no pay-to-win** (runes are not in the game; their prices
are paid in Hero Emblems). Current state: [HANDOVER.md](HANDOVER.md); open work:
[docs/TODO.md](docs/TODO.md); history: [docs/CHANGELOG.md](docs/CHANGELOG.md).

## Where things run
- **Mac:** code, tests, reverse engineering (`re/`, Ghidra/REA), client patching, and the
  PlayCover test client. Large local-only files stay on the SSD and out of git: `build/`,
  `dist/`, `ipa_extract/`, `re/bin/`, `re/ghidra_proj/`, IPAs and logs.
- **Windows PC `192.168.0.26`:** runs the server and deploys every push to `main` once the tests
  pass. Setup and troubleshooting: [docs/WINDOWS_SETUP.md](docs/WINDOWS_SETUP.md).
- **Admin pages** (items, characters): http://192.168.0.26:8090/admin/items on the home network.

## Everyday loop
```sh
sh scripts/test.sh                    # unit and flow tests (the PC runs them before deploying)
python3 scripts/smoke.py              # the whole game through the wire on a throwaway server
sh scripts/deploy.sh [--logs]         # push and update the PC now (+ follow its log)
```
Local server and a headless client:
```sh
sh scripts/local_server.sh &          # throwaway server on 127.0.0.1:7111 (fresh DB each run)
python3 scripts/play.py --host 127.0.0.1 --port 7111 --create 1 Hero 'say:.level 20' 'say:.stats'
```
`scripts/run_server.sh` runs the full server (world, auth, admin) with `server/config.json`
(copied from `server/config.example.json` on first run). Every connection writes a JSONL capture
to `server/logs/captures/`.

## Requirements
- Python 3.10+ (standard library only), OpenSSL on PATH.
- For reverse engineering: radare2; optionally Ghidra 12.1 + JDK 21 for the decompiler tools.

## Docs
| | |
| --- | --- |
| [HANDOVER.md](HANDOVER.md) | current state, system by system; read first |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | how the server is built, module map |
| [docs/GAMEPLAY.md](docs/GAMEPLAY.md) | every game rule the server implements, with its evidence |
| [docs/PROTOCOL.md](docs/PROTOCOL.md) | every opcode, generated (`re/tools/protocol_doc.py`) |
| [docs/TODO.md](docs/TODO.md) | open work |
| [docs/CHANGELOG.md](docs/CHANGELOG.md) | what landed, newest first |
| [docs/AUDIT.md](docs/AUDIT.md), [docs/CONTENT_CHECK.md](docs/CONTENT_CHECK.md) | opcode audit, quest report |
| [docs/ROADMAP.md](docs/ROADMAP.md) | the plan and the owner's rules |
| [docs/FINDINGS.md](docs/FINDINGS.md), [docs/PATCHING.md](docs/PATCHING.md) | client evidence, re-keying the client |
| [docs/WINDOWS_SETUP.md](docs/WINDOWS_SETUP.md), [docs/ANDROID.md](docs/ANDROID.md) | the PC host, the Android build |
| `docs/history/` | early notes kept for reference |

## Reverse-engineering helpers
```sh
python3 scripts/decompile.py 'Class::Method' 0x1001e22b4   # cached in re/data/dec/
python3 scripts/table.py items 5590                        # client data tables
python3 -I re/tools/gen_opcodes.py .                       # regenerate protocol/opcodes.py
```
