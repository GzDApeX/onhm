# Handover

Updated on every merge into main (see CLAUDE.md). Newest state first; keep it short.

Last update: 2026-10-19, handbook use + basic crafting merged (crafting.py); in-game check pending.

## Where things stand
Working in game (checked on the Mac with testing_v0.1): login, character select, world entry,
combat, creature AI and death/revive, XP/levels, NPC gossip, vendors (open, buy and sell),
corpse loot (money and items, several corpses in a row), and GM commands (`.mob`, `.tele`, `.hp`, ...).

Quests (merged 41df898) were **checked on the live PC with a headless client** (2026-10-18). Mastoo
offers 682 "The Apprentice"; turning it in with 10 Grenadine 5204 + 10 Poor Fur 5199 + 10 Bronze
Mineral 5192 (`.spawn <id> 10`) gives the Letters of Introduction; Lonlken then offers 685, and
turning that in sends 0x0257 SpellLearn for 1394 Primary Foundry + 1230. **XPTest now has Foundry.**
**Handbook buy checked in game (2026-10-19):** with Foundry learned the card read "Requires
Primary Foundry 20": the skill (field 77) was never sent. It is now saved (`profession_skill`
column) and re-sent on login; nothing raises it yet (no crafting), so `.profskill <n>` sets it.
Required skill = items col 111 (Bronze Boots 200, shown on the card as "20"). At `.profskill 300`
XPTest bought Handbook: Bronze Boots (5590) from Lonlken for 1 silver. Other handbooks also
need hero level 30+ (col 103).
**Handbook use + crafting (merged 2026-10-19, `crafting.py`, tests in `test_crafting.py`):** using
a handbook from the bag (C2S 0x031B) teaches its recipe (0x0257, saved) and removes it; making an
item in DlgBusinessSkills is a recipe spell cast (0x0247 -> 0x024A, reagents out, product 0x0094,
0x024B SpellGo) and raises field 77 by 10 [I] while below required skill + 200. Recipes come from
the client's spell_creation table (Bronze Boots 1231: 4 Bronze Mineral 5192 + 2 x 5426 -> 5371).
In-game check as XPTest: see the line below.
Quest UI (offer, accept and turn-in dialogs) in the real client is also unchecked.

## In flight
- Branch `skills-talents` (pushed; worktree `../woc-skills`): **unfinished WIP** (46bf247). The session
  stopped mid-task. New modules `spell_data.py`, `spellcast.py`, `spells.py`, `talents.py`, a
  `data/catalog/skills.json` and edits to `db.py`/`protocol/spell.py`, about 880 lines. Not wired into
  session.py/gameplay.py and no tests yet; the existing tests pass. Brief: class spell kits from spell_new
  (cast time/instant/projectile, damage/heal, mana, cooldowns, AoE) and talents (learn/reset,
  points per level, sent at login), with exact-byte tests.
  Next: read those modules, wire them in, add tests, merge, deploy, check in game, update this file.

## Next ideas (not started)
Groups/dungeons (the groundwork for bots), creature respawns and roaming, gear stats and
durability, social features (whispers, friends, mail, guilds), the auction house, a nightly DB
backup on the PC (needs the owner's OK: it adds a scheduled task), and an Android build.

## Environment (memory doesn't carry between Claude accounts, so it's recorded here)
- Repo: GzDApeX/onhm (private), checked out at `/Volumes/Krys SSD/GameDev/ONHM/woc`. Server is
  `server/ocserver` (Python stdlib). Tests: `sh scripts/test.sh`.
- Windows PC server: 192.168.0.26, `ssh onhm-pc` (PowerShell), clone at `C:\OAC_SERVER\repo`.
  `sh scripts/deploy.sh` pushes main and triggers the PC's "OAC Server AutoUpdate" task, which
  tests and restarts (it won't run on battery). Log: `C:\OAC_SERVER\repo\windows\logs_server.out`.
  Admin: http://192.168.0.26:8090/admin/items.
- Mac test client: PlayCover with `../ipas/testing_v0.1.ipa` (ad-hoc signed, points at the PC).
  Install with `open -a PlayCover <ipa>`, launch with
  `open "/Volumes/Krys SSD/GameDev/ONHM/playcover-apps/org.onhm.client.publicb.mobile.app"`.
  Account `test` (the owner logs in; Claude never types passwords). Test character: XPTest (Warrior 10).
  Window 1446x840: chat arrow (717,803), Speak (70,525), type in the text field, return, close (1397,287);
  PLAY (1342,782); loot by tapping the dead target's portrait (330,105), then Pick All (1222,748);
  open a vendor by tapping the icon above the NPC's head. Goblin = `.mob 975`.
- Client RE: Ghidra project `re/ghidra_proj` (copy it to a scratch dir before running headless),
  binary `re/bin/ONHMClient` (`nm -C` for symbols), scripts `re/DecompileTargets.java` and
  `re/FindRefsDecompile.java`. Analyzer:
  `JAVA_HOME=/opt/homebrew/opt/openjdk@21 "/Volumes/Krys SSD/GameDev/ONHM/tools/ghidra_12.1.4_PUBLIC/support/analyzeHeadless" <proj> onhm -process ONHMClient -noanalysis -readOnly -scriptPath re -postScript DecompileTargets.java out.c <addrs>`.
  Client tables: `playcover-apps/.../ONHMAssets/tables.bin` (read via `ocserver.assets`).
- Owner preferences: work in parallel sessions/forks; don't archive a session that's still
  working; end with a single open session; ask before persistent changes on the PC.
