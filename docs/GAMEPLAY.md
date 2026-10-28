# Vanities, bag deletion, and the first gameplay prototype

This update extends the local server. It does not modify the original IPA, client
assets, or `re/bin`. Keep auth_bind_host and advertise_host at the server host's IP (192.168.0.26, see WINDOWS_SETUP.md).
[C] means confirmed reader/data; [I] is inference or server policy; [U] unknown.

## Available to try

### Hero stats (HP, resource, CharacterAttribute)

Original base stats are still the target and are **not verified**. The client ships no
class/level stat table: tables.bin has `character_class`/`character_race` only, and the
`playercreateinfo*` tables named in the binary are server-side. So the server computes:

- [C data] equipped item bonuses: the 9 (type, value) pairs in items.tbl columns 28..45
  (ItemPrototype +0x70..+0xb4, summed per type by IGM::UpdateHeroAccPropValue @0x10036299c),
  armour col 54 of class-4 items, weapon damage f32 cols 48/49 and speed col 55 (ms)
  (Item::GetDesc @0x10011e274). Stat-type names: ItemProtoStringMgr::_InitText @0x100344c40
  vector +0x1a0, listed in `re/data/item_stat_types.tsv` (1 Health, 2 Mana, 3..8 fire/frost/
  poison/energy/holy/shadow resistance, 9 all resistance, 10 armour, 11 Str, 12 Agi, 13 Sta,
  14 Wis, 15 AP, 16 ranged AP, 17 hit, 18 crit, 20 block, 21 block value, 22 dodge, 23 parry,
  24 spell power, 25 spell hit, 26 spell crit, 27 healing, 28/29 MP/HP per 8 s, 46..51 school
  spell power, 59 resilience, 60 haste, 61 spell haste).
- [I] everything else in `server/ocserver/hero_stats.py`, fitted in the 2026-10-23 balance pass
  (section "Balance" below): per-class Str/Agi/Sta/Wis growth; max HP = 60 + 6*L + 0.75*L^2 +
  1 per Sta up to 20 + 10 per Sta beyond (+ item Health); MP = 60 + 15*L + 1 per Wis up to 20 +
  15 per Wis beyond (+ item Mana); Morale/Vigor fixed 100; AP = 2*Str, ranged AP = 2*Agi, 14 AP =
  1 DPS; ratings by the WoW 2.x table at 70 (crit 22.08 per 1 %, hit 15.77, dodge 18.92, parry
  23.65, block 7.88, haste 15.77, spell hit 12.62, resilience 39.42) x (20 + L) / 90 below 70
  (+5 % base crit/dodge); armour +2 per Agi; mitigation = armour / (armour + 400 + 85*L) below
  60, armour / (armour + 467.5*L - 22167.5) from 60, max 75 %; unarmed 1-2 / 2.0 s.
- [C] resource label by class (UpdateProperty @0x10019f268, field 33): 1 Morale, 3 Vigor, else MP.

Sent: hero 0x94 (Hero tail, full HP/resource), 0x315/0x31A after equip (plus 0x9E when max
HP/resource changed; current values are kept and clamped, full stays full), 0x9E + 0x0099
after a level change (a level-up refills). C2S 0x0098 SendRequestPlayerAttribute
@0x10001d330 (u64 guid) is answered with S2C 0x0099 HandlePlayerAttributeRespon @0x100020814,
whose whole body is the 72-word block; it always loads into the hero, so only the hero's own
guid is answered. `.stats` and `/admin/character` show the computed values.

#### CharacterAttribute slots

[C] CharacterAttribute::read @0x10010a1fc (via Hero::LoadFromCharacterStatsPacket
@0x10010a1f0, Hero+0x8508) reads 72 u32 to the struct offsets below; it also derives two
floats that are not on the wire: +0x6c melee DPS = ((min+max)/2)/(speed/1000) of main hand
plus off hand, +0x98 ranged DPS. Readers: base page ChrBasePage::UpdateProperty @0x10019f268
(copy at page+8, SetCurAttr @0x1001a0780, labels _InitText @0x10019f080), ChrMeleePage
@0x1001a3400, ChrRangedPage @0x1001a54e8, ChrSpellPage @0x1001a6680, ChrDefensePage
@0x1001a1a28 (`re/data/dec_character_attribute.c`). f32 = the page formats the word as a float
(chances are 0..1, shown x100 %). Values shown with SetSWFAccPropText(.., true) @0x10036265c
use a highlight colour when bit 31 is set [C]; the server never sets it. Label column is [C]
unless marked; the value column is what the server sends.

| Slot | Offset | Meaning | Value sent |
|---|---|---|---|
| 0 | 0x00 | resource "Restore" (base page, MP line) | [I] 2 + Wis/5 (MP classes) + item 28 |
| 1 | 0x04 | HP "Restore" ("%s/%ds", HP line) | [I] 2 + Sta/10 + item 29 |
| 2 | 0x08 | Strength (0x158) | [I] base + item 11 |
| 3 | 0x0c | Agility (0x15a) | [I] base + item 12 |
| 4 | 0x10 | Stamina (0x159) | [I] base + item 13 |
| 5 | 0x14 | Wisdom (0x15b) | [I] base + item 14 |
| 6 | 0x18 | Armor (0x73; base page when page flag set, defence page) | col 54 + item 10 + [I] 2*Agi |
| 7, 8, 9 | 0x1c, 0x20, 0x24 | main hand damage min, max, attack time ms | slot 13 weapon cols 48/49/55, else [I] 1-2/2000 |
| 10, 11 | 0x28, 0x2c | [U] (main-hand extra line?) | 0 |
| 12 | 0x30 | [C] non-zero shows a second main-hand line; meaning [U] | 0 |
| 13, 14, 15 | 0x34, 0x38, 0x3c | off hand damage min, max, attack time ms | slot 14 weapon, else 0 |
| 16, 17, 18 | 0x40, 0x44, 0x48 | [U] | 0 |
| 19 | 0x4c | melee Attack power | [I] 2*Str + item 15 |
| 20 | 0x50 | f32 AP as DPS ("(x DPS)") | [I] AP/14 |
| 21, 22 | 0x54, 0x58 | hit level, f32 hit chance (melee and ranged page) | item 17, [I] chance |
| 23, 24 | 0x5c, 0x60 | crit level, f32 crit chance | item 18, [I] 5% + chance |
| 25, 26 | 0x64, 0x68 | haste level, f32 haste ratio | item 60, [I] chance |
| 27, 28, 29 | 0x70, 0x74, 0x78 | ranged damage min, max, attack time ms | slot 15 weapon, else 0 |
| 30, 31 | 0x7c, 0x80 | [U] | 0 |
| 32 | 0x84 | [C] non-zero shows a second ranged line; meaning [U] | 0 |
| 33 | 0x8c | [U] | 0 |
| 34 | 0x88 | f32 ranged hit chance | [I] same as slot 22 |
| 35, 36 | 0x90, 0x94 | ranged Attack power, f32 its DPS | [I] 2*Agi + item 16, /14 |
| 37..42 | 0x9c..0xb0 | Spell Power, six per-school icons ([I] order fire, frost, poison, energy, holy, shadow) | [I] Wis + item 24 + items 46..51 |
| 43 | 0xb4 | Healing power | [I] Wis + item 27 |
| 44, 45, 46 | 0xb8, 0xbc, 0xc0 | spell hit, crit, haste levels | items 25, 26, 61 |
| 47, 48, 49 | 0xc4, 0xc8, 0xcc | f32 spell hit, crit chance, haste ratio | [I] chances (crit +5%) |
| 50 | 0xd0 | f32 Physical mitigation | [I] armour curve |
| 51, 52, 53 | 0xd4, 0xd8, 0xdc | dodge, parry, block levels | items 22, 23, 20 |
| 54 | 0xe0 | Block value | item 21 |
| 55, 56, 57 | 0xe4, 0xe8, 0xec | f32 dodge, parry, block chance | [I] chances (dodge +5%) |
| 58..63 | 0xf0..0x104 | Resistance, six per-school icons ([I] order as items 3..8) | items 3..8 + item 9 |
| 64, 66, 68 | 0x108, 0x10c, 0x110 | talent tree skillset ids: tag_Talent::SetTalent @0x1001a07d8 (Spell_Skillset lookup) for 0x108 and 0x10c; 0x110 [I] third tree | 0 [U] |
| 65, 67, 69 | 0x114, 0x118, 0x11c | talent points shown "%d" for the trees above (0x11c [I]) | 0 [U] |
| 70 | 0x120 | Resilience | item 59 |
| 71 | 0x124 | f32 PVP damage reduction | [I] chance (cap 50%) |

Equipment slots 13/14/15 as main hand / off hand / ranged are [I] (protocol/item.py).
Not modelled: set bonuses, enchants/gems, buffs, talents, the bit-31 highlight; the original
rating conversions are [U] (WoW 2.x's are used, see "Balance"). Crocodile 807 still uses inferred level 6 / HP 183; its raw
column 8 (224) is unresolved. Use `.stats` or `.stats mob 807` to inspect.

### Balance (2026-10-23)

Where every combat number now comes from. [C data] = the game's own table values (no client
code reads them, so applying them is still [I]); [I] = fitted policy with the reason given.

- **No per-level hero table exists.** iOS tables.bin (297 tables), the APK's tables.bin (312) and
  conf.bin (315) were listed in full: only playercreateinfo carries (level-1) stats; neither the
  iOS binary nor the APK's libgame.so holds a level -> HP/XP array (scan for long increasing u32
  runs). ChrBasePage::UpdateProperty @0x10019f268 only displays what 0x0099 sends.
- **creature_proto columns** [I data, strong]: the table follows ArcEmu's creature_proto order:
  col 1 type (1 humanoid, 2 beast, 9 critter...), 3 rank, 4/5 level, 6 reaction, 7/8 HP, 9 mana,
  10 scale, 11 NPC flags, 12 attack ms, 14/15 melee damage, 16 ranged attack ms, 17/18 ranged
  damage, 19 respawn, 22 armour (unused so far), 53/54 money in copper. Evidence for 14/15 =
  damage and 53/54 = money: 14/15 is on 3399 of 3879 templates, spreads ~1.1x (a weapon), the
  level-2 Timber Wolf has 2-3 (WoW's own wolf), and level-70 trash 440-530 against level-70
  epic weapons of 120-236 DPS; 53/54 is on 77 % of hostile humanoids but 6 % of beasts and no
  critters (WoW's coin rule), spreads ~1.8x and repeats per level (778-1369 on 51 level-60
  elites), and the level-20 Knahswahs Executioner would otherwise one-shot any level-20 hero
  (1628-2042 against ~900 HP; 14/15 says 45-56). The 2026-10-22 build read 53/54 as damage with a
  stopgap boss cap; the cap is gone.
- **Creature damage per swing** [C data] col 14/15; medians: level 1 7, 10 20, 20 51, 40 208,
  60 366, 70 488 (open-world level-70 trash 3990 HP / 450-530); level-70 group elites (rank 2)
  20,552 HP / 3400-4100; level-70 dungeon bosses 1700-3100 (Leonhart 2877-3095, Lendoerl 67
  2543-2900 every 1.5 s); world bosses 2-5 M HP / 5000-12,500. Templates without 14/15 use the
  level median x the rank's data median: rank 1 x1.3, 2 x1.4, 3 x5.0, 4 x6.6, 5 x3.8.
- **Hero HP / MP** [I]: WoW 2.x conversions (10 HP per Stamina, 15 MP per Wisdom past 20),
  because the item budgets are WoW 2.x's [C data: a level-3 gem is +15 Str = +22 Sta = +30 AP =
  +18 spell power = +33 healing = +15 rating]. The per-level base is fitted to creature_proto: an
  unequipped hero has 0.9-1.5x a same-level normal's HP and takes 10-20 of its swings to die; MP holds
  ~4 rank-1 Fireballs (27 MP) at level 1 and 10-20 max-rank ones (462 MP) at 70. [U] potions and
  food are bigger than that (level-70 Arena Healing Potion 5110-6385 HP, food 10,000 HP / 15,000
  MP); they may have been tuned for PvP.
- **Ratings and armour** [I]: WoW 2.x rating table at 70 (hero_stats.RATING_70), (20 + L) / 90 of
  it below; WoW 2.x armour curve (hero_stats.armor_mitigation, attacker = hero level).
- **XP** [I] fitted to [C data] rewards: required = 120 L^2 + 200 L (320 at 1, 14,000 at 10,
  585,120 at 69); quests.tbl col 108 grows as ~6 L^2 (20 quests a level, as in WoW; all quests
  of 60-69 give 6.3 M against 5.0 M needed), the finder's dungeon_reward XP is a third to half a
  level (7400 for Knahswahs at 10). Kill XP = 45 + 5 L + 0.4 L^2, x2 for ranks 1-5 (WoW's elite
  rule), with the old level-difference rules.
- **Legend creatures** [C data]: 114 of the 132 hostile templates spawned in legend dungeons have
  a same-name twin at the legend level (60, or 70-73) with its own HP and damage (Knahswahs Bone
  Golem 800 HP / 13-16 -> 6856 / 525-630, the Executioner 2500 / 45-56 -> 100,000 / 2600-2700);
  `dungeon_mode.DungeonModes.twin`. The rest keep the [I] median-HP and damage-curve scaling.
- **Loot** [C data rows]: offline rolls over every spawned hostile template (200 kills each):
  trash 0.7-0.9 items a kill, 4-5 % with a Good+ gear piece, 15-28 % empty; elites (rank 1)
  1.4-1.6 items, ~50 % Good+; bosses 1.4-3.3 items, ~60 % Superior+, 11 % Epic at 60+; money from
  col 53/54. No change needed.
- **Headless check** (local server, play.py, 2026-10-23): a level-70 warrior in bot best gear
  (11,885 HP, 26,566 armour, 72 %) killed a level-70 Giant Woods Bear (3990 HP) with 13 auto
  attacks taking ~145 a swing, and took ~830 a swing from Leonhart (level-70 boss); a level-70
  mage in best gear (8135 HP, 10,610 MP) killed the bear with 3 Fireballs (~1890 each) and took
  ~440 a swing from it; Leonhart hit the mage for ~2600 a swing, which it survived 3 times.

### Existing prototype features

The Items page has **All items**, **Vanities**, and **Your bag** sections. Vanity
membership is structural: item class 4 with inventory types 23..26, rather than
an English name search. The supplied catalog contains 44 such items, including
some client test entries and missing names. Wings/back, head ornaments and
tail/accessory display fields are supported. The fourth effect slot's rendering
is still [U]; spawning/equipping that slot does not prove its visual effect.

Your bag lets you delete an entire stack or a selected count after a confirmation.
The game's existing discard action also works. In chat, `.bag` lists slots and
`.delete <bag slot> [count]` deletes a stack (or the requested quantity). Deletion
checks character ownership, current guid/slot pairing and count, and rejects
worn items. It commits before notifying the client. Deleted items do not replay
on login; freed bag slots are reused.

The skills/world part is an **experimental local prototype**:

- **Class spell kits and talents** (`spells.py`, `spellcast.py`, `talents.py`, data from
  `spell_data.py` -> `skills.json` beside gameplay.json). SpellInit carries the class kit: every
  line of the class's two talent trees that no talent teaches, at the highest rank for the
  hero's level ([I] rank r of n arrives at level 1 + (r-1)*69/(n-1)), plus Auto Attack; a line
  taught by a talent joins once that talent is learned (Warrior at 70 with all points spent:
  13 spells). Casts use spell_new and spell_effect data: cast time, cooldown and global
  cooldown (0x024F), cost, range, missile speed, damage/heal rolls, weapon and attack-power
  effects, area/chain targets, auras (0x02B6/0x02B8) with periodic ticks, stuns (creature AI
  pauses) and talent modifiers. Crits x1.5 from the hero's crit chance; no misses, resists or
  armour [I]. Talents: the client's Talent window (0x0293 -> 0x0294), one point per level from
  10 (field 65), tier/prerequisite rules from spell_talent; `.talents` lists them,
  `.talentreset` refunds (the client has no reset button). Level-ups teach new ranks (0x0257).
  Without skills.json the older three-starter prototype below is used.
- Login grants three real rank-one class spells plus basic attack (legacy prototype, without
  skills.json). Spell books are saved per character/class. The six primary and 36 shortcut slots can now
  carry spells/items, and native drag/drop bar edits persist.
- `.skills` lists supported spells. Select a creature and tap a skill, or use
  `.cast <id> [creature guid]`. Basic attack currently performs one hit per native
  start-attack request, not a complete sustained-auto-attack simulation.
- Event creatures: creature_proto col 64 [I data] is the creature's festival (tables/festival:
  1 Winter Solstice, 2 Anniversary, 509 Halloween, ...; 176 templates, 1587 spawn rows such as
  snowmen and event bosses). The client never reads the festival table ([C] GetTable<Festival>
  @0x100b2eba0 has no code callers), so [I policy] they spawn (wildlife and NPCs alike) only for
  festivals that are running: a date calendar plus config `active_festivals` (festivals.py,
  "Scripted content" below). gameplay.active_spawns.
- Nearby creatures are streamed from the shipped creature_spawns data at their native
  map positions. creature_proto col 6 [I data] is the reaction: 0 aggressive, 1 friendly
  (spawned as an ambient NPC, team 0), 2 passive (attackable, only fights back once hit:
  rabbits, Goblin Miner, Prairie Wolf). GM/test/script templates ("Elf Test",
  "cast_born_skill_npc", "...Judgement...", "#play sound", empty-model triggers) never spawn
  (gameplay.is_script_template). Details and evidence: docs/WORLD_AUDIT.md.
  Default visibility radius is 120, with at most 12 creatures per session.
- `.enemies` lists spawned creatures. `.mobs <name>` searches all extracted
  creature templates; `.mob <id>` places one five units beside your current hero.
  [I policy] When visibility is full, an explicit `.mob` removes the farthest
  visible creature before creating the requested one, keeping the same limit.
  Unknown IDs report an explanation without removing any existing creature.
- Training dummies: the 13 "Dummy" templates (784, 1040-1043 "Dummy 5..20", 1226, 2885-2887
  Phy/Mag/Boss, 3270, 3501 Little Dummy, 3643, 4275) spawn at their 44 shipped positions like
  wildlife (High Forest: 1226 near (-5, 57), three 784 near (-578, 142)). `.dummies` places all
  of them in an 8-unit circle around you, clearing other creatures and ignoring the local limit.
  [I policy] A dummy bottoms out at 1 HP (the target bar draws HP 0 like a full bar) for 3 s,
  then refills instead of dying
  (an instant refill hid the hit on the target bar). HP comes from creature_proto col 7
  uncapped up to 10M, so Dummy_Boss has 300000 and dummy 4275 has 500000.
- Casts have start/go/failure replies and update target HP. Each hit/heal also sends 0x0256
  SpellDamageLog (u64 attacker, u64 victim, u32 spell, i32 result, i32 amount, u64 source):
  result 0x14 = normal hit, 0x0e = heal ("+N"), 5/0xc/0x13 = crit; the client only draws the
  number when `source` is the hero (Unit::DisplayCombatLog @0x10014f0a4). HP reaching zero leaves
  a corpse (Loot below); natural spawns respawn at their spawn point (see Respawns and roaming).
  Manual creatures are session-only and never come back. A supported healing spell targets the hero.

- NPCs (`npcs.py`, wire in `protocol/npc.py`): 1,414 templates / 1,836 shipped spawns are
  non-hostile NPCs: creature_proto col 11 (the interaction flag word the client reads at
  creature+0x630) or col 56 (gossip String_Menu id) is non-zero, or the template starts/finishes
  a quest [I data]. They spawn at their shipped positions with team 0 (the hero's team, so the
  client will not attack them) and their col 11 flags, nearest first, within the same radius,
  at most `gameplay_max_npcs` (64; up to 122 NPC spawns lie within 120 units of each other).
  Friendly templates without flags (col 6 = 1: guards, monks, horses; 683 templates, 873 more
  spawns) spawn as ambient NPCs; interactive NPCs take the slots first and evict ambient ones.
- Talking: tap -> 0x0516 GossipHello -> 0x0517 (npc guid, col 56 String_Menu id). Options send
  0x0518 (guid, link, kind 1, current menu); [I] the next menu is current + link (true of every
  multi-option menu). Back (0x0519) re-shows the first text. Gossip scripts (teleports, kind 2)
  close the dialog: not implemented.
- Vendors (flag bit 2): 0x0324 HelloProfiteer -> 0x0329 ShowMerchandises. [C data] creature_proto
  col 55 lists each vendor's sell programs ("46,138," -> creature_machant_sell_program 46 and 138;
  384 of 390 vendors carry valid ids, non-vendors "0"); config `gameplay_vendor_programs`
  (`{"1272": [24]}`) overrides it per entry. Buy 0x0325 -> money (field 59) minus items col 8, item via
  `db.add_item` + 0x0094, 0x0326 OK. Sell 0x0327 -> whole stack removed (0x009C), money plus
  items col 9 x count, 0x0328 OK; col 6 bit 0 items are unsellable (client prices, [C]).
- Quests (`server/ocserver/quests.py`, wire in `protocol/quest.py`, data in
  `data/catalog/quests.json`). A quest giver is marked by its QuestStatus, not a creature flag:
  the client asks 0x0443 for every unit it adds (ObjectMgr::AddUnit) and 0x0454 answers
  1 low level / 3 in progress / 4 available ("!") / 6 ready to turn in ("?"). A non-zero status
  makes the quest an interaction option: alone, a tap sends 0x0442 GetQuests; with gossip or a
  vendor the client's NPC menu shows it. 0x0442 -> 0x0455 opens the quest dialog (offer,
  unfinished or complete text, money and reward items), or 0x0453 lists several quests first.
  Accept 0x0446 -> 0x0456 adds the log entry (slot 0..19) plus 0x0450 per creature to kill;
  kills send 0x044C (quest, objective, count), then 0x044F when everything is done. Turn in
  0x0447 -> 0x0458, reward items via `db.add_item` + 0x0094, money (field 59) and XP (0x00A1,
  same path and level cap as kill XP). Abandon 0x0448 -> 0x044B. The log is saved in
  `character_quests` (schema v6) and sent back on login inside the hero ObjectCreate.
  Collect objectives count matching items in the bag (re-checked every 3 s and before each quest
  action, 0x044D updates) and the items are taken at turn-in. [I policy] Quests using other
  objective columns (47..62) are not offered. Previous-quest (col 122) and min-level (col 4)
  gating, priority turn-in > offer > in progress. Quests an item starts (items col 75, the
  Letters of Introduction) are offered by their finisher while you carry the item.
- Crafting (professions): "The Apprentice" (quest 682, Mastoo 2262 at (-585, 5, 136), level 6)
  asks for 10 Grenadine (5204), 10 Poor Fur (5199) and 10 Bronze Mineral (5192) and gives the
  three Letters of Introduction. A letter makes its teacher offer the next quest: 683 Maythies
  (2122, garment), 684 Wakye (2123, leather), 685 Lonlken (2124, foundry). Turning that in with
  the handbook chosen teaches the profession at once: the handbook's use spell (items col 58,
  e.g. 1397 "Learn Primary Foundry") learns spells through "Learn Spell" effects (spell_effect
  col 7 == 10 -> col 11): Primary Foundry 1394 + recipe 1230, Primary Leather 1393 + 1110,
  Primary Garment 1392 + 964. The server sends 0x0257 SpellLearn per spell and sets hero field 68
  (m_values +0x110) to the profession type (0x17 foundry, 0x18 garment, 0x19 leather), which
  BusinessSkillData::BusinessSkillLearnState @0x1001e59c8 compares with the type of the spell a
  handbook requires (handbook col 19, e.g. Bronze Boots needs 1394). Field 77 (+0x134, skill vs
  the item's required skill) starts at 0 [I], rises by crafting (below) and can be set with
  `.profskill <n>` (saved, re-sent on login with field 68). A handbook's required skill is items
  col 111 (Bronze Boots 200, Bronze Longsword 350); the card prints it as "Primary Foundry 20",
  apparently /10 [I]. Checked in game: at 300 the Bronze Boots card shows BUY and buying works.
  Most of Lonlken's other handbooks also need a hero level (col 103: 30..88). Learned
  profession spells are re-sent on login.
  [I policy] one profession per hero; materials come from gathering (below) or `.spawn`.
- Handbooks and crafting (`server/ocserver/crafting.py`, data in the `handbooks` and `recipes`
  sections of quests.json). Using an item from the bag sends [C] C2S **0x031B**
  (CGameSession::SendUseItem @0x10004b568, from Hero::UseItem @0x100113354 via
  DlgItemInfo::SendUseItemRequest @0x100246238): `i32 slot, u64 item guid, SpellCastTarget`
  (SpellCastTarget::Write @0x1000f9cb8: `u32 mask, u64 guid, f32 x, y, z`). A handbook (items col
  58 use spell with Learn Spell effects, e.g. 5590 -> 1310 -> effect 1659 -> recipe 1231 "Bronze
  boot") is used if [I] the hero knows its profession spell (col 19) with the required skill
  (col 111) and the recipe is new: 0x009C/0x031C removes the handbook, 0x0257 teaches the recipe
  (saved). No reply to 0x031B is known; a refusal is only logged.
  Crafting is a spell cast [C]: DlgBusinessSkills' make button (ProductsGroup::onClicked
  @0x1001dfb74) calls Hero::CastSpell @0x10010f0bc with the recipe spell -> C2S 0x0247. The server
  answers 0x024A SpellStart (cast time spell_new col 16, 3 s for Bronze Boots), then takes the
  reagents, sends the product (0x0094) and 0x024B SpellGo, which reaches
  DlgBusinessSkills::onSpellSuccess @0x1001e551c through HandleSpellGo @0x10006a67c (success sound,
  list and level refresh). Failures send 0x0251 (-> onSpellFailed @0x1001e547c) with [I] code
  0x8005. Recipes are spell_creation rows [C] (BusinessSkillData::addItem @0x1001e0990 reads the
  spell's creation record: six reagent (entry, count) pairs, cols 1..12, product col 23; col 43 is
  the handbook, read by ProductsGroup::_updateMakeDetailText @0x1001de958). Bronze Boots 1231:
  4 Bronze Mineral 5192 + 2 x 5426 -> 5371. [I data] col 24 product count; cols 25 (10000), 41,
  42 are [U] and unused (crafts always succeed).
  Skill [I policy]: +10 (one point as the card shows it) per craft while field 77 is below the
  recipe's required skill + 200; [C] _updateMakeDetailText switches to its "no gain" text at that
  difference ([I] that the value it compares is col 111).
- Gathering (`server/ocserver/gathering.py`, wire in `protocol/staticobject.py`). Gather nodes are
  static objects [C]: 0x0094 with a guid whose high word is exactly 0x12 (HandleObjectCreate
  @0x100024140 -> ObjectServer::SpawnStaticObject @0x10012fb24). Body: the LocatableObject part as
  for creatures (map, u64, xyz, direction, u32 unit state; LoadFromCreatePacket @0x100122cc4), then
  StaticObject::LoadFromCreatePacket @0x100145c68: u32 entry (staticobject_proto), u32 display
  (staticobject_displayinfo: the model), u32 type, u32 spell, u8 interactive, u32 [U] (0), u32
  interaction range cm (0 -> 200), u32 gossip menu (type 11), u32 model variant (1), u32 state
  (1 = opened, not interactable), u8 physics, f32 scale xyz (SetScale @0x100145bc0). The client
  shows them within its enter range and snaps them to the ground (UpdateGround @0x100146f30).
  Tapping one [C] (Hero::StartInteractive @0x1001126f8): type 1 casts its spell, type 5 casts it
  too when nothing else applies; the gather spells need not be learned (Hero::CanCast
  @0x10011477c loads unknown spell prototypes). C2S 0x0247 carries the node guid; SendSpellCast
  @0x100068dcc calls LootPrizeRouting::SpellRequested @0x10004b7d0, which expects loot for an
  interactable static object when the spell has an immediate effect of type 5 ("Open Static
  Object"), so HandleLootPrizes @0x10004d32c accepts 0x0304 for that guid without a 0x0300 first.
  Server: 0x024A SpellStart (spell_new col 16: Gather Mine 2 = 3.5 s, Gather Normal 1 = 2 s),
  then 0x024B SpellGo and 0x0304 LootPrizes (stacks; money 0). Pickups (0x0301) put each stack in
  the bag (0x0094) and remove it from the window (0x0302); an emptied node gets 0x009F
  SOUpdateState state 1 (HandleSOUpdateState @0x100024594: "opening" animation, CanInteractive
  @0x100146d90 false) and 0x009C after 3 s. Refusals send 0x0251: 0x800a out of range, 0x8002 a wrong or emptied node.
  Where and what (since 2026-10-20, replacing invented nodes beside the hero): nodes grow only on
  the game's 1411 staticobject_spawns "Ore_Point" markers (proto 52; maps 1, 4, 6, 9, 19, 20, 23).
  The APK's zone_object gives each zone (zones id) a weighted pool of node protos and how many are
  up at once; zones col3 map and col4/6/8/10 the x-min/z-min/x-max/z-max box (this reading places
  every point in a pooled zone) [I data]. Tear Coast 71: 80 of 215 points, Bronze Metal 132 :
  Marcasite 167 = 21 : 49; Lesser zone 403 (map 1): 50 of 144, all Bronze Metal. Kinds come from
  staticobject_proto (col 1 type, col 3 display, col 12 spell, col 16 respawn s, col 17 range cm),
  yields from the APK's static-object loot (loot col2 = 3): Bronze Metal 2-4 Bronze Mineral 5192
  only, Marcasite 2-3 Marcasite 5193, Primal Iron 1-3 5194, ... (no node gives Flux 5426 or
  Grenadine 5204; those come from creature loot). The field is shared by the whole server
  (gathering.NodeField): an emptied node leaves after 3 s, and its kind's respawn time later the
  zone grows a new node on a random free point. Built by `game_data.build_gather` into
  server_tables.json `gather`. [I policy] anyone can gather (every start kit has Gathering); a hero
  with a profession gains +10 field 77 per gather while below 200. Poor Fur 5199 (leather) still
  drops from beasts for Primary Leather 1393 heroes (loot.py). `.node [ore|herb|<proto>]` places a
  private node 3 m away for testing. The nearest Ore_Point to the human start is ~208 m west
  (around (-205, 8, 39)).
  Try it: `.tele Edgar` (Sheriff Edgar 745 near the Fallen Leaf Tavern, High Forest map 1),
  accept "Wolves!" (quest 6), kill 5 Prairie Wolves (756, around (80, 8, -25)), return:
  74 XP, 240 money, Fading Scholar's Gloves and Dust-Covered Boots. Alex (732, at (24, 3, 4))
  offers "A Climate of Unrest" (quest 5): accept, then turn it in at Edgar.

- Death: "Revive from cemetery" sends 0x0501 (nearest graveyard); "Revive here" sends 0x002B
  SendRuneConsumptionRequest with u32 type 2, answered with 0x0502 at the death spot. The hero's
  0x0143 combat-off is sent on death so the client allows logout afterwards.
- `.tele <x> <y> <z>` / `.tele <name>` (nearest spawn of that NPC or creature) / `.tele home`
  move the hero on the current map via 0x0502 [I] with unchanged HP.
- Loot (`server/ocserver/loot.py`): a kill sends 0x0507 UnitDead and keeps the creature as a
  corpse for 60 s. Tapping it sends 0x0300 SendLootBody (u64 corpse, u8 open); the reply is 0x0304
  LootPrizes (u64 corpse, u32 money, u8 count <= 9, per item u64 + item body + u32). 0x0301
  SendPickupItem (u64 corpse, i32 slot) takes an item (0x0094 into the bag, 0x0302 removes it from
  the window); [I] a slot outside the item list takes the money. The iOS client has no loot
  tables; the Android 2.5.1 APK ships the server's (`server_tables.py`, data
  `server/data/catalog/server_tables.json`, see "Server tables from the APK" below). [C data rows,
  I application] A creature's loot_feature rows apply when its level is inside the feature's
  level range; each item rolls its own percent chance and count range (stacks, e.g. Poor Fur x1..3
  from a level-7 bear); the feature's drop limits then top up (chance-weighted) or trim the list.
  Quest items (any quest's collect objective) drop only while an active quest still needs them.
  Money is creature_proto col 53..54 in copper [I data] (until 2026-10-23 col 14..15, which is the
  swing damage: see "Balance"); humanoids carry it, beasts rarely, critters never. Creatures with
  no loot rows (198 of 1309 spawned hostile templates: rabbits, dummies, test templates) roll that
  money and an [I] 35% chance of one common item within 5 levels. Every kill logs
  `loot [table]` or `loot [invented]` with the contents. Headless check (2026-10-20, local server):
  a Timber Wolf 757 (level 2) dropped 2 copper + Broken Tooth Fragment 5953 (its "Beast_1" feature:
  5953 23%, 5959 5%, at least one), both picked up; 20,000 offline rolls give 5953 83%, 5959 18%,
  each "1~2" gear item ~0.5%, Young Lobo 0.02%.
- Hostile creatures fight back (`server/ocserver/combat.py`, `creature_ai_enabled`, default on).
  A wildlife creature aggroes when you damage it or come within 6 units, chases at speed 5
  (the hero moves at 7, so you can escape), stops at 3 units and swings every creature_proto
  col 12 ms for col 14..15 damage [C data] (`combat.creature_damage`; "Balance" below), shown as
  a swing plus a floating number over the hero.
  [I] Each swing rolls against the hero's defence (`combat.defend`, values from hero_stats, so
  gear counts): 5% miss, then dodge, parry and block chance, then armour mitigation
  (`hero_stats.armor_mitigation`, max 75%); a block takes off the block value. Avoided
  swings show the word (result codes 0 Miss, 1 Dodge, 2 Parry, 4 Block: [C] they map to
  strings 11..14; the words are [I] from the order in string.bin) and do no damage.
  It leashes home (and refills HP) past 40 units from its spawn or from you. Training dummies
  never aggro or move. At 0 HP the hero dies; after the death animation the client's revive
  box offers release, which revives you at full HP at the map spawn point (`spawn_x/y/z` on
  `spawn_map_id`, otherwise where you entered the map). Numbers are all [I] policy.
- Respawns and roaming (`gameplay.py`, `combat.py`): a killed natural spawn comes back at its
  creature_spawns position, with the same guid and full HP, after creature_proto col 19
  seconds [I data] (180 s for most creatures, 90 s for Prairie Wolf, 10 h+ for bosses; clamped to
  10 s..24 h, 180 s when missing), and only once its corpse is gone: the corpse stays lootable for
  60 s or the respawn time when that is shorter. The countdown is per session (logging out
  resets it). The `gameplay_max_creatures` limit keeps the nearest spawns: when a kill frees a
  slot a farther spawn may fill it, and the respawn then evicts that farther idle spawn [I]. An idle spawn whose creature_spawns col 7 is 1 [I data: wildlife rows] roams: after
  a 4-12 s pause it walks at speed 2.5 to a random point within col 27 units [I data, usually 4]
  of its spawn point, one 0x0096 move packet per leg (the client walks it there and idles on
  arrival). Aggro interrupts a leg; a leash returns it to its spawn point, not to where it was
  pulled. Movement type 0 (guards, vendors, scripted NPCs), GM `.mob` spawns and dummies stand
  still. Pauses and speed are [I].
- Patrols (`combat.py`, `server_tables.py`): a spawn whose creature_spawns col 26 names a patrol
  route [I data] walks the APK's way_points for it in order instead of roaming (704 hostile spawns;
  the 225 NPC spawns with routes stand still for now: NPCs have no movement tick). It pauses at a
  point for its col 9 ms (0, 5 s, 60 s, ...), loops where the route closes (809 of 921 routes) and
  turns back at the ends of an open one [I]. Pulled, it leashes from and evades back to where it was
  pulled, then carries on. Checked headless: Wandering Rogue spawn 4644 walked route 583
  (x 126.67 -> 117.9 -> 114.0 -> 118.29 -> 126.67) in order.
- Random item prefixes (`server_tables.roll_prefix/prefix_stats`, `loot.py`, schema v11
  `items.prefix`): gear that drops from the loot tables and has item_prefix rows (400 items,
  mostly quality 3..4) gets one of its prefixes at random. The item body carries it [C]: offset 8
  the prefix's String_Item id (the client shows "<item> of the Earth"), offset 56 a (stat type,
  value) pair count (at most 9) and the pairs, which Item::GetDesc @0x10011e274 adds to the
  tooltip's stat lines. The amounts are [I]: item level (col 16, at least 1) x 0.5 / 0.75 / 1.0 for
  Excellence / Polish / Epically, split over the prefix's stats (Dusty Squire's Boots, level 9,
  "of the Earth": Str +4). Equipped prefixes count in the hero's attributes. Mail and the auction
  house store only entry and count, so an item sent through them loses its prefix (follow-up).
- Rare spawns (`gameplay.refresh`, `server_tables.rare_spawn_present`): the APK's zone_creature
  spawns (rare mounts and pets: White Horse 60%, Black Destrier 5%, the "of the Dawn" bosses 5%)
  appear with their chance; when the roll fails they count as dead for one respawn time and roll
  again [I].
- Talent modifiers now compare the whole spell-group mask (spell_new col 44..47, see "Server tables
  from the APK"): before, only cols 44 and 46 were read, so 109 modifier ranks whose groups sit in
  cols 45/47 (Courage, Winter Sleep, Ring of Healing, ...) did nothing (235 -> 344 modifiers in the
  class kits).
- Quest phasing (`gameplay.shown`, `npcs.py`): creatures and NPCs in the APK's
  creature_visibleifquest appear only once quest col 1 is turned in and until quest col 2 is
  [I data, from the starter/finisher chains: Malin Daragon 3273 finishes 833 (until 833), 3158
  starts 834 (after 833, until 843), 3251 (after 843)]. Re-checked on the 3 s refresh; a hidden
  one in combat stays until it leaves combat.
- New characters (`session._apply_start_kit`): with gameplay on, the APK's playercreateinfo row
  for the race/class sets the start map and position (Humans and Elves on map 1 at the trainers
  beside the Dummy, 1.8 7.0 56.75; Orcs and Undead on map 7 West Land at -2639 32 100; Mendel on
  map 6), the starting gear (worn where the client's equip-slot rule puts it, potions and bread
  in the bag), spells (the class's four level-1 spells, which match our kits, plus Gathering,
  Auto Shoot, Traveler's Campfire, ...) and bars (Auto Attack, the class's first spell).
  Existing characters keep their position, bag, spells and bars. Level-1 Str/Agi/Sta/Wis come from
  the same rows for every character (`hero_stats.base_primary`, human warrior 20/15/20/10);
  the growth per level stays [I].
- Pathing (`navmesh.py`, `navmesh_build.py`, `combat.py`, data in `server/data/navmesh`, tests
  `test_pathing.py`): chase, evade (leash) and roam legs walk around walls, buildings and
  cliffs instead of through them.
  - Data [C data, I meaning]: each `world_split/<world>/effective_pc_base.bin` (a zip) ships
    `world/<world>/navmesh/<tx>_<ty>.nav`, one Recast/Detour tile per 64 x 64 units: magic
    'DNAV' (bytes "VAND"), version 4, a 96-byte header `<4s13i10f` (x, y, poly/vert/link/detail
    counts, walkableHeight 1.8, radius 0.1, climb 0.9, bmin, bmax, quant), then verts, 32-byte
    polys (6 verts, 6 neighbours: 0 wall, 0x8000 tile border, else index + 1), links, 8-byte
    detail meshes, detail verts/tris, BV tree. Every tile of every world parses to its exact
    file size. The client never reads them (no navmesh code or strings in ONHMClient; it walks
    on CPhysics/model_phy.bin and terrain heights), so they are the original server's walkable
    data. Coordinates are the game's (x, height, z) unchanged: the High Forest start point
    (-298.7, 8.0, 24.2) is on a polygon 8.0-8.8 high, and 95-100% of creature_spawns rows on
    land1, middle_land, west_land, city, eternal_frostlund and pirate_island lie on a polygon
    with the ground 0.3 (median) below the spawn height. Every polygon has flags 1 / area 0;
    no tile has off-mesh connections.
  - Regenerate: `python3 -I scripts/extract_navmesh.py` (about 75 s) rewrites
    `server/data/navmesh/<world>.onav` for every map_info world with creature spawns, plus
    `maps.json` (map_info id -> world; swamp_eye serves maps 15 and 16). `<world>.onav` is our
    format (xz-compressed; layout in navmesh.py): tiles merged, border edges joined the way
    Detour's connectExtLinks does, coordinates in 1/16 units, detail meshes kept (without them
    the ground is off by 1.7 units at p90). 26 worlds, 31 MB, land1 6.3 MB.
  - Runtime [I]: a map's mesh loads in a background thread the first time a creature moves on
    it (land1: 0.7 s, under 160 MB peak); until then, and on maps without data, legs stay straight.
    A* over polygons (4096-node cap; an unreachable goal gives the path to the nearest reachable
    polygon), then Detour's funnel for the corner points. Positions off the mesh snap to the
    nearest polygon within 4 units (else: straight line). The server keeps each creature's
    copy on the ground (detail-mesh height) as it advances.
  - Wire [C, U in game]: one 0x0096 per leg carries the path: n points (current position first,
    at most 32), the points, path index 1, destination = the last point. MoveBase::Update
    @0x1001253b8 walks point[index], moves the index on within 0.02 (x/z) and stops at the
    destination after the last point; SetOwnerMoveToPos @0x1001257f8 snaps each step to
    CPhysics::GetHeight probed from max(current Y, target Y) + 0.5, so the client does its own
    ground clamp. A two-point (straight) leg is still sent with n = 0 as before.
  - Chase: re-pathed each 0.5 s tick unless the hero moved less than 0.5, stopping 2.4 units
    short along the path. Roam: the random point snaps onto the mesh; a leg whose path is longer
    than 3 x the wander radius is skipped (pause, try again). Evade ends at the end of the path
    home even when home is off the mesh. Hero movement is not checked against the mesh.

**Not implemented:** collision-aware placement (spawns and `.mob` use their raw position), creature avoidance of each other,
spell-specific damage formulas, resources, full cooldown rules, auras/DoTs/AoEs,
cast cancellation, sustained auto attack, creature spells, corpse runs, quest items or
quest objectives other than kills.
Damage/healing is deliberately `10 + 2*hero_level` [I]. This is useful for validating
cast/target/health plumbing, not a claim of original gameplay balance. The client
may additionally enforce weapon/target requirements locally.

Physical device checks remain necessary: inspect vanity models, action bar icons,
spell visuals and creature models. Protocol tests do not establish rendering.

- Social (`server/ocserver/social.py`, wire in `protocol/chat.py` and `protocol/social.py`):
  chat now reaches other players. Speak/Yell/Local and expressions go to everyone on the same
  map (no distance check yet [I]), Global/Trade/Custom to everyone in the world; the sender gets
  the line back too, which is how the client shows its own messages. Whispers (type 2) find the
  target by guid or name (any case) and echo to the sender, who sees "To <name>"; an unknown or
  offline target gets "Player [X] does not exist." / "Player [X] is offline." from "System"
  (the client's own wording, string.bin 0x351/0x353). Team/Guild answer "You are not in a
  team/guild." The friends list (Add Friend by name, a player's portrait menu, or Delete) and
  ignore list are saved in `character_social` (schema v8): world entry sends 0x0522 with both
  lists, online friends show level, race/class and zone (extend data), friends get 0x051A when
  you enter or leave the world, and adding someone online opens their "X has added you as a
  friend. Add back?" box (0x0A77). An ignored player's chat and whispers don't reach you.
  Headless: `play.py --account aa Annie friend:Bobby 'whisper:Bobby:hi' 'chat:6:hello'` with a
  second play.py as Bobby (`wait:15`). Team chat (type 3) reaches the sender's group (see
  Groups), Guild chat (type 4) the guild's online members, Local (type 5) the sender's local
  channel (below).
- Guilds (`server/ocserver/guilds.py`, wire and every layout in `protocol/guild.py`, tests
  `test_guilds.py`; tables `guilds` / `guild_members`, created by the module): the Guild Manager
  NPCs (2393/2394) sell the Guild Stone (item 3800, 5 gold) [C data]; creating (0x0856 -> 0x0857)
  uses it up. The creator is Guild Master; master and administrators invite online players
  (0x085A -> 0x085D "X invites you to join Y" -> 0x085C accept/decline -> 0x085E/0x085F and
  "X has joined the guild." in the Guild channel), kick (0x0860 -> 0x0861 "You have been kicked
  out" to the kicked), change ranks (0x0862; ranks 0 master, 1 administrator, 2 member, 3 new
  member; handing over mastership demotes the master to administrator), and set the notice
  (0x086C, "Guild Notice: ..." to everyone); the master renames ranks (0x086A); remarks 0x0864.
  A master who leaves (0x0858) hands the guild to the highest rank, longest member [I]; the last
  one out disbands it. 0x0868 (sent right after character select) answers the member list
  0x0869, which also gives the client its guild id (Hero+0x2b40). Guild names show under heroes'
  names: the ObjectCreate's second str16 (Player+0xe8) and 0x0232 when it changes, plus field
  0x42 = guild id. Party bots wear their master's guild name and list as online New Members.
  `.guild create <name>` (GM, no stone), `.guild leave`, `.guild`. Unknown: which client code
  opens the create dialog once the stone is used (the client sends a plain 0x031B for it), the
  11 u32 in the guild block and two member fields (sent as 0).
- Local channels (`server/ocserver/channels.py`): the client joins the local channel of its top
  zone itself (0x0886 str16 zone id, 0x0888 to leave the old one); the server echoes 0x0887/0x0889
  ("Joined Channel <zone>"). Local chat reaches the same channel on the same map, or the whole map
  for a hero without one [I]. Chat tab settings 0x0423 are answered 0x0424 (the client only logs
  it) and kept for the session; tapping a name in chat (0x0425) gets the card 0x0426 (name, gender,
  class, level, guild); 0x0414 voice chat is logged only.
- Titles (`server/ocserver/titles.py`, tables `character_titles` / `character_title_current`,
  names in `server/data/catalog/titles.json` from the `title` table + String_Title_en): 0x089A
  lists the owned titles (0x089B), 0x089C shows one the hero owns (0x089D to the hero and the
  map; the ObjectCreate carries it too), a new one sends 0x089E "You have gained this Title".
  Achievements grant titles (achievements.py, below); `.title add <id>` (GM) grants one directly;
  `.title`, `.title <id>`.
- Groups (`server/ocserver/groups.py`, wire in `protocol/team.py`, tests `test_groups.py`):
  the client calls parties teams. Invite by name or guid (C2S 0x0406) -> the target gets 0x0407
  ("%s invites you to join a team.") and the inviter 0x0413 ("Invite was successfully sent.");
  yes/no is 0x0408. Accepting sends 0x0410 TeamCreate (leader, loot method/quality, every member
  including yourself) to both; later joiners get 0x0410 and the others 0x040C ("%s joined this
  team."). Leave 0x040A, kick 0x040D, pass the lead 0x040E, loot method 0x0404 / quality 0x0405
  are answered with 0x040B TeamMemberQuit (u8 1 = kicked), 0x0412 TeamDisband (u8 1 = "You have
  been kicked off the team", 0 = "Team has been disbanded.") and 0x0411 TeamUpdate (mask: leader,
  loot method, loot quality, member states). The party frames (DlgTeam) read each mate's HP/power
  percent from the member state while the mate's unit is not visible (players don't see each
  other's models yet), so every 2 s the members whose level/HP/power/map/position changed go out
  in one 0x0411. Rules [I]: four members (three mate frames), only the leader invites, kicks and
  changes settings, errors in chat with the client's own strings ("Team is full", "Player already
  has a team", "Not the team leader", ...). Logging out leaves you in the group shown offline;
  logging back in re-sends it; a group with nobody online or one member left disbands.
  Member record fields that are [U]/[I]: race and gender bytes, two u32 after them, the level byte
  and one u32 before the position (see the module docstring). Shared kills [I]: members on the
  same map and instance within 60 m of the killer share the XP (`progression.group_kill_xp`: each
  gets their own kill_xp x (1 + 0.1 x (n - 1)) / n, 55% each for a pair), and their copy of the
  creature (natural spawns have the same guid for everyone) dies with it and shows the same
  corpse, whose money and items go to whoever takes them first (free for all; the loot method is
  stored and broadcast but not applied yet). Headless: `play.py ... Bob wait:3 accept wait:5`
  beside `play.py ... Ann invite:Bob` (also `leave`, `kick:GUID`, `leader:GUID`; 0x0410/0x0411 are
  decoded). **Not yet checked in the real client**: the invite box, the party frames, the
  leader crown, the minimap dots and the team settings window (DlgTeamSetting).
- Dungeon instances (`server/ocserver/instances.py`, tests `test_groups.py`): a map change is
  0x0050 CharacterLeaveMapResp (client deletes every object) then 0x004D CharacterLoadMap; the
  client answers 0x004E and the session re-enters as at login (hero, bag, spells, creatures of
  the new map). The hero ObjectCreate carries the instance id (the u64 after the map,
  LocatableObject +0x108), as does each team member state. Dungeons come from map_info (type 2,
  4 players: col 4 min level, col 5-7 inside, col 8-10 outside on parent map col 11) snapped to
  the teleport_spot rows their triggers lead to (`DUNGEONS`; Field trials 31 is a one-player
  trial off Frostlund). Entrances and exits are the game's own area triggers (see Travel below):
  walking into one enters the dungeon (level-gated by map_info col 4) or leaves it. A group
  shares one instance per dungeon (alone, you get your own); inside, every non-NPC spawn of the map appears (minus script helpers, the
  12-creature limit still applies) and kills stay dead for the whole instance; it resets 60 s
  after the last player leaves (or at once with the team window's reset, 0x0689 -> 0x068A).
  Leaving or logging out inside puts you at the entrance. GM: `.dungeon` lists, `.dungeon <id or
  name>` enters your (group's) instance, `.dungeon leave`, `.dungeon entrance <id>` stands you at
  its entrance. Checked in the real client: loading a dungeon map mid-game and coming back.
  **Not yet checked in the real client**: walking into the visible portals (travel.py);
  dungeon creatures (scripted bosses have no AI here).
- Travel (`server/ocserver/travel.py`, data `data/catalog/travel.json` from
  `game_data.build_travel`, tests `test_travel.py`; every address in the module docstring):
  * Area triggers [C data]: staticobject_proto type 102 objects are invisible triggers; their
    spawns (staticobject_spawns col 15 = radius) sit on the scene's portals. 51 of them move the
    hero (to main city / to highforest, Under Realm <-> Frostlund, moor <-> temple, every dungeon
    entrance and exit, the Palace well, Caligula's king, Eidolon's scenes, the Amusement Park);
    the rest are quest/race/script triggers. Their scripts (proto col 8 -> the APK `scripts`
    table, graphml files) are not shipped, so `TRIGGER_SPOTS` pairs each with the teleport_spot
    of the same name / map pair [I]. The client never reports them (SendActiveTrigger has no
    callers), so the server fires one when the hero steps inside its radius (and within 10 m
    vertically); arriving, logging in or teleporting inside one does not fire it. A spot on a
    dungeon map enters its instance, one on the dungeon's own map moves you inside it, others
    leave it. Eidolon's Horizon and Pirate Island have no entrance trigger (only an exit and a
    stone): a 4 m one on their outside point stands in [I].
  * Teleporters [C]: creatures with flag 0x2000000 (56 "X Teleporter" templates, 55 spawned)
    open the area map in teleport mode; each zone's stop is the teleport_spot with col 7 = 0 inside it. Tapping a
    zone sends 0x022F (stop of your zone, stop of the zone), the server answers 0x0230 (from, to,
    copper) and the client asks "Are you sure you want to go to %s? It will cost you %s."; yes
    sends 0x0231 and the server charges and moves you (same map: 0x0502; other map: 0x0050 +
    0x004D). Price: the cheapest t_bus_route path, legs summed (col 3) [I]; free while the bag
    holds the col 4 item 7559 One-Month Teleport Pass [I]. A teleporter must stand within 15 m.
  * Gossip teleports: only the Orc Teleporter 1879 (West Land) uses gossip script links
    (0x0518 kind 2): Tear Coast / Swamp of Wyrms / Great Desert go to spots 4 / 5 / 21 [I].
  * Summoning stones [C]: 12 type-105 "callstone" objects beside dungeon entrances (jail_stone,
    swamp_stone, ...; server-spawned static objects, guid 0x12 << 32 | 0x400000 + spawn id).
    Tapping one opens DlgSummon with the team; summoning casts the stone's spell (proto col 12,
    effect 37 "Summon Team Member", col 11 the lowest level) at a member or 0 for all. Each member
    gets 0x068B "<name> summons you to <zone>." and answers 0x068C; 0x068D tells the caster (code
    0 answered, 0xa003 refused, 0xa017 level too low). Accepting puts you beside the stone.
  * GM: `.travel` lists the triggers on your map, `.travel <spot id or name>` goes to a spot.
    Headless: `play.py ... walk:X:Y:Z`, `bus:FROM:TO`, `busok:FROM:TO`, `summonok`/`summonno`,
    `gossip:GUID:LINK`.
- Mail (`server/ocserver/mail.py`, wire in `protocol/mail.py`, tests `test_mail.py`): letters
  between characters, online or offline, saved in `character_mail` (schema v9). All requests are
  C2S 0x050E and all replies S2C 0x050F with a sub-op first (MailSystem::HandleMailPacket
  @0x10015ec34): list (0), open (1), write (2), take attachment (5), delete (6), take money (7),
  return (11). Sending checks the recipient exists ("Send failed. The character doesn't exist."),
  their mailbox has room (20 letters, the most the client lists: "...mailbox is full") and the
  money ("Not enough money."); the money and up to 5 attached stacks (or part of one) leave the
  sender at once. An online recipient gets the new-mail notice (sub-op 8 [I]). Opening a letter
  shows From, subject, body, "Time left" (30 days [I]), money and the attachments (sent as
  entry + count, kind 0); the take button takes them all, money with its own button. Return
  sends a letter back once (the button is lit only for player letters not yet returned);
  expired letters holding money or items go back to the sender, others are deleted [I].
  Delete is refused by the client while money/items remain unless the player confirms.
  Headless: `play.py --account aa Ann 'say:.spawn 5192 10' 'say:.money 500'
  'mail:Bob:Ore:4 bronze:120:5192x4'`, then as Bob `mails read:last take:last` (`return:last`,
  `delmail:last`). Not checked in the real client yet. Unknown: list entry +0x3c, content words
  0x18/0x1a/0x1b/0x27..0x30 (sent as 0), the 0x050E list flag, system letters (types 1..10).
- Auction house (`server/ocserver/auction.py`, wire in `protocol/auction.py` with every address,
  tests `test_auction.py`): auctions saved in `auctions` (schema v10). Tapping an auctioneer
  (creature flag bit 21: templates 2298, 2306, 2451, 2467, 2468; map 1 has 2298 at
  -2162 26 56) sends C2S 0x0806 and the server opens DlgAuction with S2C 0x0811 when one is in
  range [C]. Tabs: Bid (browse), Auction (sell), Bid list (your bids), Auction list (your
  auctions). Everything is one query, C2S 0x0800: six (code, value) filter pairs (2/3 level
  range, 4 quality, 11/12 category/subcategory, 7 seller, 8 bidder, 10 auction id), sort key,
  offset, count 25, ascending [C]; the answer 0x080C is total + rows (id, price, buyout, seconds
  left, bidder, names, then the item's ObjectCreate body) [C, some row words I]. Selling
  (0x0801: item guid, count, start, buyout, 12/24/48 h, category) takes the stack out of the
  bag; there is no deposit (the client has no field for one) [C]. Bid (0x0803) must be at least
  the client's own minimum (start, else max(bid*1.1, bid+100), capped at the buyout) [C]; the
  previous bidder gets their money back by mail and a "bid failed" line (0x080B 0x1f9).
  Buyout (0x0804) or a bid reaching the buyout sells at once. Cancel (0x0802) only while
  nobody has bid ("Someone has bid on this item; auction cannot be canceled.") [C]. Expired
  auctions go to the highest bidder, else back to the seller; checked at server start, every
  30 s and before each query [I]. All payouts go by mail from "Auction House" with the client's
  own letter subjects (BID WON!, BID LOST!, AUCTION SOLD!, AUCTION TIMEOUT!, AUCTION CANCELED!,
  PURCHASE SUCCESSFUL!) as normal letters with Return off; the seller gets the price minus a
  5% commission ([C data] String_Mail 516) and an "auctioned successfully" line (0x1fa) if
  online. Result codes (0x080D..0x0810): 1 ok, 0 "Auction data has been updated.", bid -1
  "You have already bid on this item." [C]. Headless: `play.py Seller 'say:.spawn 5192 6'
  'ahsell:5192:150:900:12:4' ahmine`, then `play.py Buyer 'say:.money 5000' ahbrowse
  ahbid:last ahbuy:last mails take:last`; `ah` taps an auctioneer (stand next to one).
  Sort keys: 4 Quality, 2 Level, 1 Remaining time, 7 Auctioneer, 5 Present price [C + header
  text seen in game]. [I]: quality/level filters
  against item columns 5/16; row words 1..4, 7 and the two names. [U]: row words 8, 11, 12 and
  the trailing u32; the system-letter parameter format (types 1..10), so auction letters are
  plain text.

### PvP: duels, arena, weekly leaderboards

Code: `pvp.py` (fighters, hostility, duels, PvP-zone flag), `arena.py` (queue, matches, ratings, top
lists), `leaderboard.py` (weekly tournaments), wire layouts with client addresses in
`protocol/pvp.py`, tests `test_pvp.py`. UI strings below are string.bin `strings/en.bar` ids.

- How a player becomes attackable [C]: Unit::CanAttack @0x10014ebec allows a unit of another team
  (Unit+0x3b8); Hero::IsHostile @0x100118e84 also treats a team >= 4 as hostile, and the duel
  opponent when both have update field 0x43 bit 8. The team is changed live with S2C 0x009B
  ChangeFaction (u64 guid, u32 team). [I] In a fight every enemy gets team 5 on the hero's client,
  and 0 again afterwards. Server side each enemy sits in the hero's creature list as a `pvp.Proxy`,
  so the hero's spells, ranges and party bots work unchanged (Gameplay.hit hands the hit to the
  fight; the creature AI skips proxies). Hits between fighters land at half their creature value
  (`pvp.PVP_DAMAGE`).
- Opponents: another player in view (target them, Duel: 0x0197 question / 0x0198 answer, see
  "Players see each other"), your own party bot, or a bot team in the arena (one player per match).
- Duels [C packets, I rules]: 0x0196 -> a party bot accepts after 1 s -> 0x019A (flag between the
  two; "It will start in 5 seconds") -> 0x019C start. The loser stops at 1 HP: 0x019D end and
  0x01A1 "<winner> just defeated <loser> in a duel!". Leaving the 40 m duel area (the client sends
  0x019F), the map or the game loses; 3 minutes at most.
- Arena [C packets, I rules]: types 0 = 2v2, 1 = 3v3, 2 = 4v4 (strings 0x421..0x423; the PvP window
  offers 0 and 2). Join 0x081C -> 0x081D; 3 s later 0x0824 EnterMapConfirm, which the client answers
  itself (0x0812). Your team is you + your party bots, filled to the type's size with temporary
  bots; the other team is the same classes as server bots of the other side's races at your
  level. Maps 10 Eristar Ruin, 11 Street, 12 Westwood (map_info col 2 = 3; 27/28 have scripted
  level-70 creatures): red start staticobject 141, blue 142. 0x0821 lists both teams, 0x0823
  counts 10 s down, then the other team turns hostile. A team loses when everyone is down or its
  player is; after 5 minutes more HP left wins. 0x0820 result (winners first), then the client's
  0x0814 (after its result window, or Give up = a loss) takes you back where you queued.
  Ratings: Elo K 32 from 1500 per arena type with wins/draws/losses; arena points 15 a win, 5 a
  loss, cap 1500 (tables `arena_ratings`, `arena_points`, made on first use). Top list 0x0818 ->
  0x0819 and search 0x081A -> 0x081B from those; 0x0816 -> 0x0817 shows your mode and records.
- Weekly tournaments 0x0A70/0x0A72/0x0A74 [C names]: 0 Dungeon, 1 Daily Quest, 2 Honor, 3 Epic
  Loot, 4 Treasure, 5 Arena Point, 6 Attraction, 8 Arena. Weeks start Monday 00:00 UTC [I]; table
  `tournament_scores`. The arena fills 8 (kills) and 5 (points); other systems can add with
  `leaderboard.add(db, board, character_guid, amount)`. No rewards yet.
- Headless: `play.py ... 'say:.bot add monk' duel:bot wait:8` and `play.py ... arena:0 wait:45
  giveup arenadata toplist:0 board:8`.
### Players see each other

Code: `visibility.py` (registered last in `session.py`; it wraps the movement, map-loaded, select and
logout handlers and the session's `send`/`close`), tests `test_visibility.py`.

- [C] A 0x0094 ObjectCreate with another hero's 0x20a guid builds a Player (ObjectServer::SpawnUnit
  @0x10012f848) from the same body as the hero's (world.build_hero_object_create), as for party bots.
  Fields sent: level, race, class, gender, HP/resource, speeds, looks, guild, PvP flags; never money or XP.
- [C] Movement: the client's MoveInfo (C2S 0x0223..0x022c, u64 guid first) is forwarded unchanged with
  the same opcode; HandlePlayerMovement @0x100062a80 reads it with MoveInfo::init and calls
  Player::PredictMove (0x022a/0x022b select its turn modes).
- Relayed from the hero's own packets to everyone who sees it: 0x009E (public fields only), 0x024A/0x024B
  casts, 0x0507 death, 0x0502 revive, 0x0142/0x0143 combat state, 0x0232 guild name, 0x0315 equipment
  (without the hero-only stats block).
- [I] Same map and instance (dungeon or arena copy) within 100 m appear, beyond 120 m disappear
  (0x009C); range is checked on every movement packet. A map change (0x004D), back to select, logout
  and disconnect remove the hero for the others.
- Not yet: party bots are only shown to their master (other players don't see them); a dead hero is
  created alive for a player who walks up later; arena matches still take one player.
- Headless: two `play.py` at once, e.g. `--account bob --create 1 Bob wait:4 duelok:last wait:16` and
  `--account ann --create 1 Ann walk:3:7:57.5 duel:bot wait:8 cast:10258:20a00000001 wait:2`
  (`duel:bot` picks the other player once seen; play.py prints other players' 0x0094 and moves).

### World bots: roaming players in every zone

Code: `world_bots.py` (wraps 0x004E, `send` and `close` in `session.py`, before visibility), data
`data/catalog/world_zones.json` (`python3 scripts/build_world_zones.py`), GM `.worldbots`, tests
`test_world_bots.py`.

- [C data] Zones: the client's `zones` table, top-level rows (col 2 parent -1) of the open-world maps
  1, 4, 6, 7, 13, 20, 23 with their x/z box (col 4/6/8/10) and name (String_Zones_en). 13 zones have
  wildlife: Tear Coast 10-20, Swamp of Wyrms 20-33, Arcadian Forest 2-70 (Fallen Leaf start area up to
  the level-70 Arcadian spots), The Great Desert 41-58, Sinskaald Rift 50-60, The Whispering Islands
  30-70, Camp of Awakening 3-4, Under Realm 60-70, Mendel Village 1-3, Tanned Land 1-6, Greenmont 1-70,
  Hanging Gardens 56-59, Eternal Frostlund 65-70. Range = 10th..90th percentile of the zone's creature
  levels (creature_proto col 4; no NPCs, bosses or script templates), widened by its quest givers'
  quest levels. Hunting spots: 70 m cells with 3+ creatures, at their median level; hubs: quest
  givers and vendors (creature_proto col 55) within 45 m of one another. Every point is on the navmesh.
- [I] Population: per zone 0.12 x its hunting spots (spots of level 12 or less count 3x), at least 4
  (`world_bots_density`, `world_bots_per_zone`; `world_bots_enabled` is off in `Config` and on in
  `config.windows.json` and `local_server.sh`): 222 bots, the four classes in turn, any race and gender,
  player-like names (never a real hero's). Level: a hunting spot's level -2..+1. The zones fill one per
  tick after the first hero enters a map (that hero's map first).
- [I] A world bot is a `bots.Bot` (gear by level incl. the epic sets, hero stats, the class spellbook,
  MoveInfo runs, casts, potions, sitting, death) whose master is a `Crowd`: its sends go to every hero
  within 100 m (gone past 120 m, on a map load or logout), as visibility.py shows heroes. Its guid is a
  bot guid, so invites, trades and the bot menus ignore it: it never joins a group.
- [I] Life: hunting spots near its level (nearer ones likelier), quest hubs, a vendor town now and then
  or after 25 kills; mounted (a horse-speed mount, 0x0900/0x0901) from level 20 on trips over 150 m;
  sits to rest under half HP/mana; drinks a healing potion under 30 %; revives 20-40 s after dying;
  logs out after 30-90 min (while unseen) for a new one. Unseen bots coast every 5 s: no packets, no
  path search.
- [I] Fighting: creatures are per hero here, so the bot fights the copies of one creature in every
  watching hero's world: they get ai `world` (CreatureAI leaves them be), run at the bot once hit,
  swing at it (0x013E), lose HP (0x009E) to its spells and die (0x0507, removed 6 s later, back after
  their respawn time). No XP, loot or quest credit for anyone. The bot only takes an idle, full-HP
  creature 4 below to 2 above its level, more than 30 m from every hero, not a hero's target, not a
  kill objective of a watching hero and not dropping a quest item one needs; a hero who hits it takes
  it over; a creature the bot gives up or dies to evades home. A hero's world holds its 12 nearest
  creatures, so a hunting bot with nothing free sometimes brings in a free spawn point's creature near
  itself (same rules; never rare or quest spawns).
- Headless (local server, play.py): a new level-1 hero at the Fallen Leaf start sees level 2-6 bots
  run about, cast at Goblin Miners and Prairie Wolves, take their swings and kill them; at level 25 in
  Swamp of Wyrms the nearest bots are 20-28. Not checked in the client yet.

### Character services and daily systems
`services.py`, wire `protocol/services.py` (every layout with its [C] address; the cached decompiles
are in `re/data/dec/`), tests `test_services.py`. Message texts are string.bin `strings/en.bar`
(u32 count at 0x1e, then that many u32 offsets, NUL-terminated UTF-8 after the table).
- **Daily / repeatable quests** (quests.tbl col 14 flag 2 / 4, quests.py): a daily counts as turned
  in only on the server-local day it was (`character_flags` key `daily:<id>`); a repeatable never
  does, so its giver offers it again at once. Taking one again replaces its old row.
- **Rename**: 0x0041 from character select (free) and 0x0057 in game (10 Hero Emblems [I]) ->
  0x0042 u32 (0 ok). Names 2..16 characters, no spaces, unique. The client says it applies at the
  next login.
- **Appearance**: 0x0A02 -> 0x0A03 prices (race 20, look 5, `OWP1` + gender 10 emblems [I]); the
  client opens its appearance scene; 0x0A04 (race, gender, 5 looks, u32 [U]) charges the client's own
  rule (race > gender > look) and saves race/gender/appearance -> 0x0A05 0x500d (the client asks
  to log out to see it), 0x1002 not enough emblems.
- **No runes** (owner rule): rune prices are paid in Hero Emblems (10946), one per rune [I].
- **Daily login bonus**: first world entry of the day at level 5+: login streak 1..7 (reset on a
  missed day, back to 1 after 7), reward from the client's daily_bonus table (`daily_bonus.json`,
  one pool item per streak cycle) into the bag or the mailbox, then 0x0A01 (days + items) fills
  DlgDailyBonus.
- **Exchange codes** (`exchange_codes.json`, e.g. WELCOME): once per account, reward by mail ->
  0x0A5C 6000; unknown 0, expired 1, not started 2, used 3.
- **VIP quests**: no VIP status yet, so 0x0ACC lists none and 0x0ACE answers VIP level 0.
- **Quest sharing**: 0x0449 -> each other player in the group gets 0x045A (Accept/Decline box);
  their 0x044A adds the quest under their own rules; 0x0452 tells both sides (accepted, refused,
  level, prior quest, finished, log full...). Bots are skipped.
- **Aura cancel** 0x02B5 removes the buff (icon and modifiers; periodic ticks already queued still
  run). **Sitting** 0x0500 -> 0x0503 to the hero and players on the map. **SOS / Auto-Break Away**
  0x0513: nearest graveyard, 300 s cooldown (0x0514). **Report** 0x051D -> 0x051E (0 + a GM letter,
  2 = no such character). **Inspect** 0x0508 -> 0x0509 worn items + CharacterAttribute of a
  player or a party bot (DlgWatching). **Tab target** 0x0139 -> 0x0144: the next living creature
  within 30 m, nearest first. **Tutorial / character options** (0x050C, 0x0525) are stored in
  `character_flags`; no S2C answer exists. 0x0A06, 0x0AB0, 0x0AB2 (empty client handlers) and
  0x0011 track events are accepted silently.
- **Talents**: 0x0297 TalentQuery is answered only for the hero: its reply (0x0298) loads into the
  hero's own talent state (_LoadTalent on the hero), so another player's block would overwrite it.

### Scripted content: festivals, achievements, mounts, talent presets, air autorun

Modules `festivals.py`, `achievements.py`, `mounts.py`, `talent_presets.py`, `airborne.py` (wire
layouts and client addresses in each docstring), data `achievements.json` / `mounts.json` from
`python3 -m ocserver.content_data --assets <ONHMAssets> --out data/catalog`, tests
`test_scripted_content.py`. Checked headless (local server, play.py); not yet in the client.
- **Festivals** [C] the client has no festival packet and never reads the `festival` table; a
  festival is only its creatures (creature_proto col 64). [I] A calendar runs them by date
  (Halloween 20 Oct - 2 Nov then Post-Halloween to 10 Nov; Winter Solstice 15 Dec - 5 Jan; Christmas
  boss 20-31 Dec; Valentine 10-17 Feb; Anniversary 25 Jun - 10 Jul; Amusement Park 15 Jul - 20 Aug;
  Summer ending 25 Aug - 5 Sep; Easter +-7 days; Spring Festival, Dragon Boat/Duanwu, QiXi, Mid
  Autumn by a table of lunar dates to 2032). Config `active_festivals` adds ids, `"festival_calendar":
  false` turns the calendar off, `.festival on|off <id>` (GM) overrides one until a restart. A hero
  gets the festivals of the moment of each map load. The summer mini-games (501, 502, 504) run
  1 Aug - 5 Sep [I]. Off: black market merchants (11, 515), EP1/default/test (3, 13, 505, 514), 5,
  511, 513. GM: `.festival start|stop <name or id>` (race, quiz, qixi, rush, midautumn, halloween...),
  `.festival games`, `.festival rush` (a Boss Rush now), `.festival reset` (quiz cooldowns).
- **Festival mini-games** (`festival_games.py`, data `festival_games.json` from `python3 -m
  ocserver.festival_data --assets <ONHMAssets> --apk-tables <apk tables.bin> --out data/catalog`,
  tests `test_festival_games.py`, smoke `festival-race`). The original server ran them from graphml
  scripts that were never shipped; what each script did is [I] from its name and the menus.
  - *Run Quickly* (501, Franky, Greenmont): daily timed race "Run Quickly!!" 500002, 120 s [I data:
    quests col 13]: visit Braund, Debrinia, Flying Jack (trigger objectives on NPCs, `npc_triggers`,
    counted on 0x0516 hello; 0x0450 marks them as creatures) and turn in at Franky; the log carries
    the timer (QuestLog +0x3b4 limit, +0xc4 seconds gone [U which the log draws]); time out: [C]
    0x0459 QuestFailed (u32 slot, u32 0) then 0x044B, so it can be retaken; a relog loses the race.
    Horsewhip + halter + saddle (event drops) trade at Franky for the Run Quickly!! item.
  - *Wisdom Questions* (502, Smart Emily) and the *Mid-Autumn quiz* (507, Smart Amy; her festival
    column says 514 test, `gameplay.FESTIVAL_OF`): the questions are the client's own chat menus
    (`<random>`/`<randomtext>` drawn by the client); [C] HyperlinkCallback sends a link's script
    slots (kind 2) before its menu link (kind 1). answer_begin 854 starts it, sets the 3 h
    cooldown (table `character_festival_cooldowns`) and shows Erudite's Sigil 6643 (0x02B6; the root
    menu's has_aura); answer_close / wisdom_answer_right1..3 end it: N right = N cards of summer
    wisdom certificate + 1 O&C knowledge card box [I]. Mid-Autumn: sigil 516143 1 h, all three
    right (midautumn_quiz_win) = Gift bag (mid autumn). A result without a begin pays nothing.
  - *QiXi* (503): "Fight for love" 500007: Weave girl's link makes her follow the hero to the
    Cowboy (navmesh, 7 m/s); halfway a Dark Killer's Phantom attacks; she counts the objective
    within 8 m of the Cowboy; > 60 m from the hero fails it.
  - *Boss Rush* (504): the four Gold Burning Horns (rank 4) at the judgement_1..4 spawners (2 in
    Eternal Frostlund, 2 in the Under Realm) are held out of the spawn lists; every full hour one
    at a time, the next 60 s after a kill (or after 15 min), announced to everyone; heroes within
    150 m get it; APK loot BossEvent (summer technique certificate). Server-wide `Rush`.
  - *Exchanges*: 51 chat-menu trades parsed from the link texts (Doom's pumpkins, Christmas lucky
    candy, mooncakes, zongzi, anniversary medals, lucky crosses, dungeon boss cards); rune-spending
    ones are left out. *Event drops* [I rates]: small pumpkins 25 % (Halloween / Post-Halloween),
    Run Quickly parts 3 % each, Mid-Autumn letter cakes 3 % each, from the creatures of APK features
    501083/501084/501098 (chance 0 in the shipped table: the original switched them on by event).
    *Festival boxes* (pumpkin suits, knowledge box, moon cake bag, treasure bag, Duanwu weapon box)
    open into the bag by their APK loot on use (0x031B); charge (rune) boxes stay closed.
- **Achievements** [C] 0x0898 -> 0x0899 (every table row: completed flag + 10 progress counters),
  0x0897 the earned toast. Criteria [C data] from the `achievement` table (10 types in use: kill
  creature, kill player, achievement, equip item, own item, be killed, skill, quests, daily quests,
  level). [I] Progress is server side: kills by creature entry and duel/arena kills and deaths by
  race/class/gender are counted (`character_achievement_counters`); the rest is read from the hero
  (level, items, learned spells, completed quests; dailies counted from now on). Checks run 2 s
  after kills, level-ups, spell/item changes, quest turn-ins and at world entry, so heroes collect
  what they already qualify for at their next login. Rewards [I data]: money col 76, item col 74 x
  col 77 (mailed when the bag is full), title col 85.
- **Mounts** [C data] vendors sell the chain: every hero starts with the race's Riding Permit
  (playercreateinfo), Riding Skill manuals (items class 14 subclass 1) teach the race skill rank +
  "Any Riding Skill", Bonds (subclass 0) need a riding skill and teach the mount spell (spell_new
  col 1 = 101); temporary bonds (subclass 2) cast it directly. Learned spells join the kit (0x0257,
  SpellInit after a relog). Casting the mount spell: 0x024a (2-3 s), 0x024b, [C] 0x0900 RideOnMount
  (mountprototype id = the spell's aura 50 misc), run speed field 22 + the aura 52 percentage [I].
  [C] 0x0903 (dismount button) -> 0x0901. [I] No mounting in combat or in dungeons; another spell,
  an attack, death, a map change or the mount spell again dismounts. Players who see the hero get
  0x0900/0x0901; one who walks up later sees it on foot [U]. The 4 other u32 of 0x0900 are [U] (0);
  mounts' own skills (mountprototype col 4, e.g. the battlefront wolves) are not cast.
- **Talent presets** [C] 0x0B20/0x0B21 (layouts and the client's acceptance rules in
  PROTOCOL.md). 3 s after each map load the server pushes the opening reply the client waits for;
  the Talent window then opens the session (op 0), lists 8 pages (op 1), saves the current talents
  under a name (op 2), applies a page (op 3: reset, then learn the saved ranks in tier order within
  the hero's points; 0x0296 full block) and clears one (op 4 [I]). Stored in `talent_presets`.
- **Air autorun** [C] 0x0AE2/0x0AE0/0x0AE1 are jump/drop telemetry (no reply exists); the server
  takes 0x0AE0's position. The client has no flight paths (no taxi code or table); travel is
  portals, teleporters and summoning stones (travel.py).

### Dungeon scripts: boss mechanics and dungeon events

Modules `dungeon_scripts.py` (engine) and `dungeon_bosses.py` (one block per dungeon), tests
`test_dungeon_scripts.py` (a class per dungeon on the real templates). session.py registers it; it
wraps Gameplay.hit/refresh/reset, the AI tick, evade and creature_spells' cast finish/interrupt.
**Credit:** what the bosses do, their order, thresholds and timings come from the public *Dungeon
Field Guide* of the ubiquitous-server project (docs/guides/dungeon-field-guide.md, compiled from
player guides, videos and play), read for facts only; no code was taken (that project is AGPL C#).
Evidence:
- [C data] spell ids: spell_new gives each boss its own skill line (col 2: 104 Executioner, 105
  Ariel, 106 Cosmo, 108-110 their legend copies, 144-167 Eristar, 188-207 Lower City, 221-228
  Palace, 245-289 Eidolon, 277-308 Ziggurat, 297-299 Abyss, 1087-1103 Flame dungeons, 1111-1140
  Khalin's Rebirth); a script uses the row's visual and cast bar and the legend line in legend runs.
  [C data] every yell and notice is a String_Script_en row (ids next to the text in the code), e.g.
  187 "The demons stir within me!", 197 "You hear a faraway gate creaking open...". The few the table
  lacks ("You are being controlled!", Ned's Lethargy line, "My spell... failed.") are [I].
- [C data] creatures: boss/add/escort templates and spawn rows; event bosses without a row appear at
  the map's "Create BOSS Judgement" trigger spawn (Cosmo) or a named spot (seal, well, platform).
- [C prefix] creature chat 0x0421: u64 creature guid, u32 String_Creature id, u64 0, u32 type
  (1 yell), str16, u32 0 (HandleChatMessage @0x10005ba9c reads a name id for a 0x40a guid).
- [I: observed] the guide's thresholds and rhythms ("about every 10 s", "at around 75 %").
- [I] damage = a multiple of the creature's own average swing (so legend twins scale), stun /
  silence seconds, area radii, add counts, wave make-up, positions without a spawn row, the
  modifiers (Shadow Shield halves damage, Patridon immortal at 60 %/70 %, absorb pools).
Engine rules [I]: a scripted creature casts only its script (no generic kit); its fight starts on
aggro and resets on evade (adds removed, buffs off); abilities run on per-phase timers, one per
tick, phases switch at HP fractions; areas with a windup are marked so party bots step out; bots
take a few steps on Lethargy. Dungeon state is per instance: gates hold spawn rows
(`instance.held`, skipped by Gameplay.refresh) until an event releases them, event creatures are
shared (synthetic spawn ids 0x7E......, so kills stay in `instance.dead`), escorts walk navmesh
paths, proximity triggers fire when the hero comes within a few metres. A scripted dungeon is
finished by its final boss (dungeon_mode.on_kill), not by "every boss-rank spawn" (the tables
also hold friendly boss-rank story NPCs and both random-door bosses). Adds are per session: in a
group of several humans each runs its own copy of a fight, as for all creatures.
Per dungeon (map):
- **Knahswahs Jail (14)**: Executioner (armour -> Cyclone Slash -> Reaping), Ariel (Putrefying,
  Decayed Seed stun, Detonation at 10 % kills her, the kill counts), both dead -> gate notice ->
  Cosmo 10 s later (curses / demon form with puppets he devours / Shadow Shield at 25 %), Bone
  Golems break into two. Final: Cosmo.
- **Relic's Key (15, legend 16)**: walk up to Tharrath ("Follow me!"), he walks to the ritual site,
  three blocks of waves 30 s apart (unpulled waves reach and hit him; at 0 HP the ritual fails and
  restarts) each ending with Hathraad (Tempest, splits at 75/50/25 %), Kermode (Soul Growl / Roar,
  legend opens with Roar, Frenzy at 30 %), Alr-Rahjil (Siphon/Mire/Ignite, Wraith Blast at 30 %).
- **Eristar Temple (17)**: the cursed path is the 'eristars_death_way' area trigger (spawn 2826,
  radius 20): entering it gives the guide's notice (no spell row exists for Mind Contaminated);
  Crystal Guard; the four champions (Barstikar Fearless until the others
  die, Gindular group heals, Ultanjin multi fire/frost, Ansurui Laceration and Crazy); Khaphichelur
  in four elemental stages (resists, Wind Summoners, Earthquake), The One at 20 %, End at 10 %;
  Anti-Cheat buff if the champions live.
- **Sailen Lower City (18)**: Titehelm (Storm Shell 90/60/30, Spikeweed, Sons that blow up,
  Frenzy at 25 %); his death opens the way; Kha-Anata waits in his vines until they die (or 75 s),
  copies at 75/50/25 % (legend: on a timer, plus new vines), Silent + Magic Shield at 20 %. Legend:
  the Ninth Gate's random bonus (Rock General, Fire Origin, Edison, Golden Rooster, Lord Stan).
- **Sailen Palace (19)**: Circle of Calling waves at the guideposts; Sacharist (lightning,
  Oblations that walk to him and consecrate); Crethiyum (Shield Bash + trident, Energy Ball and
  Well Power); Sayiddy from the well to the seal; the three Spirit Ancestors; Sayiddy's Soul;
  Zargis (Endless Power stacks, Feeble Soul bomb, Sacrificial Flame at 80/60/40/20 %).
- **Eidolon's Horizon (22)**: hitting a Survivor in Deep Sleep wakes a nightmare; 25 -> Healique
  (Nightmare + lane wave, Eyes of Death at 50/10 %); three crystal stations; Wethvive (Lethargy:
  move or be hit, Dream Charge); Nacher (Oneiro Touch, Hypersomnia, a random memory boss with
  Sweet Dream at 45 %, Incubi at 20 %). Legend, "A Sultan's Lament" (quests 955-961): the Activated
  Lava Sigil (item 8387, use spell 7565 [C data]) used on Wethvive replaces him with Lamiyt 3623
  (skill line 294: a demon fire every 15 s - Angry Fire stuns twice, Greedy Fire drains three
  times, Betrayal stuns a member who burns out after 8 s unless Lamiyt loses 5 % meanwhile [I],
  Desire puts two of four 30 s Lust curses on everyone and four orbs (Tiny Lamiyt markers) each
  lift one; Lust of Ruin enrage at 6 min); his body drops the Spirit Shard (loot feature 1050).
  Outside legend the sigil answers String_Script 419 "You are not in Legend Mode.".
- **Metal Ziggurat (25)**: two Protectors -> one random door -> Patridon (immortal, bug waves:
  each bug killed takes 4 %, bugs that reach him heal; error at 20 %) or X-11A (Cracking Blade,
  Impale, guards) -> Core (Earthquake at 75/50/25 %, Energy Entities that heal unless killed).
- **Abyss of Limitless Gears (26)**: the gear puzzle: the levers AGear1-4 (static objects type 5,
  spawns 5064-5067, tap spells "gear1-4" 7579-7582 [C data]) turn all four gears / 1+2 / 1+3 / 4
  (the guide's sets); 4 positions per gear and a scrambled start [I]; a notice shows the gears
  after each pull. Gears lined up + six Dark Phantom Killers / Archers call Ilystin to the
  platform ('stopplat' triggers): Tides, bomber bugs, Darkness Kiss from 60 %, Darkness Hug at
  20/10 %. After her, both switches AGear5/6 (5104/5105, spells 11669/11670) wake the Mechanical
  Origin (fist lanes, laser, Electromagnetic Shield, faster at 85/70/55/30 %, explode at 5 %).
- **Arcadian Forest (29)**: Lendoerl escort past the Guardians to Arkolian (three phases), then
  Lendoerl turns (Mind Control, Holy Storm, Holy Symbol); Nova at the end. Legend: the Scanner
  (items 10420 from Lendoerl's loot feature 1734, 10578 for "Love Is War I"; use spell 12267) used
  in the 'Quest_create_boss' area trigger by the old woman (spawn 5269, radius 10) calls Qiu
  Yuelan 4502 (lines 457-460): a stance every 20 s from her seven class lines (the "change to"
  spells 12161-12167, each with its class's moves), a Charge that executes a target under 25 %,
  Insane Adherents / Phantoms, her seven class forms 4503-4509 at 80 %, the evil stance with Dance
  Music of the Soul at 30 %. Her loot features 1683/1718-1723 hold the seven class quests' items.
- **Flame: Ruin of Vliya (32)**: Brand (charges, Bloody Contract stacks, Sanctions Swords),
  Teresa (Divine Arrow, Divine Spring shapes, Holy Fire), Gunnar-Thyne (random buffs, Soul
  Extraction, Flame Storm).
- **Flame: Fate of Collapse (33)**: walk up to Ryton: Gunnar-Thyne flees raising a pack, Sydell, a
  bigger pack, Ned (Lethargy, Decapitate + Fist Strike, double Fervent Sweven).
- **Flame: Khalin's Rebirth (34)**: walk up to Myrst: four demon lords one at a time in a random
  order (Shadow Prince's magic/physical shields, Usnemor, Jamnysae's Curse of Agony, Galand's
  fire rings and elementals), then Gunnar-Thyne in three phases.
- **Field Trials (31)**: the Ghost King's quests' amulets (10213-10219, 1-day 11407-11413; use spells
  "open door <class>" 12013-12019 [C data]) open their trial behind the outer door by its mentor:
  Darkness the Corruptor ritual (lines 451-456), Fire the Oriental Berserker, Metals Thunder Soul,
  Light the God of Demolition Rabbits, Wood the Warrior of Thunder, Earth the Traitor and Minders,
  Water the Trial of Water Elemental with Cython (warrior) and Pytric (ranger) fighting beside the
  healer as party bots for the trial [I] (they leave when it dies). **Pirate Island (100)**: Captain Paul Wesley's Snuff Strike and Pounding Glow.
Not implemented, with the reason (also `dungeon_bosses.NOT_DONE`): Roku's harp puzzle in Ruin of
Vliya Temple is not in this build (no Roku creature, harp object or quest; only String_Script
465-467 remain). Trash mechanics beyond the generic kits are scripted only where the guide makes
them central (Bone Golem split). Script objects and item uses: the script shows its dungeon's
objects (0x0094 type 5, guid 0x12 << 32 | 0x300000 + spawn id) and takes C2S 0x0247 aimed at
them and 0x031B of items whose use spell it knows, before quest_objects / consumables.
Checked headless (local server, play.py): Knahswahs Executioner -> Cosmo -> "finished";
Relic's Key escort, ritual start and the first wave; every other dungeon's final boss starts
its script. **Needs an in-client check:** creature yells in the chat/bubble (0x0421 with a
creature guid), cast bars and aura icons of the boss spells, the friendly-faction Spirit
Ancestors made hostile with 0x009B, escorts walking.

## Configuration / extracted data

From `server/`:

```sh
python3 -m ocserver.game_data --assets ../build/ipa/Payload/ONHMClient.app/ONHMAssets --out data/catalog/gameplay.json \
    --apk-tables "../../apk-2.5.1/assets/ocdata/tables.bin"
```

### Server tables from the APK
`--apk-tables` also writes `server_tables.json` (`game_data.build_server_tables`) from the Android
2.5.1 APK's tables.bin: the original server's own tables, which the iOS client does not ship. Ids
join the iOS tables (all 3890 creature_proto rows identical, 8006 of 8007 item names and all 1353
quest titles the same); rows naming items, creatures or spells the iOS tables lack are dropped.
Column meanings are [I data] from the rows (no client code reads these tables):
- `loot` col1 owner entry, col2 owner kind (1 creature, 2 item container, 3 static object/chest),
  col3 loot_feature. `loot_feature` col1 loot_display_filter label, col2/col3 creature level range
  (0/0 any), col4/col5 money (one row), col6/col7 fewest/most items dropped (0/0 no limit).
  `loot_feature_items` col1 feature, col2 item, col3 chance %, col4/col5 count range.
- `playercreateinfo` col1 race, col2 faction, col3 class, col4 map, col5 zone, col6..8 position,
  col9 facing, col11..14 Str/Agi/Sta/Wis; col10, col15..20 [U]. `_items` (id, item, slot, count),
  `_spells` (id, spell), `_bars` (id, bar slot, spell); `_skills` (skill 1 = 1/300) unused.
- `way_points` col2 route (= its first point's id, named by creature_spawns col 26), col3/col4
  previous/next point, col5 map, col6..8 position, col9 pause ms, col10/col11 [U].
  `way_tracks` and `map_hook_script` are empty in this build (row count 0, stride 0: the FTABLE
  reader now accepts empty tables).
- `creature_visibleifquest` row id creature entry, col1 shown after quest, col2 shown until quest.
- `creature_subname` title id -> String_Creature id; the iOS client already has each creature's
  title as creature_appearance col 2, so it is kept for reference only.
- `item_prefix` col0 item entry, col1 prefix id (4295 of 4304 entries and every prefix id exist on
  iOS). iOS `prefixes` [C]: col1 is a String_Item text with the item name spliced in at "\x12N\x13"
  ("<N> of the Earth"; TextParserImpl::HandlerTag_itemid @0x1003adaf4, Item::GetNameWithPrefix
  @0x10011ca74); [I data] col2 the number of stats, col3/5/.. their item stat types, col4/6/.. their
  values, 0 on every row. `prefixes_filter` prefix id -> tier (Excellence / Polish / Epically) and
  Weapon / Armor. The client's readers for item_prefix and prefixes_filter have no callers.
- `zone_creature` row id = creature_spawns id (80 of 81), col1 zones id, col2 chance in % [I data]
  (each zone's rare mounts and pets; one row says 266, read as always).
- `spell_group` id -> name and class/tree label. Group g is bit g-1 of spell_new col 44..47 read as
  one 128-bit mask [I data] (group 1 "Fire Spells" -> Fireball/Shock Wave/Flame Storm, 18 Rapid
  Healing, 45 Courage -> col 45 bit 12, 100 -> Ring of Healing in col 47).
- Not used: `c_skills` (19 armour/weapon skill names, other columns empty; the client's
  GetTable<C_Skill> has no callers and only playercreateinfo_skills names skill 1), `config`
  (db_version 2, talent_version 6), `zone_object` (gather nodes per zone: wired by the gathering
  work, see its notes).

The extractor reads 8,274 spell records and creature templates with validated display references,
17,422 spawn rows, and character-class skillset IDs. It also writes `npcs.json` beside the output
(quest starter/finisher entries, String_Menu ids, sell-program item lists) and `quests.json`
(quests.tbl rows with [I data] column meanings, see `game_data.quest_from_row`, plus the
starter/finisher links). Output is ignored in
`server/data/catalog/`. The extended FTABLE decoder handles `i` (signed 32-bit),
`c` (one byte), and `h` (two bytes); row stride is checked for every table.
Creature spawn column semantics (entry/map/xyz/facing) are [I], cross-checked
against template IDs, map IDs and the coordinate data. Spawn rows also carry `move` (col 7,
movement type: 1 on wildlife rows) and `wander` (col 27, roam radius), both [I data]; the
client never reads creature_spawns (DatabaseMgr::GetTable<CreatureSpawn> @0x100b2e968 has no
callers). The respawn time is read from the template's raw creature_proto col 19. Unknown raw fields are
not silently assigned gameplay meanings.

Config flags:

```json
{
  "gameplay_enabled": true,
  "gameplay_data_path": "data/catalog/gameplay.json",
  "gameplay_spawn_radius": 120.0,
  "gameplay_max_creatures": 12,
  "gameplay_max_npcs": 64,
  "gameplay_vendor_programs": {}
}
```

The dataclass default is false for explicit opt-in; the local config enables it.
Schema v4 adds character_spells and character_actions, retaining v1–v3 data; v6 adds
character_quests.
Spells from a previous class are not automatically granted to a new class, and
stale cross-class bar bindings are replaced by current-class defaults. Explicit
empty bar slots remain empty. Session close/map switch cancels pending casts and
visibility timers; no timer writes to a disconnected world session.

## Confirmed packet evidence

### Vanity display

[C] GetEquipSlotByType @0x100121020 maps inventory types 23/24/25/26 to equipment
slots 16/17/18/19. ReloadPlayerModel @0x1001313e0 copies display bytes
0xcc/0xd0/0xd4 into appearance+0x4c/+0x50/+0x54. GenerateApperance @0x100090a78
passes those to ChangeDecoration @0x100090020, which looks up ItemPrototype,
ItemDisplayInfo, and ItemModelData. `DECORATION_SLOT_FIELDS` fills these existing
0x315/login equip-block fields. No extra packet bytes are added. Slot 19's
separate effect mapping remains [U], so its display field stays zero.

### Bag discard

[C] SendDestoryItem @0x10004b418, C2S **0x0318**: `u64 item guid, i32 slot,
u32 count`. DiscardItem @0x10023e7e8 passes the item's current stack count.

[C] HandleItemUpdateCount @0x10004e860, S2C **0x031c**: `u32 slot, u64 guid,
u32 remaining`. Used for partial deletion.

[C] HandleObjectRemove @0x100024400, S2C **0x009c**: `u64 guid`. High word 4
calls ItemStorage::RemoveItemByGuid and clears the pending destroy lock. Used
for full deletion; high word 0x40a also removes creatures.

HTTP: GET `/admin/api/inventory?character=<db-guid>` returns bag stacks with
guid/slot/count. POST `/admin/api/delete-item` accepts integer `character`,
`item_guid`, `slot`, `count`. Invalid input is 400; unknown character 404;
stale, excessive-count, foreign-item or equipped-slot requests are 409.
Native, HTTP and chat deletion share item_service.delete_bag_item.

### Spell book / bar / casting

[C] Existing SpellInit **0x0246** reader @0x100069c20. _LoadTalent @0x10006949c
reads three interleaved `(u32 skillset id, u32 used points)` pairs; this update
sends character_class columns 3/4/5 as IDs and zero used points. Talent count is
still explicitly zero. Current-class starter IDs are:

| Class | Starter IDs | Skillsets |
|---|---|---|
| Warrior | 5233, 5235, 5238 | 114, 115, 116 |
| Mage | 5000, 5002, 5012 | 111, 112, 113 |
| Ranger | 5692, 5695, 5706 | 117, 118, 119 |
| Monk | 5460, 5463, 5470 | 120, 121, 122 |

[C data] These IDs/names/ranks/groups exist in spell_new and spell_skillset;
[I policy] granting this starter selection. Spell 5 is the native basic attack.

[C] Hero::AddSpellToSlot @0x100115ccc / AddShortcutToSlot @0x100115d98 and
DlgShortcutBar::UpdateItem @0x1002b7fe0 establish action kind 0=spell, 1=item.
SpellInit writes `(u32 entry,u8 kind,u16 extra)` per slot. SendSetActionBar
@0x100069028, C2S **0x0242**, sends four u32s: index 0..41, entry, kind, extra;
shortcuts start at index 6 (DlgShortcutBar::SetItem @0x1002bbff0).

[C] SendSpellCast @0x100068dcc, C2S **0x0247**: `u32 spell, u64 target`.
SendChangeTarget @0x1000376f8, C2S **0x0138**: `u64 target`.
SendStartAttack @0x10003760c is C2S **0x0137**. Its initial server behavior is a
single basic hit using the last selected target [I policy].

[C] SpellCastTarget::Init @0x1000f9bd4: `u32 mask,u64 guid,f32 xyz`.
SetTarget @0x1000f9ba0 confirms mask bit 0 for a guid target.

[C] HandleSpellStart @0x10006a214, S2C **0x024a**:
`u64 caster,u32 spell,u32 duration,u32 visual,SpellCastTarget`.
HandleSpellGo @0x10006a67c, S2C **0x024b**:
`u64 caster,u32 spell,u32 visual,u32 unknown(0),SpellCastTarget,u8 hit_count,
hit_count*u64 targets,u8 miss_count,miss_count*u64 targets`.
Both loop counts are explicit. [I data linkage, validated against target tables] spell_new column 26 supplies
visual ID (Fireball=1, Swift Strike=3), while column 5 is its String_Spell name key;
column 16 supplies a bounded cast duration. Invalid visual references become zero.

[C] HandleSpellCastFailed @0x100069e8c, S2C **0x0251**:
`u64 caster,u32 spell,u32 error`. Hero::CanCast @0x10011477c confirms 0x8005
unknown spell, 0x8008 busy, 0x800e invalid target, 0x800a out of range.
Health changes reuse existing **0x009e** field 7 updates. No guessed damage-log
result codes are sent.

### Creature creation

[C] HandleObjectCreate @0x100024140 / ObjectServer::SpawnUnit @0x10012f848
recognize guid high word **0x40a** as Creature. Unit base reads are the existing
LocatableObject @0x100122cc4 and Unit @0x10014fc68 chains. The aura count is zero.
Creature::LoadFromCreatePacket @0x1001046cc then reads update fields 32..51,
name/title string IDs, an entry used for CreatureAppearance/CreaturePrototype,
fixed metadata/position/team fields, and a byte tail. The full 339-byte layout
is documented in `protocol/creature.py`; unknown metadata is explicitly zero.
The final byte is **visibility = 1**, not an unknown zero: the reader stores it
at creature+0x6dd. [C] ObjectServer::Update @0x10012ef8c checks bit 0 before
calling ObjectMgr::AddUnit, and removes already visible creatures if it is clear.
The initial prototype sent zero here, explaining invisible manual spawns.

[C] SendPlayerState @0x10003c608 uses 0x223/0x224/0x22a/0x22b/0x22c,
and SendStartTurn @0x10003c4e8 uses 0x229. All use MoveInfo::write
@0x1003d96d4. These messages now share position tracking, so a manual spawn
uses the latest reported hero location rather than only the 0x224 position.
Evidence: `dec_creature_update.c`, `dec_creature_visibility_movement.c`,
`dec_movement_write.c`, `dec_creature_render.c` and `dec_creature_activation.c`.

[C] Unit::CanAttack @0x10014ebec / IsHostile @0x10014eb4c compare team at +0x3b8.
[I policy] Wildlife uses team 1 and the existing hero uses team 0. Template/name
IDs are validated against extracted tables. Source spawn records supply native
positions; manual spawns use the hero position plus five units in X [I].

New reverse-engineering evidence is saved in `re/data/dec_gameplay_*.c`,
`dec_cast_validation.c`, `dec_creature_appearance.c`, `dec_bag_delete.c`,
`dec_discard_action.c`. No original client file was written.


[C] Creature::UpdateDisplay @0x100105094 reads update field 6 (m_values+0x18),
stores it at creature+0x6d8, then triggers model reload. LoadModelsAndAnimations
@0x100102be4 looks that value up in CreatureDisplayInfo. Field 6 is now sent
explicitly. [I data linkage] CreatureAppearance column 1 supplies the name key;
columns 5/6 supply display alternatives. References are checked against real
String_Creature/CreatureDisplayInfo rows before use. The reader layout and field
meaning are confirmed; the choice among display alternatives is local policy.

### Creature combat, hero death and revive

Full readers with addresses are in `server/ocserver/protocol/combat.py`. Summary:

- 0x0096 HandleObjectUpdatePosition @0x100062668 -> Creature::LoadFromMovePacket ->
  MoveBase::LoadMoveInfoFromPack @0x100125ad4: u64 guid, u8, u8, i32 mode (<0 stop),
  f32 field 19, f32 field 20 (speed = f19 * (1 + f20)), f32 xyz position, u32 path count,
  [path], u8, f32 xyz destination, i32 (<0 ends). Count 0 = walk straight to the destination
  (MoveBase::Update @0x1001253b8; SetOwnerMoveToPos @0x1001257f8 sets the run state 1, the
  speed and the facing, and settles the height on the ground with CPhysics::GetHeight, so a
  roam point keeps the spawn's y); within 0.02 of the destination it switches to idle state 5,
  so destination == position stops and a roam leg needs only its one packet. HandlePlayerMovement
  (0x0223-0x022c) is not used for creatures: it casts the unit to Player and calls PredictMove.
- HandleObjectCombat @0x100024ab8: 0x013a u64 unit + u64 target (set target, 0 clears),
  0x013d u64 unit (StopAttack), 0x013e u64 unit, u64 attacker, u64 victim, u64 source,
  u32 result, u32 amount, u32 [U], i32 [U] (swing animation + combat log drawn over the victim
  250 ms later by CombatLogMgr::Update @0x10010201c), 0x0142/0x0143 u64 unit (SetInCombat
  on/off; the hero also gets DlgHUD::NotifyHeroCombatState).
- 0x0507 HandleUnitDead @0x10005e608: u64 guid, f32 xyz -> OnDead. Hero::UpdateReborn
  @0x10010b7ac opens DlgRevival 2 s into the "die" animation; release sends C2S 0x0501
  SendReleaseSoul (empty).
- 0x0502 HandlePlayerRevive @0x10002050c: u64 guid, f32 xyz, f32 direction xyz, u32 HP,
  max HP, resource, max resource -> SetPosition + OnRevive. (0x0092 HandleObjectRevive is only
  u64 guid -> OnRevive, without position.)
- Opcode slots 0x96/0x502/0x507 checked in InitPacketHandlerTable @0x1000229d8
  (this+0x6a8 + 16*opcode).

### Creature spells and boss fights

Code: `creature_spells.py` (runtime, hooks in combat.py `_chase`/`tick`/`evade`, gameplay.py
`cast`, bots.py `fight`/`take_spell`), `creature_spell_data.py` (builds
`server/data/catalog/creature_spells.json`; regenerate with
`python3 -m ocserver.creature_spell_data --assets <ONHMAssets> --gameplay data/catalog/gameplay.json --out data/catalog/creature_spells.json`
from `server/`). Tests: `test_creature_spells.py`.

- Data [C data]: spell_new skill line 18 (col 2, skillset 0) is the creatures' spell pool
  (134 rows: Knockdown, Bite, Howling, Poison Teeth, Spider Net, Cure II, Thunder Clap, Shadow
  Curse, Hurricane, Dragon Howl...), with ordinary spell_effect rows. creature_proto col 3 is the
  rank [I data]: 0 normal, 1 rare/named, 2 elite (all Knahswahs trash incl. Human Prisoner Capo
  2690), 4 boss (Executioner of Knahswahs 2666, Ariel 2668, Hathraad, Kermode...), 5 world boss.
  col 59 is the combat script in the APK `scripts` table (Capo: 654
  human_prisoner_capo_combat.graphml); the scripts are not shipped and nothing else links a
  creature to a spell (no creature_proto column holds pool ids; creature_skill/creature_ai are
  test rows). Script names show the original bosses had phases (Insane_Arcadian_Boss1_combat_1/2/3,
  flame_*_bossN_combat01..03).
- Kits [I]: by name family (wolves Bite/Howling, spiders Poison Teeth/Spider Net, casters Shadow
  Curse/Cure, golems Stone Strike/Crush, undead Death Scream/Pestilence, humanoids Knockdown/Cut
  Wound...; no family = melee only unless rare or better); normal 1 spell from level 3, rare and
  elite 2, bosses 4 always with Knockdown and Thunder Clap; the rank whose numeral is nearest
  level/5. 1077 creatures get a kit. Every boss name falls into the humanoid fallback, so all
  bosses share Knockdown / Cut Wound / Thunder Clap / Crack Knee until better data turns up.
- Wire [C]: 0x024a/0x024b from the creature guid (HandleSpellStart runs SetSpellCastTime for any
  unit), 0x0256 per unit (source = the hero), 0x02b6/0x02b8 auras. Interrupt = 0x0251 from the
  creature with 0x8006: HandleSpellCastFailed @0x100069e8c clears that unit's cast time and its
  spell effects.
- Rules [I], details in the module docstring: a spell every 4..10 s by rank, heals on a hurt
  ally (< 50 %), self buffs once, values scaled to the creature's level and clamped against its
  swing; stun/sleep/fear/silence block and break the hero's casts and stop a bot; a stunned or
  slept creature loses its cast. Bosses: above 66 % HP their first two spells, then the area
  spell, under 33 % all and 25 % faster (enrage); their area spells get a 2 s wind-up.
- Bots: spell damage on their HP (weapon effects roll their defence), they walk out of a cast
  area / periodic ground area (the warrior waits at its edge), and a bot with a reliable stun
  (Charge, Winter Sleep, Phoenix Storm) interrupts a cast it can land in time.
- Checked headless (local server, 2026-10-21): Executioner of Knahswahs vs a lone level-20 hero:
  phase 1, Cut Wound and Knockdown (stun aura on the hero), the hero died in 19 s. Hathraad 2651
  vs hero + 3 bots: phase 2 at 66 %, Thunder Clap with a 2 s cast bar, the bots stepped out.
  **Not yet checked in the real client:** the creature cast bar and visuals, aura icons on the
  hero and party frames, the hero actually being unable to move while stunned, the interrupt
  clearing the creature's cast bar.

### Quests

Full layouts with addresses are in `server/ocserver/protocol/quest.py`. Summary ([C] unless marked):

- C2S: 0x0442 Hero::SendGetQuests @0x100137080 (u64 giver, u32 quest or 0), 0x0443
  SendRequestObjectQuestStatus (u64 unit; sent by ObjectMgr::AddUnit @0x10012a5c4), 0x0444
  (u64 hero, after 0x0456/0x0458; [I] answered with fresh giver statuses), 0x0445
  SendSetCanAcceptQuest (dialog closed, empty), 0x0446 SendAcceptQuest (u64, u32 quest), 0x0447
  SendFinishQuest (u64, u32 quest, i32 chosen reward, -1 = none; [U] index vs item slot),
  0x0448 SendDestroyQuest (u32 log slot, u32 quest).
- 0x0454 status list (u8 count, per unit u64 + u32 status). Head marks [C] Creature::GetHeadIconName
  @0x100104148: 1 questlowLevel, 3 questunfinished, 4 questavailable_special (purple), 5
  questavailable, 6 questfinished_special, 7 questfinished. The server sends 4/6 for daily and
  repeatable quests (quests.tbl col 14 flags 2/4, [I data] from the "(Daily)"/"(Repeatable)" titles)
  and 5/7 for the rest. Before 2026-10-20 every quest got 4/6, so all marks were purple.
- Class/race quests: quests.tbl col 8 class mask and col 7 race mask, bit 1 << id, 0 = all ([I data]:
  Warrior/Mage/Ranger/Monk Trainer quests 650..653 have 2/4/8/16; the Human/Elf start quest 19
  has race mask 3). Other classes' and races' quests are neither shown nor accepted (quests.py
  `for_hero`).
- 0x0455 Hero::HandleGetQuests @0x1001374d0: u64 giver, u32 quest, 2 x u32 [U], u32 status,
  String_Quest ids (3 for status 3/4/5, plus a 4th and an animation id for 3; 2 + animation for
  6/7), 24 x u32 [U] skipped, i32 money, 4 item lists (u32 count, per item u64 + Item body).
  BaseQuest::SetItems @0x100295548 groups items by their slot field: 5..10 = the list the player
  must pick from before turning in (choice rewards), 1..4 = second list (fixed rewards here).
  Which text id lands in which dialog field is [I].
- 0x0453 HandleQuestListResp: u8 count <= 7, per quest u32 status, u32 quest, u32 [U],
  u32 quest level (colour), u32 title id.
- QuestLog::Init @0x1000f4218 (in 0x0456 after u32 quest + u32 slot, and per quest in the hero
  ObjectCreate tail, Hero::LoadFromCreatePacket @0x10010b018): header with a timer pair and the
  can-finish byte, 3 text ids, 4 objective blocks of 13 u32 (current kills/triggers/items, item
  entry/count, trigger count, 4 x u32 [U], two kill counts, objective name id), u32 [U], 4 item
  lists, 5 zone flags. BaseQuest::GetQuestProcessInfo @0x1002958b8 draws "name  cur/need".
- 0x044C/0x044D/0x044E kill/loot/trigger update (u32 quest, u32 objective, u32 count), 0x044F
  can finish (u32 quest), 0x0458 complete (u32 quest, u32 animation count, u64 giver), 0x044B
  destroyed (u32 slot, u32 quest), 0x0450/0x0451 objective add/remove (u32 OBJECT_TYPE 0x40a,
  u32 creature entry; Creature::IsHeroQuestRelation uses them).
- Quest data: the client never reads QuestPrototype (GetTable<QuestPrototype> has no callers),
  so quests.tbl column meanings are [I data], checked against the starter chain texts
  (quest 5 Alex -> Edgar, 6 "Wolves!" kill 5 Prairie Wolves, 7 loot 6 Bone Necklaces, 8 Tyler's
  stones).
- Content check (`python3 scripts/check_content.py`, report in docs/CONTENT_CHECK.md; rerun after
  data or spawn changes): every quest's giver, turn-in NPC, kill targets, collect sources, gates,
  chain and rewards, plus vendors, travel, dungeon entrances and creature loot levels, from the
  server's own data and spawn code. 2026-10-28: 1147 quests in the game, 1080 ok, 12 broken (each
  with its reason: festival boxes, arena counts, dungeon-script bosses). Rules that came out of it
  ([I] unless marked; game_data.build_quest_data / quest_spawns): quests.tbl col 127/131 is a
  second item handed over on accept and kept (`provided`); a quest item whose use spell has a
  Create Item effect (spell_effect col 7 = 20 [I data]) or only "Do Nothing" effects (type 18,
  a script) makes the quest's missing collect item (`creates`); kill targets with no objective
  zone stand 12 m off the turn-in point (escort ambushes); a giver-only NPC with no spawn stands
  4 m off the turn-in point of its quest (Sayiddy); quests whose NPCs stand nowhere are cut
  (`cut`: the Eternal Iceland chain 244..290); daily bounties with no giver/turn-in rows go to
  the NPC taking the other dailies at their turn-in point (Arzarany, Kristna); legend twins
  (same name, higher level than a creature spawned in a dungeon) are not placed in the world:
  a legend run's kill counts the twin (mob['twin'], quests.on_kill) and rolls the twin's quest
  items (loot.py). Quest spawns at the same point serve several quests (`also`).


## Hero curves from live readings (2026-10-28)
Primary stats per class and level, base HP and mana, XP to the next level, HP regained out of
combat, attack power and kill XP come from values read off the live game's character sheet and
XP bar, published in the ubiquitous-server project (github.com/UbiquitousCore/ubiquitous-server,
docs/GAMEPLAY_READINGS.md, for the 1.1.4 client, levels 1-60). They are game facts; no code was
taken. `scripts/build_player_curves.py` turns them into `server/data/catalog/player_curves.json`
(levels 61-70 extend each curve's last band [I]); `hero_stats.attack_power` and
`progression.kill_xp` are exact on every reading. Other races add the class's per-level gains to
their own level-1 values from playercreateinfo [C data].

### Party bot talents and spells

Modules `bot_talents.py` (specs), `bot_brain.tags` (what each spell is for), `bot_spells.py` (what a
bot's spell does when it lands), `bot_rotation.py` (the priority brain); tests `test_bot_brain.py`.
All [I] policy over the client's spell_talent / spell_new / spell_effect rows.

- **Talent specs**: a bot has the hero's points (one per level from 10, 61 at 70) spent by the
  Talent window's rules (tier `req`, prerequisites at max rank). Its main tree is the one whose
  talents score best for its role (warrior tank: the Guard tree, monk healer: the Divine tree,
  mage: Frost for Winter Sleep, ranger: Archer), filled first (47 points), the rest in the other
  tree. Scores come from the rank spells' effects only: taught spells by how well they fit the
  role (taunt / group heal / crowd control count most), spell modifiers that touch the role's
  spells, attribute auras the role wants. `.bot talents [name]` lists a bot's spec and kit.
- **Talents apply**: talent-taught lines join the kit only when learned; the talents' spell
  modifiers change the bot's cost, cast time, cooldown, values, durations, radius and crit (as the
  hero's); passive attribute auras change its stats (aura 4 flat, 14 %, 30 convert, on unit
  attribute ids read off the talent texts: 0 armour, 1 max HP, 19 hit chance, 25 Str, 26 Agi,
  28 Wis, 29 attack power, 38 spell power, 83 damage taken, 84 healing taken). The hero's own
  talents still apply only their spell modifiers.
- **Every spell has a use** (tags from effects, the spells they trigger and their EtherealAOE /
  periodic-trigger spells): single / area damage, DoT, heal / group heal, taunt / area taunt
  (Counter Stance's triggered Threat), control, interrupt, defensive (absorb, invincible, damage
  taken down, armour / dodge, % heal, short-range thorns), party buff, offensive cooldown,
  resource restore, escape (stealth, speed, vanish), weapon enchant, cooldown reset, gap closer.
- **Priority** each step: resurrect the master; save itself when hit and low (tank under 50 %:
  Guardian Stance, Courage, Counter Stance...; others under 35 %: Stone Armor, Energy Field,
  Deities Infused, else Smoke Bomb / Sneak drop its threat and it runs to the tank); healer:
  Prayer of Pure Faith when 3+ are under 45 % or 2+ under 25 %, Ring of Healing on 2+ under 65 %,
  the fastest heal that lands on anyone under 45 % (a heal-over-time counts one tick, 4 s heals
  are slow), Restore kept on whoever is being hit, the best heal per mana when low, Divine Breath on
  itself or a dry caster; tank: area taunt on 2+ loose enemies, Shield Slap on one, Rampart kept
  up while hit; then long buffs (Energy Field), thorns when something is next to it, resource
  spells under 35 %, party buffs not on the party (Vitality / Offensive Shout), offensive cooldowns
  on bosses, elites, 3+ packs or big targets; crowd control on an extra add; Frozen Mind when 2+
  cooldowns are down; attack: Charge / Shadow Blink to a far target, DoTs kept up (not stacked,
  not on a target that dies first), area spells on a pack (not when the pack dies to anything),
  the strongest single, the cheapest killing spell on a nearly dead target, most damage per mana
  under 30 % mana; out of a fight poisons and long buffs.
- **Effects** of bot spells: damage (incl. weapon / AP / shield / power), heals on the party
  (chain heals jump to the 2 most hurt friends near the target), resource restore, taunts,
  interrupts, dashes, triggered spells, EtherealAOE fields, periodic damage / heal / % heal /
  resource ticks, stun / sleep / charm / root, aura icons (0x02b6 / 0x02b8) on creatures, bots and
  the master; bot buffs change its stats, max HP, damage / healing taken, absorb shield,
  invincibility and spell modifiers. Buffs on the master are shown only (its stats don't change).

## Stat buffs on the hero (2026-10-28, `hero_buffs.py`)
Scrolls, cakes, elixirs, Dan pills and blessings used from the bag, the hero's own buff spells,
party bots' buffs on the hero and the hero's learned talents' passive auras now change the
hero's real numbers; before, they only showed their aura icon. Aura 4 (flat) and 14 (percent)
effects, misc = the attribute, with each code's meaning taken from the client's own spell text
(String_Spell_en, the spell's col 7), e.g. Small Cake "critical chance, block chance, and
critical spell chance by 5 %" = 4/18, 4/20, 4/90:
- flat stats go in as item stats (Stamina also raises max HP, Strength attack power...): 0
  armour, 1 HP, 2 mana, 3..9 resistances, 25..28 Str/Agi/Sta/Wis, 29 AP, 30/38 spell power,
  31/32/34/36/37/39/40/92/94 hit/crit/block/dodge/parry/spell hit/spell crit/haste/spell haste
  levels, 35 block value, 41 healing, 42/43 regen, 89 resilience;
- chances in percentage points: 4/18 crit, 4/19 hit, 4/20 block, 4/22 parry, 4/90 spell crit,
  4/93 haste, 4/95 spell haste; 14/32, 14/34, 14/40 crit / block / spell crit (Birthday Cake);
- percent: 14/1 max HP, 14/25..28 the primaries (Horn of Honor), 14/89 resilience; 14/77-78
  damage done (Power Bread), 14/82 kill XP (Saintly Blessing +50 %), 14/83 damage taken
  (Merciless Potion), 14/84 healing taken.
They last as long as the aura (0x02b8 ends them) and are lost on logout [I]; recasting refreshes
the timer. `.stats` lists the buffed numbers and every running buff.

### Giving gear to party bots (2026-10-28)

Module `bot_gear.py` (hooks in `trade.py`, `bot_menu.py`, `Bot.setup`, `Bots.add`, `.bot gear`); tests
`test_bot_gear.py`; smoke scenario `bot-gear`; play.py `give:ENTRY[,ENTRY]`.

- **In the client**: target one of your bots -> portrait -> **Trade**. The normal trade window opens
  with the bot (S2C 0x0685 status 2 straight away: the client shows any unit it knows as the
  partner). Put up to six items in: the bot checks each change, says in party chat what it can't
  use ("that isn't made for my class", "I can't wear that kind of armour", "I need level 60 for
  that", "what I wear there is much better", "one item for each slot", "not with a two-handed
  weapon"; money: "Keep your money") and otherwise locks, showing on its side the earlier gifts
  it will hand back. Lock yours: "Trade Successful", the items leave your bag and the bot wears
  them (stats, set bonuses, random prefix stats; its look via 0x0315 and in every later
  ObjectCreate). Closing the window without putting anything in opens the bot's orders menu, the
  menu the Trade button opened before.
- **Rules**: class mask, required level against the bot's level, armour type per class, one item
  per slot (rings and trinkets: two), any quality. A two-hander frees the off hand and an off-hand
  item a two-handed main hand (as `session._hands_free`); a given off-hand next to the bot's own
  two-hander makes it take its best one-hand weapon. Gifts it replaces come back to your bag with
  their own guid, prefix and gems (by mail when the bag is full: entry and count only).
- **Sticks**: gifts are stored per master and bot name (`bot_gear`), with the bot's race, gender
  and looks (`bot_keep`). Adding a bot of that class again (by hand, `.bot party`, a dungeon's auto
  fill) brings back the same bot in its gifts. On each rebuild (login, map or level change) a gift is
  worn unless the bot is below its level there or its own pick has become clearly better (x1.25
  by gear_score); then it stays stored.
- **Take back**: Invite on the bot -> class menu -> its own class gives every gift back and the bot
  wears its own gear again; `.bot gear <name> reset` (also for a bot not in the group), `.bot gear
  reset` for all. `.bot gear [name]` lists the gifts.

### Item set bonuses, buffs over logouts, creature armour (2026-10-28)
- Sets [C data: item_set -> data/catalog/item_sets.json, `game_data.build_item_sets`; items col
  105 = the set]: 65 sets, bonus spells in cols 1, 3 .. 19, the one in col c needs c + 1 pieces
  (2/4/6, the 10-piece Field Trial set 2..10, 4-piece sets only col 3). Worn by a hero or a bot,
  their attribute auras change stats (Strong Defender 2 pieces: +30 Stamina) and their spell
  modifiers join the talents' (Vanishing Magician 4: Fireball / Frost Bolt +45; Healer of God 6:
  Prayer of Pure Faith -20 s). A flat value bonus (op 11) always adds: the data stores 8 of the 10
  as negative numbers while every text says "Increase". Bonus procs: see the next section.
  skills.json now carries the bonus spells (spell_data.py, 131 more spells, no others changed).
- Buffs are saved on logout (table character_buffs, wall-clock end, the timer runs offline) and
  come back on login; every world entry resends their icons (0x02b6 with the time left).
- Creature armour: creature_proto col 22 cuts physical damage (school 0 and weapon effects) from
  heroes and bots with the hero's armour curve at the attacker's level (`combat.armor_cut`):
  ~6-11 % on normal creatures, up to ~14 % on bosses; magic ignores it.

### Set bonus and talent procs (2026-10-28)
`procs.py`, tests `test_procs.py`. [C data] an aura 15 "Trigger Spell" effect: misc = the spell it
casts, base = chance %; the source's group mask (cols 44..47) = the spells whose cast sets it off.
The triggered spell gives duration (col 31), stack limit (col 52, now `Spell.stacks`), internal
cooldown (col 17) and "used up by the next spell it changes" (col 24 bit 4, `Spell.interrupt`).
The client has no proc handler, so when each fires is [I] from its text (`procs.TRIGGERS`):
- masked source: the caster's own cast of a spell in the mask, after it lands; crit-only ones need
  a crit among its hits (Elemental Phantom, Condense, Body Chasten, Compassion, Vanishing
  Magician's "removed by a critical spell hit");
- unmasked: own weapon hits incl. auto attack ("Melee and Ranged Attacks"), or: damage taken
  (Asylum, Accurate Block, Flame Revenge, Deep Sleep, Resistant Skin), damage from a creature
  spell (Balance, Salvation), while stunned/asleep (Resurrection, Rock Mass), under 25 % HP (Gift
  of Life), a creature swing (Counter Stance), parry (Warpath), dodge (Riposte), a kill (Wrath of
  Frost); aura 37 passive talents (Barrage, Martial Master) every period while in combat;
- running buffs with aura 15 proc while they last (Counter Stance, Deities Infused, Assassin's
  Contract); triggered spells never proc again.
- Legendary Lava gems embedded in worn gear (`gems.proc_spells`, items col 58, one at a time):
  bow 11898 on ranged weapon hits only, polearm 11900 / dagger 11908 on melee weapon hits only
  (weapon-hit events carry 'melee' / 'ranged'), shield 11902 on damage taken (2,475 Fire to the
  attacker + Fire Saint armour +3,000), hammer 11904 on healing spells and staff 11906 on attacking
  spells (their masks), warrior 11940 on weapon hits [I: its text names no trigger]; chance 15-30 %
  (100 % for 11940), internal cooldowns 20-25 s. Heroes only: bots have no sockets.
Hero (`SpellCaster.proc`, events from apply / autoattack / combat.swing / creature_spells.hurt /
gameplay.hit) and party bots (`bot_spells.proc`, from land / take_swing / take_spell / the bot
tick) run the triggered spell the usual way: stat auras -> hero_buffs / Bot.restat once per stack
(icon 0x02b6 with the stack count), modifier auras as buffs, damage/DoTs/debuffs on the target,
morale/vigor/mana restores, % heals (effect 26), % mana (32), Dispel Spell Aura (12), Reset
Cooldown (15, only its mask's spells: Bloodthirsty -> Shadow Blink). An aura refreshed by a new
stack no longer loses its icon at the old expiry (hero and bots).
Not simulated: aura 39 "when you move" (Duck mask: Duck Call does nothing; Guerrilla's spell is
missing), Brutal Impulsion and Vigilance (need critical hits taken), and the effects of triggered
auras the server does not model anywhere yet (movement / attack speed, stealth, damage taken by
school, creature armour break, "damage received" debuffs on creatures, silence on creatures):
these show their icon only. Stacks are not kept over a relog (the buff comes back at 1).

### Personal loot on the world bosses (2026-10-28, `personal_loot.py`)
- [C] The client's personal-loot window (DlgPersonalLoot) covers the creature entries its
  PersonalLoot::WorldCandidate lists: Gelinu 3832, Mato 3835, Palu the Slayer 3843 and King of the
  Ice Beasts 3844, the level-70 world bosses (maps 9, 6, 23). No ObjectCreate flag is involved:
  +0x760 is the creature's prototype, i.e. its entry. Wire layouts: protocol/personal_loot.py.
- The hello the client sends on every map entry is now answered "on" (status 0; it was "off").
  Tapping a boss corpse then sends roll (3) -> view (4) and opens the window with this hero's
  own roll; its claim button (or any row) takes every item and the money (5). What does not fit
  in the bag stays offered. Quest items only drop while a quest needs them.
- Group members whose copy of the boss dies with it roll their own loot (`Corpses.share`); bots
  get none. A client with the flow off (no hello reply) still loots the same per-hero roll with
  0x0300. Reroll (30 Hero Emblems in the client) is not offered; its button stays hidden.
- Not done: the client's 25 other personal-loot "candidates" (dungeon bosses 4202.., 3535..,
  4644.., 4426.., 4808..) keep the normal window; the client would add a personal button to it
  only for records the server pushes, and none are. `.mob ENTRY HP` spawns one at low HP to test.
