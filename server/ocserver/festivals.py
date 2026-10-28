"""Festivals and world events: which festival creatures and NPCs are in the world today.

[C] The client never reads the `festival` table (DatabaseMgr::GetTable<Festival> @0x100b2eba0 has
no callers) and has no festival packet; festivals only show through the creatures the server
spawns. creature_proto col 64 names a creature's festival (gameplay.festival): 1228 spawn rows
for Winter Solstice (Grandma/Grandpa Winter, Surly Chickens, Apprentice Gift Thieves), 201 for
the Anniversary, Halloween's Pumpkin Head (Boss), Spring Festival dumpling thieves, ...

Policy [I]: a calendar turns festivals on by date (dates below, local server time; lunar
festivals from a table of the next years). config `active_festivals` adds festivals on top,
config `festival_calendar: false` (config.json) turns the calendar off, and `.festival on|off
<id>` (GM) overrides one until the server restarts. A hero's world takes the festivals of the
moment it enters the world (each map load), so a day change shows at the next load.
The summer mini-games (501 Run Quickly, 502 Wisdom Questions, 504 Boss Rush; their scripts were
never shipped) run from festival_games.py, 1 Aug - 5 Sep with the Summer man's certificate quests
(506) [I]; the Boss Rush bosses are held out of the spawn lists (the rush places them).
Left off: the black market merchants (11, 515: black_market.py serves the black market),
EP1/default/test rows (3, 13, 505, 514), 5 World Boss and 511/513 (no spawns or one-off promotions).
"""
import datetime
import logging

from .gameplay import active_spawns

log = logging.getLogger(__name__)

WINTER_SOLSTICE, ANNIVERSARY, CHRISTMAS_BOSS, AMUSEMENT_PARK = 1, 2, 4, 6
SPRING, VALENTINE, EASTER, DRAGON_BOAT = 7, 8, 9, 10
DUANWU, QIXI, SUMMER_END, MID_AUTUMN, POST_MID_AUTUMN = 500, 503, 506, 507, 508
RUN_QUICKLY, WISDOM_QUESTIONS, BOSS_RUSH = 501, 502, 504
HALLOWEEN, POST_HALLOWEEN, CHRISTMAS_2013 = 509, 510, 512
NAMES = {1: 'Winter Solstice', 2: 'Anniversary', 4: 'Christmas Boss', 6: 'Amusement Park',
         7: 'Spring Festival', 8: "Valentine's Day", 9: 'Easter Holiday', 10: 'Dragon Boat Festival',
         500: 'Duanwu', 501: 'Run Quickly', 502: 'Wisdom Questions', 503: 'QiXi Event', 504: 'Boss Rush', 506: 'Summer ending event', 507: 'Mid Autumn',
         508: 'Post mid autumn', 509: 'Halloween', 510: 'Post-Halloween', 512: 'Christmas'}

# (month, day) windows, inclusive; a window may wrap the new year.
FIXED = {WINTER_SOLSTICE: ((12, 15), (1, 5)), ANNIVERSARY: ((6, 25), (7, 10)),
         CHRISTMAS_BOSS: ((12, 20), (12, 31)), AMUSEMENT_PARK: ((7, 15), (8, 20)),
         VALENTINE: ((2, 10), (2, 17)), SUMMER_END: ((8, 25), (9, 5)),
         HALLOWEEN: ((10, 20), (11, 2)), POST_HALLOWEEN: ((11, 3), (11, 10)),
         CHRISTMAS_2013: ((12, 20), (12, 31)),
         RUN_QUICKLY: ((8, 1), (9, 5)), WISDOM_QUESTIONS: ((8, 1), (9, 5)), BOSS_RUSH: ((8, 1), (9, 5))}
# Lunar festivals: the day itself per year, then (days before, days after) [I].
LUNAR = {
    SPRING: ({2026: (2, 17), 2027: (2, 6), 2028: (1, 26), 2029: (2, 13), 2030: (2, 3),
              2031: (1, 23), 2032: (2, 11)}, (3, 14)),
    DRAGON_BOAT: ({2026: (6, 19), 2027: (6, 9), 2028: (5, 28), 2029: (6, 16), 2030: (6, 5),
                   2031: (6, 24), 2032: (6, 12)}, (5, 5)),
    QIXI: ({2026: (8, 19), 2027: (8, 8), 2028: (8, 26), 2029: (8, 16), 2030: (8, 5),
            2031: (8, 24), 2032: (8, 12)}, (3, 3)),
    MID_AUTUMN: ({2026: (9, 25), 2027: (9, 15), 2028: (10, 3), 2029: (9, 22), 2030: (9, 12),
                  2031: (10, 1), 2032: (9, 19)}, (5, 5)),
}
LUNAR[DUANWU] = LUNAR[DRAGON_BOAT]
LUNAR[POST_MID_AUTUMN] = (LUNAR[MID_AUTUMN][0], (-6, 14))       # the week after Mid Autumn


def easter(year):
    """Gregorian Easter Sunday (anonymous algorithm)."""
    a, b, c = year % 19, year // 100, year % 100
    d, e = b // 4, b % 4
    g = (8 * b + 13) // 25
    h = (19 * a + b - d - g + 15) % 30
    i, k = c // 4, c % 4
    l = (32 + 2 * e + 2 * i - h - k) % 7
    m = (a + 11 * h + 22 * l) // 451
    month = (h + l - 7 * m + 114) // 31
    day = (h + l - 7 * m + 114) % 31 + 1
    return datetime.date(year, month, day)


def _in_fixed(day, start, end):
    key = (day.month, day.day)
    return start <= key <= end if start <= end else (key >= start or key <= end)


def _near(day, centre, before, after):
    return -before <= (day - centre).days <= after


def calendar(day=None):
    """Festival ids the calendar runs on `day` (a date; default today)."""
    day = day or datetime.date.today()
    out = {f for f, (start, end) in FIXED.items() if _in_fixed(day, start, end)}
    for f, (dates, (before, after)) in LUNAR.items():
        for year in (day.year - 1, day.year, day.year + 1):
            if year in dates and _near(day, datetime.date(year, *dates[year]), before, after):
                out.add(f)
    for year in (day.year - 1, day.year, day.year + 1):
        if _near(day, easter(year), 7, 7):
            out.add(EASTER)
    return out


def overrides(server):
    o = getattr(server, 'festival_overrides', None)
    if o is None:
        o = server.festival_overrides = {}          # festival id -> True (on) / False (off)
    return o


def active(server, day=None):
    cfg = server.cfg
    on = set(cfg.active_festivals)
    if cfg.extra.get('festival_calendar', True):
        on |= calendar(day)
    for f, state in overrides(server).items():
        (on.add if state else on.discard)(f)
    return on


def apply(session, day=None):
    """Re-filter the hero's spawn lists (wildlife and NPCs) for the festivals running now."""
    game = session.gameplay
    data = getattr(session.server, 'gameplay_data', None)
    if game is None or not data:
        return set()
    running = active(session.server, day)
    if getattr(game, 'festivals', None) == running:
        return running
    from .festival_games import held_entries
    from .quests import load_quest_data
    held = held_entries()
    spawns = [r for r in active_spawns(data, running, load_quest_data(session.server).get('spawns', ()))
              if r['entry'] not in held]
    game.spawns = spawns
    # quest spawns marked hostile are wildlife copies of an NPC (as in Npcs.__init__)
    game.npcs.spawns = [r for r in spawns if r['entry'] in game.npcs.templates and not r.get('hostile')]
    game.festivals = running
    log.info('%s festivals running: %s', session.peer, ', '.join(NAMES.get(f, str(f)) for f in sorted(running)) or 'none')
    return running


def refresh_all(server):
    for other in list(server.sessions):
        if other.world_ready and other.gameplay is not None:
            apply(other)
            other.gameplay.npcs.refresh()
            other.gameplay.refresh()


def cmd_festival(session, args, t):
    """.festival [on|off <id>] [start|stop <name>] [games] [rush] [reset] - festivals running now
    (calendar + config), switch one; start/stop also take names (race, quiz, rush, qixi...)"""
    server = session.server
    if args and args[0].lower() in ('start', 'stop', 'games', 'rush', 'reset'):
        from . import festival_games
        return festival_games.cmd(session, args, t)
    if args and args[0].lower() in ('on', 'off'):
        fid = int(args[1])
        overrides(server)[fid] = args[0].lower() == 'on'
        refresh_all(server)
    running = active(server)
    names = ', '.join(f'{f} {NAMES.get(f, "")}'.strip() for f in sorted(running)) or 'none'
    session.gm.reply(f"Festivals running: {names}.", t)


def handlers(session, current) -> dict:
    """Filters the spawn lists now and at every world entry (wraps 0x004E); adds `.festival`; the
    mini-games (festival_games.py) hook NPC talk, quests and corpses at world entry and festival
    boxes on use item (wraps 0x031B)."""
    from . import festival_games
    prev_004e = current[0x004E]
    prev_031b = current[0x031B]
    apply(session)
    session.gm.cmd_festival = lambda args, t: cmd_festival(session, args, t)

    def on_map_loaded(payload):
        apply(session)
        prev_004e(payload)
        festival_games.entered(session)

    def on_use_item(payload):
        if session.gameplay is not None and session.world_ready:
            from .crafting import parse_use_item
            slot, guid = parse_use_item(payload)[:2]
            row = next((r for r in session.db.list_items(session.selected_guid)
                        if r['slot'] == slot and r['guid'] == guid), None)
            if festival_games.use_item(session, row):
                return
        prev_031b(payload)
    return {0x004E: on_map_loaded, 0x031B: on_use_item}
