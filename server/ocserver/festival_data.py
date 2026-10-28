"""Festival mini-game data from tables.bin (+ the APK's server tables) -> festival_games.json.

  python3 -m ocserver.festival_data --assets <ONHMAssets> --apk-tables <apk tables.bin> --out data/catalog

What the data holds [C data / I data]:
  - exchanges: the chat menus' "script=N" links whose text names a trade ("300 big pumpkins = 1
    Bond: Halloween Broom", "Get 1 Small Cake for 1 Anniversary Medal.", "1 Hathraad Card+1
    Kermode Card+ Alr-Rahjil Card= 1 Relic's Key Certificate", "Collect mooncake 'hun, dun, yu,
    zhi, xu' = 1 ..."): script id -> costs and gives, item names resolved against the item table
    (ALIASES for the few spelled differently). Links that pay out for runes spent ("cosume_reward",
    "charge") or name no items ("Any kind of Certificate", "1 random buff") are left out.
  - drops: the APK loot_feature rows the original server switched on only during an event (chance
    0 in the shipped table): 501083 horsewhip / halter / saddle (Run Quickly) and small pumpkins
    on 1139 creatures of level 10-70, 501084 the same on 4 level-60-70 elites, 501098 small
    pumpkins on 1043 creatures. Feature -> items, level range, creature entries.
  - timed: quests.tbl col 13 on the race quest 500002 "Run Quickly!!" is 120 [I: the time limit
    in seconds; no other quest of the event has it].
"""
import argparse
import re
from pathlib import Path

from .assets import parse_ftable, read_gbmp_zip_entry
from .game_data import write_json

EVENT_FEATURES = (501083, 501084, 501098)
TIMED_QUESTS = (500002,)
SKIP_SCRIPT = re.compile(r'cosume_reward|charge|black_market|run_quickly|rest_mooncake', re.I)
# [I data] names the menus spell differently from the item table (lower case, as menus write them)
ALIASES = {
    'big pumpkin': 517025,             # "Pumpkin (big)"; 517014 is "Pumpkin (big) (Not in use)"
    'small pumpkin': 517015,           # "Pumpkin(small)"
    'pet: black cat': 517020,          # "Black Cat"
    'mooncake': 516979,                # "Moon Cake"
    'random gift bag': 516999,         # "Gift bag (mid autumn)" (moon cakes)
    'executioner': 516834,             # "Executioner Card" (Karasiki's Knahswahs line)
    'energy tablet': 6520,             # "Energy Tablets"
    'zongzi baby': 516878,             # "zongzibaby"
}
TRADE = re.compile(r'=|exchange|^\s*get \d', re.I)     # a link that names a trade
LINK = re.compile(r'\x12link_menu=-?\d+,icon=[^,\x13]*,script=(\d)\x13(.*?)\x12/link_menu\x13', re.S)


def norm(name):
    name = re.sub(r'\s+', ' ', name.lower().replace('’', "'")).strip(" .'")
    return name


def singular(name):
    for end, repl in (('candies', 'candy'), ('crosses', 'cross'), ('medals', 'medal'), ('pumpkins', 'pumpkin'),
                      ('certificates', 'certificate'), ('cards', 'card')):
        if name.endswith(end):
            return name[:-len(end)] + repl
    return name


def item_index(items, names):
    """lower-case name -> item entry (the lowest entry of a name used twice); items col 3 is the
    String_Item_en id of the name."""
    out = {}
    for row in sorted(items, key=lambda r: r['id']):
        name = norm(str(names.get(row.get('3')) or ''))
        if name:
            out.setdefault(name, row['id'])
            out['last:' + name] = row['id']
    return out


def resolve(name, index):
    name = norm(name)
    for key in (name, singular(name)):
        if key in ALIASES:
            return ALIASES[key]
        if key in index:
            return index[key]
        if key + ' card' in index:
            return index[key + ' card']
    return None


def parse_trade(text, index):
    """(costs, gives) as [[entry, count]] from a link text, or None."""
    text = norm(re.sub(r'\x12[^\x13]*\x13', '', text)).replace(',000', '000')
    m = re.match(r"collect mooncake ?'([^']+)' ?= ?(\d+) (.+)$", text)
    if m:
        # the letter cakes are named twice; the later rows (516990..516998, quest items) are the
        # ones the event drops (feature 501098)
        costs = [index.get('last:' + norm(f"moon cake '{p.strip()}'")) for p in m.group(1).split(',')]
        give = resolve(m.group(3), index)
        if None in costs or give is None:
            return None
        return [[c, 1] for c in costs], [[give, int(m.group(2))]]
    m = re.match(r'get (\d+) (?:pair of )?(.+?) for (\d+) (.+)$', text)
    if m:
        left, right = f'{m.group(3)} {m.group(4)}', f'{m.group(1)} {m.group(2)}'
    else:
        m = re.match(r'(.+?)\s*(?:=|exchange)\s*(.+)$', text)
        if not m:
            return None
        left, right = m.group(1), m.group(2)

    def side(part):
        out = []
        for piece in part.split('+'):
            piece = piece.strip()
            m = re.match(r'(\d+)?\s*(.+)$', piece)
            count, name = int(m.group(1) or 1), m.group(2)
            entry = resolve(name, index)
            if entry is None:
                return None
            out.append([entry, count])
        return out
    costs, gives = side(left), side(right)
    if not costs or not gives:
        return None
    return costs, gives


def build(assets, apk_tables=None):
    root = Path(assets)

    def table(name, path=root / 'tables.bin'):
        return parse_ftable(read_gbmp_zip_entry(path, 'tables/' + name + '.tbl'))[1]
    items = table('items')
    index = item_index(items, {r['id']: r['1'] for r in table('String_Item_en')})
    texts = {r['id']: r['1'] for r in table('String_Menu_en')}
    scripts = {}
    if apk_tables:
        scripts = {r['id']: r['1'] for r in table('scripts', Path(apk_tables))}
    exchanges, skipped = {}, []
    for r in table('chat_menu'):
        text = texts.get(r['1'], '')
        for slot, label in LINK.findall(text):
            sid = r[str(1 + int(slot))]
            name = scripts.get(sid, '')
            if not sid or SKIP_SCRIPT.search(name) or not TRADE.search(label):
                continue
            trade = parse_trade(label, index)
            if trade is None:
                skipped.append((sid, name, label.strip()))
                continue
            exchanges[str(sid)] = dict(name=name, text=norm(label), costs=trade[0], gives=trade[1])
    drops = {}
    timed = {}
    if apk_tables:
        apk = Path(apk_tables)
        features = {r['id']: r for r in table('loot_feature', apk)}
        for fid in EVENT_FEATURES:
            f = features.get(fid)
            if f is None:
                continue
            drops[str(fid)] = dict(
                items=[r['2'] for r in table('loot_feature_items', apk) if r['1'] == fid],
                levels=[f['2'], f['3']],
                creatures=sorted({r['1'] for r in table('loot', apk) if r['3'] == fid and r['2'] == 1}))
        for r in table('quests', apk):
            if r['id'] in TIMED_QUESTS and r['13']:
                timed[str(r['id'])] = r['13']
    return dict(exchanges=exchanges, drops=drops, timed=timed), skipped


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--assets', required=True)
    parser.add_argument('--apk-tables')
    parser.add_argument('--out', required=True)
    args = parser.parse_args()
    data, skipped = build(args.assets, args.apk_tables)
    write_json(Path(args.out) / 'festival_games.json', data)
    print(f"Festival games: {len(data['exchanges'])} exchanges, {len(data['drops'])} event drops, "
          f"{len(data['timed'])} timed quests; left out: {len(skipped)}")
    for sid, name, label in skipped:
        print(f'  {sid} {name}: {label!r}')


if __name__ == '__main__':
    main()
