"""SQLite persistence. Schema is versioned with PRAGMA user_version.

One connection is shared by the asyncio world server and the threaded HTTP auth handlers, so the
connection is opened with check_same_thread=False and every access is serialized with a lock.
"""
import sqlite3
import threading
import time
from pathlib import Path

SCHEMA = [
    # v1
    """
    CREATE TABLE accounts (
        id            INTEGER PRIMARY KEY,
        name          TEXT NOT NULL UNIQUE COLLATE NOCASE,
        token         TEXT,
        level         INTEGER NOT NULL DEFAULT 0,
        created_at    INTEGER NOT NULL,
        last_login_at INTEGER
    );
    CREATE TABLE characters (
        guid        INTEGER PRIMARY KEY,
        account_id  INTEGER NOT NULL REFERENCES accounts(id),
        name        TEXT NOT NULL UNIQUE COLLATE NOCASE,
        race        INTEGER NOT NULL,
        class       INTEGER NOT NULL,
        gender      INTEGER NOT NULL,
        level       INTEGER NOT NULL DEFAULT 1,
        map_id      INTEGER NOT NULL DEFAULT 0,
        x REAL NOT NULL DEFAULT 0, y REAL NOT NULL DEFAULT 0, z REAL NOT NULL DEFAULT 0,
        appearance  BLOB,
        created_at  INTEGER NOT NULL,
        deleted     INTEGER NOT NULL DEFAULT 0
    );
    """,
    # v2: unique slots and serial allocation survive relog/restart.
    """
    CREATE TABLE items (
        guid INTEGER PRIMARY KEY, character_guid INTEGER NOT NULL REFERENCES characters(guid),
        entry_id INTEGER NOT NULL, count INTEGER NOT NULL CHECK(count > 0),
        slot INTEGER NOT NULL, created_at INTEGER NOT NULL,
        UNIQUE(character_guid, slot)
    );
    CREATE TABLE item_serial (id INTEGER PRIMARY KEY CHECK(id = 1), value INTEGER NOT NULL);
    INSERT INTO item_serial VALUES (1, 0);
    """,
    # v3: primary currency balance (Hero::GetMoney(0), field 59).
    "ALTER TABLE characters ADD COLUMN money INTEGER NOT NULL DEFAULT 0;",
    # v4: learned spells and action-bar bindings, replayed through confirmed SpellInit.
    """
    CREATE TABLE character_spells (
        character_guid INTEGER NOT NULL REFERENCES characters(guid),
        spell_id INTEGER NOT NULL, class_id INTEGER NOT NULL DEFAULT 0,
        PRIMARY KEY(character_guid, spell_id)
    );
    CREATE TABLE character_actions (
        character_guid INTEGER NOT NULL REFERENCES characters(guid), slot INTEGER NOT NULL,
        entry INTEGER NOT NULL, kind INTEGER NOT NULL, extra INTEGER NOT NULL,
        PRIMARY KEY(character_guid, slot)
    );
    """,
    # v5: hero XP toward the next level (fields 57/58, see progression.py); existing rows get 0.
    "ALTER TABLE characters ADD COLUMN xp INTEGER NOT NULL DEFAULT 0;",
    # v6: quest log (quests.py). rewarded = 0 while in the log (slot 0..19), 1 once turned in.
    """
    CREATE TABLE character_quests (
        character_guid INTEGER NOT NULL REFERENCES characters(guid),
        quest_id INTEGER NOT NULL, slot INTEGER NOT NULL, rewarded INTEGER NOT NULL DEFAULT 0,
        kill0 INTEGER NOT NULL DEFAULT 0, kill1 INTEGER NOT NULL DEFAULT 0,
        kill2 INTEGER NOT NULL DEFAULT 0, kill3 INTEGER NOT NULL DEFAULT 0,
        PRIMARY KEY(character_guid, quest_id)
    );
    """,
    # v7: profession skill (field 77, see quests.F_PROFESSION_SKILL); no crafting raises it yet.
    "ALTER TABLE characters ADD COLUMN profession_skill INTEGER NOT NULL DEFAULT 0;",
    # v8: friends (kind 0) and ignore list (kind 1) per character, see social.py. A player is on
    # at most one of the two lists, like the client's DlgFriendList.
    """
    CREATE TABLE character_social (
        character_guid INTEGER NOT NULL REFERENCES characters(guid),
        other_guid INTEGER NOT NULL REFERENCES characters(guid),
        kind INTEGER NOT NULL CHECK(kind IN (0, 1)),
        PRIMARY KEY(character_guid, other_guid)
    );
    CREATE INDEX character_social_other ON character_social(other_guid);
    """,
    # v9: mail (mail.py). items = JSON [[entry, count], ...] taken out of the sender's bag;
    # returned = 1 once sent back to the sender (cannot be returned again).
    """
    CREATE TABLE character_mail (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        owner_guid INTEGER NOT NULL REFERENCES characters(guid),
        sender_guid INTEGER NOT NULL, sender_name TEXT NOT NULL,
        type INTEGER NOT NULL DEFAULT 0,
        subject TEXT NOT NULL, body TEXT NOT NULL,
        money INTEGER NOT NULL DEFAULT 0, items TEXT NOT NULL DEFAULT '[]',
        is_read INTEGER NOT NULL DEFAULT 0, returned INTEGER NOT NULL DEFAULT 0,
        created_at INTEGER NOT NULL, expires_at INTEGER NOT NULL
    );
    CREATE INDEX character_mail_owner ON character_mail(owner_guid);
    """,
    # v10: auction house (auction.py owns the SQL and the table text).
    "AUCTIONS",
    # v11: an item's random prefix (the iOS prefixes table id, server_tables.py; 0 = none).
    "ALTER TABLE items ADD COLUMN prefix INTEGER NOT NULL DEFAULT 0;",
]

# Learned talent ranks per character (talents.py), replayed in SpellInit's _LoadTalent block.
TALENT_TABLE = """
CREATE TABLE IF NOT EXISTS character_talents (
    character_guid INTEGER NOT NULL REFERENCES characters(guid),
    talent_id INTEGER NOT NULL, rank INTEGER NOT NULL CHECK(rank > 0),
    PRIMARY KEY(character_guid, talent_id)
);
"""


class Database:
    def __init__(self, path: str):
        if path != ":memory:":
            Path(path).parent.mkdir(parents=True, exist_ok=True)
        self.conn = sqlite3.connect(path, check_same_thread=False)
        self.conn.row_factory = sqlite3.Row
        self.conn.execute("PRAGMA foreign_keys = ON")
        self._lock = threading.RLock()
        self._migrate()
        with self._lock:
            # Outside the numbered SCHEMA so branches adding versions do not collide.
            self.conn.executescript(TALENT_TABLE)
            from .storage import STORAGE_TABLE
            self.conn.executescript(STORAGE_TABLE)
            from .services import FLAGS_TABLE
            self.conn.executescript(FLAGS_TABLE)

    def _migrate(self):
        with self._lock:
            version = self.conn.execute("PRAGMA user_version").fetchone()[0]
            for i, script in enumerate(SCHEMA[version:], start=version + 1):
                if script == "AUCTIONS":
                    from .auction import SCHEMA as script
                self.conn.executescript(script)
                self.conn.execute(f"PRAGMA user_version = {i}")
            self.conn.commit()

    def get_account(self, name: str):
        with self._lock:
            return self.conn.execute("SELECT * FROM accounts WHERE name = ?", (name,)).fetchone()

    def create_account(self, name: str, token: str | None = None, level: int = 0):
        with self._lock, self.conn:
            self.conn.execute(
                "INSERT INTO accounts (name, token, level, created_at) VALUES (?, ?, ?, ?)",
                (name, token, level, int(time.time())))
            return self.get_account(name)

    def upsert_account_token(self, name: str, token: str, level: int = 0):
        """Create the account if new, else just refresh its token. Used by the auth server so a
        later world-server Logon with this token is accepted even when accept_any_token is off."""
        with self._lock, self.conn:
            row = self.get_account(name)
            if row is None:
                return self.create_account(name, token, level)
            self.conn.execute("UPDATE accounts SET token = ? WHERE id = ?", (token, row["id"]))
            return self.get_account(name)

    def touch_login(self, account_id: int):
        with self._lock, self.conn:
            self.conn.execute("UPDATE accounts SET last_login_at = ? WHERE id = ?",
                              (int(time.time()), account_id))

    def list_characters(self, account_id: int):
        with self._lock:
            return self.conn.execute(
                "SELECT * FROM characters WHERE account_id = ? AND deleted = 0 ORDER BY guid",
                (account_id,)).fetchall()

    def get_character(self, guid: int):
        with self._lock:
            return self.conn.execute("SELECT * FROM characters WHERE guid = ?", (guid,)).fetchone()

    def create_character(self, account_id: int, name: str, race: int, klass: int,
                         gender: int = 0, appearance: bytes = b"") -> "sqlite3.Row":
        with self._lock, self.conn:
            cur = self.conn.execute(
                "INSERT INTO characters (account_id, name, race, class, gender, level, "
                "map_id, appearance, created_at) VALUES (?, ?, ?, ?, ?, 1, 0, ?, ?)",
                (account_id, name, race, klass, gender, appearance, int(time.time())))
            return self.conn.execute("SELECT * FROM characters WHERE guid = ?",
                                     (cur.lastrowid,)).fetchone()

    def admin_characters(self):
        with self._lock:
            return self.conn.execute(
                "SELECT c.*, a.name AS account FROM characters c JOIN accounts a "
                "ON a.id = c.account_id WHERE c.deleted = 0 ORDER BY c.guid").fetchall()

    def update_character(self, guid, changes):
        """Apply already validated editor fields in one transaction."""
        allowed = {'level', 'race', 'class', 'gender', 'appearance', 'money', 'profession_skill'}
        if not changes or not set(changes) <= allowed:
            raise ValueError('unsupported character changes')
        columns = list(changes)
        assignments = ', '.join('"' + key + '" = ?' for key in columns)
        with self._lock, self.conn:
            self.conn.execute('UPDATE characters SET ' + assignments +
                              ' WHERE guid = ? AND deleted = 0',
                              [changes[key] for key in columns] + [guid])

    def set_character_level(self, guid: int, level: int):
        with self._lock, self.conn:
            self.conn.execute("UPDATE characters SET level = ? WHERE guid = ?", (level, guid))

    def save_character_position(self, guid: int, map_id: int, x: float, y: float, z: float):
        with self._lock, self.conn:
            self.conn.execute("UPDATE characters SET map_id = ?, x = ?, y = ?, z = ? WHERE guid = ?",
                              (map_id, x, y, z, guid))

    def set_character_xp(self, guid: int, xp: int):
        with self._lock, self.conn:
            self.conn.execute("UPDATE characters SET xp = ? WHERE guid = ?", (xp, guid))

    def set_character_progress(self, guid: int, level: int, xp: int):
        with self._lock, self.conn:
            self.conn.execute("UPDATE characters SET level = ?, xp = ? WHERE guid = ?",
                              (level, xp, guid))

    def delete_character(self, guid: int, account_id: int) -> bool:
        with self._lock, self.conn:
            cur = self.conn.execute(
                "UPDATE characters SET deleted = 1 WHERE guid = ? AND account_id = ?",
                (guid, account_id))
            return cur.rowcount > 0

    def find_character(self, identifier):
        with self._lock:
            if type(identifier) is int:
                return self.conn.execute(
                    "SELECT * FROM characters WHERE guid = ? AND deleted = 0",
                    (identifier,)).fetchone()
            return self.conn.execute(
                "SELECT * FROM characters WHERE name = ? AND deleted = 0",
                (identifier,)).fetchone()

    # -- friends / ignore list (social.py) --------------------------------------
    def list_social(self, character_guid):
        """Rows of (other_guid, kind, name) for live characters, friends first, by name."""
        with self._lock:
            return self.conn.execute(
                "SELECT s.other_guid, s.kind, c.name, c.level, c.race, c.class, c.gender "
                "FROM character_social s JOIN characters c ON c.guid = s.other_guid "
                "WHERE s.character_guid = ? AND c.deleted = 0 ORDER BY s.kind, c.name",
                (character_guid,)).fetchall()

    def set_social(self, character_guid, other_guid, kind):
        with self._lock, self.conn:
            self.conn.execute(
                "INSERT INTO character_social VALUES (?, ?, ?) ON CONFLICT(character_guid, "
                "other_guid) DO UPDATE SET kind = excluded.kind",
                (character_guid, other_guid, kind))

    def delete_social(self, character_guid, other_guid, kind):
        with self._lock, self.conn:
            cur = self.conn.execute(
                "DELETE FROM character_social WHERE character_guid = ? AND other_guid = ? "
                "AND kind = ?", (character_guid, other_guid, kind))
            return cur.rowcount > 0

    def social_kind(self, character_guid, other_guid):
        with self._lock:
            row = self.conn.execute(
                "SELECT kind FROM character_social WHERE character_guid = ? AND other_guid = ?",
                (character_guid, other_guid)).fetchone()
            return None if row is None else row[0]

    def social_watchers(self, other_guid, kind=0):
        """Characters that have other_guid on their friends (kind 0) list."""
        with self._lock:
            return [r[0] for r in self.conn.execute(
                "SELECT character_guid FROM character_social WHERE other_guid = ? AND kind = ?",
                (other_guid, kind))]

    # -- mail (mail.py) ------------------------------------------------------------
    def list_mail(self, owner_guid):
        """Newest first; sender_name follows the sender's current name when they still exist."""
        with self._lock:
            return self.conn.execute(
                "SELECT m.*, COALESCE(c.name, m.sender_name) AS sender "
                "FROM character_mail m LEFT JOIN characters c ON c.guid = m.sender_guid "
                "WHERE m.owner_guid = ? ORDER BY m.id DESC", (owner_guid,)).fetchall()

    def get_mail(self, owner_guid, mail_id):
        with self._lock:
            return self.conn.execute(
                "SELECT m.*, COALESCE(c.name, m.sender_name) AS sender "
                "FROM character_mail m LEFT JOIN characters c ON c.guid = m.sender_guid "
                "WHERE m.owner_guid = ? AND m.id = ?", (owner_guid, mail_id)).fetchone()

    def count_mail(self, owner_guid):
        with self._lock:
            return self.conn.execute("SELECT COUNT(*) FROM character_mail WHERE owner_guid = ?",
                                     (owner_guid,)).fetchone()[0]

    def add_mail(self, owner_guid, sender_guid, sender_name, subject, body, money, items,
                 expires_at, mail_type=0):
        import json
        with self._lock, self.conn:
            cur = self.conn.execute(
                "INSERT INTO character_mail (owner_guid, sender_guid, sender_name, type, subject, "
                "body, money, items, created_at, expires_at) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)",
                (owner_guid, sender_guid, sender_name, mail_type, subject, body, money,
                 json.dumps(items), int(time.time()), expires_at))
            return cur.lastrowid

    def update_mail(self, mail_id, **changes):
        import json
        allowed = {'owner_guid', 'sender_guid', 'sender_name', 'money', 'items', 'is_read',
                   'returned', 'expires_at'}
        if not changes or not set(changes) <= allowed:
            raise ValueError('unsupported mail changes')
        if 'items' in changes:
            changes['items'] = json.dumps(changes['items'])
        cols = list(changes)
        with self._lock, self.conn:
            self.conn.execute('UPDATE character_mail SET ' + ', '.join(c + ' = ?' for c in cols) +
                              ' WHERE id = ?', [changes[c] for c in cols] + [mail_id])

    def delete_mail(self, owner_guid, mail_id):
        with self._lock, self.conn:
            return self.conn.execute("DELETE FROM character_mail WHERE owner_guid = ? AND id = ?",
                                     (owner_guid, mail_id)).rowcount > 0

    def list_items(self, character_guid):
        with self._lock:
            return self.conn.execute(
                "SELECT * FROM items WHERE character_guid = ? ORDER BY slot",
                (character_guid,)).fetchall()

    def next_free_slot(self, character_guid):
        from .protocol.item import BAG_START, BAG_END
        with self._lock:
            used = {r["slot"] for r in self.list_items(character_guid)}
            # storage.py: the bag's capacity (the whole range until its first use stores one)
            row = self.conn.execute("SELECT bag FROM character_storage WHERE character_guid = ?",
                                    (character_guid,)).fetchone()
            end = min(BAG_END, BAG_START + row[0]) if row else BAG_END
            return next((s for s in range(BAG_START, end) if s not in used), None)

    def add_item(self, character_guid, entry_id, count=1, prefix=0):
        """Atomically reserve a bag slot and globally unique high-word-4 guid."""
        if type(entry_id) is not int or not 0 < entry_id <= 0xffffffff:
            raise ValueError("invalid item entry")
        if type(count) is not int or not 0 < count <= 0xffffffff:
            raise ValueError("invalid item count")
        with self._lock:
            try:
                self.conn.execute("BEGIN IMMEDIATE")
                if self.find_character(character_guid) is None:
                    raise ValueError("unknown character")
                slot = self.next_free_slot(character_guid)
                if slot is None:
                    raise OverflowError("bag is full")
                serial = self.conn.execute("SELECT value FROM item_serial WHERE id = 1").fetchone()[0] + 1
                if serial > 0xffffffff:
                    raise OverflowError("item serial space exhausted")
                guid = (4 << 32) | serial
                self.conn.execute("UPDATE item_serial SET value = ? WHERE id = 1", (serial,))
                self.conn.execute("INSERT INTO items (guid, character_guid, entry_id, count, slot, "
                                  "created_at, prefix) VALUES (?, ?, ?, ?, ?, ?, ?)",
                                  (guid, character_guid, entry_id, count, slot, int(time.time()), int(prefix)))
                self.conn.commit()
            except Exception:
                self.conn.rollback()
                raise
            return self.conn.execute("SELECT * FROM items WHERE guid = ?", (guid,)).fetchone()

    def delete_bag_item(self, character_guid, guid, slot, count):
        """Atomically delete a whole/partial stack; reject stale guid/slot and equipped items."""
        from .protocol.item import BAG_START, BAG_END
        if type(count) is not int or count <= 0 or not BAG_START <= slot < BAG_END:
            raise ValueError('positive count and a bag slot required')
        with self._lock:
            try:
                self.conn.execute('BEGIN IMMEDIATE')
                row = self.conn.execute(
                    'SELECT * FROM items WHERE guid=? AND character_guid=? AND slot=?',
                    (guid, character_guid, slot)).fetchone()
                if row is None:
                    raise ValueError('item no longer occupies that bag slot')
                if count > row['count']:
                    raise ValueError('delete count exceeds the stack')
                remaining = row['count'] - count
                if remaining:
                    self.conn.execute('UPDATE items SET count=? WHERE guid=?', (remaining, guid))
                else:
                    self.conn.execute('DELETE FROM items WHERE guid=?', (guid,))
                self.conn.commit()
            except Exception:
                self.conn.rollback()
                raise
            return remaining

    def move_item(self, character_guid, item_guid, dst_slot):
        """Move an item to dst_slot, swapping with whatever is there. Returns the swapped item's
        guid (or None). UNIQUE(character, slot) is respected via a temporary slot."""
        with self._lock:
            try:
                self.conn.execute("BEGIN IMMEDIATE")
                row = self.conn.execute(
                    "SELECT * FROM items WHERE guid = ? AND character_guid = ?",
                    (item_guid, character_guid)).fetchone()
                if row is None:
                    raise ValueError("unknown item")
                other = self.conn.execute(
                    "SELECT * FROM items WHERE character_guid = ? AND slot = ?",
                    (character_guid, dst_slot)).fetchone()
                src_slot = row["slot"]
                self.conn.execute("UPDATE items SET slot = -1 WHERE guid = ?", (item_guid,))
                if other is not None:
                    self.conn.execute("UPDATE items SET slot = ? WHERE guid = ?",
                                      (src_slot, other["guid"]))
                self.conn.execute("UPDATE items SET slot = ? WHERE guid = ?", (dst_slot, item_guid))
                self.conn.commit()
            except Exception:
                self.conn.rollback()
                raise
            return None if other is None else other["guid"]

    def learn_spell(self, guid, spell_id, class_id=0):
        with self._lock, self.conn:
            self.conn.execute('INSERT OR IGNORE INTO character_spells VALUES(?,?,?)', (guid, spell_id, class_id))

    def character_spells(self, guid, class_id):
        with self._lock:
            return [r[0] for r in self.conn.execute(
                'SELECT spell_id FROM character_spells WHERE character_guid=? AND class_id IN (0,?) ORDER BY spell_id',
                (guid, class_id))]

    def character_actions(self, guid):
        with self._lock:
            return {r['slot']: (r['entry'], r['kind'], r['extra']) for r in self.conn.execute(
                'SELECT * FROM character_actions WHERE character_guid=?', (guid,))}

    def set_character_action(self, guid, slot, entry, kind, extra):
        with self._lock, self.conn:
            self.conn.execute('INSERT OR REPLACE INTO character_actions VALUES(?,?,?,?,?)',
                              (guid, slot, entry, kind, extra))

    def character_talents(self, guid):
        with self._lock:
            return {r[0]: r[1] for r in self.conn.execute(
                'SELECT talent_id, rank FROM character_talents WHERE character_guid=?', (guid,))}

    def set_character_talent(self, guid, talent_id, rank):
        with self._lock, self.conn:
            self.conn.execute('INSERT OR REPLACE INTO character_talents VALUES(?,?,?)', (guid, talent_id, rank))

    def reset_character_talents(self, guid):
        with self._lock, self.conn:
            self.conn.execute('DELETE FROM character_talents WHERE character_guid=?', (guid,))

    # -- quests ----------------------------------------------------------------
    def character_quests(self, guid):
        with self._lock:
            return self.conn.execute('SELECT * FROM character_quests WHERE character_guid = ? '
                                     'ORDER BY slot', (guid,)).fetchall()

    def add_quest(self, guid, quest_id, slot):
        with self._lock, self.conn:
            # OR REPLACE: a daily/repeatable quest taken again replaces its turned-in row
            self.conn.execute('INSERT OR REPLACE INTO character_quests (character_guid, quest_id, slot) '
                              'VALUES (?, ?, ?)', (guid, quest_id, slot))

    def set_quest_kills(self, guid, quest_id, kills):
        kills = (list(kills) + [0] * 4)[:4]
        with self._lock, self.conn:
            self.conn.execute('UPDATE character_quests SET kill0 = ?, kill1 = ?, kill2 = ?, kill3 = ? '
                              'WHERE character_guid = ? AND quest_id = ?', (*kills, guid, quest_id))

    def reward_quest(self, guid, quest_id):
        with self._lock, self.conn:
            self.conn.execute('UPDATE character_quests SET rewarded = 1 '
                              'WHERE character_guid = ? AND quest_id = ?', (guid, quest_id))

    def drop_quest(self, guid, quest_id):
        with self._lock, self.conn:
            self.conn.execute('DELETE FROM character_quests WHERE character_guid = ? AND quest_id = ? '
                              'AND rewarded = 0', (guid, quest_id))

    def close(self):
        with self._lock:
            self.conn.close()
