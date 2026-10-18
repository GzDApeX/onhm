# Handover

Updated on every merge into main (see CLAUDE.md). Newest state first; keep it short.

Last update: 2026-10-18, after merging `quests` (41df898). PC runs 41df898.

## Where things stand
Working in game (checked on the Mac with testing_v0.1): login, character select, world entry,
combat, creature AI and death/revive, XP/levels, NPC gossip, vendors (open, buy and sell),
corpse loot (money and items, several corpses in a row), and GM commands (`.mob`, `.tele`, `.hp`, ...).

Merged but **not yet checked in game**: quests. That covers givers, kill and collect objectives,
turn-in rewards and a saved quest log. Professions come from "The Apprentice" (quest 682, from
Mastoo), then letters, then 683/684/685, which teach Primary Garment/Leather/Foundry (one per hero).
Turning that in should make Foundry handbooks buyable at Lonlken, because the client hides the
buy button for recipes the hero can't learn (BusinessSkillLearnState).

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
