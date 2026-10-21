"""Creature spells and kits from tables.bin -> creature_spells.json (beside gameplay.json).

What the data says [C data / I data]:
  - spell_new skill line 18 (col 2, skillset col 1 = 0) is the creatures' own spell pool: 134
    rows such as Knockdown (stun), Bite, Howling, Poison Teeth, Spider Net, Cure II, Area Cure,
    Thunder Clap, Shadow Curse, Hurricane, Dragon Howl. No class kit, item or talent uses them.
    Their effects are ordinary spell_effect rows (spell_data.py reads the same columns).
  - creature_proto col 3 is the creature's rank [I data]: 0 normal, 1 rare/named (Sharp Teeth
    King, Bloody Tusk), 2 elite (all Knahswahs Jail trash, Human Prisoner Capo), 3 [U], 4 boss
    (Executioner of Knahswahs, Ariel, Hathraad, Kermode, Alr-Rahjil), 5 world boss (The One,
    Anataavian).
  - creature_proto col 59 names the creature's combat script in the APK `scripts` table (Capo:
    654 human_prisoner_capo_combat.graphml) and col 56..60 its other scripts. The .graphml files
    were never shipped, and nothing else links a creature to a spell: no creature_proto column
    holds line-18 spell ids, creature_skill / creature_ai hold three test rows each.

So which creature casts what is [I], chosen here once and written to the JSON:
  - family by name (FAMILIES, first match): wolves bite and howl, spiders poison and web,
    casters curse and heal, golems strike and clap, undead scream and curse, and so on; the
    `humanoid` family (prisoners, bandits, guards, orcs, goblins...) knocks down and cuts.
    Names matching no family keep plain melee, unless they are rare or better (then humanoid).
  - kit size by rank: normal 1 spell from level 3, rare and elite 2, boss and world boss 4, a
    boss kit always holding an area spell and a stun (Thunder Clap / Knockdown added if the
    family has none).
  - rank by level: of a spell's numbered ranks ("Bite VII", "Bite IX") the one whose numeral
    is nearest level / 5; the runtime scales values to the creature's level anyway
    (creature_spells.py).
"""
import argparse
import re
from pathlib import Path

from .assets import parse_ftable, read_gbmp_zip_entry
from .game_data import write_json
from .spell_data import TRIGGERS, _effect, _spell

CREATURE_LINE = 18
RANK_NORMAL, RANK_RARE, RANK_ELITE, RANK_BOSS, RANK_WORLD_BOSS = 0, 1, 2, 4, 5
BOSS_RANKS = {RANK_BOSS, RANK_WORLD_BOSS}
KIT_SIZE = {RANK_NORMAL: 1, RANK_RARE: 2, RANK_ELITE: 2, 3: 2, RANK_BOSS: 4, RANK_WORLD_BOSS: 4}
MIN_LEVEL = 3                   # [I] level-1/2 critters keep plain melee
LEVELS_PER_RANK = 5             # [I] "Bite VII" is a level-35 bite
# Pool rows that are halves of a scripted pair or have no use on their own.
SKIP = re.compile(r'\((self|absorb|2|trigger|sp|real)\)|invincib|taunt|immoderate|need ymmom|yddad|'
                  r'water dungeon|lift up|sacrifice|blood sacrifice|dodge up|wind combo|stomach|'
                  r'broken heart|insanity|spite|pain$', re.I)
FAMILIES = (
    ('canine', r'wolf|hound|dog|jackal|hyena|coyote|fox|warg', ('Bite', 'Howling', 'Laniate')),
    ('spider', r'spider|weaver|scorpion|insect|beetle|mantis|wasp|bug', ('Poison teeth', 'Spider net', 'Poison strike')),
    ('serpent', r'snake|serpent|lizard|crocodile|basilisk|naga|viper|saur', ('Poison teeth', 'Tail lash', "Lizardman's fury")),
    ('beast', r'bear|boar|tiger|lion|panther|cat\b|ape|gorilla|beast|tusk|rhino|yak|bull|ox\b|smasher',
     ('Crush', 'Roar', 'Laniate', 'Rampage')),
    ('bird', r'harpy|bird|eagle|hawk|vulture|owl|raven|crow|griffin', ('Harpy shriek', 'Blow dust', 'Hurricane')),
    ('shell', r'crab|turtle|tortoise|lobster|clam|shell', ('Huge pliers', 'Tortoise shell defence', 'Crush')),
    ('dragon', r'dragon|drake|wyrm|wyvern', ('Erupt fire (Dragon)', 'Dragon howl', 'Tail lash')),
    ('golem', r'golem|elemental|stone|rock|earth|construct|statue|gargoyle|giant',
     ('Stone strike', 'Crush', 'Thunder clap')),
    ('undead', r'undead|skeleton|zombie|ghoul|ghost|spirit|bone|lich|wraith|corpse|dead|mummy|banshee|'
               r'spectre|specter|soul|shade|rotten|plague', ('Death scream', 'Murrain transmit', 'Evil curse', 'Shadow curse')),
    ('water', r'water|wave|\bsea\b|ocean|naiad|murloc|fish|tide|siren', ('Water strike', 'Freezing attack', 'Fish dive strike')),
    ('fire', r'fire|flame|blaze|ember|lava|magma|inferno|\bimp\b|burn', ('Fire strike', 'Ignite', 'Fire bomb')),
    ('frost', r'\bice\b|frost|snow|winter|frozen', ('Freezing attack', 'Water strike', 'Chained')),
    ('storm', r'storm|thunder|lightning|wind|cloud', ('Bolt strike', 'Storm strike', 'Thunder clap', 'Hurricane')),
    ('caster', r'mage|shaman|witch|priest|cult|sorcer|warlock|necro|druid|apprentice|acolyte|wizard|oracle|'
               r'prophet|seer|healer|medic|hex|magus|archon|summoner', ('Shadow curse', 'Cure', 'Ignite', 'Area cure')),
    ('humanoid', r'human|orc|elf|goblin|bandit|rogue|prisoner|guard|soldier|knight|pirate|thief|warrior|'
                 r'executioner|captain|capo|brute|thug|mercenary|raider|hunter|assassin|scout|dwarf|troll|'
                 r'kobold|gnoll|sailor|jailer|bandit|outlaw|brigand|deserter|smuggler|sentry|champion|lord|king',
     ('Knock down', 'Cut wound', 'Crack knee (1)', 'Shield attack')),
)
FALLBACK = 'humanoid'
AREA_STEM, STUN_STEM = 'Thunder clap', 'Knock down'
ROMAN = {'I': 1, 'V': 5, 'X': 10, 'L': 50}


def roman(text):
    total = 0
    for a, b in zip(text, text[1:] + ' '):
        v = ROMAN[a]
        total += -v if b in ROMAN and ROMAN[b] > v else v
    return total


def stem_rank(name):
    """'Bite VII (Attack)' -> ('Bite (Attack)', 7); 'Knock down' -> ('Knock down', 0)."""
    m = re.search(r'\s+([IVXL]+)\b', name)
    if not m:
        return name.strip(), 0
    return re.sub(r'\s+', ' ', (name[:m.start()] + name[m.end():])).strip(), roman(m.group(1))


def family(name, rank):
    for fam, pattern, stems in FAMILIES:
        if re.search(pattern, name, re.I):
            return fam, stems
    if rank >= RANK_RARE:
        return FALLBACK, dict((f, s) for f, _p, s in FAMILIES)[FALLBACK]
    return None, ()


def pool(spells):
    """stem -> [(rank numeral, spell id)] of the usable line-18 spells."""
    out = {}
    for row in spells.values():
        if row['1'] != 0 or row['2'] != CREATURE_LINE or not row['33'] or SKIP.search(row['3']):
            continue
        stem, rank = stem_rank(row['3'])
        out.setdefault(stem.lower(), []).append((rank, row['id']))
    return out


def pick(ranks, level):
    want = level / LEVELS_PER_RANK
    return min(ranks, key=lambda r: (abs((r[0] or want) - want), r[1]))[1]


def kit_for(template_raw, name, stems_pool):
    level = int(template_raw.get('4', 1) or 1)
    rank = int(template_raw.get('3', 0) or 0)
    if level < MIN_LEVEL and rank < RANK_RARE:
        return None, []
    fam, stems = family(name, rank)
    if fam is None:
        return None, []
    stems = list(stems)
    if rank in BOSS_RANKS:
        if AREA_STEM not in stems:
            stems.insert(2, AREA_STEM)
        if STUN_STEM not in stems:
            stems.insert(1, STUN_STEM)
    kit = []
    for stem in stems:
        key = stem.lower()
        ranks = stems_pool.get(key) or next((v for k, v in sorted(stems_pool.items()) if k.startswith(key + ' ')), None)
        if ranks and len(kit) < KIT_SIZE.get(rank, 1):
            kit.append(pick(ranks, level))
    return fam, kit


def build_creature_spells(assets, creatures=None):
    root = Path(assets)
    def table(name):
        return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    spells = {r['id']: r for r in table('spell_new')}
    effects = {r['id']: r for r in table('spell_effect')}
    names = {r['id']: r['1'] for r in table('String_Spell_en')}
    visuals = {r['id'] for r in table('c_spellvisual')}
    if creatures is None:
        cnames = {r['id']: r['1'] for r in table('String_Creature_en')}
        creatures = [dict(id=r['id'], name=cnames.get(r['1'], ''), raw={str(k): v for k, v in r.items()})
                     for r in table('creature_proto')]
    stems_pool = pool(spells)
    kits, families = {}, {}
    for c in creatures:
        raw = c.get('raw') or {}
        if int(raw.get('6', 0) or 0) == 1:          # friendly NPCs never fight
            continue
        fam, kit = kit_for(raw, c.get('name', ''), stems_pool)
        if kit:
            kits[str(c['id'])] = kit
            families[str(c['id'])] = fam
    wanted = {s for kit in kits.values() for s in kit}
    frontier = set(wanted)
    while frontier:                                  # spells named by trigger effects
        found = set()
        for sid in frontier:
            for col in ('33', '34', '35'):
                e = effects.get(spells[sid][col])
                if e and e['7'] in TRIGGERS and e['11'] in spells and e['11'] not in wanted:
                    found.add(e['11'])
        wanted |= found
        frontier = found
    out = {str(s): _spell(spells[s], names, visuals) for s in sorted(wanted)}
    used = {e for s in out.values() for e in s['effects']}
    return dict(spells=out, effects={str(e): _effect(effects[e]) for e in sorted(used) if e in effects},
                kits=kits, families=families)


def main():
    import json
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--assets', required=True, help='the client ONHMAssets folder (tables.bin)')
    parser.add_argument('--gameplay', help='gameplay.json, for the creature names and raw rows')
    parser.add_argument('--out', required=True, help='path of creature_spells.json')
    args = parser.parse_args()
    creatures = json.loads(Path(args.gameplay).read_text())['creatures'] if args.gameplay else None
    data = build_creature_spells(args.assets, creatures)
    write_json(Path(args.out), data)
    print(f"Creature spells: {len(data['spells'])} spells, {len(data['kits'])} creatures with a kit")


if __name__ == '__main__':
    main()
