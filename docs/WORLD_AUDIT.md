# World audit (2026-10-19)

Follow-up to the festival audit (HANDOVER "Audit 2026-10-19": creature_proto col 64 gates
festival creatures). This pass compares what the server spawns with the client's own tables,
starting with High Forest (map 1) around the start point (-298.7, 8.0, 24.2) and the Arcadian
town (~250 units west, Mastoo/Lonlken at about (-560, 5, 130)). Tags as elsewhere: [C] read in
client code, [I data] inferred from the tables, [I] guess.

Tables used: creature_spawns (col 1 entry, 2 map, 3/4/5 x/height/z), creature_proto,
creature_appearance (col 1 name, col 5/6 display), creaturedisplayinfo (col 1 model),
creaturemodeldata (col 2 model path), String_Creature_en, creature_quest_starter/_finisher.

## Fixed

### 1. Most hostile creatures never spawned; some friendly ones spawned as enemies (top finding)
`gameplay.refresh` only spawned a non-NPC template when its English name matched
`wolf|boar|bear|spider|snake|scorpion|crocodile|tiger|lion|crawler|dummy`. Across all maps that
left **10,158 aggressive and 1,153 passive spawn rows unspawned** (only ~1,900 hostile rows
matched). In High Forest the missing ones include Goblin Raider 860 (10 spawns), Goblin
Carpenter 769 (13), Goblin Miner 768 (8), Goblin Archer 2009 (6), Goblin Slasher 1251 (15),
Stone Hand Bandit 861 (19) / Skirmisher 864 (14), Small Poisonous Weaver 1585 (14, a spider the
regex missed), rabbits, frogs and squirrels.
The same regex spawned 26 friendly templates as enemies: Tamed Wolf 872 (6 on map 1),
Captured Boar 1919, Wolf King Coer 870, the bear cubs 2326/2327, Tamed/Cyan/Green Lion
3089-3091, and others.

Evidence [I data]: creature_proto col 6 has three values and splits cleanly:

| col 6 | templates | examples |
|---|---|---|
| 0 | 1,433 | Black Wolf 2006, Stone Hand Bandit 861, Goblin Archer 2009, Lake Crocodile 807, Gray She-Wolf 2028 |
| 1 | 2,079 | every flagged NPC (Mastoo 2262, Lonlken 2124, Guard 727), Elite Guard 844, Storage Guard 2418, Monk 835, Horse 976, Port Guard 1322, Tamed Wolf 872 |
| 2 | 381 | Gray/White Rabbit 788/789, Forest Frog 2568, Surly Chicken 2802, Goblin Miner 768, Timber Wolf 757, Prairie Wolf 756, Dummy 784 |

Read as WoW-style reaction: 0 aggressive, 1 friendly, 2 passive until attacked. The client never
reads creature_proto for this (team comes from the server's ObjectCreate, [C] Unit::IsHostile
@0x10014eb4c compares team at +0x3b8), so it is server policy built on the data.

Fix (`gameplay.reaction`, `npcs.is_npc`, `combat.tick`):
- col 6 = 0 or 2 and not an NPC -> hostile spawn (team 1) whatever its name.
- col 6 = 2 -> `passive`: no proximity aggro; hitting it still pulls it (one condition in
  `CreatureAI.tick`, no movement code touched).
- col 6 = 1 -> NPC (team 0) even without flags: an "ambient" NPC.

### 2. Town guards, monks, horses and other townsfolk were missing
Friendly templates with no interaction flags (col 11 = 0, col 56 = 0, no quest) were neither NPCs
nor wildlife, so they never spawned: 683 templates / 873 spawn rows. In High Forest: Elite Guard
844 (7), Storage Guard 2418 (9), Port Guard 1322/1323 (17), Paladin 826/845 (9), Horse 976 (9),
Monk 835/836, Mercenary 753/754, Injured Sailor 1270 (9), Tribe Gatherers/Rangers, Paula,
Priscilla, Nicole, Laurel and more (111 templates on map 1). They now spawn as ambient NPCs.

Town centres are dense (up to 94 NPC spawns within 120 units on map 1 with them, 78 without), so
interactive NPCs (flags, gossip, quests) now take the `gameplay_max_npcs` (64) slots first and
evict the farthest ambient NPC when one comes into range. Headless at Mastoo: 46 interactive +
16 ambient NPCs within range, all shown.

### 3. GM/test/script templates spawned in the world
Shipped spawn rows place test and trigger templates. Previously the ones with NPC flags were
spawned (e.g. **"Elf Test" 951, 2 spawns in High Forest**, "Test women" 512873 on map 13), and
with fix 1 the rest would have spawned too. `gameplay.is_script_template` (applied in
`active_spawns`, so for both creatures and NPCs) drops:
- names with `test`, `judgment/judgement`, `trigger/triger`, or starting `#`/`*`:
  "Test Skill Vendor" 883, "palu test" 1511 (29 on SandBox), "Create BOSS Judgement Jail" 3199,
  "*Niger_triger" 4919, "#play sound" 4288;
- lower-case internal identifiers that never got an English name: "cast_born_skill_npc" 3644
  (3 on map 1, 3 on map 4), "lava_fog" 4341, "trigger_nomeaning" 4188, "nianbeast" 512842
  (50 on map 13; probably a Lunar New Year event creature [I]), "holyshit" 3764;
- invisible helpers without flags: 52 templates use model
  `dungeon/empty_model01/empty_model01.bdae` (Flower Watcher 4708-4717, Poison Fog 4331,
  lighter#1 3652, Invisible Watcher 4602). game_data now marks them `invisible: true`.
  Flagged invisible ones (the 1st-4th Tower switches on map 23) are kept.

Dummies ("Dummy_Phy", "Dummy_Boss") are exempt. Total: 85 templates / 251 spawn rows (54 of them
also festival rows). With festivals off the world now spawns 15,638 of 17,422 rows.

## Checked, nothing to fix
- **Heights**: compared every spawn with the median height of spawns within 20 units. Map 1
  has no outliers above 12 units. Elsewhere the outliers are multi-floor buildings (Mendel
  village on map 6) plus two Flower Watchers at height 500 (now dropped as invisible).
- **Vendors**: all 338 spawned vendor templates (flag bit 2) have at least one valid sell program
  in col 55.
- **Names/models**: every spawned template has a name and display; 5 rows whose template has no
  appearance/display (Dragonsoul Beast King 4342 x3, "Frostling Yak_copy", "female_equip_copy")
  are already left out by game_data.

## Left open
- **Level and HP ranges [I data]**: col 4/5 look like min/max level (Prairie Wolf 1-2; 588
  templates differ) and col 7/8 min/max HP (67/73; 3,203 differ). The server always uses
  col 4 and col 7. Rolling per spawn would change XP and combat balance, so it is left as is.
- **Rows with no client data**: 27 spawn rows name entries with no creature_proto row (entry 1163
  x11, 1060, 1037, 855, ...) and 60 rows are on map 0 (no map_info row). The server skips both
  already (no template / no hero on map 0); nothing to do.
- **Stacked duplicates**: 9 groups place the same entry twice or more at the same point, e.g.
  Jamnysae 4761 x7 at SandBox (1094, 0, 1004), Sacrathar Magic Defender 1496 x3 on map 4,
  Captured Boar 1919 x2 on map 7. Could be intentional packs; left.
- **Flagged NPCs with no spawn row**: 98 templates with flags and 19 quest givers/finishers have
  no creature_spawns row (they may come from scripts or other data); not spawned.
- **Facing**: creature_spawns col 6 (facing) is not sent; the ObjectCreate rotation stays
  (0, 0, 1) [I]. NPCs may face the wrong way.
- **Quest-giver status icons** were not re-audited here (quests.py).
- **col 6 = 1 bosses**: a few friendly-reaction templates look like quest-scripted characters
  (Necromancer Thraninh 1347 on map 1, Ritual Executioner 2210). They now stand as friendly
  NPCs; whether scripts should turn them hostile is unknown [I].
