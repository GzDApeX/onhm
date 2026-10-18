"""Extract gameplay tables read-only; explicit server policies are not packet facts."""
import argparse
import json
from pathlib import Path

from .assets import parse_ftable, read_gbmp_zip_entry


def build_game_data(assets):
    root = Path(assets)
    def table(name):
        return parse_ftable(read_gbmp_zip_entry(root / 'tables.bin', 'tables/' + name + '.tbl'))[1]
    names = {r['id']: r['1'] for r in table('String_Creature_en')}
    appearances = {r['id']: r for r in table('creature_appearance')}
    displays = {r['id'] for r in table('creaturedisplayinfo')}
    spell_names = {r['id']: r['1'] for r in table('String_Spell_en')}
    visuals = {r['id'] for r in table('c_spellvisual')}
    creatures = []
    for row in table('creature_proto'):
        appearance = appearances.get(row['id'])
        if appearance is None:
            continue
        # [I data linkage] name keys and display alternatives in CreatureAppearance.
        # Only send references that actually exist in the corresponding client table.
        display = next((appearance[k] for k in ('5', '6') if appearance[k] in displays), 0)
        if not display:
            continue
        name_id = appearance['1'] if appearance['1'] in names else 0
        creatures.append(dict(id=row['id'], name=names.get(name_id, ''), name_id=name_id,
                              display_id=display, raw=row))
    spells = [dict(id=r['id'], name=spell_names.get(r['5'], r['3']),
                   visual_id=r['26'] if r['26'] in visuals else 0, raw=r)
              for r in table('spell_new')]
    # [I data semantics] col1 entry, col2 map, col3..5 xyz, col6 facing:
    # row IDs join creature_proto; map IDs and coordinates match map assets.
    spawns = [dict(id=r['id'], entry=r['1'], map=r['2'], x=r['3'], y=r['4'], z=r['5'], facing=r['6'])
              for r in table('creature_spawns')]
    # The client ships no level -> required-XP table: field 58 (ChrBasePage::UpdateProperty
    # @0x10019f268, m_values+0xe8) is server-supplied, so progression.py's curve is [I].
    # [I data semantics] quests col4 min level / col5 quest level (col4 <= col5 in every row):
    # quest content tops out at level 70, as do item required levels ([C] col16,
    # _GetReqLevelString @0x100342b50; 908 items need 70, one outlier needs 100).
    level_cap = max(r['5'] for r in table('quests'))
    return dict(spells=spells, creatures=creatures, spawns=spawns, level_cap=level_cap,
                class_skillsets={str(r['id']): [r['3'], r['4'], r['5']] for r in table('character_class')})


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', required=True)
    parser.add_argument('--out', required=True)
    args = parser.parse_args()
    data = build_game_data(args.assets)
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    temporary = out.with_suffix('.tmp')
    temporary.write_text(json.dumps(data, allow_nan=False))
    temporary.replace(out)
    print(f"Gameplay data: {len(data['spells'])} spells, {len(data['creatures'])} creature templates, {len(data['spawns'])} spawn points")


if __name__ == '__main__':
    main()
