"""Procs: item set bonuses, gear spells, Legendary gems and talents that cast another spell when
something happens ("Your Fireball and Frost Bolt spells will trigger the Flame and Frost effect
on you").

Data [C data: spell_new / spell_effect]: an aura 15 "Trigger Spell" effect on a passive spell (a
worn set's bonus spell, a learned talent's rank spell) or on a running buff (Counter Stance,
Deities Infused, Assassin's Contract): misc = the spell it casts, base = the chance in %. The
source spell's group mask (cols 44..47) names the spells whose cast sets it off. An aura 37
"Periodic Trigger" on a passive talent (Barrage, Martial Master) casts its spell every period
(col 32). The triggered spell carries the rest: its duration (col 31), its stack limit (col 52,
"stacked up to 5 times"), its internal cooldown (col 17, "can be triggered only once every 12
sec") and whether the next spell it changes uses it up (col 24 bit 4, "next Elemental Finishing").
The client has no proc handler (the original server decided all this), so WHEN each one fires is
[I], read off its text (String_Spell_en / String_Talent_en):
  - a source with a mask: the hero's / bot's own cast of a spell in it ('cast'), after its hits
    land; some only on a crit among them ("When your Fireball spell causes a Critical Hit");
  - a source without a mask: its own weapon hits, auto attack included ('melee': "Your Melee and
    Ranged Attacks", "When you score a Melee Hit"), unless TRIGGERS says otherwise:
    'hurt' (damage taken; detail 'spell' = only a creature's spell, 'cc' = only while stunned or
    asleep, 'low' = only under 25 % HP, 'melee' = only a creature's swing), 'parry' / 'dodge'
    (a creature swing avoided), 'kill' (the hero's kill), 'tick' (aura 37 passives);
  - triggered spells never proc again (no loops).
Not simulated [I/U]: aura 39 "Trigger Spell When Move" (the Duck mask's Duck Call does nothing,
Guerrilla's spell is not in the data); Brutal Impulsion and Vigilance (they need critical hits
taken, which creatures do not deal here). The triggered spell itself runs the usual way
(spellcast.apply / bot_spells.land): stat auras through hero_buffs, modifier auras as buffs,
damage, heals, debuff icons on the target. Its effects that change nothing elsewhere either
(movement speed, stealth, damage taken by school, armour break on creatures) show their icon only.
"""
import dataclasses
import time

from . import spells as sp

LOW_HP = 0.25

# [I] triggered spell id -> (event, crit only, detail, ignore the source's mask), from the texts.
TRIGGERS = {
    # item sets
    2718: ('melee', False, '', True),        # Rip: "Your Melee Attacks have a 10% chance" (its mask: Kermode's Anger)
    3983: ('cast', True, '', True),          # Vanishing Magician 6: Flame and Frost removed by a spell crit
    6840: ('melee', True, '', False),        # "Your critical melee attacks ... 252 damage to all enemies"
    6823: ('hurt', False, '', False),        # Asylum: "When you take damage"
    12546: ('hurt', False, '', False),       # Accurate Block: "Any damage you receive"
    7112: ('hurt', False, 'spell', True),    # Balance: "hit by a skill attack or spell attack"
    7110: ('hurt', False, 'spell', True),    # Salvation: the same
    7106: ('hurt', False, 'cc', False),      # Resurrection: "damage in a stun, sleep or slow condition"
    # gear's own spells (items col 58 / 59 = 2, hero_buffs.gear_spells)
    2749: ('hurt', False, '', False),        # Barstikar's Honor: "When you take any damage"
    6065: ('hurt', False, 'low', False),     # Tear of Soul: "When you are attacked and your HP is below 25%"
    11966: ('hurt', False, '', True),        # Shield of the Ghost-King: Flame Essence (Stamina, Block Value), as the Lava Guardian gem
    # talents (String_Talent_en)
    10079: ('cast', True, '', False),        # Elemental Phantom: "When your Fireball ... Critical Hit"
    10202: ('cast', True, '', False),        # Condense: Frost Bolt crit
    10538: ('cast', True, '', False),        # Compassion: Rapid Healing crit heal
    10662: ('cast', True, '', False),        # Body Chasten: Arrow of Faith crit
    10081: ('hurt', False, '', False),       # Flame Revenge: "When you take any Damage"
    10209: ('hurt', False, '', False),       # Deep Sleep
    10422: ('hurt', False, '', False),       # Resistant Skin
    10204: ('hurt', False, 'cc', False),     # Rock Mass: "while in a Stun Condition"
    10540: ('hurt', False, 'low', False),    # Gift of Life: "your HP is under 25%"
    10382: ('hurt', False, 'melee', True),   # Counter Stance: "When you take a Melee Hit"
    10210: ('kill', False, '', False),       # Wrath of Frost: "When you kill any enemy target"
    10418: ('parry', False, '', False),      # Warpath: "When you parry any attack"
    10897: ('dodge', False, '', False),      # Riposte: "When you dodge any attack"
    10901: ('melee', True, '', False),       # Deadly Haste: "Critical Melee Hit"
    12577: ('melee', False, '', True),       # Assassin's Contract: on its target, per hit
    10596: ('melee', False, '', True),       # Deities Infused: "When you score a Melee Hit"
    10670: ('melee', False, '', True),       # Insight: "When you score a Melee Hit"
    # Legendary Lava gems' Gear Mastery (items col 58; the two masked ones go by their mask)
    11899: ('melee', False, 'ranged', False),   # Phoenix Wing (bow): "Your ranged attacks"
    11901: ('melee', False, 'melee', False),    # Flame Fist (polearm): "Your melee attacks"
    11909: ('melee', False, 'melee', False),    # Invincible Flame (dagger): "Your melee attacks"
    11903: ('hurt', False, '', False),          # Fire Crown (shield): "When you take damage"
    11910: ('melee', False, '', False),         # Rage Storm (warrior): the text names no trigger [I]
    10316: ('never', False, '', False),      # Brutal Impulsion: critical ranged damage taken [U]
    10782: ('never', False, '', False),      # Vigilance: a critical melee hit taken [U]
}


@dataclasses.dataclass(frozen=True)
class Proc:
    source: int            # the set bonus / talent rank / buff spell
    spell: int             # the spell it casts
    chance: int            # %
    event: str             # 'cast' 'melee' 'hurt' 'parry' 'dodge' 'kill' 'tick'
    crit: bool = False
    detail: str = ''       # a tag the event must carry ('hurt': 'melee' / 'spell', 'cc', 'low';
                           # 'melee': 'melee' / 'ranged')
    mask: int = 0          # 'cast': the spells that set it off (0 = any)
    mask2: int = 0
    period: int = 0        # 'tick': ms between casts

    def matches(self, event, spell=None, crit=False, detail=()):
        if event != self.event or (self.crit and not crit):
            return False
        if self.detail and self.detail not in detail:
            return False
        if event == 'cast' and (self.mask or self.mask2):
            return spell is not None and bool((self.mask & spell.mask) or (self.mask2 & spell.mask2))
        return True


def _of(spell):
    out = []
    for e in spell.effects:
        if not e.aura or e.type not in (sp.A_TRIGGER, sp.A_PERIODIC_TRIGGER) or not e.misc:
            continue
        if e.type == sp.A_PERIODIC_TRIGGER:
            out.append(Proc(spell.id, e.misc, e.base or 100, 'tick', period=spell.period or 2000))
            continue
        masked = bool(spell.mask or spell.mask2)
        event, crit, detail, any_spell = TRIGGERS.get(e.misc, ('cast' if masked else 'melee', False, '', False))
        if event == 'never':
            continue
        keep = event == 'cast' and not any_spell
        out.append(Proc(spell.id, e.misc, e.base or 100, event, crit, detail,
                        spell.mask if keep else 0, spell.mask2 if keep else 0))
    return tuple(out)


def of(spells, periodic=True):
    """The procs of passive `spells` (set bonuses, talent ranks). `periodic` False: running buffs,
    whose aura 37 is their own periodic spell (Lightning Shield), not a passive tick."""
    return [p for s in spells for p in _of(s) if periodic or p.event != 'tick']


def internal_cooldown(book, proc):
    """ms before it can fire again: the triggered spell's cooldown (col 17), or that of the spell
    it triggers at once (Gift of Life's heal: 10 min); a tick waits its period."""
    if proc.event == 'tick':
        return proc.period
    spell = book.get(proc.spell) if book is not None else None
    if spell is None:
        return 0
    if spell.cooldown:
        return spell.cooldown
    for e in spell.effects:
        if not e.aura and e.type == sp.E_TRIGGER:
            inner = book.get(e.misc)
            if inner is not None and inner.cooldown:
                return inner.cooldown
    return 0


def roll(procs, book, ready, rng, event, spell=None, crit=False, detail=()):
    """The procs that fire now (chance and internal cooldown); `ready` = {spell id: time} is
    updated. Returns [(proc, triggered Spell)]."""
    now = time.monotonic()
    out = []
    for p in procs:
        if not p.matches(event, spell, crit, detail) or now < ready.get(p.spell, 0):
            continue
        if p.chance < 100 and rng.random() * 100 >= p.chance:
            continue
        triggered = book.get(p.spell) if book is not None else None
        if triggered is None:
            continue
        cooldown = internal_cooldown(book, p)
        if cooldown:
            ready[p.spell] = now + cooldown / 1000
        out.append((p, triggered))
    return out


def stack(stacks, spell, now, until):
    """One more application of `spell`: its stack count (col 52 limit; a new one after it ran
    out). `stacks` = {spell id: (expiry, count)} is updated."""
    expiry, count = stacks.get(spell.id, (0, 0))
    count = min(max(1, spell.stacks), count + 1) if expiry > now else 1
    stacks[spell.id] = (until, count)
    return count


def used_up(spell):
    return bool(spell.interrupt & 4)
