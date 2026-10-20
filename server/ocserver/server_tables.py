"""The original server's own tables, from the Android 2.5.1 APK (server_tables.json beside
gameplay.json, written by `game_data --apk-tables`; column meanings in game_data.build_server_tables
and docs/APK_2.5.1.md). They are [C data] in the sense that the rows are the game's own, but no
client code reads them, so how the old server applied them is [I]:

  * loot: a creature's loot_feature rows apply when its level is inside the feature's level range;
    each item rolls its own percent chance and count range; the feature's drop limits then add
    (weighted by chance) or remove items until the count is between its fewest and most.
  * player_create: start map/position, level-1 primary stats, starting gear, spells and bars per
    race/class.
  * routes: patrol paths for the creature_spawns col 26 route ids.
  * visible_if_quest: creatures shown only once a quest is turned in and/or until one is.
  * prefixes: a dropped item with item_prefix rows gets one of its prefixes at random; the stat
    amounts are [I] (the tables carry stat types only, PREFIX_BUDGET below).
  * rare_spawns: zone_creature spawns (rare mounts and pets) are there with their percent chance,
    rolled whenever they would appear.
"""
import json
import logging
from pathlib import Path

log = logging.getLogger(__name__)
EMPTY = dict(loot={}, loot_features={}, player_create={}, routes={}, visible_if_quest={}, subnames={},
             prefixes={}, item_prefixes={}, rare_spawns={}, spell_groups={})
# [I] stat points a prefix adds per item level (items col 16, at least 1), split over its stats,
# by prefixes_filter tier (Excellence on quality-3 items, Polish on 4, Epically on 4..5).
PREFIX_BUDGET = {'Excellence': 0.5, 'Polish': 0.75, 'Epically': 1.0}


def load_server_tables(server):
    """server_tables.json beside gameplay.json, cached on the server; empty tables without it."""
    data = getattr(server, 'server_tables', None)
    if data is None:
        path = Path(server.cfg.gameplay_data_path).with_name('server_tables.json')
        data = dict(EMPTY)
        if path.exists():
            data.update(json.loads(path.read_text()))
        else:
            log.info('%s missing: invented loot, configured start point, no patrols or phasing', path)
        server.server_tables = data
    return data


def creature_features(tables, entry, level):
    """The loot_feature rows that apply to creature `entry` at `level` (0..0 = any level)."""
    out = []
    for fid in (tables.get('loot') or {}).get('creature', {}).get(str(entry), ()):
        feature = tables['loot_features'].get(str(fid))
        if feature is None:
            continue
        low, high = feature['levels']
        if (low or high) and not low <= level <= (high or level):
            continue
        out.append(feature)
    return out


def roll_feature(feature, rng, allowed=None):
    """[(entry, count)] from one feature. `allowed(entry)` filters items (quest items the hero does
    not need); filtered items never drop and do not count toward the limits."""
    candidates = [i for i in feature['items'] if allowed is None or allowed(i[0])]
    dropped = [i for i in candidates if rng.random() * 100 < i[1]]
    fewest, most = feature['drops']
    rest = [i for i in candidates if i not in dropped]
    while len(dropped) < fewest and rest:
        # [I] top up with a chance-weighted pick of the items that missed their roll
        total = sum(i[1] for i in rest)
        pick = rng.random() * total
        for item in rest:
            pick -= item[1]
            if pick < 0:
                break
        rest.remove(item)
        dropped.append(item)
    while most and len(dropped) > most:
        dropped.pop(int(rng.random() * len(dropped)))
    return [(entry, rng.randint(low, high)) for entry, _, low, high in dropped]


def roll_creature(tables, entry, level, rng, allowed=None):
    """(money or None, [(entry, count)], had_rows). Money only where a feature carries it."""
    features = creature_features(tables, entry, level)
    items, money = [], None
    for feature in features:
        items += roll_feature(feature, rng, allowed)
        if feature['money'][1]:
            money = (money or 0) + rng.randint(*feature['money'])
    return money, items, bool(features)


def visible(tables, entry, done):
    """creature_visibleifquest: shown once quest col1 is turned in and until quest col2 is."""
    rule = (tables.get('visible_if_quest') or {}).get(str(entry))
    if not rule:
        return True
    after, until = rule
    return (not after or after in done) and (not until or until not in done)


def player_create(tables, race, klass):
    return (tables.get('player_create') or {}).get(f'{race}/{klass}')


def start_stats(server, race, klass):
    """Level-1 Str/Agi/Sta/Wis for hero_stats (None: the [I] class bases). Gameplay data only
    loads with gameplay on, so a protocol-only server keeps the old bases."""
    if server is None or not getattr(getattr(server, 'cfg', None), 'gameplay_enabled', False):
        return None
    kit = player_create(load_server_tables(server), race, klass)
    return kit['stats'] if kit else None


def route(tables, route_id, map_id):
    """The patrol route's points [(x, y, z, pause seconds)] and whether it loops, or None."""
    data = (tables.get('routes') or {}).get(str(route_id)) if route_id else None
    if not data or data.get('map') != map_id or not data['points']:
        return None
    return [(x, y, z, wait / 1000.0) for x, y, z, wait in data['points']], bool(data['loop'])


def roll_prefix(tables, entry, rng):
    """A random prefix id for a dropped item entry, or 0 when it has no item_prefix rows."""
    choices = (tables.get('item_prefixes') or {}).get(str(entry))
    return int(choices[int(rng.random() * len(choices)) % len(choices)]) if choices else 0


def prefix_stats(tables, prefix_id, raw):
    """(String_Item name id, [(stat type, value)]) for an item's prefix, or None."""
    prefix = (tables.get('prefixes') or {}).get(str(prefix_id)) if prefix_id else None
    if not prefix:
        return None
    level = max(1, int((raw or {}).get('16') or 0))
    stats = prefix['stats']
    value = max(1, round(level * PREFIX_BUDGET.get(prefix['tier'], 0.5) / len(stats)))
    return prefix['name'], [(stat, value) for stat in stats]


def rare_spawn_present(tables, spawn_id, rng):
    """zone_creature: is this rare spawn there this time? True for every other spawn."""
    chance = (tables.get('rare_spawns') or {}).get(str(spawn_id))
    return chance is None or rng.random() * 100 < chance
