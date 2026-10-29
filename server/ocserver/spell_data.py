"""Class spells, spell effects and talent trees from tables.bin -> skills.json (beside gameplay.json).

Column meanings are [C] where a client reader was found, else [I] from the data itself:

spell_new (SpellPrototype, 56 columns packed in order; SpellPrototype::SpellPrototype
@0x100bbfd24 walks the same type string):
  1  skillset (Spell_Skillset id; character_class cols 3..5)                       [C] _GetClassData
  2  skill line: the live kit is 1001..1015 (one per tree), the 168..182 lines are an
     older kit with the same names                                                 [I]
  5 / 7  String_Spell name / description ids        [C] DlgSpellDesc::ShowSpellInfo @0x1002befbc
  6  rank (+0x30)                                    [C] Hero::ReplaceLowLevelSpell @0x100115a68
  12 required equip slot (-1 none), 13 item class, 14 subclass mask  [C] Hero::CanCast @0x10011477c
  16 cast time ms (+0x6c, shown / 1000)              [C] ShowSpellInfo
  17 cooldown ms (+0x70, shown / (1 + haste))        [C] ShowSpellInfo
  20 / 21 f32 min / max range                        [C] CanCast (0x800a), ShowSpellInfo
  25 map-type mask that forbids the cast (0x8013)    [C] CanCast
  26 c_spellvisual id                                [I] (gameplay.json visual_id)
  27 cooldown category (+0x98)                       [C] CCoolDownMgr::GetCoolDownSpell @0x1000f8224
  28 global cooldown ms (+0x9c, 0 = ignores the GCD) [C] GetCoolDownSpell
  29 spell line = first rank id (+0xa0)              [C] ReplaceLowLevelSpell
  30 cast target type (+0xa4, SpellCastTargetType: 0 none, 1 enemy, 4 friend, 5 corpse,
     6 other friend, 8 [U], 10 needs target)         [C] CanCast / CheckCastTarget @0x1000f9e74
  31 / 32 aura duration / tick period ms             [I] Fireball 3 ticks x 2 = "6 in 6 sec"
  33..35 spell_effect ids                            [I] descriptions match the values
  39 f32 missile speed                               [C] SpellGo -> MissileEffect
  40 power type 1 mana, 2 morale, 3 vigor; 41 cost (+0xd0, shown)  [C] ShowSpellInfo; type [I]
  43 attribute flags (+0xd8: 0x10 combat-only check, bit 3 skips weapon check)    [C] CanCast
  44..47 spell group masks matched by talent modifiers: group g (the APK's spell_group ids,
     "Fire Spells", "Rapid Healing", ...) is bit g-1 of the 128 bits col44 | col45<<32 |
     col46<<64 | col47<<96 (`mask`)                                                [I data]

spell_effect (24 columns): 4 affect type (spell_affect_type: 1 self, 2 single enemy, 3 front
arc, 4 area around caster, 6 single friend, 7 chain, 9 chain friend, 11 area party, 13 friend
corpse, 14 area around target), 5 f32 radius in cm (500 = "5 meters"), 6 0 immediate / 1 aura,
7 effect type (immediate: 1 damage, 3 heal, 9 trigger spell, 23/27/28 main/off/ranged weapon
damage with misc = weapon %, ...; aura: spell_aura_sub id), 8 school, 9 base value, 10 random
range (value = base + rand(0..col10): "20 to 30" = 20 + 10), 11 misc (weapon %, trigger
spell, modifier op), 22 designer label. All [I]: no client reader (effects are server side).

spell_talent (Spell_Talent, 42 columns): 1 tier, 2 column (slot = (tier-1)*3 + column-1,
[C] DlgTalent::_GetTalentTree @0x1002fe64c), 3 tree skillset [C] (HandleTalentActiveResp
@0x10006d940), 4 points required in the tree [C], 5..7 prerequisite talents (each must be at
max rank) [C], 8 max rank [C] (tag_TalentData::SetData @0x1002ff444, CheckActive @0x1002fe830),
9 + 5*k the spell of rank k+1 [I], 34 icon, 35 String_Talent name [C].
"""
import argparse
from pathlib import Path

from .assets import parse_ftable, read_gbmp_zip_entry
from .game_data import write_json

TRIGGERS = {9, 15, 30, 37}       # [I] immediate 9 / 30, aura 15 / 37 name another spell in misc


def _effect(row):
    return dict(affect=row['4'], radius=round(row['5'] / 100, 2), aura=row['6'], type=row['7'],
                school=row['8'], base=row['9'], rand=row['10'], misc=row['11'], label=row['22'])


def group_mask(row):
    """spell_new col 44..47 as one 128-bit spell-group mask (bit g-1 = spell_group g)."""
    return sum(int(row.get(str(44 + i)) or 0) << (32 * i) for i in range(4))


def _spell(row, names, visuals):
    return dict(id=row['id'], name=names.get(row['5'], row['3']), rank=row['6'], line=row['29'] or row['id'],
                category=row['27'], skillset=row['1'], skill_line=row['2'], cast=row['16'],
                cooldown=row['17'], gcd=row['28'], target=row['30'], aura_ms=row['31'],
                period=row['32'], power=row['40'], cost=row['41'], min_range=row['20'],
                range=row['21'], speed=row['39'], visual=row['26'] if row['26'] in visuals else 0,
                mask=group_mask(row), mask2=0, flags=row['43'], equip=row['12'],
                stacks=row['52'], interrupt=row['24'],
                effects=[row[c] for c in ('33', '34', '35') if row[c]])


def build_skill_data(assets):
    root = Path(assets)
    def table(name):
        return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    spells = {r['id']: r for r in table('spell_new')}
    effects = {r['id']: r for r in table('spell_effect')}
    names = {r['id']: r['1'] for r in table('String_Spell_en')}
    talent_names = {r['id']: r['1'] for r in table('String_Talent_en')}
    visuals = {r['id'] for r in table('c_spellvisual')}
    classes, talents, wanted = {}, [], {5}
    for klass in table('character_class'):
        trees = [klass['3'], klass['4']]          # [C] DlgTalent::_GetClassData: two talent pages
        tree_talents = [r for r in table('spell_talent') if r['3'] in trees]
        lines = {}
        for t in tree_talents:
            ranks = [t[str(9 + 5 * k)] for k in range(t['8']) if t[str(9 + 5 * k)] in spells]
            talents.append(dict(id=t['id'], tree=t['3'], tier=t['1'], column=t['2'], req=t['4'],
                                prereq=[t[c] for c in ('5', '6', '7') if t[c]], max_rank=t['8'],
                                ranks=ranks, name=talent_names.get(t['35'], '')))
            wanted.update(ranks)
        # [I] The live kit = the skill lines of the talent-taught active spells of each tree.
        live = {(spells[s]['1'], spells[s]['2']) for t in talents if t['tree'] in trees
                for s in t['ranks'] if spells[s]['1'] in trees}
        for row in spells.values():
            if (row['1'], row['2']) in live:
                lines.setdefault(row['29'] or row['id'], []).append(row)
                wanted.add(row['id'])
        taught = {t['ranks'][0]: t['id'] for t in talents if t['tree'] in trees and t['ranks']}
        classes[str(klass['id'])] = dict(
            trees=trees, skillsets=[klass['3'], klass['4'], klass['5']],
            lines=[dict(line=line, tree=rows[0]['1'], talent=taught.get(line, 0),
                        ranks=[r['id'] for r in sorted(rows, key=lambda r: r['6'])])
                   for line, rows in sorted(lines.items())])
    # Use spells of consumables (items col 1 == 0, use spell col 58 [I data]): potions, food,
    # scrolls; consumables.py casts them from the bag and party bots drink the potions.
    item_spells = {}
    for item in table('items'):
        use = int(item.get('58') or 0)
        if int(item.get('1') or 0) == 0 and use in spells:
            item_spells[str(item['id'])] = use
            wanted.add(use)
    # Gear's own spells (weapons, armour, gems: items col 1 = 2 / 4 / 3) with col 59 = 1 (on equip)
    # or 2 (chance on hit) [C data: WoW's item spell triggers, col 58 the spell]: the Legendary gems'
    # Gear Mastery, the Scanner and Lava weapons, the dungeon bosses' trinkets.
    for item in table('items'):
        use = int(item.get('58') or 0)
        if int(item.get('1') or 0) in (2, 3, 4) and int(item.get('59') or 0) in (1, 2) and use in spells:
            wanted.add(use)
    # Set bonus spells (item_set cols 1, 3 .. 19 [C data]): hero_buffs.py applies them by pieces worn.
    for row in table('item_set'):
        wanted.update(row[str(c)] for c in range(1, 20, 2) if row.get(str(c)) in spells)
    # Spells named by trigger effects (Lightning Shield's periodic bolt, Cyclone's knock-up).
    frontier = set(wanted)
    while frontier:
        found = set()
        for sid in frontier:
            for c in ('33', '34', '35'):
                e = effects.get(spells[sid][c])
                if e and e['7'] in TRIGGERS and e['11'] in spells and e['11'] not in wanted:
                    found.add(e['11'])
        wanted |= found
        frontier = found
    out_spells = {str(s): _spell(spells[s], names, visuals) for s in sorted(wanted)}
    used = {e for s in out_spells.values() for e in s['effects']}
    return dict(spells=out_spells, effects={str(e): _effect(effects[e]) for e in sorted(used) if e in effects},
                talents=sorted(talents, key=lambda t: t['id']), classes=classes, item_spells=item_spells)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--assets', required=True)
    parser.add_argument('--out', required=True, help='path of skills.json')
    args = parser.parse_args()
    data = build_skill_data(args.assets)
    write_json(Path(args.out), data)
    print(f"Skill data: {len(data['spells'])} spells, {len(data['effects'])} effects, {len(data['talents'])} talents, "
          f"{len(data['item_spells'])} consumables")


if __name__ == '__main__':
    main()
