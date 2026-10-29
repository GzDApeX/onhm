# Architecture

The server is one Python package, `server/ocserver` (standard library only), started with
`python3 -m ocserver --config <file>`. It speaks the iOS client's own protocol, recovered from the
client by reverse engineering: every packet layout is cited in `protocol/*` with the client
function that reads or writes it (`[C]` confirmed from the client, `[I]` our own policy, `[U]`
unknown). `docs/PROTOCOL.md` lists every opcode with its status.

## Processes and connections
- **World server** (`gameserver.py`, TCP 7011): one `WorldSession` (`session.py`) per connection.
  The session decodes frames (`protocol/framing.py`), dispatches C2S opcodes to handlers, and
  records every frame to a JSONL capture in `server/logs/captures/`.
- **Auth** (`authserver.py`, HTTP 8080): `/auth/login` and the signed startup policy the patched
  client verifies (`authpolicy.py`, `server/local_keys/`).
- **Admin pages** (`admin.py`, HTTP 8090): item spawner, character editor (`character_editor.py`).
- **Restart handover** (`handover.py`): a new server process takes the ports while connected
  players stay on the old one until they reconnect.

## Layers
1. **Wire** (`protocol/`): pure builders and parsers, one module per client system. No game state.
2. **Session** (`session.py`): login, character list, world entry, item moves; wires every
   system's `handlers(session)` into the dispatch table. Systems that wrap others (dungeon
   scripts, visibility) are added last.
3. **Systems** (`ocserver/*.py`): one module per game feature, each with a `handlers(session)`
   entry point and, where it keeps server-wide state, an `X.of(server)` singleton.
4. **Data** (`server/data/catalog/*.json`): extracted read-only from the client's `tables.bin`
   (and the Android 2.5.1 APK's server tables) by the builders below. The server never writes it.
5. **Storage** (`db.py`): SQLite (`server/data/ocserver.sqlite3`); systems add their own tables
   on first use (`CREATE TABLE IF NOT EXISTS`).

## Module map

**Core**: `__main__`, `config`, `gameserver`, `session`, `db`, `handover`, `authserver`,
`authpolicy`, `admin`, `assets` (tables.bin reader).

**The hero and combat**
| Module | What it does |
| --- | --- |
| `gameplay` | creatures around the hero, hits, heals, kills, XP, corpses; owns the per-hero objects |
| `combat` | creature AI (roam, aggro, chase, melee, leash), hero death and release, armour |
| `spellcast`, `spells` | casting the client's spells: costs, ranges, effects, auras, modifiers |
| `autoattack` | the swing loop (0x0137 / 0x013B / 0x013E / 0x013D) |
| `power` | mana / morale / vigor regeneration (heroes and bots) |
| `hero_stats` | max HP / resource and the 72-word character sheet |
| `hero_buffs` | timed stat buffs, set bonuses, passive talents |
| `procs` | set, talent and Legendary gem procs |
| `talents`, `talent_presets` | talent trees and the 8 saved layouts |
| `creature_spells` | creature casts, boss phases |
| `progression` | the XP curve and kill XP |

**World and content**
| Module | What it does |
| --- | --- |
| `npcs`, `gossip_scripts` | NPC spawns, talk menus, vendors, scripted chat links |
| `quests`, `quest_objects` | quest givers, the log, objectives, rewards |
| `loot`, `group_loot`, `personal_loot` | corpses, group roll rules, the world bosses' loot window |
| `instances`, `travel` | dungeon instances, map changes, portals, teleporters, summoning stones |
| `dungeon_mode`, `dungeon_queue` | legend difficulty, the finder, its rewards |
| `dungeon_scripts`, `dungeon_bosses` | boss abilities, phases, adds and dungeon events |
| `festivals`, `festival_games` | the festival calendar and its mini-games, drops and boxes |
| `gathering`, `crafting` | gather nodes and professions |
| `mounts`, `airborne`, `achievements`, `titles` | riding, jump telemetry, achievements, titles |
| `navmesh` | walkable meshes, paths and ground height |

**Items and economy**: `economy` (Hero Emblems as the rune price, shops, VIP), `bank`, `storage`,
`gems`, `trade`, `auction`, `black_market`, `lotto`, `consumables`, `item_service`, `catalog`.

**Players together**: `groups`, `guilds`, `social` (whispers, friends), `channels`, `mail`,
`visibility` (players seeing each other), `pvp`, `arena`, `leaderboard`, `services` (rename,
daily bonus, codes...), `menu_replies`.

**Party bots**: `bots` (the bot player: movement, upkeep, fights), `bot_brain` (gear, level,
spell tags), `bot_rotation` (the priority brain), `bot_spells` (what a bot's spell does),
`bot_talents`, `bot_gear` (gear given by trade), `bot_menu` (orders from the client UI).

**GM and tools**: `gm` (chat commands, `.help`), `stats_audit`.

**Data builders** (run by hand when the client data changes; output in `server/data/catalog/`):
`game_data` (gameplay, NPCs, quests, travel, item sets...), `spell_data` (skills.json),
`creature_spell_data`, `content_data` (achievements, mounts), `festival_data`, `server_tables`
(the APK's loot, routes and start kits), `navmesh_build`.

## Tests and checks
- `sh scripts/test.sh`: unit and flow tests (`server/tests/`, ~670), run by the PC before every deploy.
- `python3 scripts/smoke.py`: a throwaway server and ~36 headless clients through the real wire
  protocol, plus two-player pairs and `--load N`; fails on any server Traceback.
- `python3 scripts/check_content.py`: every quest's giver, objectives and rewards against the data
  (`docs/CONTENT_CHECK.md`).
- `python3 scripts/play.py`: one headless client for checking a single behaviour by hand.
