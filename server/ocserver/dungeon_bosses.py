"""Boss and event scripts for every dungeon (engine and evidence notes: dungeon_scripts.py).

Each boss is a Boss(entries, phases) of timed Abilities; each dungeon a Dungeon(maps, ...) with its
gates, event spawns and final boss. Spell ids are our client's own rows (spell_new, the boss's
skill line; a (normal, legend) pair where the legend line differs) [C data]; spell 0 = an ability
the client has no row for (no cast visual). Lines are String_Script_en ids [C data] or the field
guide's wording where the table has none [I]. Timings and thresholds are the guide's ("about every
10 seconds", "at around 75 %") [I: observed]; damage multiples, radii, add counts and event
positions without a spawn row are this server's choices [I].
"""
import math

from .dungeon_scripts import (Ability as A, Boss, Dungeon, Phase, YELL, SAY, adds, make_hostile, mod,
                              notice, scripts_of, unmod, use, yell)


def P(below, *abilities, enter=(), keep=False):
    return Phase(below, tuple(abilities), tuple(enter), keep)


def mid(a, b, t=0.5):
    return tuple(a[k] + (b[k] - a[k]) * t for k in range(3))


def boss_in(s, entry):
    """(guid, fight) of a scripted creature fighting in session s."""
    ds = scripts_of(s)
    for guid, fight in ds.fights.items():
        if fight.mob.get('entry') == entry:
            return guid, fight
    return None, None


def all_dead(run, entries):
    return all(run.counts.get(e, 0) for e in entries)


# ================================================================================================
# Knahswahs Jail (map 14)
# ================================================================================================
EXECUTIONER, ARIEL, COSMO, PUPPET = 2666, 2668, 2667, 2697
BONE_GOLEM, INFERIOR_BONE_GOLEM = 2674, 2692
COSMO_SPOT = (-694.0, 10.0, -2487.0)        # "Create BOSS Judgement Jail" trigger (spawn 21695)

CURSES = (A('Thunder Curse', 12, first=2, spell=(2632, 2771), hit=2.0, windup=2.0, interruptible=True),
          A('Cold Curse', 12, first=6, spell=(2633, 2772), hit=0.8, aura=3, windup=1.5),
          A('Flame Curse', 12, first=10, spell=(2634, 2773), target='random', hit=0.5,
            then=lambda f, u: [f.ground(f.pos_of(x), 4.0, 15, 0.4, 2634) for x in u if f.pos_of(x)]))


def devour(f, units):
    near = [g for g in f.living('puppet') if math.dist(f.g.creatures[g]['pos'], f.mob['pos']) <= 12]
    for g in near:
        f.despawn(g)
    f.heal(0.12 * len(near), 2636)


EXEC = Boss((EXECUTIONER,), (
    P(1.0, A('Osseous Blade Armor', 16, first=3, spell=(2674, 2761), target='self', mod=('bone armor', dict(taken=0.5), 6)),
      A('Cyclone Slash', 16, first=11, spell=(2675, 2762), target='self', radius=6, windup=2, hit=1.5,
        say=(175, 'Cyclone Slash!')),
      A('Reaping', 4, first=5, spell=(2683, 2764), hit=1.6)),),
    pull=(yell(174, 'Fear death!'),), death=(yell(177, 'Darkness take me!'),))

ARIEL_BOSS = Boss((ARIEL,), (
    P(1.0, A('Decayed Seed', 10, first=2, spell=(2652, 2768), target='random', stun=3, hit=0.8),
      enter=(use(A('Putrefying', 0, spell=(2651, 2766), dot=(0.25, 30))),)),
    P(0.10, A('Detonation', 999, first=0, spell=(2657, 2770), target='all', windup=8, hit=3.0,
              then=lambda f, u: f.kill_self())),
))

COSMO_BOSS = Boss((COSMO,), (
    P(1.0, *CURSES),
    P(0.75, A('Shadow Erode', 6, first=2, spell=(2637, 2777), dot=(0.4, 6)),
      A('Raise Puppet', 20, first=3, target='self', say=(185, 'The dead fight for ME!'),
        then=lambda f, u: f.summon(PUPPET, f.around(f.mob['pos'], 5), ttl=12, tag='puppet')),
      A('Devour Puppet', 20, first=13, spell=(2645, 2775), target='self', say=(186, 'Give me your power!'),
        when=lambda f: any(math.dist(f.g.creatures[g]['pos'], f.mob['pos']) <= 12 for g in f.living('puppet')),
        then=devour),
      enter=(yell(187, 'The demons stir within me!'),
             use(A('Demon Metamorphosis', 0, spell=(2635, 2774), target='self', mod=('demon', dict(dealt=1.25), 0))))),
    P(0.25, *CURSES, enter=(unmod('demon'),
                            use(A('Shadow Shield', 0, spell=(2638, 2779), target='self', mod=('shield', dict(taken=0.5), 0))))),
))


def knahswahs_kill(run, entry, mob, s):
    if entry == BONE_GOLEM:                     # breaks into two Inferior Bone Golems
        ds = scripts_of(s)
        for _ in range(2):
            ds.summon(INFERIOR_BONE_GOLEM, ds.around(mob['pos'], 2), aggro=True)
    if entry in (EXECUTIONER, ARIEL) and all_dead(run, (EXECUTIONER, ARIEL)) and not run.flags.get('gate'):
        run.flags['gate'] = True
        run.notice('You hear a faraway gate creaking open...')            # 197
        run.later(10, lambda r: r.spawn('cosmo', COSMO, COSMO_SPOT))


KNAHSWAHS = Dungeon((14,), (EXEC, ARIEL_BOSS, COSMO_BOSS), final=(COSMO,), kill=knahswahs_kill,
                    note='Executioner and Ariel in any order open the gate; Cosmo appears 10 s later.')


# ================================================================================================
# Relic's Key / Swamp Eye (map 15, legend copy map 16): escort Tharrath, hold the ritual
# ================================================================================================
RK = {15: dict(tharrath=2660, bosses=(2619, 2620, 2621), mirror=2626,
               earth=2627, lake=2628, rotten=2629, hunter=2630, gladiator=2631, mage=2632, priest=2633,
               lava=2634, rock=2635, flame=2648),
      16: dict(tharrath=2662, bosses=(2651, 2654, 2655), mirror=2652,
               earth=2639, lake=2640, rotten=2641, hunter=2642, gladiator=2643, mage=2644, priest=2645,
               lava=2646, rock=2647, flame=2649)}
THARRATH_START = (-205.0, 39.0, 200.0)       # beside the entrance [I]: the maps have no Tharrath row
RITUAL_SITE = (-135.0, 41.0, 148.0)          # the Swamp Guardians' clearing [I]
WAVE_GAP, BOSS_DELAY = 30.0, 8.0


def rk_blocks(e):
    """(opening line, waves, warning, boss) per block; wave make-up is ours [I]."""
    return (
        ((154, 'Here they come, right on time!'),
         ((e['earth'], e['lake']), (e['earth'], e['lake'], e['rotten']), (e['earth'], e['lake'], e['lake'], e['rotten'])),
         (155, 'The air is humming... Must be a giant one!'), e['bosses'][0]),
        ((156, 'More of them are coming!'),
         ((e['gladiator'], e['priest']), (e['gladiator'], e['hunter'], e['mage']),
          (e['gladiator'], e['hunter'], e['mage'], e['priest'])),
         (157, 'An angry spirit approaches!'), e['bosses'][1]),
        ((158, "You've got to hold them off!"),
         ((e['lake'], e['flame'], e['lava']), (e['rotten'], e['hunter'], e['rock'], e['lava']),
          (e['gladiator'], e['mage'], e['flame'], e['rock']),
          (e['gladiator'], e['priest'], e['flame'], e['lava'], e['rock'])),
         (159, "I'm almost finished!"), e['bosses'][2]),
    )


def rk_start(run):
    e = RK[run.inst.dungeon.map_id]
    run.flags.update(stage='idle', block=0, hp=None)
    run.spawn('tharrath', e['tharrath'], THARRATH_START, hostile=False)


def rk_wave_spawn(run, block, wave):
    e = RK[run.inst.dungeon.map_id]
    entries = rk_blocks(e)[block][1][wave]
    run.flags['wave_left'] += len(entries)
    for s in run.sessions():
        ds = scripts_of(s)
        for entry in entries:
            g = ds.summon(entry, ds.around(RITUAL_SITE, 25), aggro=False)
            if g is not None:
                s.gameplay.creatures[g]['wave'] = True
                ds.walk(g, ds.around(RITUAL_SITE, 2))
        break                                    # adds are per session: the leader's copy fights


def rk_block(run, block):
    e = RK[run.inst.dungeon.map_id]
    opening, waves, _warn, _boss = rk_blocks(e)[block]
    run.flags.update(block=block, wave=0, wave_left=0, stage='waves')
    run.say('tharrath', opening[1])
    for i in range(len(waves)):
        run.later(3 + i * WAVE_GAP, lambda r, i=i, b=block: r.flags.get('stage') == 'waves'
                  and r.flags['block'] == b and (rk_wave_spawn(r, b, i), r.flags.update(wave=i + 1)))


def rk_check_block(run):
    e = RK[run.inst.dungeon.map_id]
    block = run.flags['block']
    waves = rk_blocks(e)[block][1]
    if run.flags.get('stage') == 'waves' and run.flags['wave'] == len(waves) and run.flags['wave_left'] <= 0:
        run.flags['stage'] = 'boss'
        run.say('tharrath', rk_blocks(e)[block][2][1])
        boss = rk_blocks(e)[block][3]
        run.later(BOSS_DELAY, lambda r: r.spawn(f'boss{block}', boss, mid(RITUAL_SITE, THARRATH_START, 0.25), aggro=True))


def rk_kill(run, entry, mob, s):
    e = RK[run.inst.dungeon.map_id]
    if mob.get('wave'):
        run.flags['wave_left'] -= 1
        rk_check_block(run)
    if entry in e['bosses']:
        i = e['bosses'].index(entry)
        if i < 2:
            run.later(6, lambda r: rk_block(r, i + 1))
        else:
            run.flags['stage'] = 'done'
            run.say('tharrath', "It's done!")                      # 160
            run.later(4, lambda r: r.say('tharrath', "Woo! That was rather exhausting. I need to wait here, "
                                         "recover my strength... Find me later in the Wyrgast's Library."))  # 171


def rk_tick(run, s, now):
    stage = run.flags.get('stage')
    if stage == 'idle' and run.alive('tharrath') and run.near(s, run.events['tharrath']['pos'], 8):
        run.flags['stage'] = 'escort'
        run.say('tharrath', 'Follow me!')                          # 152
        run.escort('tharrath', RITUAL_SITE, arrive=rk_arrive)
    if stage in ('waves', 'boss'):
        rk_hurt_tharrath(run, s, now)


def rk_arrive(run):
    run.say('tharrath', "I'm starting!")                         # 153
    run.flags['hp'] = None
    rk_block(run, 0)


def rk_hurt_tharrath(run, s, now):
    """Wave creatures nobody pulled reach Tharrath and hit him; at 0 the ritual fails [I]."""
    g = s.gameplay
    tharrath = run.mob(s, 'tharrath')
    if tharrath is None:
        return
    if run.flags.get('hp') is None:
        run.flags['hp'] = tharrath['max_hp']
    last = run.flags.get('hurt_at', 0)
    if now - last < 2.0:
        return
    run.flags['hurt_at'] = now
    from . import combat
    damage = sum(combat.average_damage(m['level'], m) for m in g.creatures.values()
                 if m.get('wave') and m.get('ai') is None and m['hp'] > 0
                 and math.dist(m['pos'], tharrath['pos']) <= 4)
    if not damage:
        return
    run.flags['hp'] = max(0, run.flags['hp'] - round(damage))
    from .protocol import character as ch, world
    for other in run.sessions():
        m = run.mob(other, 'tharrath')
        if m is not None:
            m['hp'] = max(1, run.flags['hp'])
            other.send(0x009e, world.build_value_update(run.events['tharrath']['guid'], {ch.F_HP: m['hp']}))
    if run.flags['hp'] <= 0:
        run.say('tharrath', 'My spell... failed.')
        run.flags['stage'] = 'failed'
        for other in run.sessions():
            ds = scripts_of(other)
            for guid, m in list(other.gameplay.creatures.items()):
                if m.get('wave'):
                    ds.despawn(guid)
        run.unspawn('tharrath')
        run.later(15, rk_start)


HATHRAAD = Boss((2619, 2651), (
    P(1.0, A('Water Ball', 3, first=1, hit=0.8),
      A('Tempest', 10, first=6, spell=11972, target='all', windup=1.5, hit=0.9, say=(162, 'Tempest!'))),
    *[P(x, A('Water Ball', 3, first=1, hit=0.8),
        A('Tempest', 10, first=6, spell=11972, target='all', windup=1.5, hit=0.9, say=(162, 'Tempest!')),
        enter=(yell(163, 'Dividedness!'),
               lambda f: [f.summon(RK[f.s.map_id]['mirror'] if f.s.map_id in RK else 2626,
                                   f.around(f.mob['pos'], 4), tag='mirror') for _ in range(2)]),
        keep=True) for x in (0.75, 0.50, 0.25)],
))

KERMODE = Boss((2620, 2654), (
    P(1.0, A('Soul Growl', 16, first=4, legend_first=12, target='all', radius=30, silence=3, hit=0.5),
      A('Deafening Roar', 16, first=12, legend_first=4, target='all', radius=30, stun=2)),
    P(0.30, A('Soul Growl', 16, first=4, target='all', radius=30, silence=3, hit=0.5),
      A('Deafening Roar', 16, first=12, target='all', radius=30, stun=2),
      enter=(mod('frenzy', dealt=1.5, haste=1.5),), keep=True),
))

ALR_ROTATION = (
    A('Siphon Life', 15, first=3, spell=(2666, 2735), target='random', hit=1.0, heal=0.02),
    A('Shadow Mire', 15, first=8, spell=(7259, 7469), target='random', say=(166, 'Tremble in terror!'),
      then=lambda f, u: [f.ground(f.pos_of(x), 5.0, 8, 0.5, 7260) for x in u if f.pos_of(x)]),
    A('Ignite', 15, first=13, spell=7037, target='random', dot=(0.4, 8)),
)
ALR = Boss((2621, 2655), (
    P(1.0, *ALR_ROTATION),
    P(0.30, A('Wraith Blast', 999, first=1, target='all', radius=20, windup=4, hit=4.0,
              say=(167, 'Out, brief life!')), *ALR_ROTATION,
      enter=(mod('grown', dealt=1.2),)),
    P(0.28, *ALR_ROTATION, enter=(unmod('grown'),)),
))

RELICS_KEY = Dungeon((15, 16), (HATHRAAD, KERMODE, ALR), final=(2621, 2655), start=rk_start, kill=rk_kill,
                     tick=rk_tick, note='Talk to (walk up to) Tharrath; he walks to the ritual site, three '
                                        'blocks of waves each end with a boss.')


# ================================================================================================
# Eristar Temple (map 17)
# ================================================================================================
BARSTIKAR, ANSURUI, ULTANJIN, GINDULAR, KHAPH, THE_ONE, WIND_SUMMONER = 2737, 2738, 2739, 2740, 2743, 2760, 2759
CHAMPIONS = (BARSTIKAR, ANSURUI, ULTANJIN, GINDULAR)

CRYSTAL_GUARD = Boss((2741,), (
    P(1.0, A('Crystal Missile', 6, first=2, spell=(3939, 3978), hit=1.2),
      A('Crystal Cut', 15, first=8, spell=(3940, 3979), target='random', hit=0.8, dot=(0.6, 5), aura=5)),))


def heal_champions(f, units):
    for entry in CHAMPIONS:
        guid, mob = f.find(entry)
        if guid is not None:
            f.g.creature_spells.heal_creature(f.guid, guid, 3926, max(1, round(0.06 * mob['max_hp'])))


BARSTIKAR_BOSS = Boss((BARSTIKAR,), (
    P(1.0, A('Circled Cut', 5, first=3, spell=(3916, 3985), target='self', radius=6, hit=1.0)),),
    pull=(lambda f: f.run and not all_dead(f.run, CHAMPIONS[1:]) and f.mod('fearless', taken=0.25),
          use(A('Fearless', 0, spell=(3925, 3986), target='self', aura=60))))
GINDULAR_BOSS = Boss((GINDULAR,), (
    P(1.0, A('Group Healing', 8, first=4, spell=(3926, 3994), target='self', windup=2.5, interruptible=True,
             then=heal_champions),
      A('Prayer', 30, first=20, spell=(3924, 3993), target='self', heal=0.15)),))
ULTANJIN_BOSS = Boss((ULTANJIN,), (
    P(1.0, A('Multi Fireball', 12, first=3, spell=(3923, 3992), target='all', windup=1.5, hit=0.6),
      A('Multi Frostbolt', 12, first=9, spell=(3922, 3991), target='all', windup=1.5, hit=0.5, aura=4)),))
ANSURUI_BOSS = Boss((ANSURUI,), (
    P(1.0, A('Laceration', 6, first=2, legend_every=3, spell=(3942, 3990), dot=(0.2, 10))),
    P(0.30, A('Laceration', 6, first=2, legend_every=3, spell=(3942, 3990), dot=(0.2, 10)),
      enter=(use(A('Crazy', 0, spell=(3919, 3988), target='self', mod=('crazy', dict(dealt=1.3, haste=1.3), 0))),),
      keep=True),
))


def khaph_one_arrives(f):
    run = f.run
    if run is None:
        return
    run.spawn('one', THE_ONE, f.around(f.mob['pos'], 8), hostile=False)
    run.later(6, lambda r: r.say('one', "Sorry, Khaphichelur my son, It's my fault... But I have to stop you."))  # 212
    f.after(10, lambda f: f.yell(210, "I cannot, master! I exist to guard this place, it's my sole duty."))
    f.after(14, lambda f: f.yell(211, 'Despite your intentions, it is impossible to change my fate!'))


def khaph_end(f):
    f.yell(213, 'Arrrgh! My life is nearing the end! Let my fury burn both you and I, mortal!')
    f.use(A('End', 0, spell=(4016, 6011), target='all', windup=10, then=lambda f, u: f.kill_self()))
    if f.run:
        f.run.later(3, lambda r: (r.say('one', 'No, no more death!'),                    # 214
                                  r.notice('The One cast a mystical spell on everybody...')))  # 217


def khaph_pull(f):
    if f.run and not all_dead(f.run, CHAMPIONS):
        f.mod('anti-cheat', dealt=2.0, taken=0.5)                  # "Anti-Cheat" [I numbers]


def khaph_death(f):
    f.yell(215, 'My life is slipping away, master. But my heart is peaceful.')
    if f.run:
        f.run.later(4, lambda r: r.say('one', 'Rest in peace, Khaphichelur. You have lived up to your duty.'))  # 216
        f.run.later(12, lambda r: r.unspawn('one'))


EARTH = (A('Poison Erosion', 8, first=2, legend_every=4, spell=(3934, 4009), dot=(0.3, 20)),
         A('Earthquake', 15, first=3, spell=(3933, 4008), target='all', windup=1.5, hit=0.6, stun=3))
KHAPH_BOSS = Boss((KHAPH,), (
    P(1.0, A('Flame Breath', 5, first=2, spell=(3927, 3996), radius=6, hit=1.2),
      A('Burn Out', 30, first=10, spell=(3928, 3997), target='all', windup=3, hit=1.5),
      enter=(notice(201, 'You feel the air around you heat up...'),
             use(A('Fire Resist', 0, spell=(3944, 3998), target='self', mod=('resist', dict(taken_spell=0.6), 0))))),
    P(0.80, A('Ice Meteor', 6, first=2, spell=(3930, 4001), target='random', hit=1.0, aura=4),
      A('Subzero', 9, first=5, spell=(3929, 4000), target='all', hit=0.4, aura=6),
      enter=(notice(202, 'You feel a cold shiver in the air...'), yell(205, 'I will freeze your blood!'),
             use(A('Frost Resist', 0, spell=(3945, 4002), target='self', mod=('resist', dict(taken_spell=0.6), 0))))),
    P(0.60, A('Wind Summoner', 12, first=2, legend_every=10, target='self',
              then=lambda f, u: f.summon(WIND_SUMMONER, f.around(f.mob['pos'], 18), ttl=25 if f.legend else 30,
                                         tag='summoner')),
      enter=(notice(203, 'Your skin tingles with anticipation...'), yell(206, 'Thunder, shake the dark sky!'),
             use(A('Electrostatic Field', 0, spell=(3931, 4004), target='self', aura=20)),
             use(A('Energy Resist', 0, spell=(3946, 4005), target='self', mod=('resist', dict(taken_spell=0.6), 0))))),
    P(0.40, *EARTH,
      enter=(notice(204, 'You feel the ground shaking...'),
             yell(207, 'Oh heart of this land, give me your strength, the strength that holds together the earth!'),
             use(A('Physics Resist', 0, spell=(3947, 4010), target='self', mod=('resist', dict(taken_melee=0.6), 0))))),
    P(0.22, *EARTH, keep=True, enter=(yell(208, 'Do you think you are close to victory, foolish mortal? No, the '
                                               'strength you are about to face is our true power...'),)),
    P(0.20, *EARTH, keep=True, enter=(khaph_one_arrives,)),
    P(0.10, enter=(khaph_end,)),
), pull=(khaph_pull,), death=(khaph_death,))


def eristar_kill(run, entry, mob, s):
    if entry in CHAMPIONS[1:] and all_dead(run, CHAMPIONS[1:]) and not run.flags.get('sorrow'):
        run.flags['sorrow'] = True
        run.notice('Barstikar sees the others have died and sorrow fills his eyes...')   # 199
        for other in run.sessions():
            guid, fight = boss_in(other, BARSTIKAR)
            if fight is not None:
                fight.unmod('fearless')


ERISTAR = Dungeon((17,), (CRYSTAL_GUARD, BARSTIKAR_BOSS, GINDULAR_BOSS, ULTANJIN_BOSS, ANSURUI_BOSS, KHAPH_BOSS),
                  final=(KHAPH,), kill=eristar_kill, held=(2530,),
                  note='The One (spawn 20225) only appears in the dragon fight.')


# ================================================================================================
# Sailen: The Lower City (map 18)
# ================================================================================================
TITEHELM, KHA_ANATA, KHA_COPY, SON, VINES = 2881, 2852, 2853, 2882, (2851, 2857, 2858)
LEGEND_VINE = 2871
NINTH_BOSSES = (2876, 2877, 2878, 2879, 2842)                 # Rock General, Fire Origin, Edison, Golden Rooster, Lord Stan


def sons(n):
    def go(f, units):
        for _ in range(n):
            f.summon(SON, f.around(f.mob['pos'], 15), tag='son')
    return go


def titehelm_tick(f, now):
    """Sons of Titehelm blow up next to whoever they reach (Bug Blast)."""
    for g in f.living('son'):
        son = f.g.creatures[g]
        for u, pos, _b in f.party():
            if math.dist(pos, son['pos']) <= 3.0:
                f.blast(son['pos'], 4.0, 0.0, 2.0, 6554)
                f.despawn(g)
                break


def titehelm_set(frenzy):
    return (A('Spikeweed', 5 if frenzy else 12, first=3, spell=(6101, 6561), target='random', stun=4, hit=0.5),
            A('Sons of Titehelm', 20, first=6, target='self', say=(239, 'Go ahead, my little heroes.'),
              then=sons(2 if frenzy else 1)),
            A('Sweep', 15, first=8, spell=6611, target='self', radius=6, hit=1.2, when=lambda f: f.legend))


SHELL = (yell(240, 'When you feel the earth shaking, it is time to say goodbye.'),
         use(A('Storm Shell', 0, spell=(6552, 6562), target='self', mod=('shell', dict(taken=0.5), 10))))
TITEHELM_BOSS = Boss((TITEHELM,), (
    P(1.0, *titehelm_set(False)),
    P(0.90, *titehelm_set(False), enter=SHELL, keep=True),
    P(0.60, *titehelm_set(False), enter=SHELL, keep=True),
    P(0.30, *titehelm_set(False), enter=SHELL, keep=True),
    P(0.25, *titehelm_set(True), enter=(yell(241, 'You have no choice but to decide with a contest.'),
                                        use(A("Titehelm's Frenzy", 0, spell=(6556, 6565), target='self',
                                              mod=('frenzy', dict(dealt=1.3), 0))))),
), tick=titehelm_tick)

VINE_BOSS = Boss(VINES + (LEGEND_VINE,), (
    P(1.0, A('Convolve', 10, first=3, spell=(1629, 6122), target='random', stun=3, hit=0.6),
      A('Intake', 8, first=5, spell=(6050, 6123), hit=1.5, heal=0.05),
      A('Poison Weakening', 6, first=1, spell=(6062, 6127), target='all', hit=0.1, aura=300)),
    P(0.5, A('Convolve', 10, first=3, spell=(1629, 6122), target='random', stun=3, hit=0.6),
      A('Intake', 8, first=5, spell=(6050, 6123), hit=1.5, heal=0.05),
      A('Poison Weakening', 6, first=1, spell=(6062, 6127), target='all', hit=0.1, aura=300),
      enter=(use(A('Whipping', 0, spell=(6052, 6125), target='self', mod=('whip', dict(dealt=1.25), 0))),),
      keep=True),
))


def copies(f):
    if f.legend and f.state.get('timer_copies'):
        return
    f.yell(235, 'Everyone has strength within them; it emerges when it is needed most.')
    for _ in range(3):
        f.summon(KHA_COPY, f.around(f.mob['pos'], 5), ttl=8, tag='copy')


def vine_grows(f):
    if f.legend:
        f.yell(246, 'Look out! The Twisted Vine is attacking!')
        f.summon(LEGEND_VINE, f.around(f.mob['pos'], 5), tag='vine')


KHA_CORE = (A('Skeleton Spell', 8, first=3, legend_every=12, spell=(1611, 6113), radius=6, hit=1.6,
              notice=(247, 'Kha-Anata unleashes a powerful spell in front...')),
            A('Undead the Grudge', 10, first=6, legend_every=14, spell=(918, 6112), target='random', hit=1.0),
            A('Copies', 45, first=30, target='self', when=lambda f: f.legend,
              then=lambda f, u: (f.state.update(timer_copies=False), copies(f))))
KHA_BOSS = Boss((KHA_ANATA,), (
    P(1.0, *KHA_CORE),
    P(0.80, *KHA_CORE, enter=(vine_grows,), keep=True),
    P(0.75, *KHA_CORE, enter=(lambda f: f.legend or copies(f),), keep=True),
    P(0.60, *KHA_CORE, enter=(vine_grows,), keep=True),
    P(0.50, *KHA_CORE, enter=(lambda f: f.legend or copies(f),), keep=True),
    P(0.40, *KHA_CORE, enter=(vine_grows,), keep=True),
    P(0.25, *KHA_CORE, enter=(lambda f: f.legend or copies(f),), keep=True),
    P(0.20, *KHA_CORE, keep=True, enter=(
        yell(236, 'You need to know my real strength.'),
        use(A('Silent', 0, spell=(6036, 6114), target='all', silence=3)),
        lambda f: f.mod('magic shield', absorb=round(0.1 * f.mob['max_hp'])),
        use(A('Magic Shield', 0, spell=(6037, 6115), target='self', aura=30)))),
))
KHA_COPY_BOSS = Boss((KHA_COPY, 2873), (
    P(1.0, A('Skeleton Spell', 2, first=0.5, spell=(1611, 6113), radius=6, hit=1.0)),))


def kha_wake(run):
    if run.flags.get('kha_awake'):
        return
    run.flags['kha_awake'] = True
    for s in run.sessions():
        guid = run.spawned(KHA_ANATA)
        mob = s.gameplay.creatures.get(guid)
        if mob is not None:
            mob['passive'] = False
            (mob.get('mods') or {}).pop('vines', None)
            scripts_of(s).chat(guid, mob, "All right, here I am. It's time to end this.")   # 234
            s.gameplay.combat.aggro(guid)


def lower_tick(run, s, now):
    if run.flags.get('kha_released') and not run.flags.get('kha_awake'):
        guid = run.spawned(KHA_ANATA)
        mob = s.gameplay.creatures.get(guid)
        if mob is not None:                                   # in his Tangle Vines: waits, immune
            mob['passive'] = True
            mob.setdefault('mods', {})['vines'] = dict(taken=0.0)
            if mob.get('ai') == 'chase':
                s.gameplay.combat.evade(guid, mob)


def lower_kill(run, entry, mob, s):
    if entry == TITEHELM and not run.flags.get('kha_released'):
        run.flags['kha_released'] = True
        run.notice('You hear something wooden collapsing to the east...')               # 238
        run.release(KHA_ANATA, delay=4)
        run.later(75, kha_wake)                       # "a little over a minute" if the vines stand
        ninth_gate(run)
    if entry in VINES and all_dead(run, VINES) and run.flags.get('kha_released'):
        run.later(10, kha_wake)
    if entry == KHA_ANATA:
        ninth_gate(run)


def ninth_gate(run):
    """Legend: after a boss the Ninth Gate lets one random bonus encounter through (once)."""
    if not run.legend() or run.flags.get('ninth'):
        return
    run.flags['ninth'] = True
    entry = run.rng.choice(NINTH_BOSSES)
    d = run.inst.dungeon
    spot = mid(d.inside, (1416.0, 21.0, -970.0), 0.3)
    run.later(15, lambda r: (r.notice('You sense the enemy coming...'),                  # 250
                             r.spawn('ninth', entry, spot, hostile=entry != 2842)))
    if entry == 2842:
        run.later(17, lambda r: r.say('ninth', "The floor is quite stiff. Maybe I went the wrong way... Still, "
                                      "I'm glad to see you, my friend. Goodbye."))   # 237
        run.later(25, lambda r: r.unspawn('ninth'))


SCLEROSIS = use(A('Sclerosis', 0, spell=6080, target='self', mod=('sclerosis', dict(taken=0.5), 10)))
ROCK_GENERAL = Boss((2876,), (
    P(1.0, A('Stalagmite', 8, first=3, spell=6086, target='random', hit=1.2),
      A('Shock', 14, first=6, spell=6088, target='random', stun=3, hit=0.5)),
    P(0.8, A('Stalagmite', 8, spell=6086, target='random', hit=1.2), enter=(SCLEROSIS,), keep=True),
    P(0.6, A('Stalagmite', 8, spell=6086, target='random', hit=1.2), enter=(SCLEROSIS,), keep=True),
    P(0.3, A('Stalagmite', 8, spell=6086, target='random', hit=1.2),
      A('Sclerosis', 20, first=1, spell=6080, target='self', mod=('sclerosis', dict(taken=0.5), 10)), keep=True),
))
FIRE_ORIGIN = Boss((2877,), (
    P(1.0, A('Huge Fire', 15, first=1, spell=6128, target='all', hit=0.8),
      A('Evil Fire', 10, first=5, spell=6129, target='random', dot=(0.15, 300))),),
    death=(lambda f: [f.hurt(u, 1.5, 6135) for u, _p, _b in f.party()],))           # Gone With Me
CURIOSITY = lambda f: f.stacks('curiosity', 1, dealt=0.1)  # noqa: E731
EDISON = Boss((2878,), (
    P(1.0, A('Incandescence', 12, first=3, spell=6090, target='random', aura=10),
      A('Hypnosis Gramophone', 15, first=8, spell=6094, target='random', stun=3)),
    *[P(x, A('Incandescence', 12, spell=6090, target='random', aura=10),
        A('Hypnosis Gramophone', 15, spell=6094, target='random', stun=3), enter=(CURIOSITY,), keep=True)
      for x in (0.8, 0.6, 0.4, 0.2)],
))


def flock(f):
    f.mob['threat'] = {}
    for _ in range(4):
        f.summon(2884, f.around(f.mob['pos'], 4), tag='flock')


GOLDEN_ROOSTER = Boss((2879,), (
    P(1.0, A('Made by Gold', 20, first=0, spell=6098, target='self', mod=('gold', dict(taken=0.7), 10)),
      A('Crow', 6, first=2, spell=6099, hit=0.4, aura=10)),
    *[P(x, A('Made by Gold', 20, spell=6098, target='self', mod=('gold', dict(taken=0.7), 10)),
        A('Crow', 6, spell=6099, hit=0.4, aura=10), enter=(use(A('Mixed in Flock', 0, spell=6100, target='self')), flock),
        keep=True) for x in (0.7, 0.5, 0.3)],
))

LOWER_CITY = Dungeon((18,), (TITEHELM_BOSS, VINE_BOSS, KHA_BOSS, KHA_COPY_BOSS, ROCK_GENERAL, FIRE_ORIGIN, EDISON,
                             GOLDEN_ROOSTER),
                     final=(KHA_ANATA,), held=(KHA_ANATA,), kill=lower_kill, tick=lower_tick,
                     note='Titehelm opens the way; Kha-Anata waits in his vines until they die (or ~75 s).')


# ================================================================================================
# Sailen: The Palace (map 19)
# ================================================================================================
SACHARIST, CRETHIYUM, ZARGIS, ENERGY_BALL = 2973, 2974, 2975, (3003, 3033)
OBLATIONS = (2979, 2980, 2981, 2982, 2983, 2984)
CONSECRATED = (6668, 6669, 6670, 6671, 6672, 6673)
SAYIDDY, SAYIDDY_SOUL, ANCESTORS = 3058, 3068, (2991, 2992, 2993)
SCORPION, HOUND = 2957, 2958
GUIDEPOSTS = (1408.0, 10.0, -1035.0)          # Left/Right Guidepost (spawns 21639/21642): the Circle
SACHARIST_SPOT = (1408.0, 11.0, -967.0)
WELL = (1072.0, 5.0, -1110.0)                 # "Create BOSS Judgement Sailen the Palace" (21693)
SEAL = (1089.0, 23.0, -895.0)                 # Shield of Primeval Serpent (21584)


def oblations(f, units):
    for _ in range(2):
        g = f.summon(f.ds.rng.choice(OBLATIONS), f.around(f.mob['pos'], 20), aggro=False, tag='oblation')
        if g is not None:
            f.ds.walk(g, f.mob['pos'], speed=2.0)


def sacharist_tick(f, now):
    for g in f.living('oblation'):
        ob = f.g.creatures[g]
        if math.dist(ob['pos'], f.mob['pos']) <= 3.0:              # consecrates itself to him
            kind = OBLATIONS.index(ob['entry']) if ob['entry'] in OBLATIONS else 0
            f.despawn(g)
            n = f.stacks('consecrated', 1, dealt=0.15)
            f.ds.aura(f.guid, f.guid, CONSECRATED[kind], 60, hostile=False)
            f.heal(0.03)
        elif ob.get('ai') is None and g not in f.ds.walkers:
            f.ds.walk(g, f.mob['pos'], speed=2.0)


SACHARIST_BOSS = Boss((SACHARIST,), (
    P(1.0, A('Disciplinary Lightning', 12, first=4, spell=(6735, 6787), target='random', hit=1.4,
             say=(253, "You don't deserve to be alive, weak person!")),
      A('Ancient Sacrifice', 45, first=12, legend_first=15, spell=6666, target='self',
        say=(254, 'My ancestor! Help me!!!'), then=oblations)),), tick=sacharist_tick, keep_adds=False)


def energy_ball(f, units):
    g = f.summon(ENERGY_BALL[1] if f.legend else ENERGY_BALL[0], f.around(f.mob['pos'], 15), aggro=False,
                 ttl=30, tag='ball')
    if g is not None:
        f.g.creatures[g]['passive'] = True
    f.after(5, lambda f: g in f.g.creatures and (
        f.yell(258, 'Let me show you the strength of the Well Power.'),
        f.mod('well', dealt=1.4, taken=0.6), f.ds.aura(f.guid, f.guid, 6677, 30, hostile=False)))


TRIDENT = A('Trident Throw', 0, spell=(6689, 6819), target='random', hit=1.3, aura=4)
CRETHIYUM_BOSS = Boss((CRETHIYUM,), (
    P(1.0, A('Shield Bash', 15, first=5, spell=(6674, 6815), hit=1.2, aura=6, then=lambda f, u: f.use(TRIDENT)),
      A('Energy Ball', 40, first=20, target='self', notice=(259, 'An Energy Ball appears.'), then=energy_ball)),))

ZARGIS_BOSS = Boss((ZARGIS,), (
    P(1.0, A('Endless Power', 30, first=15, spell=(6665, 6802), target='self', say=(255, 'Ready to tremble, timid person?'),
             then=lambda f, u: (f.stacks('endless', 1, dealt=0.1),
                                f.ds.aura(f.guid, f.guid, 6665, 300, hostile=False))),
      A('Feeble Soul', 15, first=4, spell=(6663, 6800), target='random', stun=3, aura=10,
        say=(256, 'Let me taste your soul!'),
        then=lambda f, u: [f.after(10, lambda f, x=x: f.hurt(x, 2.5, 6851)) for x in u])),
    *[P(x, A('Endless Power', 30, spell=(6665, 6802), target='self', say=(255, 'Ready to tremble, timid person?'),
             then=lambda f, u: f.stacks('endless', 1, dealt=0.1)),
        A('Feeble Soul', 15, spell=(6663, 6800), target='random', stun=3, aura=10, say=(256, 'Let me taste your soul!'),
          then=lambda f, u: [f.after(10, lambda f, x=x: f.hurt(x, 2.5, 6851)) for x in u]),
        enter=(use(A('Sacrificial Flame', 0, spell=(6664, 6801), target='all', hit=0.5, aura=10,
                     say=(257, 'Feel the roaring flames of hell.'))),), keep=True) for x in (0.8, 0.6, 0.4, 0.2)],
), death=(lambda f: f.run and f.run.say('soul', 'The hate that has sustained me throughout my time on Earth is '
                                        'slipping away... Farewell, my friends...'),))      # 280

ANCESTOR_BOSSES = (
    Boss((2991, 3034), (P(1.0, A('Multiple Water Arrow', 6, first=2, spell=(3912, 6690), target='all', hit=0.6)),)),
    Boss((2992, 3035), (P(1.0, A('Fire Ball', 4, first=1, spell=6691, hit=1.0)),)),
    Boss((2993, 3036), (P(1.0, A('Rock Shield', 30, first=0, spell=6707, target='self',
                                 mod=('rock', dict(taken=0.5), 30))),)),
)


def palace_tick(run, s, now):
    if not run.flags.get('circle') and run.near(s, GUIDEPOSTS, 25):
        run.flags['circle'] = True
        for i, n in enumerate((2, 3, 4)):                          # each wave a little bigger [I]
            run.later(i * 25, lambda r, n=n: palace_wave(r, s, n))
    if run.flags.get('stage') == 'well' and run.alive('sayiddy') and run.near(s, run.events['sayiddy']['pos'], 8):
        run.flags['stage'] = 'escort'
        run.say('sayiddy', 'Sailen was once a vast, magnificent kingdom, the peak of civilization. But we, the '
                           'Daisauros, lived with a growing dread of their need to expand.', SAY)          # 262
        run.later(20, lambda r: r.say('sayiddy', 'History stands by us... we never set out to be their enemies and '
                                      'always acted out of self-preservation.', SAY))                       # 263
        run.later(40, lambda r: r.say('sayiddy', 'Their defenses look formidable and they seem intent to keep us - '
                                      'the Daisauros - on the sharp side of it.', SAY))                    # 266
        run.escort('sayiddy', SEAL, arrive=seal_broken)


def palace_wave(run, s, n):
    run.notice('Danger is nearing...')                                                   # 276
    for other in run.sessions():
        ds = scripts_of(other)
        for i in range(n):
            ds.summon(SCORPION if i % 2 == 0 else HOUND, ds.around(GUIDEPOSTS, 12), aggro=True)
        break


def seal_broken(run):
    run.say('sayiddy', "It's my time to go... only our blood can break the seal. Keep moving forward and don't "
                       "look back.", SAY)                                                             # 268
    run.later(4, lambda r: r.unspawn('sayiddy'))
    for i, entry in enumerate(ANCESTORS):
        angle = i * 2 * math.pi / 3
        run.later(6, lambda r, entry=entry, angle=angle, i=i: (
            r.spawn(f'ancestor{i}', entry, (SEAL[0] + 8 * math.cos(angle), SEAL[1], SEAL[2] + 8 * math.sin(angle)),
                    hostile=True, aggro=True)))
    run.flags['stage'] = 'ancestors'


def palace_kill(run, entry, mob, s):
    if entry == SACHARIST:
        run.later(10, lambda r: r.spawn('crethiyum', CRETHIYUM, SACHARIST_SPOT))
    if entry in ENERGY_BALL:
        run.notice('The moment the energy ball exploded, you felt the evil around it suddenly purified...')   # 260
        guid, fight = boss_in(s, CRETHIYUM)
        if fight is not None:
            fight.yell(261, 'Ah! My power has disappeared!')
            fight.unmod('well')
    if entry == CRETHIYUM:
        run.notice('Do you hear strange noises from that well in the middle of the square?')   # 269
        run.spawn('sayiddy', SAYIDDY, WELL, hostile=False)
        run.flags['stage'] = 'well'
    if entry in ANCESTORS and all_dead(run, ANCESTORS):
        run.spawn('soul', SAYIDDY_SOUL, SEAL, hostile=False)
        run.later(2, lambda r: r.say('soul', "I am not going to the kingdom of the dead any time soon. I'm here to "
                                     "take you away, monster!"))                                       # 279
        run.later(6, lambda r: r.spawn('zargis', ZARGIS, mid(SEAL, WELL, 0.1)))
        run.later(10, lambda r: r.say('soul', 'Fight on after death? It never occurred to me.'))       # 281


PALACE = Dungeon((19,), (SACHARIST_BOSS, CRETHIYUM_BOSS, ZARGIS_BOSS) + ANCESTOR_BOSSES,
                 final=(ZARGIS,), kill=palace_kill, tick=palace_tick,
                 note='Circle of Calling at the guideposts, Sacharist, Crethiyum, Sayiddy to the seal, '
                      'the Spirit Ancestors, Zargis.')


# ================================================================================================
# Eidolon's Horizon (map 22)
# ================================================================================================
SURVIVORS = (3132, 3133, 3311, 3312)
NIGHTMARES = (3130, 3131)
HEALIQUE, WETHVIVE, NACHER, INCUBUS = 3110, 3111, 3129, 3341
MESSY, SPIRITS = 3137, (3134, 3135, 3136)
STATIONS = ((23282, 23283, 23284, 23285), (23286, 23287, 23288, 23289), (23290, 23291, 23292, 23293))
WETHVIVE_SPOT = (300.0, 97.0, 190.0)          # beyond the third station [I]
MEMORIES = ((3140, 334, 'The prophet of doom and fire! I summon thee! Cower in fear at the shadow of his wings!',
             3147, "I won't let you escape again, demon!"),
            (3141, 330, 'Is it over? Have I failed?', 0, ''),
            (3142, 328, 'Khaphichelur, burn them with your fiery breath!', 3149, ''),
            (3143, 332, 'The great chieftain was destined to die in the ruins of Sailen. Now that fate has changed, '
                        'you shall face his wrath!', 3151, 'Leave now! You should not be here. '),
            (3144, 336, "Have you forgotten the first you've faced? Well, now it has returned with an even greater fury!",
             0, ''))


def healique_wave(f, units):
    for u in units:
        end = f.pos_of(u)
        if end is not None:
            f.run and f.run.notice('Avoid the wave!')                                    # 357
            far = tuple(f.mob['pos'][k] + (end[k] - f.mob['pos'][k]) * 2 for k in range(3))
            f.lane(f.mob['pos'], far, 3.0, 2.5, 2.0, 7122)


EYES_OF_DEATH = (notice(358, 'The ground shakes in the blast!'),
                 lambda f: f.blast(f.mob['pos'], 20.0, 3.0, 2.5, 7123))
HEALIQUE_SET = (A('Mouth Attack', 3, first=1, hit=1.0),
                A('Nightmare', 11, first=4, spell=(7099, 7429), target='random', silence=8, aura=8, then=healique_wave))
HEALIQUE_BOSS = Boss((HEALIQUE,), (
    P(1.0, *HEALIQUE_SET),
    P(0.5, *HEALIQUE_SET, enter=EYES_OF_DEATH, keep=True),
    P(0.1, *HEALIQUE_SET, enter=EYES_OF_DEATH, keep=True),
))
MESSY_BOSS = Boss((MESSY,), (
    P(1.0, A('Scary Ridicule', 30, first=3, spell=(7147, 7442), target='random', hit=1.0, silence=2),
      A('Sadness', 30, first=13, spell=(7162, 7445), target='random', hit=1.0),
      A('Fierce Rage', 30, first=23, spell=(7163, 7446), target='self', mod=('rage', dict(dealt=1.2), 15))),))
WETHVIVE_BOSS = Boss((WETHVIVE,), (
    P(1.0, A('Lethargy', 12, first=4, spell=(7129, 7434), target='all',
             notice=(356, 'Sleepiness surrounds you. Move to stay awake!'),
             then=lambda f, u: (f.moved_check(3.0, 2.0, 7129, stun=2),
                                f.after(3.5, lambda f: f.use(A('Asphyxia', 0, spell=(7124, 7433), target='random', aura=10))))),
      A('Dream Charge', 12, first=8, spell=(7136, 7437), target='random', charge=True, hit=1.0,
        then=lambda f, u: f.after(0.5, lambda f: f.use(A('Dream Shock', 0, spell=(7138, 7438), windup=2, hit=1.5))))),),
    death=(yell(315, 'Our waking dream is a nightmare!'),
           notice(316, '"The Teleportation Circle near the throne is shining."')))


def nacher_memory(f):
    entry, sid, line, friend, friend_line = f.ds.rng.choice(MEMORIES)
    g = f.summon(entry, f.around(f.mob['pos'], 8), tag='memory')
    if g is not None:
        f.ds.chat(g, f.g.creatures[g], line)
    if friend:
        fg = f.summon(friend, f.around(f.mob['pos'], 10), aggro=False, tag='friend')
        if fg is not None:
            f.g.creatures[fg].update(npc=True, passive=True)
            if friend_line:
                f.ds.chat(fg, f.g.creatures[fg], friend_line)
            for u, _p, _b in f.party():
                f.ds.aura(u, fg, 7192, 30, hostile=False)                # Courage
    f.mod('sweet dream', taken=0.0)
    f.ds.aura(f.guid, f.guid, 7183, 60, hostile=False)
    f.state['memory'] = True


def nacher_tick(f, now):
    if f.state.get('memory') and not f.living('memory'):
        f.state['memory'] = False
        f.unmod('sweet dream')
        for g in f.living('friend'):
            f.despawn(g)


NACHER_CORE = (A('Oneiro Touch', 3, first=1, spell=(7181, 7452), target='random', hit=0.6),
               A('Hypersomnia', 22, first=10, spell=(7189, 7459), target='random', stun=5,
                 say=(327, 'Sleep now, in a dream of dreams!')))
SWEVEN = A('Fervent Sweven', 12, first=3, spell=(7188, 7458), target='random', hit=1.2,
           say=(326, 'Evil souls, appear!'))
NACHER_BOSS = Boss((NACHER,), (
    P(1.0, *NACHER_CORE),
    P(0.80, *NACHER_CORE, SWEVEN, keep=True),
    P(0.45, *NACHER_CORE, SWEVEN, keep=True, enter=(nacher_memory,)),
    P(0.20, *NACHER_CORE, SWEVEN,
      A('Incubus of Nacher', 5, first=1, target='self', when=lambda f: len(f.living('incubus')) < 5,
        then=lambda f, u: f.summon(INCUBUS, f.around(f.mob['pos'], 10), tag='incubus')),
      keep=True, enter=(yell(337, 'Ha, I am still the ruler of this world! '),
                        use(A('Night Wish', 0, spell=(7185, 7455), target='self', aura=60)))),
), tick=nacher_tick, death=(yell(315, 'Our waking dream is a nightmare!'),))


def eidolon_start(run):
    run.later(3, lambda r: r.notice('Wake 25 Survivors in Deep Sleep to activate the guardian.'))   # 323


def eidolon_kill(run, entry, mob, s):
    if entry in SURVIVORS:
        ds = scripts_of(s)
        ds.summon(run.rng.choice(NIGHTMARES), mob['pos'], aggro=True)
        n = run.counts.get('woken', 0) + 1
        run.counts['woken'] = n
        lines = {5: 'There is a sound that comes from deep within the walls...',              # 309
                 15: '"You will see my doll," a sound says.',                                  # 310
                 25: 'A voice whispers, "Only fear drives the weak, and I can smell your fear."'}  # 311
        if n in lines:
            run.notice(lines[n])
        if n == 25:
            run.release(HEALIQUE, delay=3)
    if entry == HEALIQUE:
        run.notice('Try both paths to see where they lead. ')                               # 324
        run.later(3, lambda r: r.notice('A Crystal has appeared.'))                            # 313
        run.flags['stations'] = set()
    if entry in (MESSY,) + SPIRITS and run.flags.get('stations') is not None:
        for i, station in enumerate(STATIONS):
            ids = {(0x40a << 32) | sid for sid in station}
            dead = ids & run.inst.dead
            messy = (0x40a << 32) | station[3]
            if i not in run.flags['stations'] and (messy in dead or len(dead - {messy}) >= 3):
                run.flags['stations'].add(i)
                n = len(run.flags['stations'])
                if n == 1:
                    run.notice('Head to the next Crystal.')                                   # 354
                elif n == 2:
                    run.notice('The battle will soon be over.')                               # 355
                else:
                    run.notice("Our master's word is sacred! Heed his words, and join us!")   # 314
                    run.later(4, lambda r: r.spawn('wethvive', WETHVIVE, WETHVIVE_SPOT))
    if entry == WETHVIVE:
        run.release(NACHER)


EIDOLON = Dungeon((22,), (HEALIQUE_BOSS, MESSY_BOSS, WETHVIVE_BOSS, NACHER_BOSS), final=(NACHER,),
                  held=(HEALIQUE, NACHER), start=eidolon_start, kill=eidolon_kill,
                  note='Wake 25 survivors (hit them), Healique, three crystal stations, Wethvive, Nacher.')


# ================================================================================================
# Metal Ziggurat / Mechanical Pyramid (map 25)
# ================================================================================================
PROTECTORS, PATRIDON, X11A, CORE = (4178, 4179), 3680, 3740, 3742
BUGS, X_GUARD, ENTITY = (3404, 3405, 3406), 3654, 4180
PILLARS = ((-681.0, 126.0, -520.0), (-672.0, 125.0, -478.0), (-711.0, 125.0, -490.0))   # Summon_Pillar_1..3


def bug_wave(f, units):
    n = min(3, f.state.get('waves', 0) + 1)
    f.state['waves'] = n
    f.run and f.run.notice(('One wave of bugs is coming.', 'Two waves of bugs are coming.',       # 362-364
                            'Three waves of bugs are coming.')[n - 1])
    for _ in range(n):
        for pillar in PILLARS:
            g = f.summon(f.ds.rng.choice(BUGS), f.around(pillar, 2), aggro=False, tag='bug')
            if g is not None:
                f.ds.walk(g, f.mob['pos'], speed=2.5)


def patridon_pull(f):
    start = 0.7 if f.legend else 0.6
    f.mob['hp'] = round(start * f.mob['max_hp'])
    from .protocol import character as ch, world
    f.s.send(0x009e, world.build_value_update(f.guid, {ch.F_HP: f.mob['hp']}))
    f.mod('immortal', taken=0.0, floor=0.01)
    f.ds.aura(f.guid, f.guid, 7695, 60, hostile=False)


def patridon_tick(f, now):
    from .protocol import character as ch, world
    dead = f.state.get('dead_adds') or []
    while dead:
        if dead.pop() == 'bug' and 'immortal' in (f.mob.get('mods') or {}):   # a bug died: a chunk off his bar
            f.mob['hp'] = max(1, f.mob['hp'] - round((0.03 if f.legend else 0.04) * f.mob['max_hp']))
            f.s.send(0x009e, world.build_value_update(f.guid, {ch.F_HP: f.mob['hp']}))
    for g, tag in list(f.adds.items()):
        bug = f.g.creatures.get(g)
        if tag != 'bug' or bug is None:
            continue
        if math.dist(bug['pos'], f.mob['pos']) <= 3.0 and bug.get('ai') is None:
            f.despawn(g)
            f.heal(0.03)
        elif bug.get('ai') is None and g not in f.ds.walkers:
            f.ds.walk(g, f.mob['pos'], speed=2.5)


def patridon_error(f):
    f.run and f.run.notice('There is an error. Fatal application will begin in 10 seconds.')   # 390
    f.unmod('immortal')
    f.after(10, lambda f: (f.yell(366, 'Perish!'), f.mod('perish', dealt=2.0, haste=1.5)))


PATRIDON_BOSS = Boss((PATRIDON,), (
    P(1.0, A('Bug Wave', 20, first=3, target='self', then=bug_wave),
      A('Electrostatic Field', 20, first=10, spell=(7695, 11532), target='all', stun=2, aura=4,
        notice=(365, 'Patridon is charging.'))),
    P(0.2, A('Bug Wave', 20, target='self', then=bug_wave), enter=(patridon_error,), keep=True),
), pull=(patridon_pull,), tick=patridon_tick)


def impale(f, units):
    for u in units:
        f.after(3, lambda f, u=u: f.hurt(u, 2.5, 7711))


X11A_BOSS = Boss((X11A,), (
    P(1.0, A('Cracking Blade', 12, first=4, spell=(7306, 7731), windup=2, hit=1.4, aura=10),
      A('Impale', 12, first=9, spell=(7710, 11539), target='random', aura=3, then=impale),
      A('X-11A Guard', 15, first=6, target='self',
        then=lambda f, u: f.summon(X_GUARD, f.around(f.mob['pos'], 15), ttl=15, tag='guard'))),))
X_GUARD_BOSS = Boss((X_GUARD,), (P(1.0, A('Mangle', 5, first=1, spell=(7709, 11538), hit=0.8, aura=10)),))
PROTECTOR_BOSS = Boss(PROTECTORS, (
    P(1.0, A('Clap Ground', 8, first=3, spell=(11353, 11530), target='self', radius=5, windup=1, hit=1.2),
      A('Heavy Hit', 10, first=6, spell=(11354, 11531), target='random', hit=1.5)),))


def entity(f, units):
    g = f.summon(ENTITY, f.around(f.mob['pos'], 12), tag='entity')
    if g is not None:
        f.g.creatures[g]['heals'] = f.guid


QUAKE = (notice(381, 'Core is casting Earthquake. Run away!'),
         use(A('Earthquake', 0, target='self', radius=10, windup=3, hit=1.5, stun=2)))
CORE_SET = (A('Electric Fist', 6, first=2, spell=(7707, 11394), hit=1.3),
            A('Core Energy Entity', 25, first=10, legend_every=20, target='self',
              notice=(382, 'The energy entity is healing Core. Interrupt it.'), then=entity))
CORE_BOSS = Boss((CORE,), (
    P(1.0, *CORE_SET), P(0.75, *CORE_SET, enter=QUAKE, keep=True),
    P(0.50, *CORE_SET, enter=QUAKE, keep=True), P(0.25, *CORE_SET, enter=QUAKE, keep=True),
))


def heal_core(f, units):
    guid, core = f.find(CORE)
    if guid is not None:
        f.g.creature_spells.heal_creature(f.guid, guid, 7719, round(0.1 * core['max_hp']))


ENTITY_BOSS = Boss((ENTITY,), (
    P(1.0, A('Core Heal', 8, first=1, spell=(7719, 11400), target='self', windup=6, interruptible=True,
             then=heal_core)),))


def ziggurat_kill(run, entry, mob, s):
    if entry in PROTECTORS and all_dead(run, PROTECTORS) and not run.flags.get('door'):
        left = run.rng.random() < 0.5
        run.flags['door'] = 'left' if left else 'right'
        run.notice('The left door has been opened.' if left else 'The right door has been opened.')   # 379/380
        run.release(PATRIDON if left else X11A, delay=2)
    if entry in (PATRIDON, X11A):
        run.notice('Core is beginning to wake up.')                                                  # 378
        run.release(CORE, delay=5)


ZIGGURAT = Dungeon((25,), (PROTECTOR_BOSS, PATRIDON_BOSS, X11A_BOSS, X_GUARD_BOSS, CORE_BOSS, ENTITY_BOSS),
                   final=(CORE,), held=(PATRIDON, X11A, CORE, 4187, 4291), kill=ziggurat_kill,
                   note='Two Protectors open one random door (Patridon or X-11A), then the Core.')


# ================================================================================================
# Abyss of Limitless Gears / Mechanical Dungeon (map 26)
# ================================================================================================
ILYSTIN, ORIGIN, BOMBER = 3651, 3711, 3656
QUEEN_GUARDS = (3669, 3672)                    # Dark Phantom Killers, Dark Archers
PLATFORM = (-475.0, 80.0, -573.0)              # trigger_nomeaning (26597) on the Queen's platform
FISTS = ((-390.0, 60.0, -632.0), (-390.0, 60.0, -642.0), (-390.0, 60.0, -652.0))   # Mechanical Origin 3729 x3
QUEEN_KILLS = 6                                # [I] "enough of them"


def bomber(f, units):
    g = f.summon(BOMBER, f.around(f.mob['pos'], 18), aggro=True, tag='bomber')
    if g is not None:
        f.state[('fuse', g)] = f.now + 5


def ilystin_tick(f, now):
    for g in f.living('bomber'):
        if now >= f.state.get(('fuse', g), now + 1):
            f.blast(f.g.creatures[g]['pos'], 5.0, 0.0, 2.0)
            f.despawn(g)


def darkness_kiss(f, units):
    for u in units:
        for k in range(1, 6):
            def drain(f, u=u):
                pos = f.pos_of(u)
                if pos is not None and math.dist(pos, f.mob['pos']) <= 20:
                    f.hurt(u, 0.5, 11543)
                    f.heal(0.01)
            f.after(k, drain)


TIDES = A('Tides of Darkness', 10, first=2, spell=(11542, 11588), target='all', dot=(0.4, 3), aura=3)
BULLETS = A('Shadow Bullets', 4, first=1, hit=0.8)
BOMBERS = A('Bomber Bugs', 12, first=5, legend_every=9, target='self', then=bomber)
HUG = use(A('Darkness Hug', 0, spell=(11544, 11590), target='all', windup=3, hit=2.0))
ILYSTIN_BOSS = Boss((ILYSTIN,), (
    P(1.0, TIDES, BULLETS, BOMBERS),
    P(0.6, TIDES, BULLETS, A('Darkness Kiss', 20, first=3, spell=(11543, 11589), target='near', then=darkness_kiss),
      keep=True),
    P(0.2, TIDES, BULLETS, enter=(HUG,), keep=True),
    P(0.1, TIDES, BULLETS, enter=(HUG,), keep=True),
), pull=(yell(373, 'Abominable intruders. Let there be more soldiers for me to fight!'),
         lambda f: f.after(3, lambda f: f.yell(374, 'Soon, you would be consumed by your fear!')),
         lambda f: f.after(6, lambda f: f.yell(375, 'Come here, my little babies! Be careful of the energy discs.'))),
    tick=ilystin_tick)


def origin_set(scale):
    return (A('Fist Slam', 8 * scale, first=3, target='self',
              then=lambda f, u: (lambda lane: f.blast(lane, 6.0, 2.0, 2.0, 7707, stun=1.5))(f.ds.rng.choice(FISTS))),
            A('Laser', 10 * scale, first=5, spell=(7652, 11596), target='random', radius=2.5, windup=1.5, hit=1.2),
            A('Electromagnetic Shield', 15 * scale, first=8, spell=(7608, 11593), target='random', aura=6,
              then=lambda f, u: [f.ring(x, 6.0, 6, 0.5, 7609) for x in u]))


ORIGIN_BOSS = Boss((ORIGIN,), (
    P(1.0, *origin_set(1.0)), P(0.85, *origin_set(0.9)), P(0.70, *origin_set(0.8)),
    P(0.55, *origin_set(0.7)), P(0.30, *origin_set(0.6)),
    P(0.05, enter=(use(A('Electromagnetic Explode', 0, spell=(7671, 11597), target='all', windup=5, hit=3.0)),)),
), pull=(yell(388, 'Someone has broken in. They must die!'),))


def abyss_kill(run, entry, mob, s):
    if entry in QUEEN_GUARDS:
        run.counts['guards'] = run.counts.get('guards', 0) + 1
        if run.counts['guards'] >= QUEEN_KILLS and not run.flags.get('queen'):
            run.flags['queen'] = True
            run.notice('Angry voice: Ill-mannered intruders! Duel with me in the center of the platform!')   # 376
            run.later(10, lambda r: r.spawn('ilystin', ILYSTIN, PLATFORM))
    if entry == ILYSTIN:
        run.later(10, lambda r: r.spawn('origin', ORIGIN, mid(FISTS[1], PLATFORM, 0.15), aggro=True))


ABYSS = Dungeon((26,), (ILYSTIN_BOSS, ORIGIN_BOSS), final=(ORIGIN,), held=(4277, 4188), kill=abyss_kill,
                note='Kill six Dark Phantom Killers / Dark Archers (the gear puzzle is not implemented), Ilystin, '
                     'then the Mechanical Origin wakes.')


# ================================================================================================
# The Insane in Arcadian Forest (map 29)
# ================================================================================================
LENDOERL_FRIEND, LENDOERL, ARKOLIAN, GUARDIANS, ADHERENT, NOVA = 4362, 4354, 4358, (4351, 4352), 4356, 4367
LENDOERL_START = (-642.0, 0.0, 30.0)
LAIR = (-602.0, 13.0, -135.0)                   # Arkolian's spawn (28029)

ARKOLIAN_BOSS = Boss((ARKOLIAN,), (
    P(1.0, A('Flame Bombardment', 5, first=2, target='random', radius=4, windup=1, hit=1.0)),
    P(0.65, A('Evil Stare', 8, first=2, stun=3, aura=3)),
    P(0.25, A('Beast Dance', 8, first=1, target='random', charge=True, stun=2, hit=1.0),
      A('Insane Adherent', 20, first=3, target='self',
        then=lambda f, u: f.summon(ADHERENT, f.around(f.mob['pos'], 10), tag='adherent'))),
))
LENDOERL_CORE = (A('Shadow Strike', 4, first=1, hit=1.0),
                 A('Lunge', 11, first=5, target='random', charge=True, hit=1.2),
                 A('Mind Control', 17, first=9, target='random', stun=6,
                   notice=(0, 'You are being controlled!')))
LENDOERL_BOSS = Boss((LENDOERL,), (
    P(1.0, *LENDOERL_CORE),
    P(0.60, *LENDOERL_CORE, A('Holy Storm', 10, first=2, target='all', windup=1.5, stun=2.5, hit=0.6),
      enter=(mod('holy light', dealt=1.2),)),
    P(0.15, *LENDOERL_CORE, A('Holy Symbol', 5, first=1, target='random', dot=(0.4, 10)), keep=True),
), death=(lambda f: f.run and f.run.spawn('nova', NOVA, f.around(f.mob['pos'], 4), hostile=False),))


def arcadian_start(run):
    run.flags['stage'] = 'idle'
    run.spawn('lendoerl', LENDOERL_FRIEND, LENDOERL_START, hostile=False)


def arcadian_tick(run, s, now):
    if run.flags.get('stage') == 'idle' and run.alive('lendoerl') and run.near(s, LENDOERL_START, 10):
        run.flags['stage'] = 'guardians'
        run.say('lendoerl', 'Danger! Unusual power has been seen on them!')                  # 394
        run.say(GUARDIANS[0], 'Bloooood!')                                                    # 393
        run.say(GUARDIANS[1], 'I... feel... great!!!')                                        # 399


def arcadian_kill(run, entry, mob, s):
    if entry in GUARDIANS and all_dead(run, GUARDIANS) and run.flags.get('stage') in ('idle', 'guardians'):
        run.flags['stage'] = 'walk'
        run.escort('lendoerl', mid(LENDOERL_START, LAIR, 0.85), arrive=lair)
    if entry == ARKOLIAN:
        run.say('lendoerl', "This is... the fragment of Khalin's Hammer. Great Khalin, I, a devout adherent, will get "
                            "your power!")                                                     # 397
        run.later(4, lambda r: r.say('lendoerl', "I feel power in my body. Hahahaha! I'm the god in reality!"))  # 398
        run.later(6, lambda r: (r.spawn('lendoerl_boss', LENDOERL, r.events['lendoerl']['pos'], aggro=True),
                                r.unspawn('lendoerl')))


def lair(run):
    run.say('lendoerl', "Now, let's see the true color of that monster... Then kill him!")    # 395
    run.release(ARKOLIAN, delay=3, then=lambda r: r.say('lendoerl', 'Here it comes! Be ready to beat him!'))  # 396


ARCADIAN = Dungeon((29,), (ARKOLIAN_BOSS, LENDOERL_BOSS), final=(LENDOERL,), held=(ARKOLIAN, LENDOERL, LENDOERL_FRIEND),
                   start=arcadian_start, tick=arcadian_tick, kill=arcadian_kill,
                   note='Walk up to Lendoerl; after the two Guardians he leads to Arkolian, then turns.')


# ================================================================================================
# Flame: Ruin of Vliya Temple / Crazy of Sky-Summit (map 32); normal line 1098-1103, legend 1087-1093
# ================================================================================================
BRAND, TERESA, GUNNAR_RUIN, SWORD = 4647, 4648, 4649, 4654


def swords(f, now):
    if f.hp <= 0.8 and now >= f.state.get('swords_at', 0):
        f.state['swords_at'] = now + 8
        if not f.living('sword'):
            for k in range(4):
                a = k * math.pi / 2
                f.summon(SWORD, (f.mob['pos'][0] + 6 * math.cos(a), f.mob['pos'][1], f.mob['pos'][2] + 6 * math.sin(a)),
                         tag='sword')


BRAND_SET = (A('Flame Charge', 15, first=3, spell=(12472, 12403), target='random', charge=True, hit=1.0, repeat=3, gap=5),
             A('Bloody Contract', 15, first=6, legend_every=10, spell=(12474, 12405), target='self',
               then=lambda f, u: f.stacks('contract', 1, dealt=0.1)))
BRAND_BOSS = Boss((BRAND,), (
    P(1.0, *BRAND_SET),
    P(0.3, *BRAND_SET, A('Deadly Judgment', 40, first=5, target='all', windup=3, hit=2.5), keep=True),
), tick=swords)


def divine_spring(f, units):
    shape = f.ds.rng.choice(('area', 'small', 'big'))
    party = f.party()
    if shape == 'area' and party:
        f.blast(f.ds.rng.choice(party)[1], 7.0, 2.0, 2.0, 12406)
    else:
        f.blast(f.mob['pos'], 5.0 if shape == 'small' else 12.0, 2.0, 2.0, 12408 if shape == 'small' else 12409)


TERESA_SET = (A('Divine Arrow', 2.5, first=1, spell=(12480, 12402), hit=1.2),
              A('Divine Spring', 8, first=4, target='self', then=divine_spring))
TERESA_BOSS = Boss((TERESA,), (
    P(1.0, *TERESA_SET),
    P(0.8, *TERESA_SET, A('Holy Fire of Judgment', 6, first=2, spell=(12482, 12407), target='random', dot=(0.5, 7)),
      keep=True),
))


def gunnar_buff(f, units):
    kind = f.ds.rng.choice(('immobilizing', 'erosion', 'disability'))
    if kind == 'erosion':
        f.mod('erosion', 15, dealt=1.15)
        f.ds.aura(f.guid, f.guid, 12493 if not f.legend else 12412, 15, hostile=False)
    elif kind == 'disability':
        f.mod('disability', 15, haste=1.25)


GUNNAR_SET = (A('Buff', 25, first=4, target='self', then=gunnar_buff),
              A('Soul Extraction', 7, first=2, legend_every=9, spell=(12541, 12517), target='near', stun=1, hit=0.5))
PENETRATE = A('Sword Penetrate', 11, first=6, spell=(12500, 12453), target='near', hit=1.4)
LIGHTNING_FLAME = A('Lightning Flame', 45, first=5, target='all', windup=2, hit=1.2)
GUNNAR_RUIN_BOSS = Boss((GUNNAR_RUIN,), (
    P(1.0, *GUNNAR_SET, PENETRATE),
    P(0.8, *GUNNAR_SET, PENETRATE, LIGHTNING_FLAME, keep=True),
    P(0.3, *GUNNAR_SET, LIGHTNING_FLAME,
      A('Flame Storm', 4, first=1, spell=12116, target='random',
        then=lambda f, u: [f.ground(f.pos_of(x), 4.0, 6, 0.5, 12117) for x in u if f.pos_of(x)]), keep=True),
))

RUIN = Dungeon((32,), (BRAND_BOSS, TERESA_BOSS, GUNNAR_RUIN_BOSS), final=(GUNNAR_RUIN,),
               note="Roku's harp puzzle is not implemented (no Roku in this map's spawns).")


# ================================================================================================
# Flame: Fate of Collapse (map 33)
# ================================================================================================
SYDELL, NED, RYTON_33, GUNNAR_NPC = 4625, 4626, (-245.0, -10.0, 148.0), 4812
SKELETON, SPIDER, EYE = 4650, 4651, 4652
SYDELL_SPOT, NED_SPOT = (-281.0, -12.0, 190.0), (-198.0, -17.0, 162.0)

SYDELL_SET = (A('Earth Strike', 5, first=2, hit=1.2),
              A('Stone Strike', 8.5, first=4, spell=(0, 12462), target='near', hit=1.2))
SYDELL_BOSS = Boss((SYDELL,), (
    P(1.0, *SYDELL_SET),
    P(0.8, *SYDELL_SET, A('Deadly Poison', 13, first=3, target='random', dot=(0.4, 10)), keep=True),
    P(0.3, *SYDELL_SET, A('Power Strike', 13, first=3, hit=2.5), keep=True),
))
NED_CORE = (A('Lethargy', 7, first=3, spell=(12507, 12421), target='all',
              notice=(0, "You'll be consumed by your nightmare after 1 sec."),
              then=lambda f, u: f.moved_check(1.5, 1.5, 12507)),
            A('Decapitate', 23, first=8, spell=(12506, 12420), hit=2.0,
              then=lambda f, u: f.after(0.5, lambda f: f.use(A('Fist Strike', 0, hit=1.0)))))
SWEVEN_NED = A('Fervent Sweven', 11, first=3, spell=(12509, 12423), target='near', hit=1.2)
NED_BOSS = Boss((NED,), (
    P(1.0, *NED_CORE, A('Mangle', 13, first=5, spell=(12511, 12427), hit=1.3,
                        then=lambda f, u: f.after(0.5, lambda f: f.use(A('Fist Strike', 0, hit=1.0))))),
    P(0.7, *NED_CORE, SWEVEN_NED, keep=True),
    P(0.3, *NED_CORE, A('Fervent Sweven', 10, first=2, spell=(12509, 12423), target='near', hit=1.2,
                        repeat=2, gap=1.0), keep=True),
))


def fate_pack(run, s, centre, entries):
    run.flags['pack_left'] = len(entries)
    ds = scripts_of(s)
    for entry in entries:
        g = ds.summon(entry, ds.around(centre, 6), aggro=False)
        if g is not None:
            s.gameplay.creatures[g]['pack'] = True


def fate_tick(run, s, now):
    if not run.flags.get('stage') and run.near(s, RYTON_33, 10):
        run.flags['stage'] = 'pack1'
        spot = mid(RYTON_33, SYDELL_SPOT, 0.4)
        run.spawn('gunnar', GUNNAR_NPC, spot, hostile=False)
        run.say('gunnar', 'You will never take it from me!')                                   # 464
        fate_pack(run, s, mid(RYTON_33, SYDELL_SPOT, 0.5), (SKELETON, SKELETON, SPIDER, SPIDER))
        run.escort('gunnar', SYDELL_SPOT, speed=4.0)


def fate_kill(run, entry, mob, s):
    if mob.get('pack'):
        run.flags['pack_left'] -= 1
        if run.flags['pack_left'] > 0:
            return
        if run.flags.get('stage') == 'pack1':
            run.flags['stage'] = 'sydell'
            run.say('gunnar', 'Sydell... Blood of Rascasath... Sleep no more! Rise, rise and taste life once more!')   # 474
            run.release(SYDELL, delay=3)
            run.escort('gunnar', mid(SYDELL_SPOT, NED_SPOT, 0.5), speed=4.0)
        elif run.flags.get('stage') == 'pack2':
            run.flags['stage'] = 'ned'
            run.say('gunnar', "Ned... Such a loyal knight. I call upon your service once more; awake!")   # 475
            run.release(NED, delay=3)
            run.later(5, lambda r: r.say('gunnar', 'Ned, hear me! Kill these enemies of the Abbey! Kill them in my name!'))  # 476
            run.later(10, lambda r: r.unspawn('gunnar'))
    if entry == SYDELL:
        run.flags['stage'] = 'pack2'
        run.say('gunnar', 'You will never take it from me!')                                   # 464
        fate_pack(run, s, mid(SYDELL_SPOT, NED_SPOT, 0.5), (SKELETON, SKELETON, SKELETON, SPIDER, SPIDER, EYE, EYE))


FATE = Dungeon((33,), (SYDELL_BOSS, NED_BOSS), final=(NED,), held=(SYDELL, NED), tick=fate_tick, kill=fate_kill,
               note='Walk up to Ryton: Gunnar-Thyne runs ahead, raising a pack, Sydell, a bigger pack, then Ned.')


# ================================================================================================
# Flame: Khalin's Rebirth (map 34)
# ================================================================================================
SHADOW_PRINCE, USNEMOR, JAMNYSAE, GALAND, GUNNAR_KHALIN = 4727, 4746, 4768, 4782, 4815
MYRST = (95.0, 43.0, 605.0)
SUMMONING = (52.0, 46.0, 609.0)               # where the lords stand in the spawn table (4808-4812)


def prince_shield(f, units):
    magic = f.ds.rng.random() < 0.5
    f.mod('shield', 8, **({'taken_spell': 0.2} if magic else {'taken_melee': 0.2}))
    f.ds.aura(f.guid, f.guid, 12616, 8, hostile=False)


PRINCE_SET = (A('Crazy Dance', 12, first=4, spell=(12616, 12669), target='self', radius=8, hit=0.8),)
PRINCE_BOSS = Boss((SHADOW_PRINCE,), (
    P(1.0, A('Shield', 12, first=2, target='self', then=prince_shield), *PRINCE_SET),
    P(0.7, A('Shield', 12, target='self', then=prince_shield), *PRINCE_SET,
      A('Evil Burn', 9, first=2, spell=(12623, 12676), target='random', dot=(0.4, 6)), keep=True),
    P(0.3, A('Shield', 10, first=1, target='self', then=prince_shield),
      A('Crazy Dance', 10, first=3, spell=(12616, 12669), target='self', radius=8, hit=0.8),
      A('Evil Burn', 7, first=2, spell=(12623, 12676), target='random', dot=(0.4, 6)),
      A('Evil Shock', 16, first=5, spell=(12621, 12674), target='all', windup=1, hit=1.5)),
))
STORM = A('Spirit Storm', 8, first=3, spell=(12739, 12806), target='all', stun=1, hit=0.6)
USNEMOR_BOSS = Boss((USNEMOR,), (
    P(1.0, STORM, A('Spirit Arrow', 12, first=5, spell=(12740, 12807), target='near', hit=1.4)),
    P(0.7, STORM, A('Spirit Arrow Rain', 12, first=3, spell=(12743, 12810), target='random', radius=6, windup=2, hit=1.2),
      A('Spirit Explosion', 18, first=7, spell=(12742, 12809), target='random', hit=1.0, aura=6), keep=True),
    P(0.3, STORM, A('Spirit Shock', 12, first=2, spell=(12741, 12808), target='all', aura=8), keep=True),
), pull=(yell(479, 'Let the hunt begin!'),))


def agony(f, units):
    for u in units:
        pos = f.pos_of(u)
        if pos is not None and not any(o != u and math.dist(p, pos) <= 3 for o, p, _b in f.party()):
            for k in range(1, 5):
                f.after(2 * k, lambda f, u=u: f.hurt(u, 0.6, 12643))


JAM_SET = (A('War Stomp', 4, first=2, spell=(12631, 12693), target='self', radius=6, hit=0.6),
           A('Dark Forces', 30, first=8, spell=(12630, 12692), target='self', mod=('dark forces', dict(dealt=1.3, haste=1.3), 15)))
JAMNYSAE_BOSS = Boss((JAMNYSAE,), (
    P(1.0, *JAM_SET),
    P(0.8, *JAM_SET, A('Beast Charge', 5, first=1, spell=(12632, 12694), target='random', charge=True, hit=1.0),
      A('Curse of Agony', 7, first=3, spell=(12643, 12698), target='random', aura=8, then=agony), keep=True),
))
RAGES = (yell(477, "Elementals, follow your master's order: Devastate the invaders!"), adds(4783, 1, 8), adds(4784, 1, 8))
GALAND_SET = (A('Lightning Ball', 2.5, first=1, spell=4012, hit=0.8),
              A('Rain of Flame', 12, first=4, spell=(12602, 12725), target='random', radius=5, windup=2, hit=1.2),
              A('Endless Flame', 25, first=8, spell=(12608, 12731), target='random', aura=6,
                then=lambda f, u: [f.ring(x, 10.0, 6, 0.8, 12610) for x in u]))
GALAND_BOSS = Boss((GALAND,), (
    P(1.0, *GALAND_SET),
    *[P(x, *GALAND_SET, enter=RAGES, keep=True) for x in (0.85, 0.65, 0.40, 0.15)],
))
METEOR = A('Meteor', 12, first=4, spell=12498, target='random', radius=5, windup=2, hit=1.5)
GUNNAR_KHALIN_BOSS = Boss((GUNNAR_KHALIN,), (
    P(1.0, A('Soul Extraction', 7, first=2, target='near', stun=1, hit=0.5), METEOR),
    P(0.7, A('Soul Extraction', 15, first=2, target='random', stun=1, hit=0.5, repeat=3, gap=0.3), METEOR,
      A('Hellfire', 30, first=6, target='all', windup=2, hit=1.2),
      enter=(yell(481, 'Die! Reckless mortals!'), mod('transformed', dealt=1.2))),
    P(0.3, A('Soul Extraction', 15, first=2, target='random', stun=1, hit=0.5, repeat=3, gap=0.3), METEOR,
      A('Hellfire', 9, first=2, target='all', windup=2, hit=1.2),
      A("Evil's Judgment", 18, first=5, hit=2.5),
      enter=(mod('blood absorb', taken=0.7),), keep=True),
), pull=(yell(480, 'You dare challenge my godly power?!'),))


def khalin_tick(run, s, now):
    if not run.flags.get('order') and run.near(s, MYRST, 15):
        order = [SHADOW_PRINCE, USNEMOR, JAMNYSAE, GALAND]
        run.rng.shuffle(order)
        run.flags['order'] = order
        run.flags['next'] = 0
        khalin_next(run)


def khalin_next(run):
    order, i = run.flags['order'], run.flags['next']
    entry = order[i] if i < len(order) else GUNNAR_KHALIN
    run.later(3, lambda r: r.spawn(f'lord{i}', entry, SUMMONING, aggro=True))


def khalin_kill(run, entry, mob, s):
    if entry in (SHADOW_PRINCE, USNEMOR, JAMNYSAE, GALAND) and run.flags.get('order'):
        run.flags['next'] += 1
        run.later(5, khalin_next)


KHALIN = Dungeon((34,), (PRINCE_BOSS, USNEMOR_BOSS, JAMNYSAE_BOSS, GALAND_BOSS, GUNNAR_KHALIN_BOSS),
                 final=(GUNNAR_KHALIN,), held=(SHADOW_PRINCE, 4808, 4809, 4810, 4811, 4812),
                 tick=khalin_tick, kill=khalin_kill,
                 note='Walk up to Myrst: the four demon lords come one at a time in a random order, then Gunnar-Thyne.')


# ================================================================================================
# The Field Trials (map 31): one class trial per mentor
# ================================================================================================
ARENA_CENTRE = (-860.0, 85.0, 35.0)
WIZARD, CORRUPTOR = 4441, 4461
TRIALS = {   # mentor spawn -> (trial boss, mentor position)
    'mage': (4460, (-906.0, 85.0, 97.0)),            # Liu Zhong
    'martial': (4464, (-905.0, 85.0, -28.0)),        # Lu Hou
    'archer': (4447, (-866.0, 85.0, 104.0)),         # Xu Hanchen
    'battle': (4430, (-818.0, 85.0, -30.0)),         # Wei Wei
    'guard': (4414, (-817.0, 85.0, 95.0)),           # Lu Gong
}

RABBIT_GOD = Boss((4460,), (
    P(1.0, A('Fervent Sweven', 8, first=3, spell=12336, target='random', hit=1.0),
      A('Demolition Rabbits', 6, first=1, target='self',
        then=lambda f, u: [f.summon(4448, f.around(f.mob['pos'], 15), ttl=40, tag='rabbit') for _ in range(2)])),))
THUNDER_WARRIOR = Boss((4464,), (
    P(1.0, A('Tiger Claw Strike', 5, first=2, spell=5597, hit=1.2),
      A('Holy Fire', 9, first=4, target='random', dot=(0.4, 6))),
    P(0.7, A('Tiger Claw Strike', 5, spell=5597, hit=1.2), A('Holy Fire', 9, target='random', dot=(0.4, 6)),
      enter=tuple(lambda f, e=e, sid=sid, n=n: (f.yell(sid, f"Come to life, Warrior's {n}. And defeat this tiny enemy!"),
                                                 f.summon(e, f.around(f.mob['pos'], 6), tag='spirit'))
                  for e, sid, n in ((4440, 432, 'Fire'), (4439, 433, 'Wind'), (4438, 434, 'Water'), (4437, 435, 'Wood'))),
      keep=True),
    P(0.5, A('Tiger Claw Strike', 5, spell=5597, hit=1.2), A('Holy Fire', 9, target='random', dot=(0.4, 6)),
      A('Divine Light', 20, first=2, spell=5507, target='self', windup=4, interruptible=True, heal=0.2), keep=True),
))
BERSERKER = Boss((4447,), (P(1.0, A('Crystal Ice Strike', 6, first=2, hit=1.2, aura=4)),))
THUNDER_SOUL = Boss((4430,), (
    P(1.0, A('Swift Strike', 4, first=1, hit=1.2), A('Withering Harm', 12, first=3, aura=10),
      A('Plague Erosion', 15, first=6, aura=15, hit=0.4)),), pull=(yell(449, "I'm angry! I will drink your blood!"),))
TRAITOR = Boss((4414,), (
    P(1.0, A('Strike', 5, first=2, hit=1.0)),
    P(0.2, A('Strike', 5, hit=1.0), enter=(mod('absolute disability', dealt=2.0, haste=3.0),), keep=True),
), pull=(adds(4415, 3, 6),))
CORRUPTOR_BOSS = Boss((CORRUPTOR,), (P(1.0, A('Shadow Strike', 5, first=2, spell=5823, hit=1.2)),))


def trials_tick(run, s, now):
    for name, (boss, spot) in TRIALS.items():
        if not run.flags.get(name) and run.near(s, spot, 6):
            run.flags[name] = True
            centre = mid(spot, ARENA_CENTRE, 0.25)
            run.spawn(f'trial-{name}', boss, centre, aggro=True)
    if not run.flags.get('corruptor') and run.near(s, (-950.0, 84.0, 35.0), 25):
        run.flags['corruptor'] = True
        run.say(CORRUPTOR, 'Wizard, sir... how long do I have to wait to get the power?', SAY)            # 451
        run.later(3, lambda r: r.say(WIZARD, 'Wizard: Soon... Soon, wait one more minute!', SAY))         # 452
        run.later(6, lambda r: r.say(WIZARD, 'Wizard: Yes, my lord! 10 seconds later, you will become evil!', SAY))  # 454
        run.later(16, lambda r: r.say(CORRUPTOR, 'Corruptor: This... is... EVIL! Hmm? A strange visitor!'))       # 455
        run.later(19, lambda r: r.say(CORRUPTOR, 'Corruptor: Wonderful! You are my first prey!'))                # 456


def trials_start(run):
    for s in run.sessions():
        for guid, mob in s.gameplay.creatures.items():
            if mob.get('entry') == CORRUPTOR:
                mob['passive'] = True


FIELD_TRIALS = Dungeon((31,), (RABBIT_GOD, THUNDER_WARRIOR, BERSERKER, THUNDER_SOUL, TRAITOR, CORRUPTOR_BOSS),
                       final=tuple(b for b, _ in TRIALS.values()) + (CORRUPTOR,), tick=trials_tick,
                       note='Walk up to a mentor to start that trial. The healer trial (NPC team-mates to keep '
                            'alive) is not implemented: creatures cannot fight on the party\'s side yet.')


# ================================================================================================
# Pirate Island (map 100)
# ================================================================================================
CAPTAIN = Boss((503411,), (
    P(1.0, A('Snuff Strike', 8, first=2, hit=1.0, aura=8),
      A('Pounding Glow', 10, first=5, spell=2530, target='self', radius=5, windup=1.5, hit=1.2)),))
PIRATE_ISLAND = Dungeon((100,), (CAPTAIN,), final=(503411,))


# ================================================================================================
ALL = (KNAHSWAHS, RELICS_KEY, ERISTAR, LOWER_CITY, PALACE, EIDOLON, ZIGGURAT, ABYSS, ARCADIAN, RUIN, FATE, KHALIN,
       FIELD_TRIALS, PIRATE_ISLAND)
DUNGEONS = {m: d for d in ALL for m in d.maps}
BOSSES = {e: b for d in ALL for b in d.bosses for e in b.entries}

# Guide content left out, and why (also in docs/GAMEPLAY.md "Dungeon scripts").
NOT_DONE = {
    "Eidolon's Horizon: Lamiyt": 'replaces Wethvive only for a legend weapon quest item we do not track',
    'Arcadian Forest: Qiu Yuelan': 'a quest-gated hidden legend boss (Old Woman swap)',
    'Abyss of Limitless Gears: gear puzzle and switches': 'levers are static objects with no use packet found yet',
    'Flame: Ruin of Vliya Temple: Roku harp puzzle': 'no Roku creature in the map data',
    'Field Trials: Trial of Water Elemental (healer)': 'needs NPC team-mates that fight beside the player',
    'Eristar Temple: Mind Contaminated path': 'the cursed area has no trigger data',
}
