"""Achievements and mounts from tables.bin -> achievements.json / mounts.json (server/data/catalog).

  python3 -m ocserver.content_data --assets <ONHMAssets> --out data/catalog

achievement (86 columns; the client's Achievement struct is the row packed in column order,
[C] Achievement::Satisfication @0x100bbcb28 / UpdateProcess @0x100bbcb98 / AchElement::SetAchievement
@0x1001afefc read these offsets):
  1  category (String_Achievement id of the tab; DlgAchievement::Init groups rows by it)  [C]
  6  criteria count n (+0x18)                                                             [C]
  7..16  criterion type i (+0x1c + 4i): achievement_type ids (1 kill creature, 2 kill player,
         6 achievement, 10 equip item, 11 own item, 21 be killed, 26 skill, 28 quests,
         29 daily quests, 30 level; the type table's designer notes name the targets)    [C]
  17 + 3i, 18 + 3i, 19 + 3i  three targets of criterion i (+0x44 + 0xc i), 0 = any       [C]
  47..56 required count of criterion i (+0xbc + 4i)                                      [C]
  57..66 criterion text ids, 67 name id (+0x10c, String_Achievement)                     [C]
  68 points; 71 item reward flag, 74 reward item, 77 its count; 76 money reward;
  85 title id (DlgAchievement::UpdateTitleList @0x1001b2bc8 compares +0x168 to the hero's
  titles; titles.json names it: achievement 9 "Monster Killer" -> 5 "Monster Slayer")    [I data]

Mounts [I data, labels in spell_effect col 22]: items of class 14 are mount items
(Item::IsMountSummon @0x10011d16c: subclass 0, IsMountSkilled @0x10011d1d4: subclass 1); col 19 /
20 name a spell the hero must know first, col 58 the spell the item casts. Those spells either
teach another spell (effect type 10 "Learn Spell: <misc>") or are the mount spell itself
(temporary bonds, subclass 2). Mount spells (spell_new col 1 == 101) carry aura 50 "MOUNT"
(misc = mountprototype id, base = drop resist %) and aura 52 "MOUNT: Speedup" (base = speed %).
Riding skills are spell_new col 1 == 102 (col 6 rank, col 29 race line); 6953 / 6965 / 6966
"Any one of Riding Skill I/II/III" stand for any race's skill of that rank.
"""
import argparse
from pathlib import Path

from .assets import parse_ftable, read_gbmp_zip_entry
from .game_data import write_json

MOUNT_LINE, RIDING_LINE = 101, 102
ANY_RIDING_LINE = 6953
E_LEARN, A_MOUNT, A_MOUNT_SPEED = 10, 50, 52


def _tables(assets):
    root = Path(assets)

    def table(name):
        return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    return table


def build_achievements(table):
    names = {r['id']: r['1'] for r in table('String_Achievement_en')}
    out = []
    for r in table('achievement'):
        n = r['6']
        criteria = [dict(type=r[str(7 + i)], targets=[r[str(17 + 3 * i + k)] for k in range(3)],
                         count=r[str(47 + i)]) for i in range(n)]
        out.append(dict(id=r['id'], name=names.get(r['67'], ''), category=r['1'], criteria=criteria,
                        points=r['68'], money=r['76'], title=r['85'],
                        item=r['74'] if r['71'] else 0, item_count=max(1, r['77']) if r['71'] else 0))
    return out


def build_mounts(table):
    spells = {r['id']: r for r in table('spell_new')}
    effects = {r['id']: r for r in table('spell_effect')}
    names = {r['id']: r['1'] for r in table('String_Spell_en')}

    def fx(spell):
        return [effects[e] for e in (spell['33'], spell['34'], spell['35']) if e in effects]

    def name(spell):
        return names.get(spell['5']) or spell['3']

    mounts, riding, learn = {}, {}, {}
    for sid, s in spells.items():
        effs = fx(s)
        for e in effs:
            if e['6'] == 0 and e['7'] == E_LEARN and e['11']:
                learn.setdefault(sid, []).append(e['11'])
        if s['1'] == MOUNT_LINE:
            mount = next((e for e in effs if e['6'] == 1 and e['7'] == A_MOUNT), None)
            if mount is None:
                continue
            speed = next((e['9'] for e in effs if e['6'] == 1 and e['7'] == A_MOUNT_SPEED), 0)
            mounts[sid] = dict(name=name(s), mount=mount['11'], speed=speed, resist=mount['9'],
                               cast=s['16'], forbid=s['25'])
        elif s['1'] == RIDING_LINE or s['29'] == ANY_RIDING_LINE:
            riding[sid] = dict(name=name(s), rank=s['6'], line=s['29'] or sid)
    items = {}
    for r in table('items'):
        if r['1'] == 14 and r['58']:
            items[r['id']] = dict(subclass=r['2'], requires=[x for x in (r['19'], r['20']) if x], spell=r['58'])
    learn = {k: v for k, v in learn.items() if any(x in mounts or x in riding for x in v)}
    return dict(mounts=mounts, riding=riding, learn=learn, items=items)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', required=True)
    parser.add_argument('--out', required=True)
    args = parser.parse_args()
    table = _tables(args.assets)
    write_json(Path(args.out) / 'achievements.json', build_achievements(table))
    write_json(Path(args.out) / 'mounts.json', build_mounts(table))


if __name__ == '__main__':
    main()
