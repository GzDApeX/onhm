"""Player titles: the owned list, the shown title and new-title notices.

[C] C2S 0x089A SendGetPlayerTitles @0x10003a5e8: u64 player guid. S2C 0x089B HandleGetPlayerTitle
@0x100028d24: u64 player guid, then Hero/Player::LoadPlayerTitles @0x100117778: u32 count, u32
title id each (ids missing from the `title` table are dropped); DlgAchievement::UpdateTitleList.
[C] C2S 0x089C SendChangePlayerTitle @0x10003a4ec: u64 hero guid, u32 title id (0 = none).
S2C 0x089D HandlePlayerTitleChange @0x100028c50: u64 player guid, u32 title id -> Player+0x100
(drawn with the name) and DlgAchievement::UpdateTitle. The ObjectCreate carries the same u32
right after the guild name (Player::LoadFromCreatePacket).
[C] S2C 0x089E HandlePlayerTitleMessage @0x100028dc8: u64, u32 title id: "You have gained this
Title: %s".
[C data] `title` (64 rows, col 1 = id) and String_Title_en (names).

Policy [I]: titles are owned per character (`character_titles`); a hero can only show one it
owns. Achievements, which grant them in the original game, aren't served yet, so `.title add`
(GM) grants one.
"""
import json
import logging
import struct
from pathlib import Path

from .protocol import character

log = logging.getLogger("ocserver.titles")

TABLES = """
CREATE TABLE IF NOT EXISTS character_titles (
    character_guid INTEGER NOT NULL REFERENCES characters(guid),
    title_id       INTEGER NOT NULL,
    PRIMARY KEY (character_guid, title_id)
);
CREATE TABLE IF NOT EXISTS character_title_current (
    character_guid INTEGER PRIMARY KEY REFERENCES characters(guid),
    title_id       INTEGER NOT NULL
);
"""


def _ready(db):
    if not getattr(db, '_title_tables', False):
        with db._lock:
            db.conn.executescript(TABLES)
        db._title_tables = True


def owned(db, guid):
    _ready(db)
    with db._lock:
        return [r[0] for r in db.conn.execute(
            "SELECT title_id FROM character_titles WHERE character_guid = ? ORDER BY title_id", (guid,))]


def current(db, guid) -> int:
    _ready(db)
    with db._lock:
        row = db.conn.execute("SELECT title_id FROM character_title_current WHERE character_guid = ?",
                              (guid,)).fetchone()
    return row[0] if row else 0


def grant(db, guid, title_id) -> bool:
    _ready(db)
    with db._lock, db.conn:
        cur = db.conn.execute("INSERT OR IGNORE INTO character_titles VALUES (?, ?)", (guid, title_id))
    return cur.rowcount > 0


def set_current(db, guid, title_id):
    _ready(db)
    with db._lock, db.conn:
        db.conn.execute("INSERT OR REPLACE INTO character_title_current VALUES (?, ?)", (guid, title_id))


def build_titles(wire_guid, ids) -> bytes:
    return struct.pack(f'<QI{len(ids)}I', wire_guid, len(ids), *ids)


def build_title(wire_guid, title_id) -> bytes:
    """0x089D (shown title) and 0x089E (gained) share this body."""
    return struct.pack('<QI', wire_guid, title_id)


def title_names() -> dict:
    """title id -> English name ([C data] `title` col 1 indexes String_Title_en), from
    server/data/catalog/titles.json."""
    global _NAMES
    if _NAMES is None:
        path = Path(__file__).resolve().parents[1] / 'data' / 'catalog' / 'titles.json'
        _NAMES = {int(k): v for k, v in json.loads(path.read_text()).items()} if path.exists() else {}
    return _NAMES


_NAMES = None


class TitleSession:
    def __init__(self, session):
        self.s = session

    @property
    def wire(self):
        return character.wire_guid(self.s.selected_guid)

    def send_list(self, wire_guid=None):
        wire_guid = wire_guid or self.wire
        self.s.send(0x089B, build_titles(wire_guid, owned(self.s.db, character.db_guid(wire_guid))))

    def show(self, title_id):
        """Shown title -> this hero and everyone on the map."""
        body = build_title(self.wire, title_id)
        self.s.send(0x089D, body)
        for o in self.s.server.sessions:
            if o is not self.s and o.world_ready and o.map_id == self.s.map_id:
                o.send(0x089D, body)

    def change(self, title_id) -> bool:
        if title_id and title_id not in owned(self.s.db, self.s.selected_guid):
            return False
        set_current(self.s.db, self.s.selected_guid, title_id)
        self.show(title_id)
        log.info("%s title -> %d", self.s.peer, title_id)
        return True

    def give(self, title_id) -> bool:
        if title_id not in title_names() or not grant(self.s.db, self.s.selected_guid, title_id):
            return False
        self.s.send(0x089E, build_title(self.wire, title_id))
        self.send_list()
        return True

    def on_get(self, payload):
        guid = struct.unpack_from('<Q', payload)[0] if len(payload) >= 8 else self.wire
        self.send_list(guid or self.wire)

    def on_change(self, payload):
        if len(payload) >= 12:
            _guid, title_id = struct.unpack_from('<QI', payload)
            if not self.change(title_id):
                self.show(current(self.s.db, self.s.selected_guid))


def of(session) -> TitleSession:
    ts = getattr(session, '_title_session', None)
    if ts is None or ts.s is not session:
        ts = session._title_session = TitleSession(session)
    return ts


def handlers(session) -> dict:
    def selected(name):
        def run(payload):
            if session.selected_guid is not None:
                getattr(of(session), name)(payload)
        return run
    return {0x089A: selected('on_get'), 0x089C: selected('on_change')}
