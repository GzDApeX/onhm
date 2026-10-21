"""Weekly tournament leaderboards (DlgLeaderBoard). Packet layouts: protocol/pvp.py.

The client's boards [C names, string.bin]: 0 Dungeon, 1 Daily Quest, 2 Honor, 3 Epic Loot,
4 Treasure, 5 Arena Point, 6 Attraction, 8 Arena. Their descriptions (strings 0x795..0x79c) say
what each counts: Legend-mode dungeons finished, daily quests, kills in PvP zones, epic items
looted, gold looted, arena points gained, flowers received, arena kills.

Policy [I]: a week runs from Monday 00:00 UTC; scores are stored per board, week and character
(table tournament_scores) and every board starts empty each week. The client text says only level
70 players count; here every level counts (so it can be tried at any level). The arena feeds
boards 8 and 5 (arena.py); other systems add to theirs with `add(db, board, guid, amount)`.
0x0A71 sends the top TOP entries, plus the asking hero's own entry when it is not among them.
Rewards are not modelled (the header's five reward items are 0).
"""
import time

from .protocol import character as ch
from .protocol import pvp as wire

DUNGEON, DAILY_QUEST, HONOR, EPIC_LOOT, TREASURE, ARENA_POINT, ATTRACTION, ARENA = 0, 1, 2, 3, 4, 5, 6, 8
TOP = 20
WEEK = 7 * 24 * 3600
MONDAY = 4 * 24 * 3600      # 1970-01-05 00:00 UTC was a Monday

SCHEMA = """
CREATE TABLE IF NOT EXISTS tournament_scores (
    board INTEGER NOT NULL, week INTEGER NOT NULL,
    character_guid INTEGER NOT NULL REFERENCES characters(guid),
    value INTEGER NOT NULL DEFAULT 0,
    PRIMARY KEY(board, week, character_guid)
);
"""


def week(now=None):
    return int(((now if now is not None else time.time()) - MONDAY) // WEEK)


def seconds_left(now=None):
    now = now if now is not None else time.time()
    return int(MONDAY + (week(now) + 1) * WEEK - now)


def ensure(db):
    if not getattr(db, '_tournament_ready', False):
        with db._lock:
            db.conn.executescript(SCHEMA)
            db.conn.commit()
        db._tournament_ready = True


def add(db, board, character_guid, amount, now=None):
    if amount <= 0 or board not in wire.BOARDS:
        return
    ensure(db)
    with db._lock:
        w = week(now)
        db.conn.execute("INSERT OR IGNORE INTO tournament_scores VALUES (?, ?, ?, 0)", (board, w, character_guid))
        db.conn.execute("UPDATE tournament_scores SET value = value + ? WHERE board = ? AND week = ? AND "
                        "character_guid = ?", (amount, board, w, character_guid))
        db.conn.commit()


def score(db, board, character_guid, now=None):
    ensure(db)
    with db._lock:
        row = db.conn.execute("SELECT value FROM tournament_scores WHERE board = ? AND week = ? AND "
                              "character_guid = ?", (board, week(now), character_guid)).fetchone()
    return row[0] if row else 0


def standings(db, board, now=None):
    ensure(db)
    with db._lock:
        return db.conn.execute(
            "SELECT t.character_guid AS guid, t.value, c.name, c.class FROM tournament_scores t "
            "JOIN characters c ON c.guid = t.character_guid WHERE t.board = ? AND t.week = ? AND c.deleted = 0 "
            "AND t.value > 0 ORDER BY t.value DESC, t.character_guid", (board, week(now))).fetchall()


def entry(row, rank):
    return wire.Entry(ch.wire_guid(row['guid']), row['value'], row['name'], row['class'], '', rank)


def board_packet(db, board, character_guid, now=None):
    rows = standings(db, board, now)
    top = [entry(r, i) for i, r in enumerate(rows[:TOP])]
    own = [entry(r, i) for i, r in enumerate(rows) if r['guid'] == character_guid and i >= TOP]
    return wire.build_board(board, seconds_left(now), top, own)


def handlers(session) -> dict:
    def in_world(fn):
        def run(payload):
            if session.world_ready and session.selected_guid is not None:
                fn(payload)
        return run

    def on_data(payload):
        session.send(wire.LB_DATA, board_packet(session.db, wire.parse_board(payload), session.selected_guid))

    def on_info(payload):
        board = wire.parse_board(payload)
        session.send(wire.LB_INFO, wire.build_board_self(board, score(session.db, board, session.selected_guid)))

    def on_time_left(payload):
        session.send(wire.LB_TIME_LEFT, wire.build_time_left(wire.parse_board(payload), seconds_left()))

    return {wire.C_LB_DATA: in_world(on_data), wire.C_LB_INFO: in_world(on_info),
            wire.C_LB_TIME_LEFT: in_world(on_time_left)}
