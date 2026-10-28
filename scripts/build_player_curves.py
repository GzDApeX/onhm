#!/usr/bin/env python3
"""Build server/data/catalog/player_curves.json from live-game readings.

Source: the "Gameplay readings" tables of the public ubiquitous-server project
(docs/GAMEPLAY_READINGS.md, github.com/UbiquitousCore/ubiquitous-server), values read off the
live game's character sheet and XP bar for the 1.1.4 client (level cap 60). They are game facts;
no code is taken from that project. This script reads the markdown only (never runs anything from
it) and writes per-class, per-level tables for levels 1..70:

  primary[class][L]  Str/Agi/Sta/Wis of a Human of the class with nothing worn (1..60 as read,
                     61..70 extended at the 50..60 rate)
  base_hp[class][L]  max HP minus 10 per Stamina (quadratic per level band 1-13 / 14-35 / 36-60,
                     through the readings; 61..70 from the 36-60 band)
  base_mana[class][L] mage and monk: max mana minus 15 per Wisdom (same bands)
  xp[L]              XP to the next level (as read; gaps and 60..69 from the band quadratics)
  ap[class]          attack power = a*L + b*Str + c*Agi (least squares over the readings)
  regen[class]       HP back per 8 s out of combat = a + b*Sta (least squares)

  python3 scripts/build_player_curves.py [path/to/GAMEPLAY_READINGS.md]
"""
import json
import re
import sys
from fractions import Fraction
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT = ROOT.parent / 'reference' / 'ubiquitous-server' / 'docs' / 'GAMEPLAY_READINGS.md'
OUT = ROOT / 'server' / 'data' / 'catalog' / 'player_curves.json'
CLASSES = {'Warrior': 1, 'Mage': 2, 'Ranger': 3, 'Monk': 4}
BANDS = ((1, 13), (14, 35), (36, 60))
CAP = 70


def tables(text):
    out, sec, sub = {}, None, None
    for line in text.splitlines():
        if line.startswith('## '):
            sec, sub = line[3:].strip(), None
        elif line.startswith('### '):
            sub = line[4:].strip()
        elif line.startswith('|') and sec:
            cells = [c.strip() for c in line.strip('|').split('|')]
            if cells and re.fullmatch(r'\d+', cells[0]):
                out.setdefault((sec, sub), []).append(cells)
    return out


def num(cell):
    cell = cell.replace(',', '')
    return int(cell) if re.fullmatch(r'-?\d+', cell) else None


def solve(rows, ys):
    """Least squares by the normal equations (exact fractions)."""
    n = len(rows[0])
    a = [[sum(Fraction(r[i]) * r[j] for r in rows) for j in range(n)] for i in range(n)]
    b = [sum(Fraction(r[i]) * y for r, y in zip(rows, ys)) for i in range(n)]
    for i in range(n):
        p = next(k for k in range(i, n) if a[k][i] != 0)
        a[i], a[p], b[i], b[p] = a[p], a[i], b[p], b[i]
        for k in range(n):
            if k != i and a[k][i] != 0:
                f = a[k][i] / a[i][i]
                a[k] = [x - f * y for x, y in zip(a[k], a[i])]
                b[k] -= f * b[i]
    return [float(b[i] / a[i][i]) for i in range(n)]


def banded(points):
    """level -> value for 1..CAP: a quadratic per band through that band's points."""
    out = {}
    fits = []
    for lo, hi in BANDS:
        pts = [(level, v) for level, v in points if lo <= level <= hi]
        if len(pts) >= 3:
            fits.append((lo, hi, solve([(1, level, level * level) for level, _ in pts], [v for _, v in pts])))
        elif fits:
            fits.append((lo, hi, fits[-1][2]))
    for level in range(1, CAP + 1):
        lo, hi, (c, b, a) = next((f for f in fits if f[0] <= level <= f[1]), fits[-1])
        out[level] = max(1, round(c + b * level + a * level * level))
    for level, v in points:
        out[level] = v
    return out


def main(path):
    t = tables(Path(path).read_text())
    curves = dict(source='ubiquitous-server docs/GAMEPLAY_READINGS.md (live 1.1.4 readings), '
                         'scripts/build_player_curves.py', primary={}, base_hp={}, base_mana={}, ap={}, regen={})
    for name, k in CLASSES.items():
        rows = {int(r[0]): [num(x) for x in r[1:5]] for r in t[('Stats by level', f'{name} (class {k})')]}
        top = max(rows)
        rate = [(rows[top][i] - rows[top - 10][i]) / 10 for i in range(4)]
        for level in range(top + 1, CAP + 1):
            rows[level] = [int(rows[top][i] + rate[i] * (level - top)) for i in range(4)]
        curves['primary'][k] = {level: rows[level] for level in sorted(rows)}
        hp = [(int(r[0]), num(r[4])) for r in t[('Base health', f'{name} (class {k})')]]
        curves['base_hp'][k] = banded(hp)
        key = ('Base power (Mage and Monk)', f'{name} (class {k})')
        if key in t:
            curves['base_mana'][k] = banded([(int(r[0]), num(r[4])) for r in t[key]])
        ap = t[('Attack power', name)]
        curves['ap'][k] = solve([(int(r[0]), num(r[1]), num(r[2])) for r in ap], [num(r[3]) for r in ap])
        regen = t[('Health regained out of combat', f'{name} (class {k})')]
        curves['regen'][k] = solve([(1, num(r[1])) for r in regen], [num(r[3]) for r in regen])
    xp = [(int(r[0]), num(r[2])) for r in t[('XP to the next level', None)]]
    curves['xp'] = banded(xp)
    OUT.write_text(json.dumps(curves, indent=1, sort_keys=True))
    print(f'{OUT.relative_to(ROOT)}: primary/base_hp for {len(curves["primary"])} classes, '
          f'xp 59->60 {curves["xp"][59]}, 69->70 {curves["xp"][69]}')


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else DEFAULT)
