"""What a party bot's spell does when it lands: every effect and aura of the spell (and the
spells it triggers), on enemies or on the party, with the bot's talent and buff modifiers. The
hero's own spells run through spellcast.py; this is the same rule set for a caster that is not the
hero (party members instead of 'friend = the hero'). All [I] policy over [C data] spell rows.

Effects (spell_effect col 7, immediate): damage of every kind (plain, weapon, attack power, shield,
power) on the enemies the effect selects; heals on the friends it selects (self, the friend
target, a chain of hurt friends round the target, the party within the radius); resource
restore; Threat (taunt: the bot's threat becomes TAUNT_OVER x the top, also for area taunts);
Spell Interrupt; Teleport to the target (Charge, Shadow Blink: the bot dashes there); triggered
spells (col 9 chance); EtherealAOE fields (Flame Storm, Permafrost, Prayer of Pure Faith: the
triggered spell every period for the aura's duration); Reset Cooldown; weapon enchants (shown
as a buff).

Auras (col 6 == 1): shown with 0x02b6 / 0x02b8 on every unit they land on (the creature, the
hero or a bot); periodic damage / heal / %-heal / resource ticks; stun, sleep, charm and full
slows stop the creature (cc_until, its cast is interrupted); periodic-trigger auras cast their
spell every period round the caster (Lightning Shield). Buff auras on bots last their duration
and count in Bot.restat (attributes, max HP, damage / healing taken: bot_talents.apply_stats),
Bot.modifiers (spell modifiers: Skyfire), Bot.absorb (Energy Field) and Bot.invincible (Deities
Infused); stealth / vanish drops the bot from every threat table. On the hero, buffs are shown
only (the hero's stats are not changed) [I].
"""
import logging
import math
import random
import time

from . import bot_brain as brain
from . import power
from . import procs
from .combat import armor_cut, hasted, physical
from . import hero_stats as hs
from . import spells as spl
from .protocol import character as ch, spell as wire

log = logging.getLogger(__name__)

TAUNT_OVER = 1.3            # the bots.py taunt rule
CHAIN_FRIENDS = 2           # [I] a chain heal also heals the 2 most hurt friends near its target
CHAIN_ENEMIES = 3           # the hero's chain rule (spellcast.CHAIN_EXTRA)
MAX_DEPTH = 2
CRIT_MULTIPLIER = 1.5
DASH_SPEED = 4.0            # [I] a teleport-to-target spell dashes at 4 x run speed
MELEE_RANGE = 6.0
E_REMOVE_AURA, E_HEAL_PCT = 12, 26      # [C data] effect labels Dispel Spell Aura / heal % of max HP


def modified(bot, spell, value, op):
    return spl.modified(value, spell, bot.modifiers(), op)


def cost_of(bot, spell):
    return max(0, round(modified(bot, spell, spell.cost, spl.OP_COST))) if spell.cost else 0


def cast_ms_of(bot, spell):
    if not spell.cast:
        return 0
    ms = hasted(modified(bot, spell, spell.cast, spl.OP_CAST_TIME), spell, (getattr(bot, 'stats', None) or {}).get('attributes'))
    return max(0, min(10000, round(ms)))


def cooldown_of(bot, spell):
    return max(0, round(modified(bot, spell, spell.cooldown, spl.OP_COOLDOWN))) if spell.cooldown else 0


def duration_of(bot, spell):
    return max(0, round(modified(bot, spell, spell.aura_ms, spl.OP_DURATION))) if spell.aura_ms else 0


def amount(bot, spell, e, rng=random, ticks=1):
    """One landing of a damage / heal effect from this bot: the hero's formulas (spellcast.py)
    on the bot's stats, talent and buff modifiers included."""
    from .spellcast import power_bonus
    a = bot.stats['attributes']
    if e.aura == 0 and e.type in spl.WEAPON_EFFECTS:
        lo, hi = {spl.E_OFF_WEAPON: (hs.OH_MIN, hs.OH_MAX), spl.E_RANGED_WEAPON: (hs.RANGED_MIN, hs.RANGED_MAX)}.get(
            e.type, (hs.MH_MIN, hs.MH_MAX))
        if not a[hi]:
            lo, hi = hs.MH_MIN, hs.MH_MAX
        value = rng.randint(min(a[lo], a[hi]), max(a[lo], a[hi])) * (e.misc or 100) / 100 + e.base
    elif e.aura == 0 and e.type == spl.E_AP_DAMAGE:
        value = a[hs.ATTACK_POWER] * e.base / 100
    elif e.aura == 0 and e.type == brain.E_DAMAGE_BY_POWER:
        value = bot.mana * e.base / 100                    # 'damage: power x 100' [C data label]
    else:
        value = e.base + (rng.randint(0, e.rand) if e.rand > 0 else 0) + power_bonus(spell, e, a, ticks)
    op = spl.OP_PERIODIC if e.aura else spl.OP_VALUE
    return modified(bot, spell, value, op)


def crit(bot, spell, e, rng=random):
    a = bot.stats['attributes']
    physical = e.school in (0, 7) or e.type in spl.WEAPON_EFFECTS
    chance = a[hs.CRIT_CHANCE if physical else hs.SPELL_CRIT_CHANCE]
    chance += sum(m.value for m in bot.modifiers() if m.op == spl.OP_CRIT and m.applies(spell)) / 100
    return rng.random() < chance


# -- who an effect lands on ------------------------------------------------------------------
def friends(bot, e, spell, target, point, radius):
    """Party units (guid, hp, max hp, pos, bot or None) a friendly effect lands on."""
    party = bot.party()
    me = next((p for p in party if p[0] == bot.guid), None)
    chosen = next((p for p in party if p[0] == target), None) or me
    if e.affect == spl.AFFECT_SELF:
        return [me] if me else []
    if e.affect in (spl.AFFECT_FRIEND, 19, 20, 21) or e.affect == 0:
        return [chosen] if chosen else []
    if e.affect == spl.AFFECT_CHAIN_FRIEND:
        if chosen is None:
            return []
        near = sorted((p for p in party if p is not chosen and math.dist(p[3], chosen[3]) <= (radius or 5.0)
                       and p[1] < p[2]), key=lambda p: p[1] / p[2])
        return [chosen] + near[:CHAIN_FRIENDS]
    centre = point if e.affect in (spl.AFFECT_POS_FRIEND, spl.AFFECT_POS_PARTY) and point else bot.pos
    return [p for p in party if math.dist(p[3], centre) <= (radius or 20.0)]


def enemies(bot, game, e, target, point, radius):
    mobs = {g: m for g, m in game.creatures.items() if m['hp'] > 0 and not m.get('passive')}
    if e.affect in spl.ENEMY_AREAS or (e.affect in spl.TARGET_AREAS | {spl.AFFECT_POS_AREA} and not point):
        centre = bot.pos
    elif e.affect in spl.TARGET_AREAS | {spl.AFFECT_POS_AREA}:
        centre = point
    elif e.affect == spl.AFFECT_CHAIN and target in mobs:
        tpos = mobs[target]['pos']
        near = sorted((g for g in mobs if g != target and math.dist(mobs[g]['pos'], tpos) <= (radius or 5.0)),
                      key=lambda g: math.dist(mobs[g]['pos'], tpos))
        return [target] + near[:CHAIN_ENEMIES]
    elif e.affect == spl.AFFECT_NEARBY:
        near = sorted(mobs, key=lambda g: math.dist(mobs[g]['pos'], bot.pos))
        return [g for g in near[:1] if math.dist(mobs[g]['pos'], bot.pos) <= (radius or MELEE_RANGE)]
    else:
        return [target] if target in mobs else []
    radius = radius or MELEE_RANGE
    return [g for g, m in mobs.items() if math.dist(m['pos'], centre) <= radius
            and (m.get('ai') == 'chase' or g == target)]


# -- landing -------------------------------------------------------------------------------
def land(bot, game, spell, target, point, depth=0, rng=random):
    """Run every effect and aura of `spell` cast by `bot` at `target` / `point`."""
    if game is None or game.closed or not bot.alive:
        return
    point = point or bot.pos
    crits, melee, ranged = False, False, False
    for e in spell.effects:
        if e.aura:
            continue
        radius = modified(bot, spell, e.radius, spl.OP_RADIUS)
        friendly = e.affect in spl.FRIEND_AFFECTS
        if e.type in brain.DAMAGE_TYPES and not friendly:
            for unit in enemies(bot, game, e, target, point, radius):
                hit = crit(bot, spell, e, rng)
                crits = crits or hit
                melee = melee or e.type in spl.WEAPON_EFFECTS
                ranged = ranged or e.type == spl.E_RANGED_WEAPON
                value = amount(bot, spell, e, rng) * (CRIT_MULTIPLIER if hit else 1)
                if physical(e):
                    value = armor_cut(game.creatures.get(unit), value, bot.level)
                game.hit(spell.id, unit, max(1, round(value)), wire.DAMAGE_CRIT if hit else wire.DAMAGE_HIT,
                         attacker=bot.guid)
                if e.type in spl.WEAPON_EFFECTS:
                    bot.set_mana(bot.mana + power.on_swing(bot.klass), send=False)    # warriors: morale
                if e.type in spl.WEAPON_EFFECTS:
                    enchant_proc(bot, game, unit, rng)
        elif e.type == spl.E_HEAL:
            for p in friends(bot, e, spell, target, point, radius):
                hit = crit(bot, spell, e, rng)
                crits = crits or hit
                bot.heal_unit(game, spell, p[0], max(1, round(amount(bot, spell, e, rng) * (CRIT_MULTIPLIER if hit else 1))))
        elif e.type == spl.E_POWER and friendly:
            for p in friends(bot, e, spell, target, point, radius):
                restore(bot, p, e.base)
        elif e.type == brain.E_THREAT and not friendly:
            for unit in enemies(bot, game, e, target, point, radius):
                taunt(bot, game, unit, e.base)
        elif e.type == brain.E_INTERRUPT and not friendly:
            for unit in enemies(bot, game, e, target, point, radius):
                mob = game.creatures.get(unit)
                if mob is not None and mob.get('cast'):
                    game.creature_spells.interrupt(unit, mob, by=bot.guid)
        elif e.type == brain.E_TELEPORT_TO and target in game.creatures:
            dash(bot, game.creatures[target]['pos'])
        elif e.type == spl.E_TRIGGER and depth < MAX_DEPTH:
            triggered = game.book.get(e.misc) if game.book else None
            if triggered is not None and rng.random() * 100 < (e.base or 100):
                land(bot, game, triggered, target, point, depth + 1, rng)
        elif e.type == spl.E_ETHEREAL_AOE and depth < MAX_DEPTH:
            centre = bot.pos if e.affect in spl.FRIEND_AFFECTS else point
            repeat(bot, game, spell, e.misc, target, centre, depth)
        elif e.type == E_REMOVE_AURA and friendly:
            if bot.remove_buff(e.misc) and game.book and game.book.get(e.misc):
                gone = game.book.get(e.misc)
                bot.master.send(0x02b8, wire.build_aura_remove(bot.guid, gone.id, gone.visual,
                                                               ch.wire_guid(bot.master.selected_guid)))
        elif e.type == E_HEAL_PCT and friendly:
            for p in friends(bot, e, spell, target, point, radius):
                bot.heal_unit(game, spell, p[0], max(1, round(p[2] * e.base / 10000)))
        elif e.type == brain.E_RESET_COOLDOWN:
            now = time.monotonic()
            masked = spell.mask or spell.mask2
            for sid in list(bot.cooldowns):
                other = game.book.get(sid) if masked and game.book else None
                if masked and (other is None or not ((spell.mask & other.mask) or (spell.mask2 & other.mask2))):
                    continue                     # Bloodthirsty: only Shadow Blink
                if sid != spell.id:
                    bot.cooldowns[sid] = now
            log.info('%s bot %s resets its cooldowns (%s)', bot.master.peer, bot.name, spell.name)
        elif e.type == brain.E_ITEM_ENCHANT:
            # the poison sits on the weapon for the spell's duration: a buff the brain keeps up
            bot.enchant = (e.misc, e.base or 0)
            duration = duration_of(bot, spell)
            bot.add_buff(spell, [], time.monotonic() + duration / 1000)
            bot.master.send(0x02b6, wire.build_aura_add(bot.guid, bot.guid, spell.id, spell.visual, duration, duration, False))
    auras = [e for e in spell.effects if e.aura]
    if auras:
        apply_auras(bot, game, spell, auras, target, point, depth, rng)
    if depth == 0:                               # the bot's own cast: its procs (procs.py)
        proc(bot, game, 'cast', spell, target, crits, rng=rng)
        if melee:
            proc(bot, game, 'melee', spell, target, crits, ('ranged',) if ranged else ('melee',), rng=rng)


def bot_procs(bot):
    """Its worn set bonuses' and passive talents' procs, plus those of its running buffs."""
    now = time.monotonic()
    running = [s for until, _auras, s in bot.buffs.values()
               if until > now and any(e.aura and e.type == spl.A_TRIGGER for e in s.effects)]
    return list(bot.passive_procs) + procs.of(running, periodic=False)


def proc(bot, game, event, spell=None, target=0, crit=False, detail=(), rng=random):
    """Something happened to / by the bot: land what its procs set off (as the hero's,
    spellcast.SpellCaster.proc)."""
    if game is None or game.closed or not bot.alive or game.book is None:
        return
    found = bot_procs(bot)
    if not found:
        return
    if 'proc_ready' not in bot.__dict__:
        bot.proc_ready = {}
    for p, triggered in procs.roll(found, game.book, bot.proc_ready, rng, event, spell, crit, detail):
        mob = game.creatures.get(target)
        land(bot, game, triggered, target if mob is not None else 0, mob['pos'] if mob is not None else bot.pos, 1, rng)


def hurt(bot, attacker, kind):
    tags = [kind]
    if time.monotonic() < getattr(bot, 'cc_until', 0):
        tags.append('cc')
    if bot.hp < bot.max_hp * procs.LOW_HP:
        tags.append('low')
    proc(bot, bot.game(), 'hurt', target=attacker, detail=tuple(tags))


def repeat(bot, game, spell, triggered_id, target, centre, depth):
    """EtherealAOE / periodic trigger: the triggered spell every period for the duration."""
    triggered = game.book.get(triggered_id) if game.book else None
    duration = duration_of(bot, spell)
    if triggered is None or duration <= 0:
        return
    period = spell.period or 1000
    for k in range(1, max(1, duration // period) + 1):
        bot.later(k * period / 1000, lambda g, t=triggered: land(bot, g, t, target if target in g.creatures else 0,
                                                                 bot.pos if centre is None else centre, depth + 1))


def apply_auras(bot, game, spell, auras, target, point, depth, rng):
    duration = duration_of(bot, spell)
    if duration <= 0:
        return
    hero = ch.wire_guid(bot.master.selected_guid)
    on_friends = all(e.affect in spl.FRIEND_AFFECTS for e in auras)
    radius = modified(bot, spell, max(e.radius for e in auras), spl.OP_RADIUS)
    if on_friends:
        units = [p[0] for p in friends(bot, auras[0], spell, target, point, radius)]
    else:
        units = enemies(bot, game, auras[0], target, point, radius)
    if not units:
        return
    debuff = not on_friends
    now = time.monotonic()
    until = now + duration / 1000
    mine = {b.guid: b for b in bot.mates()}
    for unit in units:
        count = 1
        if unit in mine and spell.stacks > 1:
            if 'stacks' not in mine[unit].__dict__:
                mine[unit].stacks = {}
            count = procs.stack(mine[unit].stacks, spell, now, until)
        bot.master.send(0x02b6, wire.build_aura_add(unit, bot.guid, spell.id, spell.visual, duration, duration, debuff, count))
        bot.later(duration / 1000, lambda g, u=unit: expire(bot, g, u, spell))
        if unit in game.creatures:
            game.creatures[unit].setdefault('bot_auras', {})[(spell.id, bot.guid)] = until
        elif unit == hero:
            bot.hero_auras()[spell.id] = until
            from . import hero_buffs
            hero_buffs.add(bot.master, spell, auras, duration)    # a bot's buff on the hero: real stats
        elif unit in mine:
            mine[unit].add_buff(spell, auras * count, until)
    period = spell.period or duration
    ticks = max(1, duration // period)
    for e in auras:
        if e.type in brain.PERIODIC_DAMAGE and not on_friends:
            for unit in units:
                for k in range(1, ticks + 1):
                    bot.later(k * period / 1000, lambda g, u=unit, e=e: tick_damage(bot, g, spell, e, u, ticks))
        elif e.type == spl.A_PERIODIC_HEAL:
            value = max(1, round(amount(bot, spell, e, rng, ticks)))
            for unit in units:
                for k in range(1, ticks + 1):
                    bot.later(k * period / 1000, lambda g, u=unit: bot.heal_unit(g, spell, u, value))
        elif e.type == spl.A_PERIODIC_HEAL_PCT:
            for unit in units:
                for k in range(1, ticks + 1):
                    bot.later(k * period / 1000, lambda g, u=unit, e=e: heal_pct(bot, g, spell, u, e.base / 10000))
        elif e.type in (brain.A_PERIODIC_POWER, spl.A_POWER_PCT) and on_friends:
            for unit in units:
                for k in range(1, ticks + 1):
                    bot.later(k * period / 1000, lambda g, u=unit, e=e: restore_unit(bot, u, e))
        elif e.type == spl.A_PERIODIC_TRIGGER and depth < MAX_DEPTH:
            repeat(bot, game, spell, e.misc, target, None, depth)
        elif not on_friends and (e.type in brain.CONTROL_AURAS or (e.type == spl.A_SLOW and e.base >= 100)):
            for unit in units:
                mob = game.creatures.get(unit)
                if mob is not None:
                    mob['cc_until'] = max(mob.get('cc_until', 0), until)
                    mob['cc_by'] = bot.guid
                    game.creature_spells.interrupt(unit, mob, by=bot.guid)
        elif on_friends and e.type in (brain.A_STEALTH, brain.A_VANISH) and bot.guid in units:
            game.combat.forget(bot.guid)                 # out of sight: the creatures lose it
            log.info('%s bot %s vanishes (%s)', bot.master.peer, bot.name, spell.name)


def expire(bot, game, unit, spell):
    hero = ch.wire_guid(bot.master.selected_guid)
    mate = next((b for b in bot.mates() if b.guid == unit), None)
    if mate is not None and mate.buffs.get(spell.id, (0,))[0] > time.monotonic() + 0.05:
        return                                   # cast again / stacked since: still running
    if unit == hero or unit in game.creatures or any(b.guid == unit for b in bot.mates()):
        bot.master.send(0x02b8, wire.build_aura_remove(unit, spell.id, spell.visual, hero))
    for b in bot.mates():
        if b.guid == unit:
            b.drop_buff(spell.id)


def tick_damage(bot, game, spell, e, unit, ticks):
    if unit in game.creatures:
        game.hit(spell.id, unit, max(1, round(amount(bot, spell, e, ticks=ticks))), attacker=bot.guid)


def heal_pct(bot, game, spell, unit, share):
    for p in bot.party():
        if p[0] == unit:
            bot.heal_unit(game, spell, unit, max(1, round(p[2] * share)))


def restore(bot, p, value):
    other = p[4]
    if other is not None:
        other.set_mana(other.mana + value)
    else:
        s = bot.master
        cur, top = s.hero_fields.get(ch.F_RESOURCE, 0), s.hero_fields.get(ch.F_MAX_RESOURCE, 0)
        if cur < top:
            s.gm.set_fields({ch.F_RESOURCE: min(top, cur + value)})


def restore_unit(bot, unit, e):
    for p in bot.party():
        if p[0] == unit:
            top = p[4].max_mana if p[4] is not None else bot.master.hero_fields.get(ch.F_MAX_RESOURCE, 0)
            restore(bot, p, round(top * e.base / 10000) if e.type == spl.A_POWER_PCT else e.base)


def taunt(bot, game, unit, base):
    mob = game.creatures.get(unit)
    if mob is None:
        return
    threat = mob.setdefault('threat', {})
    threat[bot.guid] = max(threat.values(), default=0) * TAUNT_OVER + max(1, base // 100)
    if mob.get('ai') != 'chase':
        game.combat.aggro(unit, pack=False)
    log.info('%s bot %s taunts %s', bot.master.peer, bot.name, mob['name'])


def dash(bot, goal):
    """Charge / Shadow Blink: run to just short of the target at DASH_SPEED x run speed."""
    d = math.dist(bot.pos, goal)
    if d <= 2.0:
        return
    end = tuple(a + (b - a) * (d - 1.5) / d for a, b in zip(bot.pos, goal))
    path = bot.route(end) or [bot.pos, end]
    bot.move_along(path if len(path) >= 2 else [bot.pos, end], bot.master.cfg.run_speed * DASH_SPEED)


def enchant_proc(bot, game, unit, rng):
    """A weapon enchant (poison) on the bot: its chance per weapon hit to cast its spell."""
    found = getattr(bot, 'enchant', None)
    if not found or not game.book:
        return
    spell_id, chance = found
    spell = game.book.get(spell_id)
    if spell is not None and rng.random() * 100 < chance and unit in game.creatures:
        land(bot, game, spell, unit, game.creatures[unit]['pos'], MAX_DEPTH, rng)


# -- auras the brain checks --------------------------------------------------------------------
def on_target(mob, spell_id, caster):
    return mob.get('bot_auras', {}).get((spell_id, caster), 0) > time.monotonic()


def active_on(bot, unit, spell_id):
    """Is `spell_id` running on a party unit (the hero or a bot)?"""
    now = time.monotonic()
    if unit == ch.wire_guid(bot.master.selected_guid):
        return bot.hero_auras().get(spell_id, 0) > now
    other = next((b for b in bot.mates() if b.guid == unit), None)
    return other is not None and other.buffs.get(spell_id, (0,))[0] > now
