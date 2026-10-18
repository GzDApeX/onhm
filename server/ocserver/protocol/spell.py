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


def build_spell_init(spell_ids=(), tutorials_done=TUTORIALS_ALL_DONE, actions=None, skillsets=(0, 0, 0)) -> bytes:
    w = PacketWriter().u16(len(spell_ids))
    for s in spell_ids:
        w.u32(s)
    # [C] _LoadTalent @0x10006949c: three interleaved skillset ID/used-point pairs.
    if len(skillsets) != 3:
        raise ValueError('three skillset IDs required')
    for skillset in skillsets:
        w.u32(skillset).u32(0)
    w.u32(0)                      # talent count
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


def build_spell_go(caster, spell_id, visual, target, pos, missile_speed=0.0):
    """[C] 0x024b HandleSpellGo @0x10006a67c: u64 caster, u32 spell,
    u32 visual, f32 missile speed, SpellCastTarget, u8 hit count + u64 hits,
    u8 miss count + u64 misses (explicit zero). A guid target supplies one hit.
    [C] The f32 reaches SpellEffectMgr::AddMissileEffect @0x1000fd01c ->
    MissileEffect ctor @0x1000f8a14 -> LocatableObject::SetSpeed; 0 left projectiles
    (Fireball) sitting in the caster's hand.
    """
    w = PacketWriter().u64(caster).u32(spell_id).u32(visual).f32(missile_speed).raw(build_cast_target(target, pos))
    w.u8(1 if target else 0)
    if target:
        w.u64(target)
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


def build_spell_damage_log(attacker, victim, spell_id, result, amount, source):
    """[C] 0x0256 HandleSpellDamageLog @0x10006ac08: u64 attacker, u64 victim, u32 spell,
    i32 result, i32 amount, u64 source. Unit::DisplayCombatLog @0x10014f0a4 draws the
    floating number over the victim only when the source unit is the hero (or a 0x120a
    unit), so source must be the hero's guid for the hero's own hits and heals.
    """
    return (PacketWriter().u64(attacker).u64(victim).u32(spell_id)
            .i32(result).i32(amount).u64(source).bytes())
