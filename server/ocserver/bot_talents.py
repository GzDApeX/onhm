"""Party bot talent specs: which talents a bot of a class, role and level has learned, and what
they do to its spellbook and stats. All of it is [I] policy over [C data] tables (spell_talent
via skills.json 'talents', the rank spells' spell_effect rows); nothing is from the original server.

Points: the hero's rule (talents.points_for_level: one per level from 10, 61 at 70). Each class has
two trees of 47 points with seven tiers (spell_talent col 'req' = points already spent in the
tree, 0/0/5/10/15/20/25) and prerequisites that must be at max rank (talents.Talents.check).

Spec [I] "the way a sensible player specs": the bot's main tree is the one whose talents score
best for its role, filled first, then the other tree with what is left (at 70: 47 + 14, so the
second tree reaches tier 4). Inside a tree each point goes to the learnable talent whose next
rank scores best (ties: lower tier first); the score comes from the rank spell's effects only:
  - a talent that teaches a spell line: TEACH + how much the taught spell suits the role
    (tank: taunts and defensives; healer: heals; dps: damage, area damage, crowd control), plus
    KEY_SPELL when it brings what only that role brings (ROLE_KEYS);
  - spell modifiers (aura 8/9) per rank: MOD_HIT when they touch a spell the role casts;
  - attribute auras (4/14/30) per rank: ATTR_HIT when the attribute matters for the role;
  - procs (aura 15/37/39) and resists (aura 42) a little.
A bot never learns past the rules the hero's Talent window enforces.

Effects:
  - spellbook: SpellBook.kit with the learned talents (a talent-taught line only once learned)
    and the passive rank spells' spell modifiers (spells.modifiers_of: cost, cast time,
    cooldown, values, duration, radius, crit chance), as the hero's (talents.Talents.modifiers);
  - stats: the passive rank spells' attribute auras: aura 4 "Modifier Attribute" (flat), 14
    "Modifier Attribute by PCT" and 30 "ConvertAttToAtt" (base: source, misc: target, rand:
    ratio / 10000) on the unit attribute ids in ATTRIBUTES. Those ids are read off the talent
    texts [I]: Heavy Clash "Attack Power equal to 0.4 % of your Armor" (30: 0 -> 29, 200/10000 at
    5 ranks), Erudition "Spell Power equal to 20 % of your Wisdom" (28 -> 38), Inner Force "Armor
    equal to 100 % of your Strength and Agility" (25, 26 -> 0), Onslaught / Explosive Power / Deadly
    Haste "Melee and Ranged Hit Chance by 2 / 3 %" (4: 19), Vitality Shout "+max HP" (4: 1),
    Offensive Shout attack power (4: 29), Stone Armor armour (4: 0), Guardian Stance / Prayer of
    Pure Faith "damage you receive" (14: 83, negative = less), Vigor "Healing effects you
    receive" (14: 84). Other ids are [U] and are left alone.
"""
from . import hero_stats as hs
from . import spells as sp
from .talents import points_for_level

ROLES = ('tank', 'healer', 'dps')
ROLE_OF_CLASS = {1: 'tank', 2: 'dps', 3: 'dps', 4: 'healer'}
A_MOD_ATTR, A_MOD_ATTR_PCT, A_CONVERT = 4, 14, 30
A_RESIST, A_PROC, A_MOVE_PROC = 42, 15, 39
# unit attribute ids of aura 4/14/30 (misc, and base for 30) [I, see the module docstring]
U_ARMOR, U_MAX_HP, U_HIT, U_DODGE, U_STR, U_AGI, U_STA, U_WIS, U_AP, U_SPELL_POWER = 0, 1, 19, 20, 25, 26, 27, 28, 29, 38
U_DAMAGE_TAKEN, U_HEALING_TAKEN = 83, 84
ATTRIBUTES = {U_ARMOR: hs.ARMOR, U_STR: hs.STRENGTH, U_AGI: hs.AGILITY, U_STA: hs.STAMINA, U_WIS: hs.WISDOM,
              U_AP: hs.ATTACK_POWER}
ROLE_ATTRS = {'tank': {U_ARMOR, U_MAX_HP, U_DODGE, U_STA, U_STR, U_DAMAGE_TAKEN, U_HEALING_TAKEN},
              'healer': {U_WIS, U_SPELL_POWER, U_HEALING_TAKEN, U_MAX_HP},
              'dps': {U_HIT, U_AP, U_STR, U_AGI, U_WIS, U_SPELL_POWER}}
TEACH, MOD_HIT, ATTR_HIT = 60.0, 4.0, 4.0
# [I] what only a role can bring to a group: the tank's taunt, the healer's group heal and
# resurrect, a dps bot's crowd control (a mage specs Frost for Winter Sleep)
ROLE_KEYS = {'tank': {'taunt'}, 'healer': {'group_heal', 'resurrect'}, 'dps': {'control'}}
KEY_SPELL = 100.0


def role_of(klass):
    return ROLE_OF_CLASS.get(klass, 'dps')


def rank_spell(book, talent, rank):
    ranks = talent['ranks']
    return book.get(ranks[min(rank, len(ranks)) - 1]) if ranks and rank > 0 else None


def taught_lines(book, klass):
    """talent id -> the spell line (top rank Spell) it teaches."""
    out = {}
    for line in book.classes.get(klass, {}).get('lines', ()):
        if line['talent']:
            top = book.get(line['ranks'][-1])
            if top is not None:
                out[line['talent']] = top
    return out


def role_spells(book, klass, role):
    """The class's spells (top ranks of every line) that a bot of `role` casts most."""
    from . import bot_brain as brain
    out = []
    for line in book.classes.get(klass, {}).get('lines', ()):
        spell = book.get(line['ranks'][-1])
        if spell is not None and spell_fit(book, spell, role, brain) >= 20:
            out.append(spell)
    return out


def spell_fit(book, spell, role, brain=None):
    """How well a spell suits a role (0..40)."""
    if brain is None:
        from . import bot_brain as brain
    tags = brain.tags(book, spell)
    if role == 'tank':
        score = 40 if tags & {'taunt', 'area_taunt'} else 30 if 'defensive' in tags else 0
        return max(score, 20 if tags & {'area', 'party_buff'} else 10 if 'single' in tags else 0)
    if role == 'healer':
        score = 40 if tags & {'heal', 'group_heal'} else 30 if tags & {'mana', 'resurrect'} else 0
        return max(score, 15 if 'defensive' in tags else 5 if tags & {'single', 'area'} else 0)
    # crowd control counts as much as damage: in a group the dps bots keep the extra adds asleep
    score = 40 if tags & {'area', 'dot', 'single', 'control'} else 0
    return max(score, 30 if 'offensive' in tags else 10 if tags & {'defensive', 'party_buff'} else 0)


def talent_score(book, talent, role, taught, focus):
    """Value of one more rank of `talent` for `role`."""
    spell = rank_spell(book, talent, talent['max_rank'])
    if spell is None:
        return 0.0
    if talent['id'] in taught:
        from . import bot_brain as brain
        key = KEY_SPELL if brain.tags(book, taught[talent['id']]) & ROLE_KEYS[role] else 0.0
        return TEACH + key + spell_fit(book, taught[talent['id']], role)
    score = 0.0
    for e in spell.effects:
        if not e.aura:
            continue
        if e.type in (sp.A_MOD_FLAT, sp.A_MOD_PCT) and e.misc in sp.APPLIED_OPS:
            mod = sp.Modifier(e.misc, e.base, e.type == sp.A_MOD_PCT, spell.mask, spell.mask2, spell.id)
            score += MOD_HIT if any(mod.applies(s) for s in focus) else 0.5
        elif e.type in (A_MOD_ATTR, A_MOD_ATTR_PCT):
            score += ATTR_HIT if e.misc in ROLE_ATTRS[role] else 0.5
        elif e.type == A_CONVERT:
            score += ATTR_HIT if e.misc in ROLE_ATTRS[role] else 0.5
        elif e.type in (A_PROC, sp.A_PERIODIC_TRIGGER, A_MOVE_PROC):
            score += 2.0
        elif e.type == A_RESIST:
            score += 1.0
    return score


def tree_order(book, klass, role):
    """The class's trees, best for the role first (sum of the talents' scores)."""
    trees = list(book.classes.get(klass, {}).get('trees', ()))
    taught = taught_lines(book, klass)
    focus = role_spells(book, klass, role)
    def worth(tree):
        return sum(talent_score(book, t, role, taught, focus) * t['max_rank']
                   for t in book.talents.values() if t['tree'] == tree)
    return sorted(trees, key=lambda t: (-worth(t), trees.index(t)))


def spec(book, klass, level, role=None):
    """talent id -> rank: a full spec for the class, role and level (module docstring)."""
    if not book:
        return {}
    role = role or role_of(klass)
    taught = taught_lines(book, klass)
    focus = role_spells(book, klass, role)
    trees = tree_order(book, klass, role)
    talents = [t for t in book.talents.values() if t['tree'] in trees]
    scores = {t['id']: talent_score(book, t, role, taught, focus) for t in talents}
    learned = {}
    spent = {tree: 0 for tree in trees}
    points = points_for_level(level)

    def learnable(t):
        if learned.get(t['id'], 0) >= t['max_rank'] or spent[t['tree']] < t['req']:
            return False
        return all(learned.get(p, 0) >= book.talents[p]['max_rank'] for p in t['prereq'] if p in book.talents)
    while points > 0:
        pick = None
        for tree in trees:
            options = [t for t in talents if t['tree'] == tree and learnable(t)]
            if options:
                pick = max(options, key=lambda t: (scores[t['id']], -t['tier'], -t['column']))
                break
        if pick is None:
            break
        learned[pick['id']] = learned.get(pick['id'], 0) + 1
        spent[pick['tree']] += 1
        points -= 1
    return learned


def passive_spells(book, learned):
    """The learned talents' rank spells that are passive (no cast, no duration): their auras
    are always on. Talent-taught active spells (stances, shouts) are cast instead."""
    out = []
    for talent_id, rank in learned.items():
        t = book.talents.get(talent_id)
        spell = rank_spell(book, t, rank) if t else None
        if spell is not None and not spell.aura_ms and not spell.cooldown and not spell.cost:
            out.append(spell)
    return out


def modifiers(book, learned):
    """Spell modifiers of every learned talent (the hero's rule, talents.Talents.modifiers)."""
    out = []
    for talent_id, rank in learned.items():
        t = book.talents.get(talent_id)
        spell = rank_spell(book, t, rank) if t else None
        if spell is not None:
            out.extend(sp.modifiers_of(spell))
    return out


def attribute_effects(spells):
    """[(kind, attr, value, source)] from aura 4 ('flat'), 14 ('pct') and 30 ('convert',
    value = (source attr, ratio)) effects of `spells`."""
    out = []
    for spell in spells:
        for e in spell.effects:
            if not e.aura:
                continue
            if e.type == A_MOD_ATTR:
                out.append(('flat', e.misc, e.base, spell.id))
            elif e.type == A_MOD_ATTR_PCT:
                out.append(('pct', e.misc, e.base, spell.id))
            elif e.type == A_CONVERT:
                out.append(('convert', e.misc, (e.base, e.rand / 10000), spell.id))
    return out


def apply_stats(stats, effects):
    """Apply attribute_effects to a hero_stats.compute result in place; returns the extra
    values the bot needs at run time: {'damage_taken': pct, 'healing_taken': pct, 'hit': pct}."""
    a = stats['attributes']
    extra = {'damage_taken': 0, 'healing_taken': 0, 'hit': 0}
    for kind, attr, value, _source in effects:
        if kind == 'convert':
            src, ratio = value
            if src in ATTRIBUTES and attr in ATTRIBUTES:
                a[ATTRIBUTES[attr]] += round(a[ATTRIBUTES[src]] * ratio)
            elif src in ATTRIBUTES and attr == U_SPELL_POWER:
                gain = round(a[ATTRIBUTES[src]] * ratio)
                for slot in hs.SPELL_POWER:
                    a[slot] += gain
            continue
        if attr == U_DAMAGE_TAKEN:
            extra['damage_taken'] += value
        elif attr == U_HEALING_TAKEN:
            extra['healing_taken'] += value
        elif attr == U_HIT and kind == 'flat':
            extra['hit'] += value
            a[hs.HIT_CHANCE] = a[hs.HIT_CHANCE] + value / 100
            a[hs.RANGED_HIT_CHANCE] = a[hs.RANGED_HIT_CHANCE] + value / 100
        elif attr == U_MAX_HP:
            gain = value if kind == 'flat' else stats['max_hp'] * value / 100
            stats['max_hp'] = max(1, round(stats['max_hp'] + gain))
        elif attr == U_SPELL_POWER:
            for slot in hs.SPELL_POWER:
                a[slot] = a[slot] + value if kind == 'flat' else round(a[slot] * (100 + value) / 100)
        elif attr in ATTRIBUTES:
            slot = ATTRIBUTES[attr]
            a[slot] = a[slot] + value if kind == 'flat' else round(a[slot] * (100 + value) / 100)
            if slot == hs.ARMOR:
                level = stats.get('level', 70)
                a[hs.MITIGATION] = hs.armor_mitigation(a[hs.ARMOR], level)
            elif slot == hs.ATTACK_POWER:
                a[hs.AP_DPS] = a[hs.ATTACK_POWER] / 14
    return extra


def describe(book, learned):
    """'Name r/max' per learned talent, by tree and tier."""
    rows = sorted(((book.talents[t]['tree'], book.talents[t]['tier'], book.talents[t]['name'], r,
                    book.talents[t]['max_rank']) for t, r in learned.items() if t in book.talents))
    return [f'{name} {rank}/{top}' for _tree, _tier, name, rank, top in rows]
