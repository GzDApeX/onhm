# Vanities, bag deletion, and the first gameplay prototype

This update extends the local server. It does not modify the original IPA, client
assets, or `re/bin`. Keep auth_bind_host and advertise_host at the server host's IP (192.168.0.26, see WINDOWS_SETUP.md).
[C] means confirmed reader/data; [I] is inference or server policy; [U] unknown.

## Available to try

### Stat verification before combat tests

The user wants original stats as the target, with unknowns explicit. Original
HP/mana/class-growth/gear-bonus/combat formulas are **not verified**. Login still
uses 100 HP, resource fields default to zero, and detailed attributes are zeroed
on login/equip. Level changes do not recalculate them. Do not call this authentic
level-70 character balance. Crocodile 807 currently uses inferred level 6 / HP 183;
its shipped raw row also has 224 in column 8, whose meaning is unresolved.

Use `.stats` for your character or `.stats mob 807` for a template without spawning
anything. `/admin/character` and its detail API show the same distinction between
valid field identities, local test values and unimplemented calculations.
Equipped-item checks cover confirmed class masks / required level only; missing
metadata is unknown, not unrestricted. No incompatible items are automatically
removed. No new balance formulas or numerical stat changes were introduced.

[C] ChrBasePage::UpdateProperty @0x10019f268 reads resource fields 10/11 and XP
fields 57/58. `_InitText` @0x10019f080 / localized English string IDs 0x158..0x15b
identify Strength, Stamina, Agility, Wisdom. Resource labels are MP (Mage/Monk),
Morale (Warrior) and Vigor (Ranger). These mappings do not establish original
values. Cached-project evidence is `dec_stat_ui_existing_project.c`; exact
English text/offsets are in `stats_asset_ledger.json`, with lookup reader evidence
in `dec_string_pack_format.c`. These are direct local parser/Ghidra results,
not REA-returned function Evidence. See the handoff for REA query limitations.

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

- Login grants three real rank-one class spells plus basic attack. Spell books
  are saved per character/class. The six primary and 36 shortcut slots can now
  carry spells/items, and native drag/drop bar edits persist.
- `.skills` lists supported spells. Select a creature and tap a skill, or use
  `.cast <id> [creature guid]`. Basic attack currently performs one hit per native
  start-attack request, not a complete sustained-auto-attack simulation.
- Nearby wildlife is streamed from the shipped creature_spawns data at its native
  map positions. English creature-name matching selects wildlife for this first
  pass; this is [I] server policy, not verified faction/quest classification.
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
  number when `source` is the hero (Unit::DisplayCombatLog @0x10014f0a4). HP reaching zero removes
  the creature; natural spawns become eligible again after 30 seconds. Manual
  creatures are session-only. A supported healing spell targets the hero.

- NPCs (`npcs.py`, wire in `protocol/npc.py`): 1,414 templates / 1,836 shipped spawns are
  non-hostile NPCs: creature_proto col 11 (the interaction flag word the client reads at
  creature+0x630) or col 56 (gossip String_Menu id) is non-zero, or the template starts/finishes
  a quest [I data]. They spawn at their shipped positions with team 0 (the hero's team, so the
  client will not attack them) and their col 11 flags, nearest first, within the same radius,
  at most `gameplay_max_npcs` (64; up to 122 NPC spawns lie within 120 units of each other).
  Wildlife names are never spawned as hostiles when the template is an NPC.
- Talking: tap -> 0x0516 GossipHello -> 0x0517 (npc guid, col 56 String_Menu id). Options send
  0x0518 (guid, link, kind 1, current menu); [I] the next menu is current + link (true of every
  multi-option menu). Back (0x0519) re-shows the first text. Gossip scripts (teleports, kind 2)
  close the dialog: not implemented.
- Vendors (flag bit 2): 0x0324 HelloProfiteer -> 0x0329 ShowMerchandises. No shipped table links
  a vendor to a creature_machant_sell_program, so stock is the local
  `gameplay_vendor_programs` map (`{"1272": [24]}` = Merchant1-10 sells program 24 "1~10Food");
  other vendors open empty. Buy 0x0325 -> money (field 59) minus items col 8, item via
  `db.add_item` + 0x0094, 0x0326 OK. Sell 0x0327 -> whole stack removed (0x009C), money plus
  items col 9 x count, 0x0328 OK; col 6 bit 0 items are unsellable (client prices, [C]).
- Quest givers still answer 0x0443 with status 0: no quest log exists, and any non-zero status
  makes a tap send SendGetQuests instead of gossip (status values in protocol/menus.py).

- Hostile creatures fight back (`server/ocserver/combat.py`, `creature_ai_enabled`, default on).
  A wildlife creature aggroes when you damage it or come within 6 units, chases at speed 5
  (the hero moves at 7, so you can escape), stops at 3 units and swings every 2 s for
  `4 + 2*creature_level` damage, shown as a swing plus a floating number over the hero.
  It leashes home (and refills HP) past 40 units from its spawn or from you. Training dummies
  never aggro or move. At 0 HP the hero dies; after the death animation the client's revive
  box offers release, which revives you at full HP at the map spawn point (`spawn_x/y/z` on
  `spawn_map_id`, otherwise where you entered the map). Numbers are all [I] policy.

**Not implemented:** roaming/pathing AI (creatures chase in straight lines, through walls), collision-aware placement,
spell-specific damage formulas, resources, full cooldown rules, auras/DoTs/AoEs,
cast cancellation, sustained auto attack, creature spells, corpse runs, loot or quests.
Damage/healing is deliberately `10 + 2*hero_level` [I]. This is useful for validating
cast/target/health plumbing, not a claim of original gameplay balance. The client
may additionally enforce weapon/target requirements locally.

Physical device checks remain necessary: inspect vanity models, action bar icons,
spell visuals and creature models. Protocol tests do not establish rendering.

## Configuration / extracted data

From `server/`:

```sh
python3 -m ocserver.game_data --assets ../build/ipa/Payload/ONHMClient.app/ONHMAssets --out data/catalog/gameplay.json
```

The extractor reads 8,274 spell records and creature templates with validated display references,
17,422 spawn rows, and character-class skillset IDs. It also writes `npcs.json` beside the output
(quest starter/finisher entries, String_Menu ids, sell-program item lists). Output is ignored in
`server/data/catalog/`. The extended FTABLE decoder handles `i` (signed 32-bit),
`c` (one byte), and `h` (two bytes); row stride is checked for every table.
Creature spawn column semantics (entry/map/xyz/facing) are [I], cross-checked
against template IDs, map IDs and the coordinate data. Unknown raw fields are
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
Schema v4 adds character_spells and character_actions, retaining v1–v3 data.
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
  (MoveBase::Update @0x1001253b8); destination == position stops. HandlePlayerMovement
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
