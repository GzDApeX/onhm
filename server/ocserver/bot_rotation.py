"""A party bot's priority brain over its whole kit (bot_brain.tags sorts the kit; bot_spells.py
lands the spells). One decision per combat step, first match wins [I]:

  1. resurrect the master (monk; bots.Bot.try_resurrect)
  2. save itself: hit and under SAVE_HP (tank TANK_SAVE_HP): its biggest defensive cooldown not
     already running (Guardian Stance, Courage, Counter Stance, Stone Armor, Energy Field,
     Deities Infused...), a non-tank with none left escapes (Smoke Bomb / Sneak drop its threat)
  3. healer: group heals when several are low (Prayer of Pure Faith when 3+ are under LOW or 2+
     under CRITICAL, else Ring of Healing on 2+ under MEDIUM), the fastest big-enough heal on
     anyone under LOW, a heal-over-time kept up on whoever is tanking, the best heal per mana
     on the weakest under MEDIUM; mana: Divine Breath on itself or a caster that runs dry
  4. tank: area taunt (Counter Stance) on 2+ loose enemies, a single taunt (Shield Slap) on one,
     cheap defensives kept up while it is hit (Rampart)
  5. upkeep in a fight: defensive buffs that last a minute or more (Energy Field), short-range
     thorns when something stands next to it (Lightning Shield), resource spells when low
     (Martialist Stance, Divine Breath), party buffs not on the party (Vitality / Offensive
     Shout), offensive cooldowns when the fight is worth it (a boss or elite, 3+ enemies, or a
     target with a lot of HP: Skyfire, Assassin's Contract, Shooter Stance)
  6. crowd control on an extra add (bots.Bot.try_control), cooldown reset when 2+ big
     cooldowns are down (Frozen Mind)
  7. attack: dash to a far target (Charge, Shadow Blink), DoTs kept up on the target (Lacerate,
     Blaze Prison, Avulsion Shot) unless it dies before they tick out, area spells on a pack
     (AREA_COUNT, tank 2), else the strongest single spell; a nearly dead target gets the cheapest
     spell that kills it (no cooldowns or DoTs wasted), and a mana user under CONSERVE casts the
     most damage per mana
  8. out of a fight: weapon enchants (poisons) and long buffs kept up, healer tops up.
Interrupts and dodging run before all of this (creature_spells.bot_react).
"""
import math
import time

from . import bot_brain as brain
from . import bot_spells as bs
from . import spells as spl
from .protocol import character as ch

CRITICAL, LOW, MEDIUM, ALMOST_FULL = 0.25, 0.45, 0.65, 0.85   # mod-playerbots numbers (bots.py)
SAVE_HP, TANK_SAVE_HP = 0.35, 0.5       # [I] a hit bot under this uses its defensive cooldowns
BIG_COOLDOWN = 30000                    # [I] ms: a defensive this slow is saved for emergencies
LONG_BUFF = 60000                       # [I] ms: a buff this long is kept up all the time
LOW_RESOURCE = 0.35                     # [I] resource spells under 35 %
CONSERVE = 0.3                          # [I] a caster under 30 % mana casts for efficiency
OFFENSIVE_HP = 2.0                      # [I] a target with 2 x the bot's max HP is worth a cooldown
FINISH = 1.2                            # [I] a target under 1.2 x a cheap hit is nearly dead
AREA_COUNT, TANK_AREA_COUNT = 3, 2
RANGED = 16.0
MELEE = 2.2


def ready(bot, spell, now):
    return bot.affordable(spell, now)


def fighting(game):
    return {g: m for g, m in game.creatures.items() if m.get('ai') == 'chase' and m['hp'] > 0}


def hitting(bot, game):
    return [m for m in fighting(game).values() if m.get('victim') == bot.guid]


def cast_on_self(bot, spell, why):
    bot.cast_spell(spell, bot.guid, bot.pos, lambda g: bs.land(bot, g, spell, bot.guid, bot.pos))
    bot.note(spell, why)
    return True


def step(bot, game, now):
    """One combat decision (module docstring). True when the bot did something."""
    book = bot.book
    fight = fighting(game)
    if bot.klass == 4 and bot.try_resurrect(game, now):
        return True
    if fight and save_self(bot, game, now):
        return True
    if bot.role == 'healer' and heal(bot, game, now):
        return True
    if fight:
        if bot.role == 'tank' and (area_taunt(bot, game, now) or bot.try_taunt(game, now)):
            return True
        if bot.role == 'tank' and tank_upkeep(bot, game, now):
            return True
        if upkeep(bot, game, now, fight):
            return True
        if bot.try_control(game, now):
            return True
        if reset(bot, now):
            return True
    if attack(bot, game, now):
        return True
    if bot.role == 'healer' and heal(bot, game, now, idle=True):
        return True
    if not fight and calm_upkeep(bot, now):
        return True
    return False


# -- 2. saving itself ------------------------------------------------------------------------
def save_self(bot, game, now):
    line = TANK_SAVE_HP if bot.role == 'tank' else SAVE_HP
    if bot.hp >= line * bot.max_hp or not hitting(bot, game):
        return False
    options = [s for s in bot.book.get('defensive', ()) if ready(bot, s, now) and not bot.has_buff(s.id)]
    if options:
        spell = max(options, key=lambda s: (s.cooldown, -s.cost))     # the biggest one first
        return cast_on_self(bot, spell, f'saves itself at {100 * bot.hp // bot.max_hp} % HP')
    if bot.role != 'tank':
        spell = next((s for s in bot.book.get('escape', ()) if ready(bot, s, now) and not bot.has_buff(s.id)), None)
        if spell is not None:
            cast_on_self(bot, spell, 'escapes')
            tank = next((b for b in bot.mates() if b.role == 'tank' and b.alive and b is not bot), None)
            if tank is not None:
                bot.walk(tank.pos, 2.0)
            return True
    return False


# -- 3. healing ------------------------------------------------------------------------------
def heal_score(bot, spell, deficit, urgent):
    """Healing that lands soon per second spent; a heal-over-time counts one tick when urgent."""
    value = brain.value(None, spell, heal=True) if not spell.effects else 0.0
    for e in spell.effects:
        if brain.is_heal(e):
            v = bs.amount(bot, spell, e, rng=_MEAN)
            if e.aura and urgent:
                v /= brain.ticks_of(spell)
            elif e.aura:
                v *= brain.ticks_of(spell)
            value += v
    cast = bs.cast_ms_of(bot, spell) / 1000
    if urgent and cast >= 3.0:
        cast *= 3                                  # 4 s Divine Light is too slow for a dying tank
    return min(value, deficit) / (cast + 0.5)


class _Mean:
    """An rng that rolls the average (for estimates)."""
    @staticmethod
    def randint(a, b):
        return (a + b) // 2

    @staticmethod
    def random():
        return 0.5


_MEAN = _Mean()


def heal(bot, game, now, idle=False):
    book = bot.book
    heals = list(book.get('heal', [])) + list(book.get('group_heal', []))
    if not heals:
        return False
    party = bot.party()
    if not party:
        return False
    pct = {p[0]: p[1] / p[2] for p in party}
    low_mana = bot.uses_mana() and bot.mana < CONSERVE * bot.max_mana
    if not idle:
        if restore_mana(bot, now, healer=True):
            return True
        # group heals: the big one when many are low, the cheap one when a few are hurt
        group = [s for s in book.get('group_heal', ()) if ready(bot, s, now)]
        below = lambda line: [p for p in party if pct[p[0]] < line]
        if group:
            big = len(below(LOW)) >= 3 or len(below(CRITICAL)) >= 2
            if big or len(below(MEDIUM)) >= 2:
                pick = max(group, key=lambda s: s.cooldown) if big else min(group, key=lambda s: s.cooldown)
                radius = brain.area_radius(pick, game.book)
                near = [p for p in party if math.dist(p[3], bot.pos) <= radius]
                if sum(1 for p in near if pct[p[0]] < MEDIUM) >= 2:
                    bot.cast_spell(pick, bot.guid, bot.pos, lambda g: bs.land(bot, g, pick, bot.guid, bot.pos))
                    bot.note(pick, f'{len(below(MEDIUM))} of the party are low')
                    return True
                hurt = [p for p in party if pct[p[0]] < MEDIUM]
                bot.walk(min(hurt, key=lambda p: pct[p[0]])[3], radius * 0.5)
                return True
    line = ALMOST_FULL if idle else MEDIUM
    hurt = [p for p in party if pct[p[0]] < line]
    singles = [s for s in book.get('heal', ()) if ready(bot, s, now)]
    if not singles:
        return False
    tanking = {m.get('victim') for m in fighting(game).values()}
    if not hurt:
        # keep a heal-over-time on whoever is being hit
        hots = [s for s in singles if any(e.aura and brain.is_heal(e) for e in s.effects)]
        for p in party:
            if p[0] in tanking and pct[p[0]] < ALMOST_FULL and not low_mana:
                hot = next((s for s in hots if not bs.active_on(bot, p[0], s.id)), None)
                if hot is not None:
                    return heal_cast(bot, hot, p, 'keeps a heal-over-time on the tank')
        return False
    weakest = min(hurt, key=lambda p: pct[p[0]])
    urgent = pct[weakest[0]] < LOW               # under 45 %: healing that lands now
    deficit = weakest[2] - weakest[1]
    options = [s for s in singles if not (any(e.aura and brain.is_heal(e) for e in s.effects)
                                         and bs.active_on(bot, weakest[0], s.id))]
    if not options:
        return False
    if low_mana and not urgent:
        pick = max(options, key=lambda s: heal_score(bot, s, deficit, False) / max(1, bs.cost_of(bot, s)))
    else:
        pick = max(options, key=lambda s: heal_score(bot, s, deficit, urgent))
    why = 'emergency heal' if pct[weakest[0]] < CRITICAL else 'tops up' if idle else 'heals'
    return heal_cast(bot, pick, weakest, f'{why} ({100 * weakest[1] // weakest[2]} %)')


def heal_cast(bot, spell, p, why):
    if math.dist(bot.pos, p[3]) > bot.reach(spell):
        bot.walk(p[3], bot.reach(spell) * 0.8)
        return True
    target = p[0]
    bot.cast_spell(spell, target, p[3], lambda g: bs.land(bot, g, spell, target, p[3]))
    bot.note(spell, f"{why} on {p[4].name if p[4] is not None else 'its master'}")
    return True


def restore_mana(bot, now, healer=False):
    """Resource spells: on itself when low; a healer also on a caster that runs dry."""
    spells = [s for s in bot.book.get('mana', ()) if ready(bot, s, now) and not s.needs_enemy]
    if not spells:
        return False
    spell = spells[0]
    friend_target = spell.target in spl.FRIENDLY_TARGETS
    if bot.mana < LOW_RESOURCE * bot.max_mana and not bot.has_buff(spell.id):
        return cast_on_self(bot, spell, f'restores its resource ({100 * int(bot.mana) // max(1, bot.max_mana)} %)')
    if healer and friend_target:
        dry = [b for b in bot.mates() if b is not bot and b.alive and b.uses_mana()
               and b.mana < 0.2 * b.max_mana and not b.has_buff(spell.id)]
        if dry:
            b = min(dry, key=lambda b: b.mana / b.max_mana)
            p = next(p for p in bot.party() if p[0] == b.guid)
            return heal_cast(bot, spell, p, f'restores {b.name}\'s mana')
    return False


# -- 4. tanking --------------------------------------------------------------------------------
def area_taunt(bot, game, now):
    spells = [s for s in bot.book.get('area_taunt', ()) if ready(bot, s, now)]
    if not spells:
        return False
    spell = spells[0]
    radius = brain.area_radius(spell, game.book)
    loose = [m for m in fighting(game).values() if m.get('victim') not in (None, bot.guid)
             and math.dist(m['pos'], bot.pos) <= radius]
    if len(loose) < 2:
        return False
    return cast_on_self(bot, spell, f'taunts {len(loose)} enemies around it')


def tank_upkeep(bot, game, now):
    if not hitting(bot, game):
        return False
    for spell in bot.book.get('defensive', ()):
        if spell.cooldown < BIG_COOLDOWN and ready(bot, spell, now) and not bot.has_buff(spell.id):
            return cast_on_self(bot, spell, 'keeps its guard up')
    return False


# -- 5. upkeep -------------------------------------------------------------------------------
def worth_it(bot, game, fight):
    target = game.creatures.get(bot.target) or {}
    return (len(fight) >= AREA_COUNT or target.get('rank', 0) >= 1
            or target.get('hp', 0) >= OFFENSIVE_HP * bot.max_hp)


def upkeep(bot, game, now, fight):
    book = bot.book
    near = [m for m in fight.values() if math.dist(m['pos'], bot.pos) <= brain.THORNS_RADIUS]
    for spell in book.get('defensive', ()):
        if not ready(bot, spell, now) or bot.has_buff(spell.id):
            continue
        if bs.duration_of(bot, spell) >= LONG_BUFF:
            return cast_on_self(bot, spell, 'keeps its shield up')
        thorns = any(e.aura and e.type == spl.A_PERIODIC_TRIGGER for e in spell.effects)
        if thorns and near and spell.cooldown < BIG_COOLDOWN * 2:
            return cast_on_self(bot, spell, 'shocks what stands next to it')
    if restore_mana(bot, now):
        return True
    for spell in book.get('party_buff', ()):
        if ready(bot, spell, now) and not party_has(bot, spell):
            return cast_on_self(bot, spell, 'buffs the party')
    if worth_it(bot, game, fight):
        for spell in book.get('offensive', ()):
            if ready(bot, spell, now) and not bot.has_buff(spell.id) and spell not in book.get('defensive', ()):
                return cast_on_self(bot, spell, 'uses an offensive cooldown')
    return False


def party_has(bot, spell):
    """Is a party buff running on every member it would reach?"""
    radius = brain.area_radius(spell)
    near = [p for p in bot.party() if math.dist(p[3], bot.pos) <= radius]
    return all(bs.active_on(bot, p[0], spell.id) for p in near)


def reset(bot, now):
    spells = [s for s in bot.book.get('reset', ()) if ready(bot, s, now)]
    if not spells:
        return False
    down = [sid for sid, t in bot.cooldowns.items() if t - now >= 5 and sid != spells[0].id]
    if len(down) < 2:
        return False
    return cast_on_self(bot, spells[0], f'resets {len(down)} cooldowns')


def calm_upkeep(bot, now):
    """Out of a fight: weapon enchants and long buffs."""
    for kind in ('enchant', 'defensive', 'party_buff'):
        for spell in bot.book.get(kind, ()):
            long_buff = kind == 'enchant' or bs.duration_of(bot, spell) >= LONG_BUFF * 2
            if long_buff and ready(bot, spell, now) and not bot.has_buff(spell.id):
                if kind == 'enchant' and any(bot.has_buff(s.id) for s in bot.book.get('enchant', ())):
                    continue                     # one poison on the weapon at a time
                return cast_on_self(bot, spell, 'prepares')
    return False


# -- 7. attacking ----------------------------------------------------------------------------
def expected(bot, spell, mob=None):
    """Mean damage of one cast per target (immediate + periodic + triggered parts)."""
    total = 0.0
    for e, owner, times in brain.expanded(bot.master.gameplay.book if bot.master.gameplay else None, spell):
        if brain.is_damage(e) and e.affect not in spl.FRIEND_AFFECTS:
            ticks = brain.ticks_of(owner) if e.aura else 1
            total += bs.amount(bot, owner, e, rng=_MEAN, ticks=ticks) * (ticks if e.aura else 1) * times
    return total


def attack(bot, game, now):
    target = bot.enemy(game)
    if not target:
        return False
    bot.target = target
    mob = game.creatures[target]
    fight = fighting(game)
    book = bot.book
    singles = [s for s in book.get('single', ()) if ready(bot, s, now)]
    dist = math.dist(bot.pos, mob['pos'])
    # dash to a target out of melee reach
    melee = book.get('single') and all(bot.reach(s) <= MELEE * 1.5 for s in book['single'][:2])
    for spell in book.get('gap', ()):
        if melee and dist > MELEE * 2 and dist <= (spell.range or RANGED) and ready(bot, spell, now):
            bot.cast_spell(spell, target, mob['pos'], lambda g: bs.land(bot, g, spell, target, mob['pos']))
            bot.note(spell, 'dashes in')
            return True
    cheap = min((expected(bot, s, mob) for s in singles if not s.cooldown), default=0)
    finishing = cheap and mob['hp'] <= cheap * FINISH
    if not finishing:
        for spell in book.get('dot', ()):
            if (ready(bot, spell, now) and not bs.on_target(mob, spell.id, bot.guid)
                    and mob['hp'] > expected(bot, spell) * 0.6):
                return strike(bot, game, spell, target, mob, 'keeps its DoT up')
    if area(bot, game, now, target, mob, fight):       # a pack: area spells even on a dying target
        return True
    conserve = bot.uses_mana() and bot.mana < CONSERVE * bot.max_mana
    options = [s for s in singles if not (s in book.get('dot', ()) and bs.on_target(mob, s.id, bot.guid))]
    if not options:
        options = [s for s in book.get('dot', ()) if ready(bot, s, now)]
    if not options:
        return True                              # everything on cooldown: wait
    if finishing:
        killers = [s for s in options if expected(bot, s) >= mob['hp']] or options
        spell = min(killers, key=lambda s: (s.cooldown > 0, bs.cost_of(bot, s), -expected(bot, s)))
        why = 'finishes it off'
    elif conserve:
        spell = max(options, key=lambda s: expected(bot, s) / max(1, bs.cost_of(bot, s)))
        why = 'saves mana'
    else:
        spell = options[0]
        why = None
    return strike(bot, game, spell, target, mob, why)


def strike(bot, game, spell, target, mob, why=None):
    if math.dist(bot.pos, mob['pos']) > bot.reach(spell):
        bot.approach(mob['pos'], bot.reach(spell), game, mob)
        return True
    behind = bot.behind_spot(game, mob, bot.reach(spell))
    if behind is not None:
        bot.walk(behind)
        return True
    pos = mob['pos']
    bot.cast_spell(spell, target, pos, lambda g: bs.land(bot, g, spell, target, pos))
    if why:
        bot.note(spell, why)
    return True


def area(bot, game, now, target, mob, fight):
    need = TANK_AREA_COUNT if bot.role == 'tank' else AREA_COUNT
    for spell in bot.book.get('area', ()):
        if not ready(bot, spell, now):
            continue
        radius = brain.area_radius(spell, game.book)
        around_me = self_centred(game.book, spell)
        hits = [g for g, m in fight.items() if math.dist(m['pos'], mob['pos']) <= radius]   # once it stands there
        if len(hits) < need:
            continue
        if sum(fight[g]['hp'] for g in hits) < expected(bot, spell):
            continue                              # they die to anything: not worth the cooldown
        reach = radius * 0.6 if around_me else bot.reach(spell)
        if math.dist(bot.pos, mob['pos']) > reach:
            bot.approach(mob['pos'], reach, game, mob)
            return True
        pos = mob['pos']
        bot.cast_spell(spell, target, pos, lambda g: bs.land(bot, g, spell, target, pos))
        bot.note(spell, f'hits {len(hits)} enemies')
        return True
    return False


def self_centred(book, spell):
    """An area spell round the caster (Frost Blast, Vortex Blade, Permafrost, Phoenix Storm)."""
    for e in spell.effects:
        if e.affect in spl.ENEMY_AREAS:
            return True
        if e.aura == 0 and e.type == spl.E_ETHEREAL_AOE and e.affect in spl.FRIEND_AFFECTS:
            return True
    return False
