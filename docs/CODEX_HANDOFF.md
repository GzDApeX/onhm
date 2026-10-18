> **Historical hand-off (2026-10-17).** The server now runs on the Windows PC at **192.168.0.26** and deploys from GitHub; see `docs/WINDOWS_SETUP.md`. Lines below about 192.168.0.215, "server on the Mac" or admin on `127.0.0.1:8080` are outdated. The protocol tables and reversing notes still apply.

# Handoff: ONHM local server: state as of 2026-10-17 ~18:55

## Current priority and REA workflow (2026-10-17)

User explicitly requests `reverse-engineer-anything` (REA, morluto/rea) throughout
this project for shipped-client, asset, packet and runtime claims. Use normal
coding tools for server source edits and tests, as the skill directs. Read the
installed skill and relevant references; distinguish observed facts, inferences
and unknowns. Reuse existing analysis rather than importing the binary again.

- Skill installed at `~/.codex/skills/reverse-engineer-anything/SKILL.md`;
  REA setup also installed the release-matched skill under
  `~/.agents/skills/reverse-engineer-anything/SKILL.md`.
- REA 6.5.0 MCP is registered in `~/.codex/config.toml`, with backup
  `~/.codex/config.toml.rea.backup`. It uses existing Ghidra 12.1.4 and JDK 21.
  Restart Codex to load the new tool connection; setup reports the Codex scope
  healthy but does not prove tools connected to an already-running chat.
- CLI fallback is `npx -y rea-agents@6.5.0`. Actual REA `inspect-macho` ran on
  `re/bin/ONHMClient`; full evidence is `re/data/rea_onhm_macho.json`, ID
  `ev_2c931dbe0759737fcafe95ba84e521778e8ea134302d2e2fd801a0559e7392c0`.
  This is static artifact evidence, not verification of gameplay or stats.
- Preserve all local-only / original-IPA read-only / no invented packet rules
  and keep auth_bind_host and advertise_host at 192.168.0.215.

**Active task: verify/correct hero and mob stats before further spawn testing.**
This audit is incomplete; do not describe existing stats as correct:

Latest audit pass: user explicitly chose **original values as the target; leave
unknowns explicit**, rather than inventing local level/class formulas. No numeric
stat corrections have been made without a source. Added `.stats` and
`.stats mob <template id>` (inspection only), and the Character page now shows
verification status through `stats_audit` in its existing detail API. Shared
`server/ocserver/stats_audit.py` distinguishes consistency from original-value
verification and checks equipped-item class/level requirements without mutation.
SoReZ's 11 worn items passed those two checks; bonuses/other restrictions are not
verified by that result. Mage armour requires level 70; staff requires level 60.
All 123 tests passed with test files run independently. Character-page JavaScript
passes Node syntax checking. Server restarted with the audit API/UI/commands;
HTTP verification of SoReZ reports 11 checked items, zero class/level conflicts
and zero unknown class/level metadata. No browser visual verification was claimed.

Confirmed UI mapping from existing read-only Ghidra project (not returned REA
function evidence): `re/data/dec_stat_ui_existing_project.c`, UpdateProperty
@0x10019f268 / _InitText @0x10019f080. Resource uses Unit fields 10/11; XP uses
57/58. Resource labels are MP for Mage/Monk, Morale for Warrior, Vigor for Ranger.
Primary attributes are Strength, Agility, Stamina and **Wisdom**, not Intellect.
CharacterAttribute offsets are Strength 0x08, Agility 0x0c, Stamina 0x10,
Wisdom 0x14 (ChrBasePage copies the struct to `this+8`). Their values remain zero.
`dec_string_pack_format.c` verifies string-pack lookup; `stats_asset_ledger.json`
records the English IDs/text/member offsets and a bounded 81-table inventory.

REA MCP now connects: open_binary verified arm64 ONHMClient SHA-256
`c97ca8d33832b5ebe9c5fe52ccfc825e2cb131453b282d56095a57b304ad1a6b`.
Its analyze_function query for 0x10019f268 did not return usable Evidence; its
ephemeral native import disappeared after several minutes. Session still showed
the selected target but no active analysis. Did not repeat the expensive import;
used the existing analyzed Ghidra project read-only and explicitly label that
evidence as such. Closed the REA target afterward. No claim that the failed native
query verified stats. Existing REA Mach-O Evidence above remains valid.

- Read-only DB/API check: SoReZ, guid 1, Orc (race 2), Mage (class 2), gender 0,
  level 70, money 9999, appearance [2,11,5,6,1]. Offline at inspection time.
- Superseded (branch hero-stats): HP/resource/attributes now come from `hero_stats.py`
  ([C] slot layout, [I] base formulas, [C data] gear bonuses); see GAMEPLAY.md "Hero stats".
  The three bullets below describe the earlier state.
- `session.on_load_map_finish` still hard-codes hero HP/maxHP to 100.
  `gm.set_level` changes level only; it does not recalculate class attributes.
- `protocol/world.py` sends a zeroed CharacterAttribute block on hero creation.
  `protocol/item.py` sends zeroed attributes on equip responses/appearance.
  Mana, primary attributes, armour, damage and gear-derived stat totals are not
  implemented. Damage/healing remains prototype policy `10 + 2*hero_level`.
- `gameplay.add_creature` uses inferred creature_proto col4 level / col7 HP,
  with clamps; crocodile 807 currently level 6, HP 183. Table row also has
  col5=6, col8=224, col14=12, col15=16, col10=1.0. These other column meanings
  are not yet proven. Do not assign them invented stat semantics.
- New read-only Ghidra output `re/data/dec_stats_audit.c` includes
  CharacterAttribute::read @0x10010a1fc, DlgCharacter::UpdateCharacterAttributes
  @0x1001ee28c, ChrBasePage::SetCurAttr @0x1001a0780 and DlgProperty update
  @0x100290670. Struct copies are 0x128 bytes. Reader wire ordering must be
  followed exactly (later fields are not in simple struct-offset order).
- Useful next target: ChrBasePage::UpdateProperty @0x10019f268 to map attributes
  to displayed names. Class/race tables contain identity/skillset references;
  a bounded table-name inventory did not find obvious player level-stat tables.
  That search does not prove no formulas or relevant data exist elsewhere.
- No stat values, inventory or DB rows were changed during this audit.

Suggested new-chat prompt:

```text
$reverse-engineer-anything Continue the WOC project in /Users/krystiankisielewski/Documents/woc. Read docs/CODEX_HANDOFF.md first. Use REA for reverse engineering throughout this project. Resume the character and mob stats audit before further spawn testing. Verify values against client code and assets, fix confirmed issues, and keep unknown formulas explicit. Local only, never modify the original IPA, no invented packet formats, and keep the Mac/server on 192.168.0.215.
```

## Codex continuation — 2026-10-17 (supersedes the open-task status below)

- Character editor is implemented at `/admin/character`, with saved level and money,
  live HP/speeds, and offline race/class/gender/appearance. See `CHARACTER_EDITOR.md`.
- Item filters now include confirmed native rarity, usable class, required level.
  A separate tier field remains [U]; it is not inferred from rarity or IDs.
- In-game access: type `.admin` or `.menu` in normal chat. `.items <name/id>` searches,
  `.spawn <id> [count]` persists and gives the item, `.character` shows current stats,
  `.money [base units]` queries/sets the saved primary currency balance. Existing
  `.level/.levelup/.hp/.heal/.speed/.gps` remain available. `.gear` lists worn items;
  `.refreshgear` resends their confirmed 0x315 appearance. No client patch required.
- Browser help: `/admin/guide`; `server/ocserver/guide.html` provides the command guide.
- Armour: confirmed via `re/data/dec_armour_parts.c`, not the sequential-slot hypothesis:
  slots 0/2/4/5/6/7 -> field bytes 0x98/0x9c/0xa4/0xa8/0xac/0xb0.
  `protocol/item.py::ARMOUR_SLOT_FIELDS` supplies these in the existing 23-u32 block
  for both login and live equips. The proof chain is ReloadPlayerModel @0x1001313e0
  -> GenerateApperance @0x100090a78 -> ChangeEqInBody @0x10008fa48; inventory type
  -> equipment slot is GetEquipSlotByType @0x100121020. Waist/back mappings remain [U].
  **Phone visual confirmation is still needed.** Existing equipped items need relog
  or `.refreshgear`; no inventory movement is required.
- Money: [C] field 59 via HandleUpdateMoney @0x10002b184 and Hero::GetMoney(0)
  @0x100117268. Uses existing 0x9E builder; schema v3 adds `characters.money`.
  Denomination conversion remains [U], so controls use raw base units.
- All new chat commands use the existing 0x420/0x421 framing and confirmed item,
  value-update and equipment packet builders. HTTP and chat share `item_service.py`
  for spawn validation/persistence/delivery. No additional wire formats invented.
- Validation: all 100 tests passed, with every test file run independently.
  The active server writes `server/logs/character_editor_server.out`; packet
  captures remain under `server/logs/captures/`. Server reloaded on 192.168.0.215.
- Remaining work: phone check of armour and editor; waist/back display, loading-screen
  model, class spell bar, XP state, professions and NPCs/mobs remain separate gaps.
- Preserve `192.168.0.215` for both auth_bind_host and advertise_host. The original
  IPA, `build/ipa/**`, and `re/bin/**` were not modified for this continuation.


### Latest continuation: vanities, bag deletion, starter skills and creatures

- Items now has All items, Vanities and Your bag sections. Vanities are identified
  by class 4 / inventory type 23..26 (44 entries); three decoration-model slots
  use confirmed display fields 0xcc/0xd0/0xd4. Slot 19's separate effect stays [U].
- Native bag discard C2S 0x318 is handled; partial stacks update with 0x31c and full
  removal uses 0x9c. Ownership/guid/slot/count are checked and DB deletion persists.
  Browser Your bag and chat `.bag`, `.delete <slot> [count]` share the same service.
- Experimental gameplay is opt-in via gameplay_enabled. The local config enables
  it, while the dataclass default remains false. `game_data.py` extracts local
  spell/creature/spawn/class tables into ignored data/catalog/gameplay.json.
- Class starter spells and six/36 bar bindings are now populated; native 0x242
  action-bar changes persist in schema v4. Three real class spells plus basic
  attack are supported. `.skills` lists their IDs. `.cast <id>` uses your target.
- 0x247 cast requests produce confirmed 0x24a/0x24b or 0x251 responses. Health
  updates use 0x9e. Spell visual IDs come from spell_new column 26, NOT the name
  key in column 5. Creature model IDs are sent in field 6 (UpdateDisplay reader).
- Nearby wildlife streams from local spawn data; `.enemies`, `.mobs <name>`,
  `.mob <id>` provide in-game testing. `.mob 807` places a Lake Crocodile nearby.
  Phone capture showed `.mob 807` rejected because natural wildlife filled all
  12 slots (misleading usage reply). Fixed: explicit GM spawn replaces the
  farthest creature when full; unknown IDs report their reason without eviction.
  User confirms vanities work on the phone. Manual mob creation succeeds but
  was invisible: traced reader tail to creature+0x6dd. ObjectServer::Update
  @0x10012ef8c gates AddUnit on bit 0. Final create byte now sends 1 (was 0).
  Added shared position tracking for confirmed MoveInfo messages 0x223, 0x229,
  0x22a/0x22b/0x22c as well as 0x224, avoiding stale manual-spawn positions.
  See GAMEPLAY.md and dec_creature_update.c. Phone rendering needs another retest.
- This is an initial local prototype: fixed damage/healing policy, stationary
  creatures, single-hit basic-attack requests, timed cast completion, health,
  disappearance at zero HP, natural respawn eligibility after 30s. Full AI,
  resource costs, auras, cast interruption, loot, XP/quests are NOT implemented.
- Validation: all 119 tests pass, every test file run independently. Server was
  reloaded with gameplay_enabled=true and both network addresses still 192.168.0.215.
  Vanities (44 rows), Your bag, Character and Guide endpoints respond successfully.
- Wire evidence, setup, policies vs confirmed facts and remaining gaps are
  documented in GAMEPLAY.md. Phone rendering/casting still needs verification.

---

The following is the original Claude handover, retained as historical evidence:


Read this first, then `CODEX_ITEM_SPAWNER_SPEC.md` (done by you) and
`CODEX_CHARACTER_EDITOR_SPEC.md` (open). Working dir `/Users/krystiankisielewski/Documents/woc`.

## Rules (unchanged)
- **Local only:** never contact `*.worldofchaos.is` or any third-party server.
- **Never modify** `~/Downloads/ONHM-2.2.2-production-Full.ipa`, `build/ipa/**` or `re/bin/`.
  Any client patch needs the user's explicit OK, plus a re-sign/reinstall by the user.
- **No invented packet formats:** cite the client address and tag [C] confirmed / [I] inferred /
  [U] unknown. Unknown fields are sent as 0. Every client read is bounds-checked, so a short or
  zeroed tail reads as 0. **Loop counts must be sent explicitly** (an absent count can loop on
  garbage).
- Stdlib-only Python. Run every test file separately (one test binds the LAN IP):
  `cd server && for f in tests/test_*.py; do printf "%s: " $f; python3 -m unittest discover -s tests -p "$(basename $f)" 2>&1 | tail -1; done`
- Restart the server after code changes:
  `cd server && pkill -f "ocserver --config config.json"; nohup python3 -m ocserver --config config.json --host 0.0.0.0 >> ../logs_server.out 2>&1 &`
- `server/config.json` **must** keep `"auth_bind_host": "192.168.0.215"` and `"advertise_host": "192.168.0.215"`.
  That IP is baked into the patched app. If the Mac isn't on 192.168.0.215 (e.g. the user is on
  a phone hotspot), the server can't bind. Tell the user to rejoin home Wi-Fi; do **not** change
  the IP in config.
- Ghidra project `re/ghidra_proj` (`onhm.gpr`): if it's locked, rsync it to a temp dir and run
  `analyzeHeadless <copy> onhm -process ONHMClient -noanalysis -readOnly -scriptPath re -postScript DecompileTargets.java <out.c> <addr…>`
  (`FindRefsDecompile.java` lists refs + decompiles callers). Ghidra 12.1.4 at
  `~/tools/ghidra_12.1.4_PUBLIC`, `JAVA_HOME=/opt/homebrew/opt/openjdk@21`. Symbols with
  addresses: `re/data/symbols_text.txt`. Opcode→handler tables: `re/data/opcodes_s2c.tsv`,
  `re/data/opcodes_c2s.tsv`. radare2 is installed (`r2 -q -e bin.relocs.apply=true …`).
  Vtables: `__ZTV4Hero` 0x100e770b8, `__ZTV6Player` 0x100e77b98; entries start at vt+0x10.
- Oracle: `logs_server.out`, plus per-connection captures in `server/logs/captures/*.jsonl` (every
  frame, both directions, hex). Use the newest capture to see what the device actually sent.

## What works on the real iPhone (verified on device)
1. Launch → signed policy → `/auth/login` → `getconsumedinfo` (Bearer). The client patch
   `re/tools/patch_bearer_https.py` lets the bearer read go over http.
2. World TCP 7011: Logon → char list → **create character** → select → map load (High Forest,
   map 1) → hero spawned → HUD + skill bar → **movement**.
3. **GM chat commands** (`server/ocserver/gm.py`): `.help .level .levelup .speed .hp .heal .gps`
   (you may have extended it). Level persists.
4. **Item spawner** (yours): `/admin/items`. Items appear in the bag.
5. **Equipping weapons**: the staff shows in hand and in the slot, and persists across relog.

## Protocol facts (all in code; docstrings carry the addresses)
| Packet | Layout | File |
|---|---|---|
| S2C 0x44 CharacterLoginResp | u32 code(0x4001), u64 guid, u16 map, f32 x,y,z, str16 name | `protocol/character.py` |
| S2C 0x4D LoadMap | u64, u16 map (must be a `map_info.tbl` id; **0 is invalid**), f32 xyz | `protocol/world.py` |
| S2C 0x4F EnterMapResp | u64 guid, u32 map, f32 xyz | `world.py` |
| S2C 0x94 hero ObjectCreate | 820 B chain: Locatable/Unit/Player/Hero; guid hi = **0x20A** | `world.build_hero_object_create` |
| S2C 0x246 SpellInit | spells, talents, UI config (**tutorials 0xfffd/e/f done**, otherwise no HUD), 6+36 bar slots | `protocol/spell.py` |
| S2C 0x56 FirstPushToWorld | u8 1 | `world.py` |
| S2C 0x9E ObjectValueUpdate | u64 guid, u32 nbits, ceil(nbits/32) mask words, u32 per set bit | `world.build_value_update` |
| S2C 0xA1 GetExp | u32 xp, u8 levelup | `world.build_get_exp` |
| C2S 0x420 / S2C 0x421 chat | in: u32 type,u64,str16 text,str16 · out: u64 from(+str16 name if player),u64 to,u32 type,str16 text,u32 | `protocol/chat.py` |
| C2S 0x319 EquipItem | i32 src, u64 item guid, u8, i32 dst (-1 = auto) | `protocol/item.py` |
| C2S 0x313 SwapItem | i32 src, i32 dst | `item.py` |
| S2C 0x314 ItemSwapSlot | u64 guidA, u32 slotA, u64 guidB(0), u32 slotB | `item.py` |
| S2C 0x315 EquipAppearance | u64 player guid, 23 u32 equip block, 72 u32 stats | `item.py` |
| S2C 0x31A EquipRespon | u32 0x6000 (OK) + 72 u32 stats | `item.py` |

Update fields (u32 index): 3 level, 4 gender, 5 race, 7/8 hp/maxhp, 19/20 walk speed f32/mod,
21/22 run speed f32/mod, 33 class, 34–37 & 79 appearance [I order], 51 model scale f32 [I].
Create request 0x47 = str16 name, u8 class, u8 gender, u16 race, u8×5 appearance.
Equipment slots 0..19, bag 21..140. Equip slot comes from items.tbl **col 11** (inventory
type) via `INV_TYPE_TO_SLOT`; `CanEquip` = col 1 in 2..4. Weapon display: slot 13/14/15 →
entry at field byte 0xb8/0xc0/0xc8, class at 0x64/0x6c/0x74, subclass at 0x68/0x70/0x78 [C].

## OPEN TASK 1 (in progress): armour doesn't render
The user equipped a full set (hood slot 0, shoulders 2, robe 4, trousers 5, shoes 6, gloves 7;
see `server/data/ocserver.sqlite3` `items` table). The equip/swap/persist all work; only the
**visual** is missing, because `item.equip_block()` fills only the weapon fields.

What I found [C]:
- `Player::ReloadPlayerModel` @0x1001313e0 (Hero override @0x10010a19c is what 0x315 triggers
  via vt+0x368) builds an appearance struct for `CAvatarModel::GenerateApperance`
  (@0x100090740 / @0x100090a78). From the update fields it copies: 0x88–0x94 + 0x13c
  (body appearance), **0x98,0x9c,0xa0,0xa4,0xa8,0xac,0xb0,0xb4 as eight consecutive item
  ids**, then weapon 0xb8/0xc0/0xc8, 0x6c/0x70, 0xcc/0xd0/0xd4/0xd8.
- `Player::RemoveEquipmentByItemId` @0x100132c44 compares 0x98…0xc8 against **item entry ids**,
  so the armour fields hold the item's `items.tbl` id, the same as the weapon.
- Hypothesis **[I]**: equipment slot k (0..7) → field byte `0x98 + 4*k`. The weapon at slot 13
  is 0xb8 = 0x98 + 4·8, which fits the sequence if slots 8..12 (rings/trinkets/back) don't
  render.

To do:
1. Confirm the slot→part order in `CAvatarModel::GenerateApperance` / `ChangeEqInBody`
   @0x10008fa48 / `GetEqCapType` @0x10008effc / `IsEqUseSkirt` @0x10008f164 (look for body-part
   strings or array indices). Or test empirically: add a GM command
   `.eqfield <byteoffset> <entry>` that sends 0x315 with one block entry set, and ask the user
   what changes on the model.
2. Extend `item.equip_block()` with the armour mapping (keep `EQUIP_BLOCK_OFFSETS` order). It's
   used by both 0x315 and the login hero packet (`session._equip_block`), so relog keeps the look.
3. Test: block contents for a full set. Then restart the server and ask the user to relog.

## OPEN TASK 2: character editor
See `CODEX_CHARACTER_EDITOR_SPEC.md`. It no longer needs to avoid equip code (equipping is
done), but keep the equip packets as they are.

## Other known gaps (pick after the above, ask the user)
- **Loading-screen / char-select model looks wrong.** The 0x4C list record's block 2
  (`character.serialize_list_record`; fixed 2026-10-17: 28 display u32 + 6 VIP, see PROTOCOL.md) was all zeros. The client
  writes those into fields 0xe4,0xe8,0x98,0x9c,0xb0,0xb4,0xb8,0xc0,0xc8,0xcc,0xd0,0xd4,0xd8,
  0x64,0x68,0x6c,0x70,0xec (store order in `Player::LoadFromCharacterListPacket` @0x100131f50;
  confirm exact order). Fill the equipment ones from equipped items, and check whether
  0xe4/0xe8/0xec are hair/skin colours [U].
- **Empty skill bar:** send class spells in SpellInit (`spell_ids`) and fill the 36 shortcut
  slots (u32,u8,u16 each: semantics [U]). Spell data: `tables/spell_new.tbl`,
  `spell_skillset.tbl`, `character_class.tbl`.
- **XP bar:** which update field holds XP is [U].
- **No NPCs/mobs:** creature guids hi = 0x40A (`ObjectServer::SpawnUnit` @0x10012f848; the
  Creature loader is `Creature::LoadFromCreatePacket` @0x1001046cc). Spawns:
  `tables/creature_spawns.tbl`, `creature_proto.tbl`.
- Many C2S opcodes are unhandled (logged as "unhandled"). The client tolerates that.

## Tooling notes
- `tables.bin`/`icons.bin` are ZIPs whose local headers use `GBMP` magic. `.tbl` files are
  "FTABLE" (your `assets.py` parses them).
- Device logs: `idevicesyslog` works; app stdout is only visible under the debugger (rarely
  needed). Crash reports: `idevicecrashreport -k -u 00008140-000878D03EE0801C -f ONHMClient build/crash`.
- The phone is 192.168.0.153; bundle id `org.onhm.client.publicb.mobile.VKXM2M4393`.
