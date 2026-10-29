# Handover

Updated on every merge into main (see CLAUDE.md). Newest state first; keep it short.

Last update: 2026-10-29, power regen and melee reach (owner: vigor regen far too low, melee hits from metres away): `power.py` is one set of rules for heroes and party bots: Vigor 10 / s (was 2.5: one Rapid Shot per 12 s), Morale 2 / s plus 5 per melee swing landed and 3 per creature swing taken (as rage; was 1 / s and nothing from fighting), mana 2.5 % of max per 2 s in a fight and 6 % out of it plus Restore (was 1 %: a level-70 monk ran dry in 14 s); spell costs stay the client's. The hero's melee reach (auto attack and melee spells) is 3.5 m (`combat.HERO_MELEE_REACH`; was 6 m), as the client's Hero::CanCast rule (the two bodies touching); play.py `approach` walks up to a creature. Needs an in-client feel check; before that 2026-10-29, world bots removed (owner: too difficult): `world_bots.py`, its tests, `scripts/build_world_zones.py`, `world_zones.json`, `.worldbots`, the config keys and the smoke scenario are gone (history: commit e7a9049); party bots unchanged. 668 tests, 34 smoke scenarios + 40 players pass; before that 2026-10-28, every quest completable (`python3 scripts/check_content.py`: 1085 ok, 62 warnings, 0 broken, was 11): every container with item loot rows opens from the bag (`festival_games.is_box`: class gift packs, chests, Dungeon Reward boxes, the Mysterious Heart Box for Love Is War II...; the paid Charge boxes and the test item stay closed); the Dragon Boat zongzi drop from level 15+ creatures while that festival runs (`ANY_KILL_DROPS`, [I]: no table names a source); quests 400001 "Complete 4 arena matches" and 400002 "defeat the final boss 3 times in Legend mode across the latest five dungeons" count through game events (`quests.EVENT_QUESTS`, arena.finish / dungeon_mode.finish); the checker knows the dungeon scripts' bosses (Mechanical Origin), openable boxes and festival drops. Worktrees and merged branches cleaned up (only main left); before that 2026-10-28, Legendary gem procs (branch `setprocs`, `gems.proc_spells`, docs/GAMEPLAY.md "Set bonus and talent procs"): the Gear Mastery proc spell (items col 58) of the Legendary Lava gem embedded in worn gear joins the hero's proc sources next to set bonuses: bow on ranged weapon hits only, polearm/dagger on melee weapon hits only (weapon-hit events now carry melee/ranged), shield on damage taken, hammer on healing spells, staff on attacking spells, warrior gem 11940 on weapon hits ([I], its text names no trigger); chances 15-30 % (11940 100 %), internal cooldowns 20-25 s. Party bots have no sockets, so no gem procs for them. Checked with tests (680), smoke (35 scenarios) and headless (level-60 mage, staff gem 10050 embedded via 0x0A7A: Fire Casting after the 5th Fireball, then held by its 25 s cooldown); the movement speed of 11909 shows its icon only; before that 2026-10-28, festival mini-games (branch `festgames`; `festival_games.py`, data `festival_games.json` from `python3 -m ocserver.festival_data`, tests `test_festival_games.py`, smoke `festival-race`, docs/GAMEPLAY.md "Festival mini-games"): Run Quickly (Franky's daily 120 s race: visit Braund, Debrinia, Flying Jack, back to Franky; quest timer in the log, 0x0459 QuestFailed on time out, race parts -> Run Quickly!! item), Wisdom Questions and the Mid-Autumn quiz (Smart Emily / Smart Amy; the client's own chat-menu questions, scored from the links' scripts; 3 h / 1 h cooldown with the sigil aura; N right = N summer wisdom cards + a knowledge box), QiXi escort (Weave girl follows the hero to the Cowboy, phantom ambush halfway), Boss Rush (hourly, the four Gold Burning Horns one at a time, announced; held out of the normal spawns), 51 chat-menu exchanges parsed from the link texts (Doom's pumpkins, lucky candy, mooncakes, zongzi, medals, lucky crosses, boss cards; rune ones left out), event drops switched on by the calendar (small pumpkins now at Halloween, race parts, letter cakes), festival boxes open on use. Summer games run 1 Aug - 5 Sep. GM `.festival start|stop <name>`, `.festival games|rush|reset`. Checked headless with play.py (race, quiz + cooldown, box, Doom exchange + suit box, Boss Rush spawn, escort to the Cowboy + phantom) and the full smoke pass (35). Needs an in-client look: the quiz dialogs (random questions, has_aura branch after the sigil), the race timer in the quest log and the failed message, Weave girl running after the hero, the box Use button; before that 2026-10-28, item set bonus and talent procs (branch `setprocs`, `procs.py`, docs/GAMEPLAY.md "Set bonus and talent procs", tests `test_procs.py`): aura 15 "Trigger Spell" effects on worn set bonuses, learned passive talents and running buffs (Counter Stance, Deities Infused, Assassin's Contract), plus aura 37 passive talents (Barrage, Martial Master), now cast their spell for heroes (spellcast) and party bots (bot_spells). When each fires is [I] from its text (the client has no proc handler): masked sources on the caster's own cast of a spell in the mask (some crit-only), unmasked ones on weapon hits / auto attack, or damage taken (any, by a creature spell, while stunned, under 25 % HP), parry, dodge, kill, combat tick. Chance = effect base, internal cooldown = triggered spell col 17, stacks = col 52 (new `Spell.stacks`; icon shows the count, stats count once per stack), col 24 bit 4 = used up by the next spell it changes (`Spell.interrupt`); skills.json regenerated (only those two fields added). Dispel Spell Aura, Reset Cooldown (by mask), % heal and % mana effects work for the hero now. All 41 aura-15 set-bonus effects fire (35 distinct bonus spells, 36 triggered spells; 5 of those only show their icon, below) (Vanishing Magician 6: Fireball/Frost Bolt stack Flame and Frost 1..5 with +24 spell haste each, a spell crit removes it; checked headless on a local server, level-60 mage with the 6 pieces); not working: the Duck mask (aura 39 on move, its spell does nothing), and the parts of triggered auras nothing models yet (move speed of Balance, stealth of Salvation, damage-taken % of Blindage/Repression, "skill damage received" debuff of Dismemberment: icon only). Talents not firing: Brutal Impulsion and Vigilance (need crits taken), Guerrilla (aura 39). Stacks reset to 1 over a relog. Checked with tests (662+) and smoke (34 scenarios); needs an in-client look at a stacking icon; before that 2026-10-28, gems free and counted (branch `gems`, owner's rule): every socket is open (`default_sockets` open; sockets saved locked read as open), unlock and removal are free (no gold, Drilling Cones or Removal Pliers; removal still needs a free bag slot for the gem), embedded gems on worn gear now add their stats to the hero (`gems.gem_stats` in `session._hero_stats`; before they only showed), and only one Legendary gem (quality 6, the seven Legendary Lava gems, Malachite sockets) may be worn at a time (0x11, the client's "only one Legendary Unique Gem"). The Legendary gems' Gear Mastery procs (items col 58, aura 15: 15-30 % on ranged/melee hits, heals, spells or when hit) are now in skills.json for the proc system (set-procs). Checked headless with real gear: Lava Feather in the Axe of Phoenix-Killing raises crit 6.1 -> 7.4 %, a second legendary is refused, removal is free and gives the gem back; before that 2026-10-28, gear for party bots by trade (branch `botgear`; `bot_gear.py`, tests `test_bot_gear.py`, smoke `bot-gear`, play.py `give:ENTRY`, docs/GAMEPLAY.md "Giving gear to party bots"): portrait -> **Trade** on one of your bots opens the client's real trade window with it (0x0685 status 2; DlgTrade finds the partner with ObjectMgr::GetUnit, so a bot works); put items in, the bot locks for what it can wear (class mask, level, armour type, one per slot, two-hand rules as `_hands_free`, not clearly worse than its own pick) or says why not in party chat; lock yours and it wears them (stats, set bonuses, prefix stats, 0x0315 look), handing back earlier gifts it replaced (bag with the same guid, mail when full). Gifts are saved per master and bot name with the bot's looks (tables bot_gear, bot_keep), so re-adding a bot of that class brings the same bot in the same gear; closing the trade window empty opens the orders menu (what Trade opened before); Invite -> class menu -> its own class, or `.bot gear <name> reset`, takes everything back. play.py's `duel:bot`/`give:` now pick a party member, not a nearby world bot. Checked: tests, full smoke (33), headless play.py on the local server. Needs an in-client look: the trade window opening on a bot with its name, the bot's lock and its returned items on its side, the orders menu after closing an empty window; before that 2026-10-28, personal loot on the world bosses (branch `ploot`, docs/GAMEPLAY.md "Personal loot on the world bosses", `personal_loot.py`, wire in protocol/personal_loot.py): the client's DlgPersonalLoot window covers creature entries 3832 Gelinu, 3835 Mato, 3843 Palu the Slayer, 3844 King of the Ice Beasts (+0x760 is the creature prototype, i.e. the entry; no ObjectCreate flag). The per-map-entry hello (0x0B10 type 0) is now answered on (was off); roll/view/claim (types 3/4/5) show this hero's own roll and the claim takes all items and money (what does not fit stays); group members whose copy dies re-roll their own (`Corpses.share`), bots get none, reroll (30 Hero Emblems) is hidden, a client without the flow still loots the same roll via 0x0300. 0x0B10 moved from economy.py to loot.handlers. play.py `ploot`, `.mob ENTRY HP`, smoke scenario personal-loot (33 scenarios pass). Checked with tests, smoke and headless play.py only: needs an in-client look that the window opens on a boss corpse, shows the money row and item, and closes after the claim; the 25 other client "candidates" (dungeon bosses) keep the normal window; before that 2026-10-28, hero stats cache, two-player smoke, world bot spread (branch `perf`): the hero's stats are kept 1 s (`session._hero_stats`; every gear/level/buff/talent change recomputes at once through refresh_hero_stats), instead of a DB read and two stat passes on every creature swing, hero swing and cast; `scripts/smoke.py` now also runs two-player PAIRS (seeing each other move, party invite/accept, whisper, player-to-player mail with money): 32 scenarios + 40 players pass; world bots no longer stand on one point (new bots and unseen arrivals get an offset, `world_bots.py`). In flight: sessions set-procs, festival-games, bot-trade, personal-loot (see "In flight"); before that 2026-10-28, item set bonuses, saved buffs, creature armour (docs/GAMEPLAY.md "Item set bonuses, buffs over logouts, creature armour"): 65 item sets from the client table (`data/catalog/item_sets.json`) give heroes and bots their 2/4/6-piece bonuses (stats and spell modifiers via `hero_buffs.set_bonus_spells`; procs not yet); buffs survive logout and restarts (table character_buffs) and their icons come back on every map entry; creature armour (col 22) cuts physical damage 6-14 % (`combat.armor_cut`). Checked with tests and the full smoke pass (28 scenarios + 40 players); needs an in-client look at a set's bonus on the character sheet; before that 2026-10-28, whole-game smoke test and stat buffs: `scripts/smoke.py` runs its own local server and 28 scenarios at once through the wire (logins for every class, level curve, a human's first quests 19 and 6 with kills, loot, turn-in and equipping the reward, auto attack and spell kills, vendor buy/sell, potion and scroll use, death and release, mounts, talents, bot party dungeon, bot orders, legend 70, the dungeon queue, world bots, guild, titles/achievements, mail, auction, arena 2v2, duel, gathering, dummies, chat) and fails on any server Traceback; `--load 40` (also passed at 100) adds that many players fighting at once. play.py gained `attack`, `loot`, `talk`/`qaccept`/`qfinish`, `release`, `vendor`/`buy`/`sell`/`equip` and `@ENTRY` guids. Fixed from it: a client that drops its connection no longer leaves a Traceback (BrokenPipe / Windows WinError 64/121 now caught in gameserver), and a session closed before a late timer (dungeon_mode.after_entry) no longer writes to its closed capture (`session.closed`). Stat buffs (`hero_buffs.py`, docs/GAMEPLAY.md "Stat buffs on the hero", tests `test_hero_buffs.py`): scrolls, cakes, elixirs, Dan pills, blessings, the hero's buff spells, bots' buffs on the hero and the hero's passive talents change real stats, XP (Saintly Blessing), damage done/taken and healing; codes read off the client's spell texts; `.stats` lists buffed numbers and running buffs. Checked headless (Scroll of Stamina I: HP 211 -> 261; Small Cake: crit 5 -> 10 %). Needs an in-client look: the character sheet after a scroll; before that 2026-10-28, party bot talents and smart spells (branch `bot-spells`; `bot_talents.py`, `bot_spells.py`, `bot_rotation.py`, `bot_brain.tags`, GM `.bot talents [name]`, tests `test_bot_brain.py`, docs/GAMEPLAY.md "Party bot talents and spells"): every party bot has a full talent spec for its role and level (hero's points and Talent-window rules; tank Guard tree, healer Divine, mage Frost, ranger Archer) that really applies (taught lines, spell modifiers, attribute auras on its stats) and a priority brain over its whole kit, every spell classified from its effects (defensives at low HP, Prayer/Ring/emergency heals, area taunt, buffs, DoTs, area on packs, resource and cooldown use, no cooldowns on dying targets). Checked headless (local server, play.py: Knahswahs at 20 and 45, Lower City at 50). Needs an in-client look: aura icons on bots and creatures, the Charge dash; before that 2026-10-28, roaming world bots (branch `world-bots`; `world_bots.py`, `data/catalog/world_zones.json` from `scripts/build_world_zones.py`, GM `.worldbots`, tests `test_world_bots.py`, docs/GAMEPLAY.md "World bots"): 222 server-run players over the 13 open-world zones with wildlife (maps 1, 4, 6, 7, 13, 20, 23; zone level ranges from the client's zones table + creature and quest levels), each at a hunting spot's level with that level's gear (incl. the epic sets) and spellbook; they run between hunting spots, quest hubs and vendor towns on the navmesh, mount from 20, rest, drink, die and revive, and fight the zone's creatures in every watching hero's world with no XP/loot/quest credit to anyone and never a creature a hero targets, stands within 30 m of or needs for a quest. Every hero within 100 m sees them; they never join groups. Unseen bots coast every 5 s (no packets). Config `world_bots_enabled` (off in Config, on in config.windows.json), `world_bots_per_zone` 4, `world_bots_density` 0.12. Checked headless (local server, play.py: a new hero at the Fallen Leaf start sees level 2-6 bots run, cast, take swings and kill Goblin Miners). Needs an in-client look: bots' run animations and facing, the mount on a bot, creatures turning on a bot, bots' kills fading; before that 2026-10-28, bot epic sets (branch `bot-gearsets`, from the work left uncommitted in the balance worktree): from level 60 party bots wear a whole epic dungeon/raid set (items col 105 = item_set; highest required level, most pieces, best for the class or a near-equal one picked by the bot's name; PvP Combatant and test sets left out, one piece per slot; level 60 e.g. Gritty Mountain Defender / Bloodthirsty Wizard, level 70 the 5-piece world-raid sets), and at 70 the Scanner quest weapons (warrior Axe of Phoenix-Killing + Shield of the Ghost-King, mage Fan of Prophecy, ranger Dual Swords + Eagle Head Bow, monk Oriental Zither of Kite's Plume) (`bot_brain.pick_set`, `SCANNER_WEAPONS`). Set bonuses are not applied yet. Checked headless (the weapons in the bots' ObjectCreate); needs a client look at how the bots look; before that 2026-10-28, dungeon scripts part 2 (branch `boss-mechanics`): the guide items first left out are in (the client data has them): Lamiyt from the Activated Lava Sigil on Wethvive (legend, "A Sultan's Lament"), Qiu Yuelan from the Scanner at the Arcadian 'Quest_create_boss' trigger (legend; her class drops feed the Ghost King quests), the Abyss gear levers and Origin switches (type-5 static objects the script shows; taps are 0x0247 at the object), the Field Trials opened by their amulets (healer trial: Cython and Pytric join as party bots), Eristar's death-way notice; item uses and object taps go to the script first (dungeon_scripts.handlers wraps 0x031B/0x0247). Fixed: Gameplay.refresh raised "creature limit reached" (and stopped refreshing) when script adds filled the limit. Roku's harp puzzle is not in this build. Checked headless: Qiu Yuelan summoned and fighting, a lever pull. Needs an in-client look: the levers' models and tap, the amulet/sigil/scanner item use; before that 2026-10-28, dungeon boss mechanics and events (branch `boss-mechanics`, audit Missing 4, docs/GAMEPLAY.md "Dungeon scripts"; `dungeon_scripts.py` engine, `dungeon_bosses.py` content, tests `test_dungeon_scripts.py`): every dungeon of the public field guide has scripted bosses (the client's per-boss spell lines, String_Script yells, HP phases, adds, shields, enrage stacks) and events (Knahswahs gate -> Cosmo, Relic's Key Tharrath escort + ritual waves, Eristar champions/dragon stages, Lower City vines + Ninth Gate, Palace oblations/energy ball/Sayiddy/ancestors, Eidolon sleepers/crystals/memories, Ziggurat random door, Abyss Queen + Origin, Arcadian Lendoerl, Flame chases, Khalin's lords, trial mentors, Pirate captain); scripted dungeons finish on their final boss; gated spawns sit in `instance.held` (Gameplay.refresh skips them); energy balls/cores and sleeping survivors now spawn in dungeons. Checked headless (local server, play.py: Knahswahs to Cosmo and "finished", the Relic's Key escort and first wave, every final boss's script). Needs an in-client look: creature yells (0x0421 from a creature guid), boss cast bars/auras, escorts walking, the 0x009B faction change on the Palace ancestors. Not done (reasons in dungeon_bosses.NOT_DONE): Lamiyt, Qiu Yuelan, the Abyss gear puzzle, Roku's harp, the healer trial; before that 2026-10-28, quest content check (`python3 scripts/check_content.py`, report docs/CONTENT_CHECK.md, merged from quest-checker): every quest's giver, turn-in NPC, kill targets, collect sources, gates, chain and rewards, plus vendors, travel, dungeon entrances and loot levels, checked from the server's data and spawn code; 1147 quests in the game, 1080 ok, 12 broken, each with its reason (festival item boxes the server does not open, arena counts, Mechanical Pyramid energy-core adds and the Mechanical Origin event boss, which belong to the dungeon scripts). New objective kinds: use quest objects, cast spells, collect from objects, quest-giver boards (`quest_objects.py`), gossip scripts (teleports, item gives, NPCs turning hostile, summons: `gossip_scripts.py`); provided items (quests.tbl col 127/131), quest items made by using another item (`creates`), escort ambush and giver-only NPC placement, cut Eternal Iceland chain (244..290: its NPCs stand nowhere), daily bounties without rows given by their turn-in point's NPC (Arzarany, Kristna), legend twins: a legend run's kill counts the quest's twin entry and drops its quest items (`mob['twin']`). Fixed: `festivals.apply` (run at login) rebuilt the spawn lists without quest spawns, so none showed in play. Checked headless with play.py on the local server (105 note -> name list, 1269 Lu Gong's Spell, 816 Sayiddy, 229 Swordskin ambush appears on accept, 739 bounty from Arzarany); not checked in the client: the quest-object taps and the twin kill in a real legend run; before that hero numbers from live-game readings (public ubiquitous-server project's docs/GAMEPLAY_READINGS.md, credited in docs/GAMEPLAY.md; facts only, no code): `scripts/build_player_curves.py` -> `data/catalog/player_curves.json` (Str/Agi/Sta/Wis per class and level, base HP + 10/Stamina, base mana + 15/Wisdom, XP to level, HP regen per 8 s; 61-70 extended); attack power exact per class (warrior 3L+2Str-20, mage 3L+Str-6, ranger 2L+Str+Agi-20, monk 2L+2Str-20); kill XP 50+5x hero level, +5 %/level above (max +50 %), -10 %/level for 1-2 below then linear to grey at 5 + level//20 (all 14 readings exact); dungeon mode and exhaustion stored per character (`character_dungeon`); reference clones (read-only) in ../reference/; before that 2026-10-28, party bots finished (audit Missing 3; `bots.py`, `bot_menu.py`, tests `test_bot_tactics.py`, checked headless): tank taunts adds off the healer (Shield Slap's Threat effect, morale kept for it), damage bots sleep/stun one extra add of a 3+ pack (Winter Sleep, Shadow Strike) and leave it, interrupts also with Spell Interrupt spells (Cyclone, Dragon Tail Kick...), melee damage stands behind its target, no walk ends in an area spell, the master's death no longer ends the fight (bots finish it, a monk bot resurrects the master at 50 %; last bot down = wipe, dead bots wait for the master); orders `.bot follow|stay|clear|stop` and the same without chat (see "Party bots: control from the client UI" below); before that 2026-10-23, balance pass (branch `balance`, audit Missing 5, docs/GAMEPLAY.md "Balance"): creature_proto col 14/15 is the swing damage and col 53/54 the money in copper (yesterday's build had them the other way round: level-70 trash hit for ~1,380-2,400 instead of 450-530, bosses 24-60k, hence the BOSS_CAP stopgap, now removed; `combat.creature_damage`, `loot.roll_money`; beasts and critters now drop no coins, as the data says); rank factors for templates without damage are the data's medians; legend dungeons give each creature its same-name level-60/70 twin's HP/damage/attack time (`dungeon_mode.DungeonModes.twin`, 114 of 132 templates; the rest keep the scaling); hero HP = 60 + 6L + 0.75L^2 + 10 per Stamina past 20, MP = 60 + 15L + 15 per Wisdom past 20, WoW 2.x rating table and armour curve (`hero_stats`; geared level 70: warrior 11.9k HP, mage 8.1k HP / 10.6k MP); XP to level = 120L^2 + 200L, kill XP 45 + 5L + 0.4L^2, elites x2 (`progression`; existing characters keep their level, the bar just gets longer). Checked headless (play.py, local server): geared level-70 warrior kills a level-70 normal in 13 auto attacks taking ~145 a swing, ~830 a swing from Leonhart (level-70 boss); geared mage kills it with 3 Fireballs and survives 3 Leonhart swings (~2600). Needs an in-client look: the character sheet numbers, fights at 10-30; before that 2026-10-22, stats in play: spell damage/heals add spell power / healing power x max(cast, 1.5 s) / 3.5 s, spread over a periodic aura's ticks (`spellcast.power_bonus`, heroes and bots); mana regen is 1 % of max + the Restore stat (wisdom, mana-regen items) per 2 s; out of combat HP comes back 2 % per 2 s + the HP-regen stat. Every item stat type in items.json is summed by hero_stats; before that packs and hands: creatures aggro as packs (creature_spawns col 34 = pack leader spawn, added to gameplay.json spawns as `leader`; plus hostile neighbours within 5 m, 8 m in dungeons, no chaining; `CreatureAI.pack`); in dungeons the bots clear on their own and the tank leads: walks the navmesh to the nearest pack and pulls it from 20 m (`.bot stop` keeps it off); two-handers (items col 11 = 0xF) and off-hand items never share the hands, the other one goes to the bag (`session._hands_free`, also slot validation on drag); tank bots wear one-hand + shield; before that creature melee from creature_proto col 53/54 (damage per swing) and col 12 (attack ms); templates without it use the per-level median of ranks 0-2 x rank factor (rank 3 x7, bosses x20), bosses capped at half a geared same-level tank's HP [I] (`combat.creature_damage`); bots wear the best-scoring gear for their class up to Epic (`bot_brain.gear_score`); before that in-client test pass fixes (testing_v0.5): auto attack is a real swing loop (`autoattack.py`: 0x013B/0x013E/0x013D; it used to cast spell 5 on the hero); queue pop sends the hero's role (0 tank, 1 healer, 2 dps); finder rewards from the client's `dungeon_reward` table (`dungeon_rewards.json`: XP, copper, a box); after a queued run a quiet 0x0A0E resets the client's finder state; the dungeon mode is sent on entry; exhaustion pool (fields 72/73, 0/100, legend clear uses 25) because a legend Find Group needs used < max; queue types 0-3 (random/specific x normal/legend, entry = index*2 + legend). Legend levels: the client table's 60 or 70, 70 for Insane Arcadian and the walk-in legend dungeons (Sky-Summit, Flame); legend creatures keep their own loot at their own level plus the APK's 'Level 60/70(legend)' rows, bosses 'Boss all Legend' + the killer's class 'BOSS ... Legend'. Bots: dungeon level inside dungeons (not the master's), navmesh paths, run with player MoveInfo (0x0223 legs, 0x0224 stop; Players ignore 0x0096 moves), facing atan2(dx, -dz), formation behind the hero's run direction. Mounts checked in the client (all 138 via `.mount all`). Needs a client check: legend loot, bot facing, the finder after a run; before that 2026-10-21, audit Missing 4, scripted content (checked headless, not in the client yet; `festivals.py`, `achievements.py`, `mounts.py`, `talent_presets.py`, `airborne.py`, docs/GAMEPLAY.md "Scripted content"): festivals run by a date calendar (Halloween is on now: Pumpkin Head spawns), achievements (0x0899 list with progress, 0x0897 toast, money/item/title rewards, kills and PvP counted), mounts (permit -> riding skill -> bond -> mount spell -> 0x0900 with +run speed, 0x0903 -> 0x0901), talent presets (0x0B20/0x0B21, 8 named pages saved/applied), air autorun 0x0AE0..2 accepted (jump telemetry: the client has no flight paths); before that audit red items part 1 (checked headless, not in the client yet): dungeon difficulty (`dungeon_mode.py`: 0x0690 legend/normal per group, legend instances raise creatures to the legend level 60/70 with HP by the median per level and bots follow; the last boss finishes a dungeon: today's list 0x0AC7, Dungeon leaderboard for legend runs, the finder reward 0x0A10 paid to heroes who came from the queue; legend queue entries switch the mode; teleporter permission 0x0510 -> 0x0511; 0x050D ignored). Consumables (`consumables.py`): potions, food/drink, teleport scrolls used from the bag (skills.json `item_spells`, 788 items, regenerate with `python3 -m ocserver.spell_data --assets <ONHMAssets> --out data/catalog/skills.json`); scroll attribute buffs only show their aura. Bots: mana/morale/vigor with the hero's costs and regen, sit to rest after fights, drink potions, ranged bots fan out 12 m from the target. Talents (0x0293/0x0297) were already handled; before that players see each other (`visibility.py`, docs/GAMEPLAY.md "Players see each other"): heroes on the same map and instance within 100 m get each other's ObjectCreate, moves (the client's MoveInfo relayed as S2C 0x0223..0x022c), HP/resource, casts, death/revive, guild name and gear, and 0x009C on leaving range, map change, select, logout or disconnect; two players can now duel (target, 0x0197 question, 0x0198 answer). Checked headless only (two play.py clients); before that items and economy (workstream 5): bank, stack split, gem sockets, Nick's shop, black market, lucky chests, player trade, group loot rolls (bots roll for gear they can wear), the account shop reply that shows Hero Emblems as the client's rune balance, VIP cards, the gift bag and the personal-loot hello (see "Items and economy" below; checked headless, not in the client yet); before that PvP (workstream 3, `pvp.py`, `arena.py`, `leaderboard.py`, docs/GAMEPLAY.md "PvP"):
duels (with your own party bot; player-vs-player duels are coded but players can't see each other yet), the
arena (queue, auto enter confirm, 2v2/3v3/4v4 on maps 10-12 against a server bot team, your party bots +
temporary bots as team-mates, countdown, result, Elo ratings, arena points, top list/search) and the weekly
tournament boards (Arena and Arena Point filled by the arena). Enemies are made attackable with 0x009B
ChangeFaction (team 5) and sit in the hero's creature list as proxies. Checked headless only; before that
character services and daily systems (workstream 6, `services.py`): daily quests
reset at local midnight and repeatables are offered again at once; rename, appearance change, daily login
bonus, exchange codes, quest sharing, SOS, inspect, tab target and the other menu buttons answer.
Checked headless only; before that guilds, guild chat, local channels and titles (workstream 4, `guilds.py`,
`channels.py`, `titles.py`): create a guild with the Guild Stone, invite/join, ranks, kick, notice, member list,
Guild chat, guild names under heroes (and on party bots), Local chat per zone channel, the chat player card,
titles (`.title add`). Checked headless only; before that creatures cast their spells (workstream 2, `creature_spells.py`): 1077 creature
templates have a kit from the creature spell pool (spell_new skill line 18) with cast bars, damage, heals on
allies, stuns; bosses (creature_proto col 3 = 4/5) fight in three HP phases; party bots take spell damage,
step out of area spells and interrupt with Charge / Winter Sleep / Phoenix Storm. Checked headless only; before that protocol reference complete (workstream 7): `docs/PROTOCOL.md` documents all 524 entries (197 C2S send paths, 307 S2C handlers + extra senders); 55 entries still have [U] parts (personal loot record FUN_100053110, LootMsg kinds, leaderboard records, talent presets, DlgChatPlayerInfo/ShowShareQuery readers). Regenerate with `python3 re/tools/protocol_doc.py` after merges so the status column stays true; before that protocol reference part 2 merged: S2C layouts for loot/items/bank, trade, gems, black market, lotto, personal loot (header only), VIP, appearance change, rename, account shop, daily bonus, dungeon finder; S2C the server already sends quote the layout from the server docstrings; 379/524 entries documented (`docs/PROTOCOL.md`); before that protocol reference part 1 merged (workstream 7, branch `protocol`): `docs/PROTOCOL.md` has one entry per opcode (all 197 C2S send paths with layouts, callers and server status; S2C duel/arena/guild layouts so far, the other S2C entries list address/status and say "not yet documented"). Edit `re/data/protocol_notes.md` and rerun `python3 re/tools/protocol_doc.py` (status comes from the live server code, so rerun after merges); before that 2026-10-21, testing_v0.5 built (`../ipas/testing_v0.5.ipa`, not yet installed or checked in
PlayCover/iPhone): v0.4 + a first-launch progress bar (`re/tools/progress_tweak/`, see "Client builds"
below); before that 2026-10-20, owner rule: no pay-to-win, no runes; rune prices are paid in Hero Emblems
(item 10946, 1 per rune; docs/ROADMAP.md). Bag/bank steps priced in runes now take Hero Emblems
(storage.py). The emblem count still has to be reported as the client's rune balance (items-economy
workstream), until then the client blocks those buttons itself; before that seamless dungeons: the client's dungeon queue works (`dungeon_queue.py`: join pops
after 2 s, the "enter?" box takes you in; 18-entry table from the binary, level-gated), and entering any
dungeon (queue or walking in) fills a short group to tank/healer/2 dps with bots at the dungeon's level;
those auto bots leave when you come out (`.bot auto off|on`, config `bots_auto_fill`). Epic drop rates
from the APK loot: bosses drop an epic every kill, trash 0.1-1 %, 1-3.6 per full clear. Roadmap in
docs/ROADMAP.md with workstreams 2-8 running in their own sessions. Queue not yet checked in the
client; before that bots look like real players (a race from the master's side, random gender,
appearance bytes in ranges every race has art for, race/gender names) and `.bot clear` / `.bot stop`: the
tank bot (else the first damage bot) pulls the nearest hostile creature within 40 m of the master whenever
no fight is on and everyone is above 60 % HP. Not checked in the client yet; before that smarter party bots (`bot_brain.py`): bots take the dungeon's level inside one
(75th-percentile creature level: Knahswahs 20, Eristar 40...; `.bot party` there, or existing bots re-level
on entry), wear the best class/level gear from the item catalog (armour type per class; col 15 item level,
col 16 required level or the item level capped at 70), and cast their real spellbook (SpellBook.kit with
their class's talent lines): area spells on 3+ grouped enemies (tank 2+), else the strongest ready single;
the healer uses heal thresholds from mod-playerbots (critical 25 / medium 65 / top-up 85 %), Ring of
Healing on 2+ hurt in range, else a single heal on the weakest. Also fixed a crash in kill sharing with a
bot in the group (PlayerMember.same_place). Checked headless; before that party frames no longer list the player themself (each member's 0x0410/0x0411
lists only the others; the client drew every listed member), `.bot party` fills the group to tank +
healer + 2 dps around your class (warrior tank, monk healer, mage/ranger dps), and bots get a hero's
max HP and defence rolls for their class/level/kit (hero_stats.compute). First dungeon run with bots
(Knahswahs, XPTest 10 + warrior + monk): the bots followed into the instance, fought, and the party was
wiped by Human Prisoner Capo 2690 (level 20 boss); bots revived after; before that party bots step 1 (`bots.py`, tests `test_bots.py`): `.bot add
<warrior|mage|ranger|monk> [name]` makes a server-controlled Player (guid 0x20a7e00000n, sent with the hero
create packet: [C] SpawnUnit builds a Player for any other 0x20a guid) wearing its class start kit, adds
it to your group (party frames), and it follows you (0x0096) and reappears after map/dungeon changes;
`.bot remove [name|all]`, `.bot list`; bots leave when you log out. **Seen in the client:** Elowen the
mage shows as a robed player with a staff, name over head, and in the party frames. Step 2, combat:
bots attack the master's target once it fights (else whatever chases the master within 30 m) with
their class's first spell (Swift Strike / Fireball / Rapid Shot / Arrow of Faith, real cast times and
visuals); a monk heals the master below 70 % HP (Rapid Healing). Creatures still only attack the
master (no threat/tanking yet). **Combat checked in the client (17:58):** with Elowen (mage) and Oswin
(monk) in the party, attacking a `.mob 975` goblin made both cast at it (0x024A from the bots: Fireball
10000, Arrow of Faith 10588; Oswin's hit logged as attacker 0x20a7e000002 for 10). Step 3 (threat): creatures keep a threat table and hit their top-threat unit (0x013A ChangeTarget,
10 % stickiness); warrior bots count 3x and go for creatures hitting someone else; bot heals add half as
threat. Bots take the hero melee formula, show HP, die (0x0507), leave threat tables, and revive with full
HP 10 s after the fight (0x0502). **Checked in the client (18:32):** XPTest hit a Prairie Wolf (it targeted
him), Brannoc (warrior bot) hit it for 28 and the wolf switched to Brannoc (0x013A) and bit him for 6,
Oswin (monk bot) hit for 28, Brannoc killed it. Bot death/revive checked headless only. Next: mana/rest, smarter
rotations, bots in group dungeons. Ideas from mod-playerbots / BloogBot, no code taken; before that bag sizes and auto-sort (`storage.py`, tests `test_storage.py`): the bag was
120 slots (10 pages); now each character has stored sizes from storage_upgrade (bag 12, gem bag 12,
bank 24, gem bank 24; existing characters' bags grow in 6-slot steps to cover their items), bag
upgrades (0x0310 -> 0x0311) charge the table's money (gem-priced steps 66+ refused: no gem currency
yet), and the sort button (0x032A) packs the bag by class/subclass/quality with 0x0314 swaps then
0x032B. No stack merging yet. **Checked in the client (v0.4, XPTest):** the bag shows 2 pages (18 slots
to cover its items) instead of 10, and the sort button sorted 10 items ("Auto-sort Complete").
A client that pressed sort before this fix keeps waiting for 0x032B until it is restarted.
Restored icons checked too: Cool Kevin 516767 shows its icon in the bag; before that testing_v0.4 built and running in PlayCover (`../ipas/testing_v0.4.ipa`:
v0.3 + the APK icon kit `../apk-2.5.1-patch/icons-gbmp/` + `re/tools/patch_asset_manifest.py`, which
writes the new manifest's SHA-256 into the client (it rejects any other manifest) and puts the
loading-screen texts into English; pack local headers must say GBMP). First launch copies about 2.9 GB to
the container's Application Support/ONHMAssetSets/<manifest sha> (the old v0.3 set is still there).
Admin site: item catalog with the restored icons, guide rewritten. Icons checked in game (Cool Kevin); before that travel merged (area triggers into/out of every dungeon and between maps,
teleporter NPCs with the area-map "bus" prices, summoning stones; checked headless, not yet in the
client); before that quest marks fixed (purple only on daily/repeatable quests) and class/race-only
quests limited to their class/race (docs/GAMEPLAY.md "Quests"; not yet checked in the client); before that Android client built (`../ipas/onhm-android-v0.1.apk`, docs/ANDROID.md;
not yet run on a device); before that gathering moved onto the real Ore_Point spawns with APK zone pools and node
loot; before that APK prefixes/rare spawns/spell groups merged (random item prefixes with
schema v11 `items.prefix`, zone_creature rare spawn chances, talent modifiers over all four
spell-group mask words; checked headless, not in the real client); before that APK icon patch kit merged (docs/APK_2.5.1.md "Blank icons on iOS":
157 item/spell icons blank on iOS restored from the APK; built in ../apk-2.5.1-patch/icons/, not
installed yet); before that 2026-10-20, APK 2.5.1 third pass merged (docs only: docs/APK_2.5.1.md "Third pass";
the 2.5.1 client speaks our exact protocol, its other assets are not better than iOS); before that
APK server tables merged (real loot tables, start kits for new
characters, creature patrol routes, quest phasing; checked headless; APK loot also checked in the real client 2026-10-20);
before that 2026-10-19, world audit merged (creatures spawn by creature_proto col 6 reaction, not
by name; docs/WORLD_AUDIT.md); before that creature pathing merged (creatures walk around walls; checked headless on
the real map data, not yet in the real client); before that groups and dungeon instances, the auction
house (schema v10), the restart handover and mail. Then a493c1c: DB writes roll back on error (a
failed INSERT in the old server held the write lock, so the v10 migration hit "database is locked"
during the restart handover and the PC rolled the auction deploy back).

## Where things stand
**Party bots: talent specs and a priority brain over the whole kit (merged 2026-10-28, branch `bot-spells`;
`bot_talents.py`, `bot_brain.tags`, `bot_spells.py`, `bot_rotation.py`, tests `test_bot_brain.py`, docs/GAMEPLAY.md
"Party bot talents and spells").** Specs: the hero's talent points spent by the Talent window's rules, main tree by
role scored from the rank spells' effects (warrior tank 115 Guard, monk healer 120 Divine, mage 112 Frost so it has
Winter Sleep from 34, ranger 117 Archer), the rest in the other tree; `.bot talents [name]` lists spec and kit.
Talents apply: taught lines only when learned, spell modifiers on cost/cast/cooldown/values/duration/radius/crit,
attribute auras on stats (ids [I], read off the talent texts; list in bot_talents.py). Every kit spell is tagged
from its effects (incl. triggered and EtherealAOE spells): single, area, dot, heal, group_heal, taunt, area_taunt,
control, interrupt, defensive, party_buff, offensive, mana, escape, enchant, reset, gap, resurrect; bot spells now
land with all their effects and auras (`bot_spells.land`: DoT/HoT ticks, %-heals, resource, area taunts, dashes,
fields, buffs with stats/max HP/damage taken/absorb/invincible, aura icons). Brain order in bot_rotation's
docstring. **Checked headless** (port 7194, play.py): Knahswahs (tank Vitality Shout, Charge, Lacerate, taunts;
mage Frost Blast on 3-4, Winter Sleep, Frozen Mind, Energy Field; ranger Shooter Stance, Split Shot, Shadow Strike CC,
poison; healer Restore on the tank, Rapid Healing, Fire of Faith), Lower City (Rampart, Counter Stance on 2 loose,
Guardian Stance at 39 %, Ring of Healing on 2 low, emergency Rapid Healing at 14 %, Divine Breath at 32 % mana,
Divine Light, potions). A pull of 4-5 extra elites on an idle master still wipes the bots (balance, not brain).
**Needs an in-client look:** aura icons from bot casts on bots/creatures/the master, the Charge / Shadow Blink dash
(a fast MoveInfo run), Vitality Shout's max-HP change on a bot's frame. Known [I]/[U]: resist auras are not simulated
(bot buffs on the master change its stats since 2026-10-28, hero_buffs.py; talent and set procs run, procs.py).

**Party bots: tactics and control from the client UI (merged 2026-10-28, branch `bots-polish`; `bots.py`,
`bot_menu.py`, `bot_brain.py` taunt/control/resurrect lists, `combat.party_check`, tests `test_bot_tactics.py`).**
Control without chat, all from buttons the client already has (the chat windows reuse String_Menu texts,
so their wording is the client's own): target a bot -> portrait -> **Trade** opens a trade window to give it gear (see the bot gear entry at the top); closing it empty opens its orders (menu 8492:
"attack with my weapon" = clear, "attack with my spell" = stop pulling, "protect my friend" = follow,
"heal my friend" = stay); **Invite** on one of your bots opens the class menu (8488: might = warrior,
shadows = ranger, arcane = mage, weapon and shield = warrior, heal = monk; the "300 Star Tokens" line is the
client's, nothing is charged) and swaps that bot; team window **Invite by name** with `warrior`, `mage`,
`ranger`, `monk` (or `tank`, `healer`) adds one, `party` fills tank + healer + 2 dps; **Kick** dismisses a bot;
promoting a bot to leader is refused. **Checked headless** (play.py on a private server, port 7191): every
menu path (trade -> 0x0517 8492, 0x0518 script 4 / 3 -> "hold their places" / "follow you", invite -> 0x0517
8488 -> swap, invite "mage" adds, kick removes); in Knahswahs (`.dungeon 14`, ranger hero, level 20) the tank
pulled packs, taunted the Capo, the mage slept an Elf Prisoner (interrupting its Knockdown). **Needs an
in-client look:** that the portrait Trade button on a bot opens the NPC chat window (0x0517 with a Player guid;
HandleGossip takes any unit) with the bot's name/portrait and that its options send 0x0518; Invite on a bot
already in the group (the client may refuse it itself, then use the team window's invite box); the sleep aura
icon on the controlled add (0x02b6 from the bot); melee bots visibly running round to the back; the master's
DlgRevival closing on a monk's Resurrect (0x0502 at 50 %). Known: at level 20 a 4-pack with the Capo can still
kill the healer when the hero stands idle (one taunt per 5 s / 30 morale; numbers are the balance session's). The
tank's other attacks leave the morale its next taunt costs (`Bot.affordable`). Re-checked after merging the
balance pass (2026-10-28, `sh scripts/local_server.sh`, play.py): every menu path again, and in Knahswahs
with `.bot clear` the tank pulled a 3-pack and a 4-pack, taunted the Capo, the mage slept a Human Prisoner,
all 7 died, nobody fell. Note: a by-hand follow/stay/stop turns pulling off for that character until
`.bot clear` (also in dungeons). **In-client checklist** (PlayCover): 1. Trade on a bot's portrait opens
the chat window with the bot's name, its 4 options answer; 2. Invite on a bot opens the class menu and the
swap shows the new bot in the party frame; 3. team window Invite "mage" / "party" adds bots, Kick removes
one; 4. the sleep icon on the slept add; 5. melee bots behind the target, facing it; 6. a monk's Resurrect
closes the death dialog; 7. bots walking out of a boss's area spell.
Ideas not done (from reading a public playerbots module, ideas only): a bot accepts gear the master hands it
by trade and wears it (trade is the orders menu now, so it would need a menu option); bots leave creatures
other players are fighting in the open world; bots answer a group mate's summon; short idle pauses and
emotes after a fight; bots that keep playing while the master is offline (Back burner).
**Scripted content (merged 2026-10-21, branch `scripted-content`; `festivals.py`, `achievements.py`, `mounts.py`,
`talent_presets.py`, `airborne.py`, data `achievements.json` / `mounts.json` from `python3 -m ocserver.content_data`,
tests `test_scripted_content.py`, docs/GAMEPLAY.md "Scripted content", AUDIT Missing 4):** session.py only registers
them (before visibility); they wrap 0x004E, 0x031B, 0x0247, 0x0137, Gameplay.kit/award_kill/combat.hero_died,
session.send/close and pvp.Fight.down (kill counting). Tables created by the modules: `character_achievements`,
`character_achievement_counters`, `talent_presets`. **Checked headless (local 7111, play.py):** `.festival` lists
509 Halloween today; Human's Riding Skill I manual -> 0x0257 6952 + 6953, Bond: Brown Horse -> 0x0257 6978, cast 6978
-> 0x024a 3 s, 0x024b, 0x0900 (mount 3060) + field 22 = 0.2, raw 0x0903 -> 0x0901 + field 22 = 0; 0x0898 -> 8427-byte
0x0899 (187 rows); `.level 10` -> 0x0897 "Level 10" + 20000 money + title 1 "Hello World"; the 0x0B21 hello 3 s
after entry. Talent preset replies are checked against a Python port of the client's validator (tests).
**Checked in the client 2026-10-21 (testing_v0.5, PlayCover):** `.mount all` teaches all 138 mounts, they list in Spells -> Mount, tapping one mounts the hero (seen riding, faster). `.mount <name>` / `.mount off` for tests.
**Needs an in-client check:** the mount on other players' screens, the mount
skill button and the dismount button; the riding/mount spells in the spell book; DlgAchievement tabs, progress
bars and completed marks from 0x0899, the toast; the Talent window's preset page (names, save/apply buttons);
Halloween/Winter creatures in the world. **Open:** a player who walks up to a mounted hero sees it on foot;
mounts' own skills (mountprototype col 4); the [U] u32s of 0x0900. (Festival mini-games: done, see the top.)

**Players see each other (merged 2026-10-21; `visibility.py`, tests `test_visibility.py`, docs/GAMEPLAY.md
"Players see each other"):** session.py only registers it (last, wrapping movement/0x004E/select/logout
handlers and `send`/`close`). pvp.py: HeroFighter keeps its guid/name/class (a duel ending after its player
logged out crashed in Duel._close), and fight HP/death packets skip viewers who already get the relay.
**Checked headless (local port 7141, two play.py clients, warriors Bob and Ann):** each got the other's
0x0094 on entry, Bob got Ann's 0x0224 moves, Ann `duel:bot` -> Bob 0x0197, `duelok:last` -> 0x019A both,
0x019C + team 5, Ann's Swift Strike (10258) took Bob 100 -> 92 -> 84 HP (Bob saw the 0x024A/0x024B and his
0x009E), Ann logged out -> Bob got 0x009C and "Bob defeated Ann". **Needs an in-client check (two devices
or PlayCover + iPhone):** the other player is drawn with the right body, gear, name, guild and title; moves
look smooth (PredictMove from relayed MoveInfo; 0x0226 landing and 0x0229 turns); the Duel button on a
player's portrait and the accept box; the attacker's swing/spell visuals on the other screen (targets
creature guids that both clients know); the HP bar of the other player in its target frame; disappearing at
120 m and at map change; that relayed 0x009E resource/flags for another Player are harmless.
**Open:** party bots are shown only to their master (bot moves/casts go to `bot.master` only); a hero who is
dead when another player walks up is created alive; arena is one human per match (`arena.Match.s`; join
refuses groups with other players): a second human team-mate needs Match to hold several sessions, transfer
each into the instance, and ArenaBot show/moves/casts sent to every human in the match.
**Items and economy (merged 2026-10-21, workstream 5; `economy.py`, `bank.py`, `gems.py`, `trade.py`,
`group_loot.py`, `lotto.py`, `black_market.py`, tests `test_economy.py`; layouts and client addresses in
each module's docstring):** no runes: every rune price is Hero Emblems (10946) from the bag, 1 per rune
(`economy.emblems(session)`, `economy.spend_emblems(session, n)`, `economy.give(session, entry, n)` stacks;
storage.py and services.py still have their own emblem take, switch them over when convenient). The
client's rune balance (DlgStore::s_heroStone) is only set by replies to its own requests: 0x0070 account
shop on the character list now answers 0x0071 with the emblem count (the largest among the account's
characters on the list, the hero's in game), status 0, 5 slots unlocked. Nick (creature 2612, or the HUD
button 0x0A57): 4 tabs (gem tools, Dim/Ordinary gems, VIP pets) priced in emblems with the client's
'NKP1' price quote; buying checks the quote. Bank: 0x030D at an NPC in range -> 0x030E items + 0x030F
open; 0x0313 moves bag<->bank (gem bag/bank take gems only), capacity from storage.py; 0x0322 split into
the client's chosen slot. Items now carry 3 gem sockets in their body (protocol/item.py: gear of quality
2+ gets 3 locked sockets coloured by entry; state stored in `item_sockets`): unlock (150 gold, then 1 / 3
Drilling Cones), embed (gem colour must match), remove (1/3/5/10/20/0/30 Removal Pliers by gem level, gem
back), combine 3 same gems -> next tier at 80/40/40/1 %; all costs are the client's own tables. Embedded gem
stats do not count in hero stats yet. Lucky chests: 3 chests at 5/20/50 emblems, each free once a day,
one item of quality 2/4/5 at or below the hero's level. Black market: 8 Epic+ items a day, bids in emblems
(taken at once, refunded by mail when outbid), the winner gets the item by mail the next day. Trade:
request/accept/refuse, offers (6 bag items + money), lock both -> all-or-nothing swap, cancel. Group loot
(the team settings' methods: 0 Free, 1 Loot in turn, 2 Team allotment, 3 Leader allotment; items at the
group's loot quality or better): Team allotment rolls (dice window 0x0309, Want/Drop 0x030A, 30 s,
highest 1..100 among Want wins; bots Want only gear their class can wear that beats what they wear, and
put it on when they win), Leader allotment (leader gets the 0x0306 member list, 0x0307 gives it), Loot in
turn (one member per corpse, in join order). VIP week/month card at the character list: 30/100 emblems,
stored in `character_vip` (the 6 VIP words of 0x0AC9 are [U]; nothing uses VIP status yet, services.py's
VIP quests could read it). Gift bag (0x005B): one Package of Hero Emblems by mail per account. Personal
loot 0x0B10 hello: answered "off" (status 1), so the client stops retrying and uses normal corpse loot.
0x0316 item-proto query: closed with an empty 0x0317 (only sent for entries missing from the client).
**Checked headless (local server 7215):** `.spawn 10946 40`, 0x0070 -> 0x0071 shows 40; 0x0A57 -> Nick's
0x0329; lotto list and a 20-emblem chest (emblems 40 -> 20, prize in the bag); black market goods 0x0AA3;
personal-loot hello -> 55-byte 0x0B11. Bank, split, sockets, rolls with a bot and a two-player trade are
covered by the tests.
**Needs an in-client check:** the rune balance on the character list and in the bag-upgrade button after a
relog (does s_heroStone stay set in game?); Nick's tab opening with the price quote (the client rejects
the whole list on any mismatch); the bank window from a banker and dragging items in/out; the split
dialog; sockets showing locked/coloured in the gem window and embed/remove/combine; the lotto window and
its free countdown; the black market list and bid dialog; the trade window between two players (players
can't see each other yet, so the trade request needs a target guid: test with two clients); the dice
window in a party with bots on Team allotment; DlgLootAssign on Leader allotment; VIP purchase at the
character list (the 6 VIP words are guesses).

**PvP (merged 2026-10-21, workstream 3; `pvp.py`, `arena.py`, `leaderboard.py`, `protocol/pvp.py`, tests
`test_pvp.py`, docs/GAMEPLAY.md "PvP: duels, arena, weekly leaderboards", PROTOCOL.md entries updated):**
**Checked headless (local server 7131):** `.bot add monk` + `duel:bot`: 0x019A flag, 0x019C start, field 0x43=8 on
both, 0x009B team 5; the monk hit the hero to 1 HP, 0x019D + 0x01A1 "Oswin defeated Duelist2", team back to 0.
Level-20 ranger `arena:0`: 0x081D ok, 0x0824, map 10 Eristar Ruin, 0x0821 red [hero, warrior bot] blue [ranger,
warrior], countdown, both teams cast real spells, bots won, 0x0820, rating 1484 (-16), 5 points; `giveup`
returned to map 1 and 0x0815; top list and Arena Point board show the stored values. Shared-code hooks: one line
each in Gameplay.hit, CreatureAI.tick and Bot.tick (`pvp`), session.py registration, menu_replies' placeholder
0x0816/0x0A74 replies removed. **Needs an in-client check:** the Duel button on a party bot's portrait and the
accept/countdown/"Start!" lines; whether 0x009B makes the bot attackable (red name, spells allowed) and back;
the PvP window (DlgPVPSetting: join 2v2/4v4, "In arena queue...", quit), the arena load (y of the start points
on maps 10-12), the team list, the big countdown numbers, the VICTORY/DEFEAT animation and result table, the
30 s auto-leave, the rating/points panel and top list/search, the weekly tournament window. **Open:** player
visibility (so two players can duel / queue together), arena bot movement is straight-line (no navmesh on 10-12),
party bots still jump their server position when they walk (Bot.walk), 0x01A2 (no caller found) only records a
flag, Honor/other tournament boards need feeds from their systems, draws, rewards, rated bots.
**Character services and daily systems (merged 2026-10-21, `services.py`, `protocol/services.py`, data
`daily_bonus.json` (from game_data) and `exchange_codes.json`, table `character_flags` / `account_codes`
(outside the numbered schema), tests `test_services.py`, docs/GAMEPLAY.md "Character services and daily
systems"):** dailies (quests.tbl col 14 flag 2) count as done only on the day they were turned in;
repeatables (flag 4) never stay done. Rename: 0x0041 at character select free, 0x0057 in game 10 Hero
Emblems; appearance (0x0A02/0x0A04) priced race 20 / gender 10 / look 5 emblems [I], saved, the client
then asks to relog. Daily bonus at the first entry of a day (level 5+, streak 1..7, client table) into the
bag/mail + 0x0A01. Exchange codes by mail, once per account (WELCOME = 5 Healing Potions, 5 Hero
Emblems, 10 silver). VIP quests: empty list, VIP level 0 (no VIP status yet). Quest sharing between group
players (bots skipped) with the client's reason messages. Aura cancel, sitting (0x0503), SOS =
Auto-Break Away to the nearest graveyard (300 s), report (GM letter back), tutorial/options stored,
inspect 0x0509 (players and bots), tab target 0x0144. TalentQuery stays hero-only: its reply loads into
the hero's own talents. **Checked headless (local port 7166):** appearance refused without emblems and
paid with 30; paid rename -> next login as the new name; daily bonus at login (0x0A01 day 1, Minor
Healing Potion x5); SOS moved the hero + 0x0514; inspect 780 B; WELCOME mailed; tab target cycled.
**Needs an in-client check:** the daily bonus dialog pops up after entry (s_bHasDailyBonus is set; who
opens it is unknown); the appearance scene opens on 0x0A03, its price labels (shown as runes), and
whether the client blocks Change/Rename itself for lack of runes (like the bag steps, until the
emblem count is reported as the rune balance); 0x0A04's u32 order (race, gender, 5 looks assumed: the
server log prints all 8); the rename box result texts; the quest share Accept/Decline box and
messages (two players); DlgWatching with a bot's gear; the SOS cooldown on the button; tab target
via the client's target-switch button; aura cancel by tapping a buff icon.
**Guilds, channels, titles (merged 2026-10-21, `guilds.py`, `protocol/guild.py`, `channels.py`, `titles.py`,
tests `test_guilds.py`, docs/GAMEPLAY.md "Guilds", "Local channels", "Titles"):** tables `guilds`,
`guild_members`, `character_titles`, `character_title_current` are created by the modules (CREATE TABLE IF
NOT EXISTS, no schema version). Buy a Guild Stone (item 3800) from a Guild Manager (creature 2393/2394),
use it, name the guild; or `.guild create <name>` (GM, no stone). **Checked headless** (local server, two
play.py clients, new actions gcreate/ginvite/gaccept/gmembers/gnotice/gkick/grank/local/pinfo/title):
create, invite+accept, Guild chat, notice, member list with online flags, player card, local channel echo,
title grant/show, a bot listed in the roster. **Needs an in-client check:** (1) does using the Guild Stone open
the "Carve the guild name" dialog? The client sends a plain 0x031B for it and I could not find the code that
opens DlgGuildCreate (IGM+0x508); if nothing opens, use `.guild create`. (2) The guild window (Guild button):
member list, ranks, online/zone line, Manage page (notice, rank names), invite by name, the invite box on the
other player, kick/promote buttons. (3) The guild name under the hero's name (and on bots; "Display guild
names" must be on in settings). (4) "Joined Channel <zone>" in the chat on login / zone change. (5) Tapping a
name in chat -> the player card. (6) Titles in the Achievements window (`.title add 4` then pick it); the title
next to the name. Unknown fields sent as 0: 11 u32 in the guild block, two member fields.
**Creature spells and boss fights (merged 2026-10-21, `creature_spells.py`, `creature_spell_data.py`, data
`server/data/catalog/creature_spells.json`, tests `test_creature_spells.py`, docs/GAMEPLAY.md "Creature spells and
boss fights"):** the creature-to-spell mapping lived in the unshipped .graphml scripts (creature_proto col 59 names
them), so kits are [I]: family by name (wolves bite and howl, spiders poison and web, casters curse and heal, golems
crush, humanoids Knockdown / Cut Wound...), 1 spell for normal creatures, 2 for rare/elite, 4 for bosses. Every boss
lands in the humanoid fallback (Knockdown, Cut Wound, Thunder Clap, Crack Knee). Note: Human Prisoner Capo 2690 is
elite (col 3 = 2, 8 spawns), not a boss; Knahswahs' bosses are Executioner of Knahswahs 2666 and Ariel 2668. Bosses:
phase 2 at 66 % adds the area spell, phase 3 under 33 % enrages (25 % faster); their area spells get a 2 s cast bar so
bots can step out. A stunned creature (hero or bot stun) loses its cast (0x0251 from the creature, 0x8006). Stun /
sleep / fear / silence on the hero block its casts server-side. **Checked headless (local server):** Executioner vs a
lone level-20 hero cast Cut Wound and Knockdown and killed it in 19 s; Hathraad 2651 vs hero + 3 bots entered phase 2
and the bots stepped out of its Thunder Clap. **Not yet checked in the real client:** creature cast bars and visuals,
aura icons (hero, party frames), whether the hero can't move while stunned (client side, [U]), the interrupt clearing
the creature's cast bar. Follow-ups: per-boss kits if better data turns up (creature_shout yells, boss scripts' names),
tank swaps, ranged creatures keeping their distance.
**Client builds: testing_v0.5 (2026-10-21, `re/tools/progress_tweak/README.md`):** v0.4 plus
`Frameworks/ONHMProgress.dylib`, loaded by an LC_LOAD_DYLIB that `re/tools/insert_load_dylib.py` adds
after the last existing one (header padding; ordinals unchanged). The dylib rebinds `open` and
`CC_SHA256_Update` in the executable only (vendored fishhook) and, while
`ONHMNativeGameView._assetPreparing` is set, shows a progress bar and "NN %  ·  x.xx / 3.15 GB" under
"Preparing files…" (manifest files in order: 1 hash pass for a file already in the set, 3 for a copy).
Rebuild from the repo root: `sh re/tools/progress_tweak/build_ipa.sh build/v0.4 build/v0.5
../ipas/testing_v0.5.ipa testing_v0.5` (needs Xcode's iPhoneOS SDK; signs the dylib then the app ad hoc,
`zip -0 -r`, then `scripts/fix_ipa_utf8.py`). Same CFBundleVersion 200202 and manifest as v0.4, so an
existing v0.4 asset set is reused (one verify pass, about 3.1 GB hashed). Checked: the hooks and the
progress math in a Mac Catalyst harness (fresh copy and already-installed cases), `codesign -v --strict
--deep`, the fixups still bind to libSystem. **Not yet checked:** running in PlayCover and on the iPhone
(look for `[ONHMProgress] watching 269 files` in the log), the bar's placement on screen.
**Travel (merged 2026-10-20, `travel.py`, data `server/data/catalog/travel.json` from
`game_data.build_travel`, tests `test_travel.py`, docs/GAMEPLAY.md "Travel" and "Dungeon instances"):**
the game's portals are invisible static objects (staticobject_proto type 102) with a radius in
staticobject_spawns col 15; 51 of them move the hero (every dungeon entrance/exit, main city <->
High Forest, Under Realm <-> Frostlund, moor <-> temple, Palace well, Caligula's king, Eidolon's
scenes, Amusement Park). Their scripts (APK `scripts` table -> graphml) aren't shipped, so each is
paired with the teleport_spot it names [I]. The server fires one when the hero walks into it
(never on arrival/login); dungeon spots enter the instance (level-gated), exits leave it. The
invented 4 m portals are gone except for Eidolon's Horizon and Pirate Island, which have no
entrance trigger. Field trials (map 31, level 70, solo) added. Teleporter NPCs (creature flag
0x2000000, 55 spawns) open the area map in teleport mode: 0x022F -> 0x0230 price (cheapest
t_bus_route path, legs summed [I]; free with the One-Month Teleport Pass 7559 [I]) -> 0x0231 pays and
moves. Orc Teleporter 1879's gossip links go to Tear Coast/Dragon Swamp/Great Desert. The 12
summoning stones beside dungeons are spawned (type 105 opens DlgSummon); summoning sends members
0x068B, they answer 0x068C, the caster hears 0x068D (refused / level too low), accept = beside the
stone. GM `.travel` (list triggers here / go to a spot). **Checked headless (local server):** walk
into "to main city" -> map 13, back -> map 1 at out_main_city; Swamp Eye refused at level 1, entered
at 25 (instance 1), its exit trigger -> map 1; Silent Town teleporter: Cliffwatch 45c (same map),
Vega Square 3893c (map 4); Ann at jail_stone summoned Bob (accept -> moved beside it).
**Travel checked in the real client (v0.4, XPTest, 2026-10-20 17:08):** walking into High Forest's
"to main city" trigger 2131 at (-913.6, 63.7, -320.9) loaded map 13 at (-285, 1.5, 345), and walking
into "to highforest" 2652 there returned to map 1 at (-915, 60, -293), outside the trigger (no
ping-pong). From the Mac, `.tele -913.6 63.7 -299` puts you 1 m outside it; walk south.
Teleporter checked too: Silence Teleporter 1853 opened the route map, stop 30 TC-Crystal Camp cost 508 and
moved the hero. Dungeon entrance checked: Knahswahs 2820 entered map 14 instance 1 (level 10 gate; the
level-63 message showed at the Insane in Arcadian entrance). But the arrival point is 7.5 m from the exit
2821 along +z, the hero's only facing, so the first step forward left again. Fixed: travel.py
`away_from_trigger` now faces arrivals away from a trigger within 20 m (hero create facing vector).
Checked after the fix (afeeff1): entering again, the hero faced into the jail and walking forward stayed inside.
Summoning stones still unchecked in the client.
**Not yet checked in the real client (need these):** walking into a visible portal (does the portal
art sit on the trigger? does the map change play?); tapping a teleporter NPC: the area map in
teleport mode, the price box, being moved; tapping a stone: DlgSummon lists the team, the summon
prompt on the other player; the Orc Teleporter's gossip links. Open: the price rule, Pirate
Island/Eidolon's real entry, quest/script triggers (not travel) still do nothing, the old SandBox
`<teleport=...>` gossip tags (0x0510/0x0511) aren't served.
**Android client (merged 2026-10-20, docs/ANDROID.md, `scripts/build_android.sh`, tools in
`re/tools/android/`, tests `AndroidPlatformLoginTests` + `test_android_tools.py`):**
`../ipas/onhm-android-v0.1.apk` (3.0 GB) is the 2.5.1 repack pointed at 192.168.0.26 (world 7011,
web 8080). Install: `adb install -r ../ipas/onhm-android-v0.1.apk`, or copy it to the phone and open
it (allow unknown apps); uninstall any original copy first (same package, other signature). The
phone needs **32-bit ARM support** (libgame.so is armeabi-v7a only: Pixel 7+ and some 2024+ phones
can't run it) and Android 7+. What changed: the "Jiagu" layer is an OnDev shell whose dex key is
bound to the signing cert, so the real dex is decrypted offline and shipped as classes.dex (the
shell's appComponentFactory removed); the UC SDK was already stripped by the repackers (no UC
servers, no bypass needed); conf.bin's game.conf `server1`/`UC_HOST` retargeted (other servers and
the repackers' platform logins removed); repacked entry by entry, zipaligned, signed v2+v3 with
`../android-work/onhm-debug.keystore` (keep it: updates must use the same key). Login is automatic
per install: `GET ?action=getmiuilogin&code=<install_id>`, which the server now answers
(account `android_<install_id>`; no username screen, so characters don't carry over from iOS).
S2C handler table 299/299 identical to iOS 2.2.2, Logon same layout (proto 119), character list
same. **Unchecked:** never run (no device on the Mac; the SDK's emulator image is 64-bit only and
Apple Silicon can't run 32-bit ARM), other C2S/S2C payload layouts. First run: watch the PC log
for `android login ok` then `Logon account='android_…' proto=119`.
**First run (2026-10-20, Galaxy S20 Ultra SM-G988B, Android 13):** `adb install -r` succeeded
(streamed, ~3 GB), the game launched without a crash, logged in automatically (`android login ok`,
`Logon account='android_and-585f…' proto=119 platform=6`) and reached character creation (class
select 2/4, hero model renders properly). UI text is Chinese (the 2.5.1 build's strings). Unhandled
C2S 0x0059 (4 zero bytes, `SendRequestTopUpState`, an empty stub on iOS; S2C 0x005A
`HandleTopUpState` reads u32 + str16) arrives after Logon and each character list; unanswered.
First create attempt: the phone stopped pinging 25 s after Logon while on the name screen and the
PC logged WinError 121 (TCP timeout) at 09:14:07. The name was never sent, so the client showed error
8331 "request timed out" and didn't reconnect. After a force-stop and relaunch, creating 'gm'
(Warrior) worked, and it entered map 1 at the start point with creatures spawned and the in-game
menu working. The drop is unexplained (Wi-Fi stayed up). Also unhandled from Android:
0x0A59 SendLocalModelPhyMD5, 0x0A62 (0 bytes), 0x0AC6 SendGetPlayerTodayCompleteDun.
**APK prefixes, rare spawns, spell groups (merged 2026-10-20, `server_tables.py`, `loot.py`,
`protocol/item.py`, `spell_data.group_mask`, tests in `test_server_tables.py`, docs/GAMEPLAY.md
"Random item prefixes", "Rare spawns", "Server tables from the APK"):** gear from the loot tables
with item_prefix rows drops with a random prefix ("<item> of the Earth"): saved in `items.prefix`
(schema v11), sent in the item body (prefix name id + stat pairs; client readers [C]), counted in
hero stats when worn; amounts [I] (item level x 0.5/0.75/1.0 by tier). zone_creature rare mounts
and pets appear with their % chance. spell_group showed spell_new col 44..47 are one 128-bit mask:
talent modifiers now compare all of it (344 modifier ranks instead of 235). c_skills and config are
useless (docs/APK_2.5.1.md). **Checked headless (local server):** a prefixed Dusty Squire's Boots
replays at login as 104 bytes with prefix name 3558 and (Str, 4). **Not yet checked in the real
client:** the prefixed name and the extra tooltip line; the boosted talents in combat. Mail and
the auction house drop an item's prefix (they store entry/count only): follow-up.
**APK icon patch (merged 2026-10-20, `scripts/apk_icon_patch.py`):** 131 items (VIP pets/cards,
zongzi, certificates, O&C knowledge cards, festival gift bags; ids 516xxx) and 26 spells (VIP
mounts, fashion, zongzi buffs) have no icon on iOS; vendors, quests 500002-500012 and the APK loot
tables hand them out. The kit in `../apk-2.5.1-patch/icons/` (tables.bin, icons.bin,
ONHMAssetManifest.json) fills them from the APK. **Not installed or checked in the client yet**
(main session). Also: the APK's 512x512 terrain masks are rejected by iOS LoadMSK (128x128 only);
UI swf files on iOS are a superset of the APK's.
**APK 2.5.1 dive (merged 2026-10-20, docs only, docs/APK_2.5.1.md "Third pass", scripts
`apk_compare.py` and `apk_opcodes.py`):** libgame.so is the original 2014 CN UC build and its
packet tables match `protocol/opcodes.py` (299 S2C handlers, 161 C2S senders; only the iOS
rebuild's own opcodes are missing), so an Android client needs no server changes. Sounds, models,
UI, strings and navmesh are identical to or older than iOS. Possibly useful: spell tomes 6800-7123
have real prices in 2.5.1 (iOS: 1 copper), and world_split terrain masks/shadows are 512x512 vs
128x128 on iOS (untested swap). Full extract in `../apk-2.5.1-full/`. REA's Ghidra provider is
broken on this Mac (no application.properties in ~/tools/ghidra_12.1.4_PUBLIC).
**APK server tables (merged 2026-10-20, `server_tables.py`, data `server/data/catalog/server_tables.json`
from `game_data --apk-tables`, tests `test_server_tables.py`, docs/GAMEPLAY.md "Loot", "Patrols",
"Quest phasing", "New characters", "Server tables from the APK"):** the Android 2.5.1 APK's
server-only tables, joined to the iOS tables by id (creature_proto identical, item/quest names
match). Kills roll the creature's real loot_feature rows (level band, per-item % and count, drop
limits; quest items only while a quest needs them; money creature_proto col 14..15); 198 spawned
templates without rows (rabbits, dummies) keep the old invented roll. The server log says
`loot [table]` / `loot [invented]` per kill. New characters (gameplay on) start at their
race/class playercreateinfo position (humans/elves: map 1 at 1.8 7.0 56.75 by the trainers, not
the old graveyard point; orcs/undead: map 7; Mendel: map 6) with its gear worn, potions/bread in
the bag, its spells and bars; existing characters keep theirs. Level-1 Str/Agi/Sta/Wis come from
those rows for everyone (human warrior 20/15/20/10; growth per level still [I]). 704 hostile spawns
walk their way_points patrol route (creature_spawns col 26); 225 NPC spawns with routes still stand
(NPCs have no movement tick). creature_visibleifquest hides/shows quest-phased creatures and NPCs
(col1 after quest, col2 until quest turned in). **Checked headless (local server, 2026-10-20):** a
new warrior spawned at the pci point with Rookie gear worn; a killed Timber Wolf dropped 2 copper +
Broken Tooth Fragment (its Beast_1 row), both picked up; Wandering Rogue spawn 4644 walked route 583
in order. **Real client (testing_v0.3, 2026-10-20):** `.mob 975` Goblin dropped exactly its APK row
("Random test": item 6611 Essence of Soul Signet, no money), bind prompt shown, picked up.
**Not yet checked in the real client:** the new start point and gear on screen, stacked
loot counts in the loot window, patrol walking, phased NPCs appearing after a turn-in.
**World audit (merged 2026-10-19, docs/WORLD_AUDIT.md, tests in test_gameplay/test_npcs/test_combat):**
hostile spawns were picked by an English name regex (wolf|boar|...), so 10k+ shipped rows never
spawned (in High Forest: goblins, Stone Hand bandits, "Small Poisonous Weaver" spiders) and
Tamed Wolf / Captured Boar spawned as enemies. Now creature_proto col 6 [I data] decides: 0
aggressive, 2 passive (rabbits, Goblin Miner, Prairie Wolf: no proximity aggro, fight back when
hit), 1 friendly -> NPC; flagless friendlies (Elite/Storage/Port Guards, monks, horses: 873 rows)
spawn as ambient NPCs behind interactive ones under the 64 cap. GM/test/script templates ("Elf
Test" was in High Forest, cast_born_skill_npc, Judgement/trigger helpers, empty-model
invisibles) never spawn. Checked headless on a local server (start point: spiders, rabbits,
Lonely Smasher; Arcadian town: 46 interactive + 16 ambient NPCs). **Not yet checked in the real
client**, and the world is much busier: watch for creatures in odd places. Open items (level/HP
ranges col 4/5 and 7/8, facing not sent) are listed in the doc.
**Creature pathing (merged 2026-10-19, `navmesh.py`, `navmesh_build.py`, `scripts/extract_navmesh.py`,
data `server/data/navmesh`, tests `test_pathing.py`, docs/GAMEPLAY.md "Pathing"):** the walkable
data exists: every world_split pack ships Recast/Detour v4 navmesh tiles (`world/<w>/navmesh/*.nav`,
64x64 units each) that the client never reads, i.e. the original server's. They are extracted
into one `.onav` per world (26 worlds with spawns, 31 MB; regenerate with
`python3 -I scripts/extract_navmesh.py`, ~75 s). Chase, leash and roam legs now A* over the mesh
and send the corner points in one 0x0096 (the client's MoveBase walks a path of up to 32 points);
creatures stay on the ground. No data or off-mesh -> the old straight line. Checked headless on a
local server with land1: a Goblin 4 units away behind the wall east of the start walked a
10-point path around it (24 units) and swung. **Not yet checked in the real client** (that the
client walks the multi-point path rather than cutting through). Test site for that:
`.tele -282.5 7.1 29`, `.mob 975` (spawns at -277.5), `.tele -273.3 6.6 28.9`. Same module
serves future dungeon bots (dungeon worlds are included).
**Groups + dungeon instances (merged 2026-10-19, `groups.py`, `instances.py`, `protocol/team.py`,
tests `test_groups.py`, docs/GAMEPLAY.md "Groups" and "Dungeon instances"):** team packets reversed
(invite 0x0406/0x0407, accept 0x0408, leave/kick/leader 0x040A/0x040D/0x040E, create/update/add/
quit/disband 0x0410/0x0411/0x040C/0x040B/0x0412) and run for players on the server: invites by
name, four members, offline members stay, team chat, party frames updated every 2 s. Members near
a kill share XP ([I] `progression.group_kill_xp`) and the corpse (free-for-all loot). `groups.Member`
is the seam for future server-run bots. Dungeons: map change = 0x0050 + 0x004D (client re-sends
0x004E and the session re-enters); 14 dungeons from map_info/teleport_spot; a group shares one
instance (own creature set, kills stay dead, resets 60 s after empty or via 0x0689); walking onto a
dungeon's entrance point enters it [I: the client has no portal/trigger data], walking back to the
arrival point leaves; logout inside saves the entrance. GM: `.dungeon`, `.dungeon <id|name>`,
`.dungeon leave`, `.dungeon entrance <id>`. Headless: `play.py` actions `invite:`, `accept`,
`decline`, `leave`, `kick:`, `leader:`, and map changes are followed automatically.
**Checked in game (2026-10-19, Mac client):** `.dungeon 14` loaded Knahswahs Jail with its prisoners (LoadMapFinish 1.4 s after 0x004D); later runs entered maps 15, 32, 33, 34 and 100 and `.dungeon leave` returned to the parent map each time; empty instances reset after 60 s (server log). Gather nodes also spawn inside dungeons (harmless).
**[U]/unchecked:**
the invite box, party frames, minimap dots, DlgTeamSetting; whether the entrance points sit on the
visible portals; some member-record bytes (race/gender/level positions, three u32s are [U]).
Players still don't see each other's models (no player-to-player ObjectCreate), and creatures are
per-player copies: group members only share kill/death state of the same spawn guid.
**Auction house (merged 2026-10-19, `auction.py`, `protocol/auction.py`, tests `test_auction.py`,
docs/GAMEPLAY.md "Auction house"):** tap an auctioneer (flag bit 21; on map 1 template 2298 stands
at -2162 26 56) -> 0x0806 -> 0x0811 opens DlgAuction. Browse with filters/sort/pages (0x0800 ->
0x080C), sell from the bag (12/24/48 h, start + optional buyout, no deposit: the client has no
field), bid (client's own minimum), buyout, cancel while unbid, "my auctions"/"my bids". Payouts,
refunds and returns are letters from "Auction House" (5% commission, from the client's String_Mail
516); expiry at server start, every 30 s and before queries. Checked headless on a local server
(play.py `ah`, `ahsell:`, `ahbrowse`, `ahmine`, `ahbids`, `ahbid:`, `ahbuy:`, `ahcancel:`).
**Checked in game (2026-10-19, XPTest, testing_v0.1):** `.tele -2160 26 57` puts you by
"Auctioneer - Bellshoal"; tapping it opens the window. Selling Bronze Mineral x3 (50s, buyout 1g,
12 H) took it from the bag; Search on the Bid tab listed it (icon, 11H59M, XPTest, 50s / 1g,
"Total number: 1"); AHBuyer bought it out with play.py, after which Search showed "Found no matching
items" and XPTest's chat read "Bronze Mineral x 3 has been auctioned successfully." The headers fixed
the sort keys (4 Quality, 2 Level, 1 Remaining time, 7 Auctioneer, 5 Present price). The Level
column showed 3 for Bronze Mineral (no level in its row): [U] which word it reads. Not clicked in
game: bidding, Bid list / Auction list, cancel. Bind-on-pickup items can be listed (not checked
server-side yet). After a reinstall the client hung at "Checking update" until it was relaunched.
**Phone build (fixed 2026-10-19):** `testing_v0.1.ipa` and `testing-192.168.0.26-adhoc.ipa` stopped
on the iPhone at startup with "缺少完整资源…" (`base_resources_required`, the resource installer
FUN_100bfb470) but ran in PlayCover. Cause: they were zipped without the ZIP UTF-8 flag (Info-ZIP/
Finder), so the iPhone's installer reads `world_split/pirate_island - 副本/...` as CP437 and the
file is "missing"; PlayCover decodes the name anyway. Same bug `scripts/repackage_utf8.py` fixed
before; this time the IPA was re-zipped after signing. Fix: `python3 -I scripts/fix_ipa_utf8.py
in.ipa out.ipa` (rewrites names only; contents and signature unchanged). `../ipas/testing_v0.1-utf8.ipa`
installed with iloader works on the phone (confirmed by the owner). Always check a new IPA with it.
Away from home the phone needs Tailscale on (subnet route to 192.168.0.26) or it hangs at the
update check.
**Social (merged 2026-10-19, `social.py`, tests `test_social.py`, docs/GAMEPLAY.md "Social"):**
Speak/Yell/Local reach the same map, Global/Trade everyone, whispers by name or guid with
"does not exist"/"is offline" errors; friends and ignore list saved (`character_social`, schema
v8), online/offline notices, the "X added you as a friend" prompt. Checked headless with two
play.py clients (new actions `whisper:`, `chat:`, `friend:`, `ignore:`, `unfriend:`).
**Not yet checked in the real client** (needs two accounts logged in at once): the chat lines,
"To <name>" whispers, the Friends window (list, online level/zone, add/delete, prompt).
**Mail (merged 2026-10-19, `mail.py`, `protocol/mail.py`, tests `test_mail.py`, docs/GAMEPLAY.md
"Mail"):** send to online or offline characters with money and up to 5 item stacks, list, open,
take money / take all items, delete, return; `character_mail` (schema v9), 30-day expiry [I],
20-letter mailbox (client list cap). Checked headless on a local server with two play.py clients
(`mail:`, `mails`, `read:`, `take:`, `delmail:`, `return:`): offline send, read, take, the online
new-mail notice (sub-op 8 [I]) and return all work. **Not yet checked in the real client:**
the Mail window (list icons, the letter, Time left, attachments, Take/Return/Delete/Reply
buttons, the write dialog's item/money pickers). No "you have mail" notice at login yet.
Audit 2026-10-19: festival creatures (creature_proto col 64) were spawning everywhere; now off by
default (`active_festivals: [1]` in the config turns Winter Solstice on). Class spell visuals checked
headless for all 4 classes: SpellStart/SpellGo carry each spell's own visual (spell_new col 26).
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
**Checked in game (2026-10-19, XPTest at skill 300):** Use on Handbook: Bronze Boots removed it and
Bronze Boots appeared under Spells -> Blacksmithing; Produce showed "Producing..." for 3 s, took
4 Bronze Mineral + 2 Flux (5426), put Bronze Boots in the bag and the rank went 30 -> 31 (skill 310).
**Class spells + talents (merged 2026-10-19, see docs/GAMEPLAY.md):** SpellInit sends the class
kit from skills.json; casts run from spell data (cooldowns, costs, AoE, auras, talent modifiers);
the Talent window learns talents. Tests: `test_spells.py`. Smoke-tested headless on the real data
(all 4 classes, level 70, every talent spent, every kit spell cast: no errors). **Not yet checked
in the real client:** the spell book/bar showing the new kit, cooldown swirls, aura icons, the
Talent window (points, learning, the taught spell appearing). Saved bars holding the old 5000-series
starters are remapped to same-named kit spells on login.
Quest UI (offer, accept and turn-in dialogs) in the real client is also unchecked.
**Creature respawns + roaming (merged 2026-10-19, tests in `test_respawn.py`, docs/GAMEPLAY.md
"Respawns and roaming"):** a killed natural spawn returns at its spawn point with the same guid
after creature_proto col 19 s [I data] (Prairie Wolf 756: 90 s, most: 180 s), once its corpse
is gone (corpse lasts 60 s or the respawn time if shorter). Idle spawns with creature_spawns
col 7 = 1 roam within col 27 units (usually 4) of their spawn point, one 0x0096 move packet
per leg at speed 2.5 after 4-12 s pauses. Before this, `dead_until` re-created the creature
after 30 s while its 60 s corpse still existed (same guid), so it looked like it stayed dead.
Under the 12-creature limit a kill's free slot went to the next-nearest spawn and the killed one
never came back (seen in game); refresh now keeps the nearest spawns (the respawn evicts the
farthest idle spawn).
**Checked on the live PC (2026-10-19):** headless (`play.py --account roamtest`) Prairie Wolf
0x40a00000c93 died 11:40:20 and was re-created at its spawn point 11:41:52 (90 s + the 3 s refresh),
and 51 roam legs (0x0096) arrived in 60 s. In the Mac client as XPTest the idle wolves visibly
walk around, and a killed wolf's corpse vanished and Prairie Wolf 0x40a00000c4a stood again at its
spawn point (respawned 11:48:30). Kills that give 0 XP (grey mobs) log nothing; watch for the
`spawned creature` refill or `respawned` lines. The client crashed once when the server restarted
under it (WebSession::HandleConsumedInfo -> ReturnToLogin, null +0x258): a client-side race, not
from these packets.
**Gathering (rewritten 2026-10-20, `gathering.py`, tests in `test_gathering.py`, docs/GAMEPLAY.md
"Gathering"):** the owner saw ore with Flux appearing at random spots beside the hero. That was the
old invented placement. Nodes now grow only on the game's 1411 "Ore_Point" spawn markers, with the
zone pools and caps from the APK's zone_object (Tear Coast: 80 of 215 points, Bronze 21 : Marcasite 49),
shared by everyone on the server, and yield the APK's static-object loot (Bronze Metal: 2-4 Bronze
Mineral, no Flux). Anyone can gather; profession skill rises only with a profession. The nearest
point to the human start is ~208 m west, around (-205, 8, 39): `.tele -205 8.4 39.4`. Checked
headless on a local server (5 nodes appeared there). **Checked in the real client (v0.3, 2026-10-20):**
no ore in town any more; at `.tele -200 8.4 39.4` (Cliff Passage Valley) a Bronze Metal node stood on
Ore_Point 1902, Gather Mine gave 4 Bronze Mineral and no Flux, Pick All took it and the node vanished.
Don't teleport onto the point itself: the hero ends up inside the rock and taps miss.

**Deploy restarts no longer crash a client in the world (merged + deployed 2026-10-19, `handover.py`,
tests in `test_handover.py`, cause with addresses in docs/WINDOWS_SETUP.md "Restart handover"):**
the crash at 0x258 on every deploy was the client's instant reconnect sending getconsumedinfo
(state 1) while port 8080 was closed; the error path calls ReturnToLogin@100255dc4, which reads
the null Singleton<LGM> (+0x258). oac.ps1 now asks the running server to close its ports but keep
its players (`server\logs\handover.request`), starts the new one, and kills the old one only
once 7011 and 8080 are up. **Checked on the PC** with a headless client: it stayed connected and
was served through the handover. The server now opens `logs_server.out` itself (`--log-file`):
the old cmd `>>` redirect locked it and the new process could not start. The first deploy after
that change logs to `windows\logs_server.<pid>.out` until the next restart (the server running
then was started through cmd). **Checked in game (2026-10-19 16:31, `oac.ps1 restart` with the owner in the
world):** no crash; the client showed "Disconnected from network. (error id=0)" over the login
scene and stayed running. It does not reconnect into the world by itself (a possible follow-up).

**Defence (2026-10-19, 8ab9fc3, `combat.defend`, tests `DefendTests` in test_combat.py):** creature
melee was a flat `4 + 2*level` that ignored gear. Each swing now rolls 5% miss, then the hero's
dodge/parry/block chances, then armour mitigation and block value (all from hero_stats, so
equipped gear counts). Avoided swings send result codes 0/1/2/4, which the client shows as
Miss/Dodge/Parry/Block (words [I] from string order). **Not yet checked in game.** The game
has no item durability (owner, 2026-10-19), so gear is done with this.

**Login screen (2026-10-19, `re/tools/patch_login_buttons.py`):** `../ipas/testing_v0.2.ipa` (already
UTF-8 fixed for the phone, ad-hoc signed) hides the QQ/Discord/KOOK buttons and the "节点"
server-node button on the login screen. It repoints three dead hide-by-name blocks in DlgLogin::Init
and makes ShowServerButton pass false. v0.2 still showed "节点" because DlgLogin::Show also calls
IsUnifiedCTotalTarget; `../ipas/testing_v0.3.ipa` patches that call too. **v0.3 checked on screen
2026-10-20: the social buttons and the node button are gone.** It's installed in PlayCover now. Only the
main session installs builds there.
**Android APK 2.5.1 (2026-10-19):** see `docs/APK_2.5.1.md`. Its server-side tables are now used
(see "APK server tables" above); zone_creature, zone_object, item_prefix, spell_group are not yet.

## In flight
- Session "Stop the client crashing when the server restarts" (other folder/branch; see its notes when it merges).

## Back burner (owner's call: only after everything else is sorted)
- **Offline bots for dungeons.** Server-run party members, reusing the design of WoW playerbots
  (tank/healer/DPS roles, assist the leader's target, heal the lowest, follow/stay/attack), not
  their code. Needs, in order: groups/parties (done: a bot implements groups.Member), then a follow-and-fight bot in the open world, then
  dungeon instances (done, instances.py) plus pathing (done, navmesh.py: find_path/ground), then bots
  in dungeons. Builds on the class kits, creature AI/threat, combat and hero ObjectCreate we have.

## Next ideas (not started)
Other players seeing your party bots, arena with two human players (see "Players see each other"), achievements (they grant
titles), a nightly DB
backup on the PC (needs the owner's OK: it adds a scheduled task), and a real-device run of the
Android build.

## Environment (memory doesn't carry between Claude accounts, so it's recorded here)
- Repo: GzDApeX/onhm (private), checked out at `/Volumes/Krys SSD/GameDev/ONHM/woc`. Server is
  `server/ocserver` (Python stdlib). Tests: `sh scripts/test.sh`.
- Windows PC server: 192.168.0.26, `ssh onhm-pc` (PowerShell), clone at `C:\OAC_SERVER\repo`.
  `sh scripts/deploy.sh` pushes main and triggers the PC's "OAC Server AutoUpdate" task, which
  tests and restarts (it won't run on battery). Log: `C:\OAC_SERVER\repo\windows\logs_server.out`.
  Admin: http://192.168.0.26:8090/admin/items.
- Android: `../ipas/onhm-android-v0.1.apk` (rebuild: `sh scripts/build_android.sh`, see docs/ANDROID.md).
- iPhone: `../ipas/testing_v0.1-utf8.ipa`, installed by the owner with iloader (not testing_v0.1.ipa,
  see "Phone build").
- Mac test client: PlayCover with `../ipas/testing_v0.1.ipa` (ad-hoc signed, points at the PC).
  Install with `open -a PlayCover <ipa>`, launch with
  `open "/Volumes/Krys SSD/GameDev/ONHM/playcover-apps/org.onhm.client.publicb.mobile.app"`.
  Account `test` (the owner logs in; Claude never types passwords). Test character: XPTest (Warrior 10).
  Window 1446x840: chat arrow (717,803), Speak (70,525), type in the text field, return, close (1397,287);
  PLAY (1342,782); loot by tapping the dead target's portrait (330,105), then Pick All (1222,748);
  open a vendor by tapping the icon above the NPC's head. Goblin = `.mob 975`.
  Bag/Spells: tap the hero portrait (75,100); Spells -> last category icon (967,675) = Blacksmithing.
  Don't minimize the game window: PlayCover then backgrounds the app and it disconnects.
- Away from home: the PC (Tailscale `DESKTOP-QATP1EB`, 100.102.104.91) advertises 192.168.0.0/24
  as a Tailscale subnet route (approved 2026-10-19) and the Mac accepts routes, so the client and
  `ssh onhm-pc` reach 192.168.0.26 unchanged from any network.
- Client RE: Ghidra project `re/ghidra_proj` (copy it to a scratch dir before running headless),
  binary `re/bin/ONHMClient` (`nm -C` for symbols), scripts `re/DecompileTargets.java` and
  `re/FindRefsDecompile.java`. Analyzer:
  `JAVA_HOME=/opt/homebrew/opt/openjdk@21 "/Volumes/Krys SSD/GameDev/ONHM/tools/ghidra_12.1.4_PUBLIC/support/analyzeHeadless" <proj> onhm -process ONHMClient -noanalysis -readOnly -scriptPath re -postScript DecompileTargets.java out.c <addrs>`.
  Client tables: `playcover-apps/.../ONHMAssets/tables.bin` (read via `ocserver.assets`).
- Owner preferences: work in parallel sessions/forks; don't archive a session that's still
  working; end with a single open session; ask before persistent changes on the PC.
