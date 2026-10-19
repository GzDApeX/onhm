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
"""
import json
import logging
from pathlib import Path

log = logging.getLogger(__name__)
EMPTY = dict(loot={}, loot_features={}, player_create={}, routes={}, visible_if_quest={}, subnames={})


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
