# Roadmap: a complete, playable game with party bots

Written 2026-10-20 from an inventory of the client's packets: the iOS client can send 155 C2S
opcodes (`re/data/opcodes_c2s.tsv`) and the server handles 48 of them, so 107 are still unanswered.
Each workstream below runs in its own session and branch, merges to main with a HANDOVER.md entry
(CLAUDE.md rules), and deploys through the PC's auto-update. Owner tests on the iOS client
(PlayCover, testing_vN.ipa); only the main session installs client builds.

**Owner rule: no pay-to-win.** Runes (the premium currency: DlgStore::s_heroStone, account gold
0x0033) are not in the game. Everything the client prices in runes is paid in **Hero Emblems**
(item 10946; packages/chests 10948, 10949, 517056, 517057), one emblem per rune [I]. Report the
emblem count where the client expects the rune balance so its own checks pass. Never sell or grant
runes, and don't add a real-money shop.

Shared rules for every workstream:
- Decompile what you need with `scripts/decompile.py` (cache `re/data/dec/`, commit new entries)
  or the REA MCP tools; label evidence [C]/[I]/[U] as in docs/GAMEPLAY.md.
- New features go in their own module (`server/ocserver/<area>.py`, wire in `protocol/<area>.py`);
  touch session.py only to register handlers, so parallel branches don't conflict.
- Party bots (`bots.py`, `bot_brain.py`) are groups.Member objects: any group feature must work
  with a bot member (no session) as well as a player.
- Tests with every feature (`sh scripts/test.sh`); a headless check with `scripts/play.py`;
  list what still needs an in-client check.

## Workstreams

| # | Area | Unhandled packets / gaps | Done when |
|---|---|---|---|
| 1 | **Dungeon queue + seamless bot groups** (main session) | 0x0A07 join, 0x0A09 role pick, 0x0A0C enter confirm, 0x0A0D quit, 0x0A0F rewards, 0x0AC6 today's dungeons, 0x0681 reset instance, dungeon mode | Queue or walk in and the group (you + bots: tank, healer, 2 dps at the dungeon's level) is there |
| 2 | **Creature abilities and boss fights** | creatures only melee; creature_proto spell columns, creature AI scripts are not shipped (APK `scripts` names only) | Creatures cast their spells (heals, AoE, CC); bosses have phases from their spell lists; bots react (spread from AoE, interrupt, tank swap) |
| 3 | **PvP: duels, PvP zones, arena** | 0x01xx duel request/answer/out of range, IsEnterPVPZone, 0x08xx arena queue/abort/player data/top lists, leaderboards 0x0Axx | Duels and arena matches work, with bots as arena team-mates/opponents |
| 4 | **Guilds, chat channels, titles** | 0x08xx guild create/invite/kick/rank/remark/info/title/tip, local channel join/leave, chat UI config, player info, change title | Guilds persist and show in the UI; channels and titles work |
| 5 | **Items and economy** | bank (0x030D), split stack, query item proto, gems and sockets (unlock/embed/remove/combine), Nick shop, black market, lottery boxes, player trade (0x06xx), group loot rolls/allot, personal loot (0x0B10), account shop / VIP / gift bags, all rune prices paid in Hero Emblems | Every item window in the client works; bots roll sensibly on loot |
| 6 | **Character services and daily systems** | rename, appearance change (0x0A02..0A06), daily bonus/events, VIP quest rewards, exchange codes, quest sharing, talent query/active, aura cancel, stand state, tutorial, SOS/report, character options, daily quests repeat after reset | Every menu button does something sensible; dailies reset |
| 7 | **Client protocol survey (decompile the rest)** | every S2C handler and C2S send not yet documented | `docs/PROTOCOL.md`: one entry per opcode (layout, handler address, what it drives, status), feeding 2-6 |
| 8 | **Client polish** | first-launch progress bar, sharper APK terrain masks, remaining Chinese strings | testing_vN builds with each |

## Bots: from "help in a fight" to "dungeon-ready"
Done: `.bot party` (tank/healer/2 dps), dungeon level, class gear, real spellbooks, AoE and group
heals, threat and tanking, death/revive, `.bot clear` auto-pull, varied looks.
Next (workstream 1 then 2): auto-fill on dungeon entry and from the queue, mana and resting,
consumables, line-of-sight/positioning (ranged stand back, melee behind), following through
portals reliably, crowd control and interrupts, reacting to boss mechanics, looting rules.
