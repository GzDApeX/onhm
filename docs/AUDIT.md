# Audit, 2026-10-21

State of main at 39a5aaa: 480 tests pass, and the PC runs main. The client can send 155 packet types and
135 are handled; the other 20 are listed under "Missing" (several are deliberate). Details for every
feature are in HANDOVER.md; the opcode reference is docs/PROTOCOL.md, and the plan docs/ROADMAP.md.

## Working and checked in the real client (testing_v0.4, PlayCover)
- Login, character create/select, world entry, movement, the start zones; reconnect after a server restart.
- Combat (melee/skills, defence rolls), creature AI with pathing around walls, respawns, patrols.
- Loot from the APK loot tables (money, items, epics from bosses), gathering on the real ore spots.
- Quests (offer/accept/turn-in flow), crafting and professions (The Apprentice), vendors.
- Bags: real sizes per character (12 slots to start, upgrades), auto-sort; restored icons (157).
- Travel: portals between zones, teleporter NPCs (paid routes), dungeon entrances with the level gate.
- Groups and dungeon instances; auction house.
- Party bots: visible as players, in the party frames, follow you, fight what you fight, warrior bots
  tank (monsters switch to them), monks heal; the party frames no longer list you.
- Login screen without the Chinese/social buttons; English loading text.

## Built but only checked headless (needs a real-client pass)
- Seamless dungeons: the dungeon queue (pops in 2 s) and auto-filled bot groups on dungeon entry;
  bot looks (race/gender/appearance/names), `.bot clear` auto-pull, smart spells (AoE, Ring of Healing),
  dungeon-level bots in class gear.
- Creature spells and boss phases (1077 creature kits, bosses in three HP phases, bots dodge AoE).
- PvP: duels (vs your bot), arena 2v2/3v3/4v4 against bot teams, ratings, top lists, weekly boards.
- Guilds (Guild Stone, ranks, guild chat, names under heroes), local zone channels, titles.
- Items and economy: bank, split stacks, gem sockets, Nick's shop, black market, lucky chests, trade,
  group loot rolls (bots roll), account shop and VIP paid in Hero Emblems (no runes).
- Character services: daily quest reset, repeatables, rename, appearance change, daily bonus, exchange
  codes, quest sharing, inspect, SOS, tab-target.
- Mail, chat between players, friends/ignore, summoning stones, the yellow vs purple quest marks.
- testing_v0.5.ipa: the first-launch progress bar (built, not installed yet).

## Missing
1. ~~Players can't see each other~~ done 2026-10-21 (`visibility.py`, headless): heroes on one map
   and instance see each other (create, moves, HP, casts, removal); two-player duels. Needs a
   two-account check in the client.
2. ~~Packets still unanswered~~ done 2026-10-21 (`dungeon_mode.py`, headless): legend difficulty,
   finder rewards, today's dungeons, teleporter permission; talents were already handled.
   Consumables from the bag (potions, food, teleport scrolls) were missing too: `consumables.py`.
   Deliberately left out: rune gold (0x0027/0x0031, no pay-to-win), server migration
   (0x0051/0x0053), the asset checksum (0x0A59).
3. ~~Bots~~ done 2026-10-24 (headless; `bots.py`, `bot_menu.py`, tests `test_bot_tactics.py`):
   mana, resting, potions and ranged spread (2026-10-21); interrupts (stuns, sleeps, silences and
   "Spell Interrupt" spells), the tank taunts adds off the healer (Shield Slap, morale kept for
   it), damage bots sleep/stun one extra add of a 3+ pack and leave it alone, melee damage stands
   behind its target, no walk ends inside an area spell; the master's death no longer ends the
   fight (bots finish it, a monk resurrects the master, else a wipe); orders follow / stay /
   clear / stop and party composition from the client's own UI (Trade on a bot = orders menu,
   Invite on a bot = class menu, Invite by name "mage" / "party" = add, Kick = dismiss).
   Re-checked headless 2026-10-28 after the balance pass (menus, `.dungeon 14` clear run).
   Still missing: bots only exist while their master is online; the menus reuse client strings
   (their wording is the client's, not ours); handing a bot gear by trade; an in-client look at
   the menus, sleep icon, melee positioning and Resurrect (checklist in HANDOVER).
4. Content that the original server scripted: AI/event scripts (the APK's 2172 `.graphml` names) are
   not shipped, so boss mechanics, scripted quests and world events are approximations [I].
   ~~Festivals, achievements, mounts, flight paths, talent presets~~ done 2026-10-21 (headless;
   docs/GAMEPLAY.md "Scripted content"): festivals run by a date calendar (`festivals.py`),
   achievements track the table's criteria with toasts and rewards (`achievements.py`), mounts work
   from the vendors' permit/skill/bond chain to riding with speed and dismount (`mounts.py`), talent
   presets save/list/apply 8 pages (`talent_presets.py`). Not possible: flight paths, because the
   client has none: "air autorun" (0x0AE0..2) is jump/fall telemetry with no reply, now accepted
   (`airborne.py`). Still approximations: festival mini-games that only ran from scripts (Run
   Quickly, Wisdom Questions, Boss Rush), mounts' own skills, the [U] fields of 0x0900.
   ~~Boss mechanics and dungeon events~~ done 2026-10-28 (headless; docs/GAMEPLAY.md "Dungeon
   scripts", `dungeon_scripts.py` + `dungeon_bosses.py`): all 14 dungeons of the public field guide
   have scripted bosses (timed abilities with the client's own boss spell lines, HP phases, adds,
   enrage stacks, shields) and events (gates, Relic's Key escort and ritual waves, Sayiddy, the
   random Ziggurat door, the sleepers and crystals, Lendoerl, the Flame chases, Khalin's lords, trial
   mentors); a scripted dungeon finishes on its final boss. Lamiyt (the Lava Sigil quest), Qiu Yuelan (the
   Scanner quests), the Abyss gear puzzle and switches, the amulet trials (healer trial with Cython
   and Pytric as bots) and Eristar's cursed path are in too. Not done: Roku's harp puzzle (not in
   this build: no Roku, harp or quest).
   Numbers (damage multiples, radii, add counts, unspawned positions) are [I].
5. ~~Many numbers are local policy [I]~~ balance pass done 2026-10-23 (docs/GAMEPLAY.md "Balance"):
   creature damage from creature_proto col 14/15 and money from col 53/54 (the 2026-10-22 build had
   them swapped; the boss cap is gone), legend dungeons use the data's own level-60/70 twins, hero
   HP/MP/ratings/armour follow WoW 2.x conversions (the item budgets match it) on bases fitted to
   creature_proto, the XP curve is fitted to quest and finder XP, loot checked per rank (no change).
   No per-level hero or XP table exists in either client, so those bases stay [I]. Still [I]:
   prices of rune items in emblems, potion/food sizes [U]. Creature armour (col 22) is used
   since 2026-10-28 (`combat.armor_cut`), item set bonuses too (not their procs).
   Stat buffs (scrolls, food, elixirs, blessings, passive talents) now change stats, done
   2026-10-28 (`hero_buffs.py`).
6. Operations: nightly database backup on the PC (needs the owner's OK), a way to hand testing builds
   to other players (iPhone), Android dropped.

## Removed
- World bots (roaming open-world players), 2026-10-29, owner's call.

## Automated whole-game check
`python3 scripts/smoke.py` (28 wire-level scenarios on a throwaway server, `--load N` players at
once; all pass, 100 players at once too, 2026-10-28). Run it before each gameplay deploy.

## Suggested order
1. A full in-client test pass of everything in "headless only" (fastest way to find what's broken).
2. Player-to-player visibility (in progress), then real multiplayer checks with two accounts.
3. The remaining packets in Missing 2.
4. ~~Bots: mana/rest, positioning, a simple party UI~~ done (needs an in-client look, HANDOVER).
5. Balance pass on the [I] numbers using the APK tables where they exist.
