# To do

The project's open work in one place, by area. Keep it current: tick an item off when it lands
(and record it in `docs/CHANGELOG.md`), add new ones as they come up. `HANDOVER.md` has the state
of the project, `docs/AUDIT.md` the opcode-by-opcode audit, `docs/CONTENT_CHECK.md` the quest report.

Tags: **[client]** needs a look in the real client (PlayCover); **[owner]** needs the owner's
decision or action; **[data]** the client data doesn't say, so the server's number is our own [I].

## 1. Check in the real client
Everything below works headless (tests, `scripts/smoke.py`), but nobody has seen it in the client yet.

- [ ] Power from the live readings: Vigor 10/s, Morale resting at 20 and built by fighting, mana and health 8 s ticks (`power.py`).
- [ ] Skill numbers with attack power, double physical crits, the global cooldown from the press.
- [ ] Melee reach 3.5 m: auto attack and melee spells only land when close (`combat.HERO_MELEE_REACH`).
- [ ] Character sheet after a stat scroll, cake, set bonus and an embedded gem (0x0099).
- [ ] Gem sockets: all open, inlay and removal free, the "only one Legendary Unique Gem" message.
- [ ] Legendary gem, set bonus and gear procs (Scanner weapons, boss trinkets): the triggered effect and its icon.
- [ ] Ranged auto attack: the bow stance and arrow (0x013C / 0x013F), switching to melee up close.
- [ ] Cast bars shortened by haste; training dummies taking full hits without dying.
- [ ] Opening boxes from the bag (gift packs, chests, Mysterious Heart Box).
- [ ] Festival games: quiz dialogs, race timer, QiXi escort, Boss Rush, festival box Use button.
- [ ] Giving a party bot gear by trade; its new look; taking the gear back.
- [ ] Personal loot window on the four world bosses (Gelinu, Mato, Palu the Slayer, King of the Ice Beasts).
- [ ] Dungeon boss scripts: creature yells (0x0421 from a creature), boss cast bars and auras,
      escorts walking, levers and switches, amulet / sigil / Scanner item use.
- [ ] Party bots: talents and spell choices, taunts, crowd control icons, melee standing behind,
      resurrect, facing, the orders and class menus, epic sets and Scanner weapons on show.
- [ ] Legend dungeons: loot, the finder after a run, the two event dailies (400001 arena, 400002 legend).
- [ ] Buff icons coming back after a zone change or relog.
- [ ] Two accounts at once: seeing each other, party, trade, duel, mail (headless pairs pass).

## 2. Gameplay still missing or approximate
- [ ] Mount skills (the mounts' own abilities) and the [U] fields of 0x0900.
- [ ] Roku's harp puzzle (not in this client build: no Roku, harp or quest rows).
- [ ] Resist auras (aura 42) are not simulated.
- [ ] Party bots have no gem sockets (so no gem procs).
- [ ] Party bots exist only while their master is online.
- [ ] The bot menus reuse client strings (their wording is the client's).
- [ ] Asset checksum 0x0A59 is not answered (deliberately; nothing breaks without it).

## 3. Numbers that are our own [data]
The client data has no table for these; they are tuned by hand and marked [I] in the code.
- [ ] The 3.5 m melee reach; the weapon-skill attack power formula and crit multipliers (WoW rules).
- [ ] Hero HP/MP/ratings beyond the live readings' level 60 (61-70 are extended).
- [ ] Creature melee for templates without damage columns (rank factors in `combat.py`).
- [ ] Festival drop chances, the Dragon Boat zongzi drop, the "latest five" legend dungeons for quest 400002.
- [ ] Rune item prices in Hero Emblems; potion and food sizes.
- [ ] Boss script numbers: damage multiples, radii, add counts (`dungeon_bosses.py`).

## 4. Operations [owner]
- [ ] Nightly database backup on the PC (adds a scheduled task: needs the owner's OK).
- [ ] A way to hand testing builds to other players (iPhone).
- [ ] Decide on Android (dropped for now).

## 5. Code and repo
- [ ] Keep `scripts/smoke.py` growing with each feature (36 scenarios + two-player pairs today).
- [ ] Regenerate `docs/PROTOCOL.md` after server changes (`python3 re/tools/protocol_doc.py`).
- [ ] Regenerate `docs/CONTENT_CHECK.md` after quest or loot changes (`python3 scripts/check_content.py --out docs/CONTENT_CHECK.md`).
