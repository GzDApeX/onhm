# Character page

The local admin site now has **Items** and **Character** navigation. Open
`http://192.168.0.26:8090/admin/character` on the PC server (`/admin/character` on whatever
`admin_bind_host:admin_port` is configured). The existing admin bind, enabled flag,
Host/Origin validation and world-loop scheduling protect both pages equally.

## Available controls

- Every non-deleted character is listed with its account, level and online state.
- Level: saved and applied live; range 1..GMCommands.MAX_LEVEL (currently 80,
  server policy [U] rather than a verified client maximum).
- HP/max HP and separate walk/run speeds: live only, reset on relog. The
  character must have completed world entry. Speeds must be finite, 0.5..50.
- Race, class, gender and five raw appearance bytes: saved, offline only.
  Connected characters are blocked even during map loading. Existing appearance
  serialization supplies the saved bytes on login; equipment code is unchanged.
- Money: saved u32 primary currency balance in client base units, applied live
  when the character is ready and restored on login. Gold/silver denomination
  conversion is [U], so no guessed conversion is presented.

The page reports whether each change was saved, applied live or deferred to next
login. Identity fields use the available character_race and character_class rows;
race names join character_race column 5 to String_Character_en. The supplied
assets give Human (0), Elf (1), Orc (2), Undead (3), Mendel (7); classes are Warrior
(1), Mage (2), Ranger (3), Monk (4). Advanced appearance controls expose values
0..255; their ordering against face/hair/skin is [I]. Gender labels 0 male / 1
female follow the existing character-creation convention [I].

## API

- GET `/admin/api/characters`: character list and supported race/class options.
- GET `/admin/api/characters/<db-guid>`: saved character, online state, live
  hero fields and decoded live HP/speeds where available. No account token.
- POST `/admin/api/characters/<db-guid>`: JSON with any of `level`, `hp`,
  `max_hp`, `walk_speed`, `run_speed`, `speed` (both speeds), `race`, `class`,
  `gender`, `appearance` (five bytes), `money`.

Responses include `saved`, `applied_live`, `next_login`, and `live_only` lists.
Unknown fields, out-of-range or non-finite values return 400. Unknown/deleted
characters return 404. Identity edits while connected, or live stats while
not ready, return 409. All fields are validated before any DB or session mutation.
Saved fields share one DB transaction. Work executes on the world asyncio loop,
serializing editor operations with login and GM commands.

`GMCommands.set_level` now holds the existing shared level-update behavior and
is used by both chat `.level` and the editor. HTTP edits do not emit chat replies.

## Confirmed protocol evidence

[C] `HandleObjectValueUpdate` @0x100025fb0 and `Object::LoadUpdateValueFromPacket`
@0x1001269d4 consume guid, bit count, bitmap words, then u32 values in increasing
field order (`CBitMask::Init` @0x1003d5ae8). The editor reuses the existing 0x009E
builder and GM set_fields helper. Level field 3, HP fields 7/8 and f32 speed
fields 19/21 are the previously reversed fields documented in character.py.

[C] `HandleGetExp` @0x100025e74 reads u32 gained XP + u8 level-up flag. Level
increases send `(0,1)` using the existing builder. A level change also restarts the
XP bar: fields 57/58 (current/required XP, [C] `ChrBasePage::UpdateProperty`
@0x10019f268) go to 0 / the new level's requirement. The client has no XP table, so
the requirement curve and kill rewards are [I] (`ocserver/progression.py`); XP stops
at the data cap (70, highest quest level), where required 0 draws a full bar.

[C] New money evidence, `re/data/dec_character_editor.c`:

- HandleUpdateMoney @0x10002b184 reads a u32 and writes update field 0x3b (59).
- Hero::GetMoney(CurrencyType) @0x100117268 reads m_values+0xec for currency 0,
  independently confirming field 59. Other currency mappings are left unused.
- HandlePlayerGetMoney @0x100026054 reads two u32s into a floating item-message
  structure. It displays a gain; it is not used as a balance setter.

Money uses the confirmed existing 0x009E field update; no new packet shape is
invented. Schema v3 adds `money INTEGER NOT NULL DEFAULT 0`, preserving v1/v2
accounts, characters and items. Money is included in the hero's existing field
map at login. No inventory/equip opcodes, item slots or equipment/appearance
update handling were changed for the character editor.

## Not yet supported

[U] XP-bar field and level-to-XP requirements are not confirmed. XP is rejected
by the API and has no editable control. The level-up visual is not XP storage.

[U] Crafting/profession spell IDs and rank/progress storage are not confirmed.
The supplied spec identifies SpellInit 0x0246 and candidate spell tables, but
that alone does not prove which spells or progress values to grant. No guessed
profession controls or live profession-learn packets are sent. Starter-spell
persistence is now implemented separately; see GAMEPLAY.md.
Talents are also deferred. These features require further client-reader/table
work before implementation.

## Item filters included in this update

[C] `ItemProtoDisplayImpl::DisplayItemProto` @0x10033f690 passes prototype+0x14
(column 5) to GetQualityColor. `CBidQualityData::_InitData` @0x1003579ec maps
rarity IDs 1..6 to CString IDs 0x378..0x37d; the native English strings are
Coarse, Normal, Good, Superior, Epic, Legendary. Values outside this mapping
remain Unknown. These labels deliberately preserve the client's terminology.

[C] `_GetAllowableClassString` @0x100342d80 reads prototype+0x34 (column 13),
with bits 1..4 = Warrior, Mage, Ranger, Monk (CString IDs 0x2e,0x2f,0x32,0x33).
Zero means no class restriction. The class filter includes unrestricted items;
there is a separate unrestricted-only option. Missing raw metadata remains
unknown rather than being treated as unrestricted.

[C] `_GetReqLevelString` @0x100342b50 reads prototype+0x40 (column 16).
The page filters the raw required-level range; zero shows no stated requirement
(the client can display a default requirement of 1 for equipable items).

[U] A distinct tier field/T1–Tn assignment is not confirmed. Tier stays disabled,
with an explanation, rather than using rarity, IDs or set numbers as tier labels.
The original icon-prefix/ID filters remain available.

## Validation

Tests exercise the actual HTTP routes, offline/online guards, all-or-nothing
validation, shared GM level logic, exact level/money update bytes, migration
round trips, native race/class names, item facets and class-mask filtering.
Run every test file independently as requested by the spec:

```sh
cd server
for f in tests/test_*.py; do
  python3 -m unittest discover -s tests -p "$(basename "$f")" || exit 1
done
```

Manual device verification remains: edit level while online, relog and check
persistence; edit identity offline and check the new model after login. Transport
success and automated packet checks do not establish those UI outcomes.
