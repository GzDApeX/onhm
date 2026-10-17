# Task: Character Editor for the local ONHM server

Working dir: `/Users/krystiankisielewski/Documents/woc`. Local single-player private server
(Python 3 stdlib, `server/`) for the user's own ONHM iOS client. You already built the item
spawner (`server/ocserver/admin.py`, `admin.html`, `/admin/items`). Extend that admin site with a
**Character Editor**: pick a character, edit its stats, and apply the changes live to the
logged-in hero **and** persist them.

Same hard rules as `docs/CODEX_ITEM_SPAWNER_SPEC.md`:
- local only
- never touch the IPA, `build/ipa/**` or `re/bin/`
- **no invented packet formats**: every byte the server sends must come from a reversed client
  reader, cited by address and tagged [C]/[I]/[U]
- keep all tests green (run each file: `for f in tests/test_*.py; do python3 -m unittest discover -s tests -p "$(basename $f)"; done`)
- stdlib only

**Coordination:** another agent is implementing **equipping items** right now. Do **not** edit
equip/inventory-slot handling: anything that handles C2S item-move/equip opcodes, the
equipment/appearance update path in `session.py`, or `protocol/item.py` slot logic. If you need
a hook there, leave a TODO and say so in your summary.

If the Ghidra project `re/ghidra_proj` is locked, copy it to a temp dir and run headless against
the copy (read-only). Do not delete lock files.

---

## What already exists (verified, use it)

| Piece | Where | Notes |
|---|---|---|
| Live hero field update | `protocol/world.py::build_value_update(guid, {field: u32})` → S2C **0x009E** | [C] `HandleObjectValueUpdate` @0x100025fb0 + `CBitMask::Init` @0x1003d5ae8 |
| Level-up effect / "+N XP" | `world.build_get_exp(xp, level_up)` → S2C **0x00A1** | [C] `HandleGetExp` @0x100025e74 |
| GM chat commands | `server/ocserver/gm.py` (`.level .levelup .speed .hp .heal .gps .help`) | Working on device. Reuse its helpers, don't duplicate them |
| Hero's live fields per session | `WorldSession.hero_fields: dict[int,int]`, `hero_pos`, `selected_guid` | Filled in `on_load_map_finish` |
| Live sessions | `WorldServer.sessions` | From HTTP threads, send via `loop.call_soon_threadsafe` (your admin already does this) |
| Player guid on the wire | `character.wire_guid(db_id)` = `0x20A<<32 \| id` | |
| DB | `db.py`: `characters(level, race, class, gender, appearance, map_id, …)`, `set_character_level` | Add a schema migration for new columns |

### Update-field indices (u32 slots in the hero's value array)

Values are u32. Float fields carry raw f32 bits (`character.f32_bits`).

| idx | meaning | source |
|---|---|---|
| 3 | level | [C] `TeachMgr::Update` disables the tutorial when `field[3] > 2`; `SetU32Value` refreshes the UI on idx 3 |
| 4 | gender | [C] `TextParserImpl::GetRaceString` @0x1003a92d8, `DlgRaceSelect` |
| 5 | race | [C] same |
| 7 / 8 | hp / max hp | [C] `Unit::InHPCondition` @0x100151cec |
| 19 / 20 | walk speed f32 / walk modifier f32 | [C] `Player::GetStateVelocity` @0x100130abc (`speed = base * (1 + mod)`) |
| 21 / 22 | run speed f32 / run modifier f32 | [C] same |
| 33 | class (1..4) | [C] `TextParserImpl::GetClassString` @0x1003a91f0 |
| 34–37, 79 | appearance (face/hair/skin…) | [C] read by `ChangeOutward::InitCurrentAndNewHeroAppear` @0x1000ddaec; order vs the create dialog is [I] |
| 51 (+0xcc) | model scale f32 (≈0 → 1.0) | [I] `Player::LoadModelsAndAnimations` |

Everything else in 1..0x50 is **[U]**. Find the meanings by decompiling the readers of
`*(Object+0x18) + 4*idx` (e.g. mana/energy near 7/8, XP, money, faction). Add each one you
confirm to `character.py` as an `F_*` constant with its address.

---

## Editor features (in priority order)

1. **Character list** (`GET /admin/api/characters`): every character with id, name, account,
   level, race, class, gender and online/offline.
2. **Level** (1..`gm.MAX_LEVEL`): persist (`set_character_level`). If online, send 0x9E for
   field 3 (+0xA1 level-up when increasing). Reuse `GMCommands.cmd_level`'s logic.
3. **HP / max HP, walk/run speed:** live only (not persisted) unless you add columns.
4. **Race / class / gender / appearance** (offline only: changing the model live is [U] and may
   break rendering). Persist to the DB, and show the client's names from
   `tables/character_race.tbl` and `character_class.tbl` (FTABLE parser from your `assets.py`).
   Changes apply on next login.
5. **XP:** reverse the XP field(s) and the level-to-XP table first. `HandleGetExp` only shows
   "+N" and the level-up effect; the XP bar's value must be an update field. Find which index
   the XP bar reads (look at DlgHUD / the hero portrait's XP code). Until then, XP is [U]:
   don't ship it.
6. **Money (gold/silver):** [U]. Reverse before sending:
   - `CGameSession::HandleUpdateMoney` @0x10002b184
   - `HandlePlayerGetMoney` @0x100026054 (S2C 0x00A2)
   - `Hero::GetMoney` @0x100117268 (which field/offset it reads)
   Persist in a new `money` column.
7. **Crafting / professions ("business skills"):** [U]. On the client these are spell-based:
   `BusinessSkillData` (`getCurSpellIndex`, `setType`, `addItem` around 0x1001df3bc–0x1001e2ddc),
   UI in `DlgBusinessSkills` (`RefreshBusinessSkill`, `RefreshLevelText`).
   - Data tables: `spell_creation.tbl`, `spell_skillset.tbl`, `spell_new.tbl`, `spell_talent.tbl`
     in `tables.bin` (GBMP zip, FTABLE).
   - The hero's spell list is sent in S2C **0x0246 SpellInit**: `protocol/spell.py::build_spell_init(spell_ids=…)`,
     [C] `HandleSpellInit` @0x100069c20; learning live is S2C 0x0257 `HandleSpellLearn`
     @0x10006d5e8 (layout [U]).
   - Goal: find which spell ids are profession skills and how the profession level/skill points
     are stored (update field? spell rank?), then let the editor grant professions and set
     their level. Persist them in a `character_spells` table and send them in SpellInit at login.
   - If the storage can't be confirmed, ship only "grant profession spells" and document the
     rest as [U].
8. **Talents** (optional): S2C 0x0294/0x0296/0x0298 (`HandleTalentActiveResp` @0x10006d940,
   `HandleTalentResetResp` @0x10006dbdc, `HandleTalentQueryResp` @0x10006dbc0). The SpellInit
   talent block layout is already [C] in `spell.py`'s docstring.

## UI
Add a "Characters" tab to the existing `admin.html` with the character list on the left and an
edit form on the right. Show an "online" badge, apply buttons per section, and a toast with the
server result. Clearly label which edits are **live** and which **apply on next login**.

## API sketch
- `GET /admin/api/characters`
- `GET /admin/api/characters/<id>`: DB row + live `hero_fields` if online
- `POST /admin/api/characters/<id>`: `{level?, hp?, speed?, race?, class?, gender?, appearance?, money?, professions?}`.
  Validate ranges, persist, push live packets if online, and return what was applied live vs on
  next login.

## Tests (`server/tests/test_character_editor.py`)
- Validation: out-of-range values return 400; unknown character returns 404.
- An online edit sends exactly the expected 0x9E (and 0xA1 for a level up) to a fake session.
- Persistence round-trips through the DB migration.
- For every newly reversed packet: an exact byte-layout test citing the client address.

## Acceptance
1. With the phone logged in, changing level in the browser updates the in-game level
   immediately, and the change survives relog.
2. Race/class/appearance edits show up after relog.
3. Money and crafting are either working with reversed layouts, or explicitly documented as
   [U] with what you found and what's missing (in `docs/CHARACTER_EDITOR.md`).
