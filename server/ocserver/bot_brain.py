"""Party bot know-how: level for the place, gear for the class and level, and a spellbook sorted
into what each spell is for, so bots.py can pick the right one. All of it is [I] policy over
[C data] tables; nothing here is from the original server.

Level: outside a dungeon a bot is its master's level. In a dungeon it is the dungeon's level:
the 75th-percentile max level (creature_proto col 5) of the dungeon map's creature spawns,
capped at 70 (Knahswahs Jail 20, Eristar Temple 40, Sailen: The Lower City 50, Pirate Island 12),
and never below the master's level.

Gear (items.tbl via the item catalog): for every equipment slot, the best item the class can
wear at that level:
  col 1 item class (2 weapon, 4 armour), col 11 inventory type -> slot (protocol/item.py),
  col 13 class mask (bit 1 << class, 0 = all; as quests.tbl col 8), col 2 subclass (armour: 1 cloth,
  2 leather, 4 plate, 5 shield, 0 jewellery/misc, 6 off-hand books), col 15 item level (ranking,
  then col 5 quality; endgame gear is 130..154), col 16 required level (Deep Night Hood 15 / 15),
  which is 0 on most items: then the item level, capped at 70, stands in for it. Warrior: plate and shields; ranger: leather;
  mage and monk: cloth. Items over quality 5 (Epic) and the iOS rebuild's additions (ids >= 400000)
  are left out so bots look like ordinary players.
Sets: from level 60 a bot wears a whole epic set [C data: items col 105 = item_set id, item_set
  lists the pieces]: the dungeon/raid sets of the highest level it can wear with the most pieces
  (level 60: the 6-piece tier sets such as Strong Defender or Vanishing Magician; level 70: the
  5-piece sets from the world raid bosses, Haughty Wrath of Heaven...), the one that scores best
  for its class and role, or another within SET_SPREAD of it picked by the bot's name, so a party
  shows different dungeons' sets [I]. PvP "Combatant" sets are left to arena players. The other
  slots keep the best single items. Set bonuses apply as for heroes (hero_buffs.set_bonus_spells).
Scanner weapons: at 70 each class holds its weapons from the Scanner quests [C data: legend
  Lendoerl drops the Scanner, which summons Qiu Yuelan; quests 1279/1283/1290/1295/1300/1305/1310
  pay a "Covenant: <weapon>"]: warrior Axe of Phoenix-Killing + Shield of the Ghost-King, mage Fan
  of Prophecy, ranger Dual Swords + Eagle Head Bow, monk (healer) Oriental Zither of Kite's Plume.

Spells (spells.SpellBook, the hero's own book): the kit for class and level, each sorted by its
effects into single-target damage, area damage, single heal and group heal. Strength is the
average immediate value of the spell's damage/heal effects per second of cast (+1 s), the same
numbers the hero's spells use.
"""
import statistics
import zlib

from . import spells as sp
from .protocol import item as it

ARMOUR = {1: {4, 5, 0}, 2: {1, 6, 0}, 3: {2, 0}, 4: {1, 6, 0}}
SHIELD = 5                         # armour subclass of shields (items col 2) [C data]
MAX_QUALITY = 5                    # up to Epic (catalog.RARITIES); Legendary stays for players
REBUILD_IDS = 400000
SET_COL = '105'                    # items col 105: item_set id [C data]
SET_LEVEL = 60                     # [I] bots wear whole sets from this level
SET_SPREAD = 0.95                  # [I] sets scoring this close to the best are all candidates
# [C data] the Covenant rewards of the Scanner quests, per class (warrior, mage, ranger, monk)
SCANNER_WEAPONS = {1: (9932, 9939), 2: (9938,), 3: (9935, 10035), 4: (9936,)}
LEVEL_CAP = 70
# Ring of Healing: affect 11 party, 20 m. Rapid Healing's 9 (chain friend) heals one target.
GROUP_HEAL_AFFECTS = {sp.AFFECT_AREA_FRIEND, sp.AFFECT_PARTY, sp.AFFECT_POS_FRIEND, sp.AFFECT_POS_PARTY}
AREA_AFFECTS = sp.ENEMY_AREAS | sp.TARGET_AREAS | {sp.AFFECT_CHAIN}
E_REVIVE, E_THREAT, E_INTERRUPT = 25, 35, 43   # [C data] effect labels Revive / Threat / Spell Interrupt
E_TELEPORT_TO, E_RESET_COOLDOWN, E_DAMAGE_BY_POWER, E_ITEM_ENCHANT, E_SHIELD_DAMAGE = 14, 15, 21, 29, 31
DAMAGE_TYPES = {sp.E_DAMAGE, sp.E_AP_DAMAGE, E_DAMAGE_BY_POWER, E_SHIELD_DAMAGE} | sp.WEAPON_EFFECTS
# [C data] spell_aura_sub labels: 3 Energy Field (absorb), 4 / 14 Modifier Attribute (flat / PCT),
# 16 Speedup, 18 Periodic Power Recover, 23 Stealth, 24 (Vanish's aura), 25 Periodic Damage
# Modified When Move, 28 Change Faction, 34 Invincible, 40 Extra Physics Damage (PCT)
A_ABSORB, A_MOD_ATTR, A_MOD_ATTR_PCT, A_SPEEDUP, A_PERIODIC_POWER = 3, 4, 14, 16, 18
A_STEALTH, A_VANISH, A_MOVE_DAMAGE, A_CHARM, A_INVINCIBLE, A_EXTRA_PHYSICAL = 23, 24, 25, 28, 34, 40
PERIODIC_DAMAGE = {sp.A_PERIODIC_DAMAGE, A_MOVE_DAMAGE}
CONTROL_AURAS = {sp.A_STUN, sp.A_SLEEP, A_CHARM}
U_ARMOR, U_DODGE, U_DAMAGE_TAKEN = 0, 20, 83   # unit attribute ids (bot_talents.py)
PARTY_AFFECTS = {sp.AFFECT_PARTY, sp.AFFECT_AREA_FRIEND, sp.AFFECT_POS_PARTY, sp.AFFECT_FRIEND}
THORNS_RADIUS = 4.0                # [I] a periodic self trigger this short only hits who stands close
WEAPON_GUESS = 20.0                # [I] average weapon hit when the bot's weapon is not known
CONTROL_MIN_MS = 4000              # [I] a stun / sleep this long is worth spending on an extra add


def dungeon_level(server, map_id):
    cache = getattr(server, 'dungeon_levels', None)
    if cache is None:
        cache = server.dungeon_levels = {}
    if map_id not in cache:
        data = getattr(server, 'gameplay_data', None) or {}
        templates = {c['id']: c for c in data.get('creatures', ())}
        levels = sorted(int((templates[s['entry']].get('raw') or {}).get('5', 1) or 1)
                        for s in data.get('spawns', ()) if s.get('map') == map_id and s['entry'] in templates)
        cache[map_id] = min(LEVEL_CAP, levels[3 * len(levels) // 4]) if levels else 0
    return cache[map_id]


def place_level(session):
    """The level a bot should have where its master stands."""
    from .protocol import character as ch
    master = session.hero_fields.get(ch.F_LEVEL, session.selected_row['level'])
    inst = getattr(session, 'instance', None)
    if inst is None:
        return master
    # Inside a dungeon the bots are its level (the legend level in legend mode), even under a
    # higher master: a level-70 group one-shots a level-20 dungeon and nobody needs healing.
    level = dungeon_level(session.server, inst.dungeon.map_id)
    if getattr(inst, 'legend', False):
        from .dungeon_mode import legend_levels
        level = legend_levels().get(inst.dungeon.map_id, level)
    return level or master


def wearable(raw, klass, level):
    if int(raw.get('1', 0) or 0) not in (2, 4) or not raw.get('11'):
        return False
    required = int(raw.get('16', 0) or 0) or min(LEVEL_CAP, int(raw.get('15', 0) or 0))
    if required > level or int(raw.get('5', 0) or 0) > MAX_QUALITY:
        return False
    mask = int(raw.get('13', 0) or 0)
    if mask and not mask >> klass & 1:
        return False
    if int(raw.get('1')) == 4 and int(raw.get('2', 0) or 0) not in ARMOUR.get(klass, {0}):
        return False
    return it.INV_TYPE_TO_SLOT.get(int(raw['11'])) is not None


# [I] what each class wants from item stats (hero_stats IT_* types, value per point): tank
# warriors stamina/strength/defence, mages spell power/wisdom, rangers agility/attack power,
# healer monks healing/wisdom/mana regen; everyone a little stamina and armour.
def stat_weights(klass):
    from . import hero_stats as hs
    common = {hs.IT_STA: 0.5, hs.IT_HEALTH: 0.05, hs.IT_ARMOR: 0.02}
    by_class = {
        1: {hs.IT_STA: 1.5, hs.IT_STR: 1.2, hs.IT_DEFENSE: 1.0, hs.IT_BLOCK: 0.8, hs.IT_BLOCK_VALUE: 0.4,
            hs.IT_DODGE: 0.8, hs.IT_PARRY: 0.8, hs.IT_AP: 0.4, hs.IT_HIT: 0.5, hs.IT_ARMOR: 0.08},
        2: {hs.IT_SPELL_POWER: 1.2, hs.IT_WIS: 1.0, hs.IT_SPELL_CRIT: 0.8, hs.IT_SPELL_HIT: 0.8,
            hs.IT_SPELL_HASTE: 0.8, hs.IT_MANA: 0.05, hs.IT_MANA_REGEN: 0.5},
        3: {hs.IT_AGI: 1.2, hs.IT_AP: 0.5, hs.IT_RANGED_AP: 0.6, hs.IT_CRIT: 0.8, hs.IT_HIT: 0.8,
            hs.IT_HASTE: 0.7},
        4: {hs.IT_HEALING: 1.2, hs.IT_WIS: 1.0, hs.IT_SPELL_POWER: 0.8, hs.IT_MANA_REGEN: 1.0,
            hs.IT_SPELL_CRIT: 0.5, hs.IT_SPELL_HASTE: 0.6, hs.IT_MANA: 0.05},
    }
    weights = dict(common)
    weights.update(by_class.get(klass, {}))
    for school in hs.IT_SCHOOL_SPELL_POWER if klass in (2, 4) else ():
        weights.setdefault(school, 0.6)
    return weights


def gear_score(raw, klass):
    """How good an item is for a bot of `klass` [I]: its stats by stat_weights, weapon DPS for
    the physical classes, a little item level to break ties."""
    from . import hero_stats as hs
    weights = stat_weights(klass)
    score = 0.0
    for type_col, value_col in hs.ITEM_STAT_COLUMNS:
        kind, value = int(raw.get(str(type_col), 0) or 0), int(raw.get(str(value_col), 0) or 0)
        if kind and value > 0:
            score += weights.get(kind, 0.0) * value
    score += weights.get(hs.IT_ARMOR, 0.0) * max(0, int(raw.get(hs.COL_ARMOR, 0) or 0))
    if int(raw.get(hs.COL_CLASS, 0) or 0) == 2 and klass in (1, 3):
        speed = int(raw.get(hs.COL_SPEED, 0) or 0)
        if speed:
            dps = (float(raw.get(hs.COL_DMG_MIN, 0) or 0) + float(raw.get(hs.COL_DMG_MAX, 0) or 0)) / 2 * 1000 / speed
            score += 1.5 * dps
    return score + 0.1 * int(raw.get('15', 0) or 0)


def best_gear(catalog, klass, level, seed=''):
    """slot -> (entry, raw): for every slot the wearable item (up to epic, the bot's level) that
    scores best for the class (gear_score); from SET_LEVEL a whole epic set (pick_set, `seed`
    picks among near-equal ones) and at 70 the class's SCANNER_WEAPONS."""
    pool = sorted(((gear_score(r, klass), int(r.get('5', 0) or 0), e, r)
                   for e, rec in catalog.items() if e < REBUILD_IDS and (rec or {}).get('name')
                   and 'test' not in rec['name'].lower()
                   for r in [rec.get('raw') or {}] if wearable(r, klass, level)), reverse=True)
    worn = {}
    two_hand = next(((s, q, e, r) for s, q, e, r in pool if it.is_two_handed(r)), None)
    if klass == 1 or two_hand is None:              # tanks: one-hand + shield [I]
        pool = [x for x in pool if not it.is_two_handed(x[3])]
        if klass == 1:                              # the tank's off hand is a shield (class 4, subclass 5)
            pool = [x for x in pool if it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) != it.OFF_HAND_SLOT
                    or (int(x[3].get('1', 0) or 0) == 4 and int(x[3].get('2', 0) or 0) == SHIELD)]
    else:                                           # others: a two-hander, or main + off hand
        main = next((x for x in pool if not it.is_two_handed(x[3])
                     and it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) == it.MAIN_HAND_SLOT), None)
        off = next((x for x in pool if it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) == it.OFF_HAND_SLOT), None)
        pair = (main[0] if main else 0) + (off[0] if off else 0)
        if two_hand[0] >= pair:
            pool = [x for x in pool if it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) != it.OFF_HAND_SLOT
                    and (it.is_two_handed(x[3]) or it.INV_TYPE_TO_SLOT.get(int(x[3].get('11', 0) or 0)) != it.MAIN_HAND_SLOT)]
        else:
            pool = [x for x in pool if not it.is_two_handed(x[3])]
    for _score, _quality, entry, raw in pool:
        slot = it.equip_slot_for(raw, set(worn))
        if slot is not None and slot not in worn:
            worn[slot] = (entry, raw)
    if level >= SET_LEVEL:
        for entry, raw in pick_set(catalog, klass, level, seed):
            slot = it.equip_slot_for(raw, set())
            if slot is not None:
                worn[slot] = (entry, raw)
    weapons = [(e, catalog[e]['raw']) for e in SCANNER_WEAPONS.get(klass, ())
               if e in catalog and wearable(catalog[e].get('raw') or {}, klass, level)]
    if weapons and len(weapons) == len(SCANNER_WEAPONS[klass]):
        for entry, raw in weapons:
            slot = it.equip_slot_for(raw, set())
            worn[slot] = (entry, raw)
            if it.is_two_handed(raw):
                worn.pop(it.OFF_HAND_SLOT, None)
    return worn


def best_one_hand(catalog, klass, level):
    """(entry, raw) of the best-scoring wearable one-hand main-hand weapon, or None (a bot given an
    off-hand item while its own pick is a two-hander, bot_gear.dress)."""
    pool = [(gear_score(r, klass), e, r) for e, rec in catalog.items() if e < REBUILD_IDS and (rec or {}).get('name')
            for r in [rec.get('raw') or {}] if wearable(r, klass, level) and not it.is_two_handed(r)
            and it.INV_TYPE_TO_SLOT.get(int(r.get('11', 0) or 0)) == it.MAIN_HAND_SLOT]
    return max(pool, key=lambda x: (x[0], x[1]))[1:] if pool else None


def pick_set(catalog, klass, level, seed=''):
    """[(entry, raw)] the pieces of the epic set a bot of `klass` wears at `level`: among the sets
    with at least two wearable pieces, those of the highest required level, then the most pieces;
    of those the best total gear_score, or any within SET_SPREAD of it, chosen by `seed`."""
    sets = {}
    for e, rec in catalog.items():
        raw = (rec or {}).get('raw') or {}
        sid = int(raw.get(SET_COL, 0) or 0)
        name = (rec or {}).get('name') or ''
        if (sid and e < REBUILD_IDS and int(raw.get('5', 0) or 0) == MAX_QUALITY and name
                and 'combatant' not in name.lower() and 'test' not in name.lower().split()
                and wearable(raw, klass, level)):
            sets.setdefault(sid, []).append((e, raw))
    sets = {sid: one_per_slot(pieces, klass) for sid, pieces in sets.items()}
    sets = {sid: pieces for sid, pieces in sets.items() if len(pieces) >= 2}
    if not sets:
        return []
    def required(pieces):
        return max(int(r.get('16', 0) or 0) or min(LEVEL_CAP, int(r.get('15', 0) or 0)) for _, r in pieces)
    top = max((required(p), len(p)) for p in sets.values())
    scored = sorted((sum(gear_score(r, klass) for _, r in p), sid) for sid, p in sets.items()
                    if (required(p), len(p)) == top)
    best = scored[-1][0]
    near = [sid for score, sid in scored if score >= SET_SPREAD * best]
    return sets[near[zlib.crc32(str(seed).encode()) % len(near)]]


def one_per_slot(pieces, klass):
    """A set's pieces with one per equipment slot (some sets list a slot's piece more than once,
    e.g. three God's Favor Robes): the best gear_score of each."""
    best = {}
    for entry, raw in pieces:
        slot = it.equip_slot_for(raw, set())
        if slot is not None and (slot not in best or gear_score(raw, klass) > gear_score(best[slot][1], klass)):
            best[slot] = (entry, raw)
    return sorted(best.values())


def is_heal(e):
    return (e.aura == 0 and e.type == sp.E_HEAL) or (e.aura == 1 and e.type == sp.A_PERIODIC_HEAL)


def ticks_of(spell):
    """Periodic ticks of an aura spell (duration / period, at least 1)."""
    return max(1, spell.aura_ms // spell.period) if spell.period and spell.aura_ms else 1


def expanded(book, spell):
    """[(effect, owner spell, times)]: the spell's own effects, those of spells it always
    triggers (Shield Slap -> Threat, Cyclone -> Elemental Release) and those its EtherealAOE /
    periodic-trigger aura casts every period (Flame Storm, Permafrost, Prayer of Pure Faith,
    Lightning Shield), times = how often they land. One deep."""
    out = []
    for e in spell.effects:
        out.append((e, spell, 1))
        triggered = book.get(e.misc) if book is not None and e.misc else None
        if triggered is None or triggered is spell:
            continue
        if e.aura == 0 and e.type == sp.E_TRIGGER and (e.base or 100) >= 100:
            out += [(x, triggered, 1) for x in triggered.effects]
        elif (e.aura == 0 and e.type == sp.E_ETHEREAL_AOE) or (e.aura and e.type == sp.A_PERIODIC_TRIGGER):
            out += [(x, triggered, ticks_of(spell)) for x in triggered.effects]
    return out


def is_damage(e):
    return (e.aura == 0 and e.type in DAMAGE_TYPES) or (e.aura and e.type in PERIODIC_DAMAGE)


def effect_value(e, owner, weapon=WEAPON_GUESS):
    """Expected amount of one landing of a damage / heal effect (before power bonuses)."""
    if e.aura == 0 and e.type in sp.WEAPON_EFFECTS:
        return weapon * (e.misc or 100) / 100 + e.base
    if e.aura == 0 and e.type == sp.E_AP_DAMAGE:
        return weapon * 2 * e.base / 100                   # [I] AP ~ 2 x weapon damage
    if e.aura == 0 and e.type == E_DAMAGE_BY_POWER:
        return e.base / 2                                  # [I] half the power pool on average
    value = e.base + e.rand / 2
    if e.aura and e.type in PERIODIC_DAMAGE | {sp.A_PERIODIC_HEAL}:
        value *= ticks_of(owner)
    return value


def value(book, spell, weapon=WEAPON_GUESS, heal=None):
    """Expected damage (or with heal=True healing) per target of one cast, periodic parts and
    triggered / ethereal parts included."""
    total = 0.0
    for e, owner, times in expanded(book, spell):
        if e.affect in sp.FRIEND_AFFECTS and not is_heal(e):
            continue
        if (heal is True and is_heal(e)) or (heal is not True and is_damage(e) and e.affect not in sp.FRIEND_AFFECTS):
            total += effect_value(e, owner, weapon) * times
    return total


def strength(spell, book=None, weapon=WEAPON_GUESS):
    """Value per second of cast (+1 s): damage spells by their damage, heals by their healing."""
    heal = any(is_heal(e) for e, _o, _t in expanded(book, spell))
    total = value(book, spell, weapon, heal=heal or None)
    if not book and not heal:          # legacy callers: weapon spells get a flat bonus
        total += 20 if any(e.type in sp.WEAPON_EFFECTS for e in spell.effects) else 0
    return total / (spell.cast / 1000 + 1.0)


def with_triggers(book, spell):
    """The spell's effects plus those of spells it always triggers (one deep; col 9 = chance,
    0 or 100 = always), e.g. Shield Slap -> Threat, Shadow Strike -> Stun."""
    effects = list(spell.effects)
    for e in spell.effects:
        if e.aura == 0 and e.type == sp.E_TRIGGER and (e.base or 100) >= 100 and book.get(e.misc):
            effects += [(x, book.get(e.misc)) for x in book.get(e.misc).effects]
    return [x if isinstance(x, tuple) else (x, spell) for x in effects]


def is_taunt(book, spell):
    """A Threat effect (type 35, 'Threat: <base: time ...>' [C data label]) on an enemy."""
    return spell.needs_enemy and any(e.aura == 0 and e.type == E_THREAT and e.affect not in sp.FRIEND_AFFECTS
                                     for e, _ in with_triggers(book, spell))


def control_ms(book, spell):
    """How long a single-target stun / sleep / charm on an enemy holds (the aura's own
    duration), 0 when the spell is no such crowd control. Area and self effects don't count."""
    if any(e.affect in AREA_AFFECTS for e in spell.effects):
        return 0
    return max((owner.aura_ms for e, owner in with_triggers(book, spell)
                if e.aura and e.type in CONTROL_AURAS and e.affect == sp.AFFECT_ENEMY), default=0)


def is_resurrect(spell):
    return any(e.aura == 0 and e.type == E_REVIVE for e in spell.effects)


def tags(book, spell):
    """What a spell is for, from its effects (and those it triggers or casts periodically):
      single / area   immediate damage on one / several enemies (EtherealAOE fields: area)
      dot             periodic damage on an enemy at least half its immediate damage
      heal / group_heal  heals one friend / the party (party, area-friend, position affects)
      taunt / area_taunt  Threat on one enemy / every enemy around (Counter Stance's trigger)
      control         single-target stun / sleep / charm (control_ms), resurrect
      interrupt       Spell Interrupt effect (Cyclone, Ankle Slash, Dragon Tail Kick, Cutthroat)
      defensive       self aura that absorbs (Energy Field), makes invincible (Deities Infused),
                      lowers damage taken (Guardian Stance, Rampart), adds armour / dodge (Stone
                      Armor, Counter Stance), heals a % (Courage) or hits whoever stands next to
                      the caster (Lightning Shield)
      party_buff      attribute aura on the party (Vitality Shout, Offensive Shout)
      offensive       self aura with spell modifiers or attack attributes (Skyfire, Assassin's
                      Contract, Martialist / Shooter Stance)
      mana            restores resource (Divine Breath, Martialist Stance)
      escape          stealth / speed-up / vanish on self (Escape, Sneak, Smoke Bomb)
      enchant         weapon enchant / poison (Acute Toxicity, Paralyzing Toxicity)
      reset           resets cooldowns (Frozen Mind)
      gap             teleports to the enemy (Charge, Shadow Blink)"""
    key = spell.id
    cache = getattr(book, '_bot_tags', None) if book is not None else None
    if cache is not None and key in cache:
        return cache[key]
    out = set()
    effects = expanded(book, spell)
    on_self = spell.aura_ms > 0 and all(e.affect in sp.FRIEND_AFFECTS for e in spell.effects)
    imm = sum(effect_value(e, o) * t for e, o, t in effects
              if e.aura == 0 and e.type in DAMAGE_TYPES and e.affect not in sp.FRIEND_AFFECTS)
    dot = sum(effect_value(e, o) * t for e, o, t in effects
              if e.aura and e.type in PERIODIC_DAMAGE and e.affect not in sp.FRIEND_AFFECTS)
    hits = [(e, o, t) for e, o, t in effects if is_damage(e) and e.affect not in sp.FRIEND_AFFECTS]
    for e, owner, times in effects:
        friend = e.affect in sp.FRIEND_AFFECTS
        if is_heal(e) and (friend or e.affect == 0):
            group = e.affect in GROUP_HEAL_AFFECTS or (times > 1 and owner is not spell)
            out.add('group_heal' if group else 'heal')
        if e.aura == 0 and e.type == E_THREAT and not friend:
            out.add('area_taunt' if e.affect in AREA_AFFECTS else 'taunt')
        if e.aura == 0 and e.type == E_INTERRUPT and not friend:
            out.add('interrupt')
        if e.aura == 0 and e.type == E_TELEPORT_TO and e.affect == sp.AFFECT_ENEMY:
            out.add('gap')
        if e.aura == 0 and e.type == E_ITEM_ENCHANT:
            out.add('enchant')
        if e.aura == 0 and e.type == E_RESET_COOLDOWN:
            out.add('reset')
        if friend and ((e.aura == 0 and e.type == sp.E_POWER) or (e.aura and e.type in (A_PERIODIC_POWER, sp.A_POWER_PCT))):
            out.add('mana')
        if not (e.aura and friend):
            continue
        if e.type in (A_ABSORB, A_INVINCIBLE, sp.A_PERIODIC_HEAL_PCT) and on_self:
            out.add('defensive')
        elif e.type in (A_EXTRA_PHYSICAL, A_MOD_ATTR_PCT) and e.misc in (0, U_DAMAGE_TAKEN) and e.base < 0 and \
                (on_self or e.type == A_EXTRA_PHYSICAL):
            out.add('defensive')
        elif e.type == A_MOD_ATTR and e.misc in (U_ARMOR, U_DODGE) and e.base > 0 and on_self:
            out.add('defensive')
        elif e.type in (A_MOD_ATTR, A_MOD_ATTR_PCT) and e.affect in PARTY_AFFECTS and e.base > 0:
            out.add('party_buff')
        elif e.type in (sp.A_MOD_FLAT, sp.A_MOD_PCT) and on_self:
            out.add('offensive')
        elif e.type in (A_MOD_ATTR, A_MOD_ATTR_PCT) and on_self and e.base > 0:
            out.add('offensive')
        elif e.type in (A_STEALTH, A_VANISH) or (e.type == A_SPEEDUP and e.base > 0):
            out.add('escape')
        elif e.type == sp.A_PERIODIC_TRIGGER and on_self and any(
                is_damage(x) and x.radius <= THORNS_RADIUS for x, o, _t in effects if o is not spell):
            out.add('defensive')
    if 'offensive' in out and 'defensive' in out and any(
            e.aura and e.type in (sp.A_MOD_FLAT, sp.A_MOD_PCT) for e in spell.effects):
        out.discard('defensive')               # Shooter Stance: a damage stance that also heals
    if out & {'heal', 'group_heal'}:
        out.discard('defensive')               # Prayer of Pure Faith: its damage cut rides on a group heal
    if hits and 'defensive' not in out and 'heal' not in out and 'group_heal' not in out:
        area = any(e.affect in AREA_AFFECTS | {sp.AFFECT_POS_AREA} for e, _o, _t in hits)
        if imm > 0 or area:
            out.add('area' if area else 'single')
        if dot > 0 and dot >= imm / 2 and not area:
            out.add('dot')
    if is_taunt(book, spell):
        out.add('taunt')
    if control_ms(book, spell) >= CONTROL_MIN_MS:
        out.add('control')
    if is_resurrect(spell):
        out.add('resurrect')
    if cache is None and book is not None:
        try:
            cache = book._bot_tags = {}
        except AttributeError:
            cache = None
    if cache is not None:
        cache[key] = out
    return out


KINDS = ('single', 'area', 'dot', 'heal', 'group_heal', 'taunt', 'area_taunt', 'control', 'resurrect',
         'interrupt', 'defensive', 'party_buff', 'offensive', 'mana', 'escape', 'enchant', 'reset', 'gap')


def sort_spells(book, klass, level, talents=None, role=None, weapon=WEAPON_GUESS):
    """kind (KINDS, tags) -> spells: damage and heals strongest first, control longest first,
    the rest cheapest cooldown first. `talents` = the learned talents (bot_talents.spec for the
    class's role and level when None): only their spell lines join the kit."""
    out = {k: [] for k in KINDS}
    if not book:
        return out
    if talents is None:
        from . import bot_talents
        talents = bot_talents.spec(book, klass, level, role)
    for spell_id in book.kit(klass, level, set(talents)):
        spell = book.get(spell_id)
        if spell is None or not spell.effects:
            continue
        for kind in tags(book, spell):
            out[kind].append(spell)
    for kind, spells in out.items():
        if kind == 'control':
            spells.sort(key=lambda s: control_ms(book, s), reverse=True)
        elif kind in ('single', 'area', 'dot', 'heal', 'group_heal'):
            spells.sort(key=lambda s: strength(s, book, weapon), reverse=True)
        else:
            spells.sort(key=lambda s: (s.cooldown, s.cost))
    return out


def area_radius(spell, book=None):
    radius = max((e.radius for e in spell.effects if e.affect in AREA_AFFECTS | GROUP_HEAL_AFFECTS), default=0)
    if not radius and book is not None:
        radius = max((e.radius for e, o, _t in expanded(book, spell)
                      if o is not spell and e.affect in AREA_AFFECTS | GROUP_HEAL_AFFECTS | {sp.AFFECT_POS_AREA}),
                     default=0)
    return radius or 6.0


def best_potion(book, catalog, level, effect_type):
    """The strongest potion spell (healing: sp.E_HEAL, mana: sp.E_POWER) a bot of `level` may
    drink: consumables whose use spell has that immediate effect, required level (col 16) at most
    `level` [I: bots carry an endless supply]."""
    best = None
    for entry, spell_id in getattr(book, 'item_spells', {}).items() if book is not None else ():
        item = catalog.get(entry) or {}
        raw = item.get('raw') or {}
        need = int(raw.get('16', 0) or 0)
        if need > level or str(item.get('name', '')).startswith('Arena '):   # arena-only potions
            continue
        spell = book.get(spell_id)
        effect = next((e for e in spell.effects if not e.aura and e.type == effect_type), None) if spell else None
        if effect is not None and (best is None or effect.base > best[1].base):
            best = (spell, effect)
    return best
