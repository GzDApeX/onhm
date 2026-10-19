"""Spell / UI-init packets.

0x0246 SpellInit — CGameSession::HandleSpellInit @0x100069c20. One packet carries the hero's
spell book, talents, UI config (incl. completed tutorials) and both slot bars:

  u16 spell_count, spell_count x u32 spell id                      -> Hero::AddSpell
  _LoadTalent @0x10006949c:   u32 x6 (skillset ids / used points), u32 talent_count,
                              talent_count x (u32 id, u32 value)    [count is sent explicitly:
                              if absent the client loops on an uninitialised value]
  _LoadUiConfig @0x1000697a0: u32 T, T x u32 completed-tutorial id  -> Hero::AddTutorial
                              u32 n (<=15), n x u8 (0/1)            UI flags (+0x1196d)
                              u32 m (<=13), m x u8 (0/1)            language filters (+0x11960)
                              Returns 0 (and the client SKIPS the bars below) if a count is out
                              of range or the packet is short.
  6  x (u32, u8, u16)  -> Hero::AddSpellToSlot(i, u16<<48 | u8<<32 | u32)
  36 x (u32, u8, u16)  -> Hero::AddShortcutToSlot(i, ActionBarSlot)   (the skill bar)

Why the tutorials matter [C]: DlgShortcutBar::Show @0x1002bb000 keeps the skill bar hidden while
TeachMgr::IsNeedCheckTutorial() and tip 0xe is not over. TeachMgr::Update @0x1003a7370 derives
those from Hero::IsTutorialOver(0xfffd / 0xfffe / 0xffff), i.e. this packet's tutorial list.
A fresh character with none of them is stuck in the tutorial with no HUD (device, 18:18).
"""
from .packet import PacketWriter

TUTORIALS_ALL_DONE = (0xFFFD, 0xFFFE, 0xFFFF)
SPELL_SLOTS = 6
SHORTCUT_SLOTS = 36


def build_talent_block(skillsets=(0, 0, 0), used=(0, 0, 0), talents=None) -> bytes:
    """[C] CGameSession::_LoadTalent @0x10006949c: (u32 skillset, u32 used points) x3 ->
    Hero::SetSkillsetId / SetTalentUsedPoint, then u32 n, n x (u32 talent id, u32 rank) into
    the hero's talent map (Hero+0x8888, read by GetTalentRankById @0x100118068). Shared by
    SpellInit and 0x0296 TalentResetResp (HandleTalentResetResp @0x10006dbdc parses the
    same block). DlgTalent counts a tree's points per skillset, so the ids must be
    character_class cols 3..5 (the tree ids in spell_talent col 3)."""
    if len(skillsets) != 3 or len(used) != 3:
        raise ValueError('three skillset IDs required')
    w = PacketWriter()
    for skillset, points in zip(skillsets, used):
        w.u32(skillset).u32(points)
    talents = sorted((talents or {}).items())
    w.u32(len(talents))
    for talent, rank in talents:
        w.u32(talent).u32(rank)
    return w.bytes()


def build_spell_init(spell_ids=(), tutorials_done=TUTORIALS_ALL_DONE, actions=None, skillsets=(0, 0, 0),
                     used=(0, 0, 0), talents=None) -> bytes:
    w = PacketWriter().u16(len(spell_ids))
    for s in spell_ids:
        w.u32(s)
    w.raw(build_talent_block(skillsets, used, talents))
    # _LoadUiConfig
    w.u32(len(tutorials_done))
    for t in tutorials_done:
        w.u32(t)
    w.u32(0)                      # n UI flags (keep client defaults)
    w.u32(0)                      # m language filters
    # [C] Hero::AddSpellToSlot @0x100115ccc and DlgShortcutBar::UpdateItem
    # @0x1002b7fe0: kind 0=spell, nonzero=item. Empty slot entry=0.
    # SendSetActionBar @0x100069028 indexes spell slots 0..5, shortcuts 6..41.
    actions = actions or {}
    for index in range(SPELL_SLOTS + SHORTCUT_SLOTS):
        entry, kind, extra = actions.get(index, (0, 0, 0))
        w.u32(entry).u8(kind).u16(extra)
    return w.bytes()


def build_cast_target(target, pos):
    """[C] SpellCastTarget::Init @0x1000f9bd4: u32 mask, u64 target, f32 xyz.
    SetTarget @0x1000f9ba0 sets bit 0 for a guid target. Unknown target bits zero.
    """
    w = PacketWriter().u32(1 if target else 0).u64(target)
    for value in pos:
        w.f32(value)
    return w.bytes()


def build_spell_start(caster, spell_id, duration, visual, target, pos):
    """[C] 0x024a HandleSpellStart @0x10006a214:
    u64 caster, u32 spell id, u32 cast duration, u32 visual, SpellCastTarget.
    """
    return PacketWriter().u64(caster).u32(spell_id).u32(duration).u32(visual).raw(build_cast_target(target, pos)).bytes()


def build_spell_go(caster, spell_id, visual, target, pos, missile_speed=0.0, hits=None):
    """[C] 0x024b HandleSpellGo @0x10006a67c: u64 caster, u32 spell,
    u32 visual, f32 missile speed, SpellCastTarget, u8 hit count + u64 hits,
    u8 miss count + u64 misses (explicit zero). By default a guid target supplies one hit;
    area spells pass every affected unit in `hits`.
    [C] The f32 reaches SpellEffectMgr::AddMissileEffect @0x1000fd01c ->
    MissileEffect ctor @0x1000f8a14 -> LocatableObject::SetSpeed; 0 left projectiles
    (Fireball) sitting in the caster's hand.
    """
    w = PacketWriter().u64(caster).u32(spell_id).u32(visual).f32(missile_speed).raw(build_cast_target(target, pos))
    hits = list(hits) if hits is not None else ([target] if target else [])
    w.u8(len(hits[:255]))
    for guid in hits[:255]:
        w.u64(guid)
    return w.u8(0).bytes()


def build_spell_failed(caster, spell_id, error):
    """[C] 0x0251 HandleSpellCastFailed @0x100069e8c: u64 caster, u32 spell, u32 error.
    Error values are confirmed returns in Hero::CanCast @0x10011477c.
    """
    return PacketWriter().u64(caster).u32(spell_id).u32(error).bytes()


# [C] Result codes, Unit::HandleCombatLogString @0x10014ec64 (low 15 bits; 0x8000 shifts the
# text left): 0/1/2/4/0xb = word messages, 5/0xc/0x13 = critical (large number), 0xe/0x10 =
# heal shown as "+N", anything else = plain number. HandleSpellDamageLog plays the victim's
# hurt sound for 0x14, so 0x14 is the ordinary hit.
DAMAGE_HIT, DAMAGE_CRIT, DAMAGE_HEAL = 0x14, 0x05, 0x0E
# [C] the word codes show CStringManager strings 11/12/13/14/15; [I] those are Miss, Dodge,
# Parry, Block, Resist (the five words stand in that order in string.bin strings/en.bar).
# Code 4 with a negative amount prints the number instead of the word.
DAMAGE_MISS, DAMAGE_DODGE, DAMAGE_PARRY, DAMAGE_BLOCK, DAMAGE_RESIST = 0x00, 0x01, 0x02, 0x04, 0x0B


def build_spell_damage_log(attacker, victim, spell_id, result, amount, source):
    """[C] 0x0256 HandleSpellDamageLog @0x10006ac08: u64 attacker, u64 victim, u32 spell,
    i32 result, i32 amount, u64 source. Unit::DisplayCombatLog @0x10014f0a4 draws the
    floating number over the victim only when the source unit is the hero (or a 0x120a
    unit), so source must be the hero's guid for the hero's own hits and heals.
    """
    return (PacketWriter().u64(attacker).u64(victim).u32(spell_id)
            .i32(result).i32(amount).u64(source).bytes())


# [C] Hero::ReportError(SpellCastError) @0x100114d6c -> GetSpellErrorMsg @0x1003d7204: code -
# 0x8000 indexes a String table (pointer list @0x100d16b74, en.bar pack 2), e.g.
CAST_OK, NO_MANA, TARGET_DEAD, INVALID_SPELL = 0x8000, 0x8003, 0x8004, 0x8005
INTERRUPTED, CASTING, NOT_READY, OUT_OF_RANGE = 0x8006, 0x8008, 0x8009, 0x800a
NEED_TARGET, NOT_LEARNED, PASSIVE, NO_MORALE, NO_VIGOR = 0x800e, 0x8010, 0x8011, 0x801e, 0x801f
INVALID_TARGET = 0x8002
# texts: 0x8002 "Invalid target.", 0x8003 "Not enough mana.", 0x8004 "Target is dead.",
# 0x8009 "Spell is not ready.", 0x800a "Target is out of range.", 0x800e "You need a target.",
# 0x8010 "Spell not learned.", 0x8011 "Cannot cast a passive spell.", 0x801e "Not enough
# morale.", 0x801f "Not enough vigor."; 0x8008 is blank (no message while casting).

# [C] CCoolDownMgr::AddCoolDownEx @0x1000f80e8 kinds: 0 spell (keyed by spell id,
# Handler_AddSpell_Spell @0x1000f6938), 1 category (keyed by SpellPrototype +0x98, spell_new
# col 27), 2 global (consulted when col 28 != 0, GetCoolDownSpell @0x1000f8224).
CD_SPELL, CD_CATEGORY, CD_GLOBAL = 0, 1, 2


def build_spell_cooldown(kind, key, duration, remaining=None, spell_id=0, item=0):
    """[C] 0x024f HandleSpellCooldown @0x10006cfa4 (register-level reading in
    re/data/dec_spell_cooldown_talent.c): u32 kind, then
      kind 2:    u32 ms                         -> AddCoolDownEx(2, 0, 0, ms, ms, 0)
      kind 0/1:  u32 id, u32 remaining, u32 duration, u32 spell, u32 item
                 -> AddCoolDownEx(kind, item != 0, id, duration, remaining, item or spell)
    The cooldown starts at now - (duration - remaining). For kind 0 the client also looks up
    the spell's slot (Hero::GetSlotBySpellID @0x1001170b4). The first id is stored in the
    record (+8) but not used as the key [U]; the key is the last non-zero word."""
    w = PacketWriter().u32(kind)
    if kind == CD_GLOBAL:
        return w.u32(duration).bytes()
    remaining = duration if remaining is None else remaining
    return w.u32(key).u32(remaining).u32(duration).u32(spell_id or key).u32(item).bytes()


def build_remove_cooldown(kind, key):
    """[C] 0x0250 HandleSpellRemoveCooldown @0x10006d20c: u32 kind (0 spell, 1 category),
    u32 key -> CCoolDownMgr::RemoveSpellCoolDown @0x1000f7f48 (marks it finished)."""
    return PacketWriter().u32(kind).u32(key).bytes()


def build_spell_learn(spell_id):
    """[C] 0x0257 HandleSpellLearn @0x10006d5e8: u32 spell -> Hero::LoadSpellProto,
    AddSpell, ReplaceLowLevelSpell (a new rank replaces lower ranks of the same col 29 line
    on the bars)."""
    return PacketWriter().u32(spell_id).bytes()


def build_spell_forget(spell_id):
    """[C] 0x0258 HandleSpellForget @0x10006d68c: u32 spell -> Hero::RemoveSpell."""
    return PacketWriter().u32(spell_id).bytes()


def build_spell_interrupt(caster, spell_id):
    """[C] 0x024d HandleSpellInterrupt @0x10006a0d8: u64 caster, u32 spell, then a u32 the
    handler skips [U] (sent 0). Clears the cast bar and the caster's spell effects."""
    return PacketWriter().u64(caster).u32(spell_id).u32(0).bytes()


def build_aura_add(unit, caster, spell_id, visual, remaining_ms, duration_ms, debuff, stacks=1):
    """[C] 0x02b6 HandleAuraAdd @0x10006d23c: u64 unit, then Unit::LoadAndAddAura
    @0x10014fddc: u64 caster, u32 spell, u32 effect key, i32 remaining ms (expiry = now +),
    i32 duration ms (< 0 = unlimited; BuffDataList::isUnlimitDuration @0x1001dbc14), u8 debuff
    (BuffDataList +0x18, isDebuff @0x1001dbbe4), u32 stacks (getStack @0x1001dbacc). The
    effect key goes to SpellEffectMgr::AddAurasEffect as the SpellEffect id; [I] the spell's
    visual (spell_new col 26), as for SpellStart/SpellGo."""
    return (PacketWriter().u64(unit).u64(caster).u32(spell_id).u32(visual).i32(remaining_ms)
            .i32(duration_ms).u8(1 if debuff else 0).u32(stacks).bytes())


def build_aura_remove(unit, spell_id, visual, caster=0):
    """[C] 0x02b8 HandleAuraRemove @0x10006d2bc: u64 (skipped [U]; caster here), u64 unit,
    u32 spell -> BuffDataList::removeItem, u32 effect key -> RemoveAurasEffect."""
    return PacketWriter().u64(caster).u64(unit).u32(spell_id).u32(visual).bytes()


def build_talent_active_resp(talent, rank, points_spent):
    """[C] 0x0294 HandleTalentActiveResp @0x10006d940: u32 talent, u32 rank, i32 points.
    points == 0 makes the client ignore the packet; otherwise the rank is stored and points are
    added to the used count of the talent's tree (spell_talent col 3 matched against the
    SpellInit skillsets), then DlgTalent::SetTalentRank redraws the page."""
    return PacketWriter().u32(talent).u32(rank).i32(points_spent).bytes()
