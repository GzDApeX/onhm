"""Guilds: create, invite, join, leave, kick, ranks, remarks, rank titles, the notice, the
member list, the Guild chat channel and the guild name under heroes' names.

Wire formats: protocol/guild.py. Tables (created here, outside db.py's numbered schema so other
branches' schema versions don't collide): `guilds` and `guild_members`.

How the client gets there [C]: the Guild Manager NPCs (creature 2393/2394) sell the Guild Stone
(item 3800, sell programs 37/38; String_Menu 90 "just buy a guild stone from me and use it");
DlgGuildCreate ("Carve the guild name on the stone", 0x344) sends 0x0856 with the name and
DlgGuildCreate+0x2d8 [I: the stone's item guid]. Which client code opens DlgGuildCreate after the
stone's use is not found yet (the client sends a plain 0x031B for it); `.guild create <name>`
(GM) creates one without a stone.

Policy [I]:
  * Creating needs a Guild Stone in the bag (consumed) and a name of NAME_MIN..NAME_MAX
    characters that no other guild uses (any case). The creator is Guild Master.
  * Master and administrators invite (one pending invite per player, the invitee must be
    online); new members join as New Member. Master/administrators kick and change ranks of
    lower ranks; the master can hand mastership over (they become an administrator).
  * A master who leaves hands the guild to the highest-ranked, longest-standing member; the last
    member leaving disbands it. Rank titles: master only; the notice: master and administrators;
    remarks: your own, or any lower rank's for master/administrators.
  * At most MAX_MEMBERS (the client keeps up to 240 GMember_Info_Client records, Hero+0x2c30
    .. +0x7eb0 at 0x58 bytes each [C]).
  * Party bots (bots.py) wear their master's guild name and show in the member list as online
    New Members while they exist; they are not stored and can't be managed.
"""
import json
import logging
import time

from .protocol import character, chat, world
from .protocol import guild as gp

log = logging.getLogger("ocserver.guilds")

F_GUILD = 0x42                  # [C] HandleAddGuild / HandleQuitGuild: Object::SetU32Value(0x42)
GUILD_STONE = 3800              # [C data] items 3800 "Guild Stone" ("Use it to create your own guild!")
NAME_MIN, NAME_MAX = 2, 24      # [I]
REMARK_MAX = 64                 # [I]
NOTICE_MAX = 200                # [I]
MAX_MEMBERS = 240

TABLES = """
CREATE TABLE IF NOT EXISTS guilds (
    id      INTEGER PRIMARY KEY AUTOINCREMENT,
    name    TEXT NOT NULL UNIQUE COLLATE NOCASE,
    notice  TEXT NOT NULL DEFAULT '',
    titles  TEXT NOT NULL DEFAULT '["", "", "", ""]',
    created INTEGER NOT NULL
);
CREATE TABLE IF NOT EXISTS guild_members (
    character_guid INTEGER PRIMARY KEY REFERENCES characters(guid),
    guild_id       INTEGER NOT NULL REFERENCES guilds(id),
    rank           INTEGER NOT NULL,
    remark         TEXT NOT NULL DEFAULT '',
    joined         INTEGER NOT NULL
);
CREATE INDEX IF NOT EXISTS guild_members_guild ON guild_members(guild_id);
"""


# -- storage --------------------------------------------------------------------------
class Store:
    """The two guild tables on one Database (thread-safe through its lock)."""

    def __init__(self, db):
        self.db = db
        if not getattr(db, '_guild_tables', False):
            with db._lock:
                db.conn.executescript(TABLES)
            db._guild_tables = True

    def _q(self, sql, args=()):
        with self.db._lock:
            return self.db.conn.execute(sql, args).fetchall()

    def _w(self, sql, args=()):
        with self.db._lock, self.db.conn:
            return self.db.conn.execute(sql, args)

    def get(self, guild_id):
        rows = self._q("SELECT * FROM guilds WHERE id = ?", (guild_id,))
        return rows[0] if rows else None

    def by_name(self, name):
        rows = self._q("SELECT * FROM guilds WHERE name = ?", (name,))
        return rows[0] if rows else None

    def membership(self, character_guid):
        rows = self._q("SELECT * FROM guild_members WHERE character_guid = ?", (character_guid,))
        return rows[0] if rows else None

    def members(self, guild_id):
        """Members with their character rows (deleted characters left out), oldest first."""
        return self._q(
            "SELECT m.*, c.name, c.level, c.class, c.gender FROM guild_members m "
            "JOIN characters c ON c.guid = m.character_guid "
            "WHERE m.guild_id = ? AND c.deleted = 0 ORDER BY m.joined, m.character_guid", (guild_id,))

    def create(self, name, master_guid):
        """New guild id, or None when the name is taken."""
        if self.by_name(name) is not None:
            return None
        with self.db._lock, self.db.conn:
            now = int(time.time())
            cur = self.db.conn.execute("INSERT INTO guilds (name, created) VALUES (?, ?)", (name, now))
            gid = cur.lastrowid
            self.db.conn.execute("INSERT INTO guild_members VALUES (?, ?, ?, '', ?)",
                                 (master_guid, gid, gp.MASTER, now))
        return gid

    def add(self, guild_id, character_guid, rank=gp.NEW_MEMBER):
        self._w("INSERT OR REPLACE INTO guild_members VALUES (?, ?, ?, '', ?)",
                (character_guid, guild_id, rank, int(time.time())))

    def remove(self, character_guid):
        self._w("DELETE FROM guild_members WHERE character_guid = ?", (character_guid,))

    def set_rank(self, character_guid, rank):
        self._w("UPDATE guild_members SET rank = ? WHERE character_guid = ?", (rank, character_guid))

    def set_remark(self, character_guid, remark):
        self._w("UPDATE guild_members SET remark = ? WHERE character_guid = ?", (remark, character_guid))

    def set_notice(self, guild_id, notice):
        self._w("UPDATE guilds SET notice = ? WHERE id = ?", (notice, guild_id))

    def titles(self, row):
        try:
            out = [str(t) for t in json.loads(row["titles"])]
        except (ValueError, TypeError):
            out = []
        return (out + [""] * 4)[:4]

    def set_title(self, guild_id, rank, title):
        titles = self.titles(self.get(guild_id))
        titles[rank] = title
        self._w("UPDATE guilds SET titles = ? WHERE id = ?", (json.dumps(titles), guild_id))

    def disband(self, guild_id):
        with self.db._lock, self.db.conn:
            self.db.conn.execute("DELETE FROM guild_members WHERE guild_id = ?", (guild_id,))
            self.db.conn.execute("DELETE FROM guilds WHERE id = ?", (guild_id,))


# -- server-wide state ------------------------------------------------------------------
class Guilds:
    """Pending invites and the online-member helpers, one per server."""

    def __init__(self, server):
        self.server = server
        self.invites = {}           # invitee db guid -> (guild id, inviter db guid)

    @staticmethod
    def of(server):
        if getattr(server, 'guilds', None) is None:
            server.guilds = Guilds(server)
        return server.guilds

    def online(self):
        return [o for o in self.server.sessions if o.world_ready and o.selected_guid is not None]

    def session_of(self, db_guid):
        return next((o for o in self.online() if o.selected_guid == db_guid), None)

    def session_named(self, name):
        name = name.lower()
        return next((o for o in self.online() if o.selected_row["name"].lower() == name), None)

    def online_members(self, store, guild_id):
        guids = {r["character_guid"] for r in store.members(guild_id)}
        return [o for o in self.online() if o.selected_guid in guids]

    def bots_of(self, session):
        bots = getattr(self.server, 'bots', None)
        return list(bots.mine(session)) if bots is not None else []


def store(session) -> Store:
    return Store(session.db)


def tag(session):
    """(guild id, guild name) of the session's hero, (0, "") outside a guild: ObjectCreate field
    0x42 and the name drawn under the hero's."""
    if session.selected_guid is None:
        return 0, ""
    st = store(session)
    m = st.membership(session.selected_guid)
    g = st.get(m["guild_id"]) if m else None
    return (g["id"], g["name"]) if g else (0, "")


def guild_info(session, guild_id, with_members=True):
    """protocol GuildInfo for a guild, members online-aware (bots of online members added)."""
    st, gs = store(session), Guilds.of(session.server)
    row = st.get(guild_id)
    if row is None:
        return None
    info = gp.GuildInfo(row["id"], row["name"], st.titles(row), row["notice"])
    if not with_members:
        info.members = [None] * len(st.members(guild_id))
        return info
    for m in st.members(guild_id):
        o = gs.session_of(m["character_guid"])
        info.members.append(gp.MemberInfo(
            m["character_guid"], m["name"], m["rank"],
            level=o.hero_fields.get(character.F_LEVEL, m["level"]) if o else m["level"],
            klass=m["class"], gender=m["gender"], online=o is not None,
            map_id=(o.map_id or 0) if o else 0, pos=tuple(o.hero_pos) if o else (0.0, 0.0, 0.0),
            remark=m["remark"]))
        for bot in gs.bots_of(o) if o else ():
            info.members.append(gp.MemberInfo(
                bot.guid, bot.name, gp.NEW_MEMBER, level=bot.level, klass=bot.klass,
                gender=getattr(bot, 'gender', 0), online=True, map_id=bot.map_id or 0,
                pos=tuple(bot.pos), remark="Party bot"))
    return info


class GuildSession:
    """One hero's guild requests."""

    def __init__(self, session):
        self.s = session

    # -- helpers ------------------------------------------------------------------
    @property
    def st(self):
        return store(self.s)

    @property
    def gs(self):
        return Guilds.of(self.s.server)

    @property
    def name(self):
        return self.s.selected_row["name"]

    def me(self):
        return self.st.membership(self.s.selected_guid)

    def system(self, text):
        self.s.send(0x0421, chat.build_chat_message(character.wire_guid(self.s.selected_guid),
                                                    "System", chat.SPEAK, text))

    def show_tag(self, target, gid, gname):
        """Field 0x42 and the name tag on `target`'s hero, for that session and its bots."""
        wire = character.wire_guid(target.selected_guid)
        target.hero_fields[F_GUILD] = gid
        target.send(0x009E, world.build_value_update(wire, {F_GUILD: gid}))
        target.send(0x0232, gp.build_player_change_guild(wire, gname))
        for bot in self.gs.bots_of(target):
            if getattr(bot, 'shown', False):
                target.send(0x0232, gp.build_player_change_guild(bot.guid, gname))

    def broadcast(self, guild_id, opcode, payload):
        for o in self.gs.online_members(self.st, guild_id):
            o.send(opcode, payload)

    def push_info(self, guild_id):
        """Every online member's guild window gets the new state (0x0869)."""
        for o in self.gs.online_members(self.st, guild_id):
            o.send(0x0869, gp.build_guild_info(guild_info(o, guild_id), True))

    def find_stone(self, stone_guid):
        rows = [r for r in self.s.db.list_items(self.s.selected_guid) if r["entry_id"] == GUILD_STONE]
        return next((r for r in rows if stone_guid and (r["guid"] == stone_guid or
                                                        r["guid"] & 0xFFFFFFFF == stone_guid & 0xFFFFFFFF)),
                    rows[0] if rows else None)

    # -- world entry ------------------------------------------------------------------
    def entered(self):
        """After the hero's ObjectCreate: the bots' name tags (the hero's own is in its create)."""
        gid, gname = tag(self.s)
        if gid:
            for bot in self.gs.bots_of(self.s):
                if getattr(bot, 'shown', False):
                    self.s.send(0x0232, gp.build_player_change_guild(bot.guid, gname))

    # -- requests ---------------------------------------------------------------------
    def on_get_info(self, payload=b""):
        m = self.me()
        self.s.send(0x0867, gp.build_guild_info(guild_info(self.s, m["guild_id"], False) if m else None, False))

    def on_get_members(self, payload=b""):
        m = self.me()
        self.s.send(0x0869, gp.build_guild_info(guild_info(self.s, m["guild_id"]) if m else None, True))

    def create(self, name, stone=None, need_stone=True):
        """Create a guild; returns the 0x0857 result (guild id or an error code)."""
        name = name.strip()
        if self.me() is not None or not NAME_MIN <= len(name) <= NAME_MAX:
            result = gp.CREATE_FAILED
        elif need_stone and stone is None:
            result = gp.CREATE_FAILED
        else:
            result = self.st.create(name, self.s.selected_guid) or gp.CREATE_NAME_TAKEN
        self.s.send(0x0857, gp.build_add_guild(result))
        log.info("%s guild create %r -> %d", self.s.peer, name, result)
        if result > 0:
            if stone is not None:
                from .item_service import delete_bag_item
                delete_bag_item(self.s.server, self.s.db, self.s.selected_guid, stone["guid"], stone["slot"], 1)
            self.show_tag(self.s, result, name)
            self.on_get_members()
        return result

    def on_create(self, payload):
        name, stone_guid = gp.parse_add_guild(payload)
        self.create(name, self.find_stone(stone_guid))

    def leave(self):
        m = self.me()
        if m is None:
            return False
        gid = m["guild_id"]
        self.st.remove(self.s.selected_guid)
        rest = self.st.members(gid)
        if not rest:
            self.st.disband(gid)
        elif m["rank"] == gp.MASTER:
            heir = min(rest, key=lambda r: (r["rank"], r["joined"]))
            self.st.set_rank(heir["character_guid"], gp.MASTER)
            self.broadcast(gid, gp.MSG_MASTER, gp.build_guild_msg(heir["name"]))
        self.s.send(0x0859, gp.build_quit_guild(True))
        self.show_tag(self.s, 0, "")
        if rest:
            self.broadcast(gid, gp.MSG_LEFT, gp.build_guild_msg(self.name))
        log.info("%s left guild %d%s", self.s.peer, gid, "" if rest else " (disbanded)")
        return True

    def on_quit(self, payload):
        if not self.leave():
            self.s.send(0x0859, gp.build_quit_guild(False))

    def invite(self, target_name):
        """Returns the 0x085B code."""
        me = self.me()
        if me is None or me["rank"] > gp.ADMIN:
            return None
        row = self.s.db.find_character(target_name)
        if row is None:
            return gp.INVITE_NO_PLAYER
        target_name = row["name"]
        other = self.st.membership(row["guid"])
        if other is not None:
            return gp.INVITE_SAME_GUILD if other["guild_id"] == me["guild_id"] else gp.INVITE_HAS_GUILD
        target = self.gs.session_of(row["guid"])
        if target is None:
            return gp.INVITE_OFFLINE
        if len(self.st.members(me["guild_id"])) >= MAX_MEMBERS:
            return gp.INVITE_FULL
        pending = self.gs.invites.get(row["guid"])
        if pending and pending[0] == me["guild_id"]:
            return gp.INVITE_PENDING
        if target.social.ignores(self.s.selected_guid):
            return gp.INVITE_OFFLINE          # [I] an ignoring player looks offline
        self.gs.invites[row["guid"]] = (me["guild_id"], self.s.selected_guid)
        g = self.st.get(me["guild_id"])
        target.send(0x085D, gp.build_invite_recv(self.name, g["name"], self.s.selected_guid, g["id"]))
        log.info("%s guild invite %s -> %s", self.s.peer, self.name, target_name)
        return gp.INVITE_SENT

    def on_invite(self, payload):
        name = gp.parse_invite(payload)
        code = self.invite(name)
        if code is None:
            return self.system("Only the guild master and administrators can invite.")
        row = self.s.db.find_character(name)
        self.s.send(0x085B, gp.build_invite_result(code, row["name"] if row else name))

    def answer(self, guild_id, accept):
        pending = self.gs.invites.pop(self.s.selected_guid, None)
        if pending is None or pending[0] != guild_id:
            return False
        inviter = self.gs.session_of(pending[1])
        g = self.st.get(guild_id)
        if accept and (g is None or self.me() is not None
                       or len(self.st.members(guild_id)) >= MAX_MEMBERS):
            accept = False
        if accept:
            self.st.add(guild_id, self.s.selected_guid)
            self.s.send(0x085F, gp.build_receiver_result(True))
            self.show_tag(self.s, guild_id, g["name"])
        if inviter is not None:
            inviter.send(0x085E, gp.build_invitor_result(self.name, accept))
        if accept:
            self.broadcast(guild_id, gp.MSG_JOINED, gp.build_guild_msg(self.name))
        log.info("%s guild invite to %d %s", self.s.peer, guild_id, "accepted" if accept else "declined")
        return accept

    def on_invite_answer(self, payload):
        guild_id, _inviter, accept = gp.parse_invite_answer(payload)
        self.answer(guild_id, accept)

    def on_invite_respon(self, payload):
        guild_id, _inviter, _error = gp.parse_invite_respon(payload)
        self.answer(guild_id, False)

    def _target(self, member_guid):
        """(my membership, the target's) in the same guild, else (me, None)."""
        me = self.me()
        if me is None:
            return None, None
        other = self.st.membership(member_guid)
        if other is None or other["guild_id"] != me["guild_id"]:
            return me, None
        return me, other

    def _char_name(self, guid):
        row = self.s.db.find_character(guid)
        return row["name"] if row else "?"

    def kick(self, member_guid):
        me, other = self._target(member_guid)
        if other is None or me["rank"] > gp.ADMIN or other["rank"] <= me["rank"]:
            return False
        gid, name = me["guild_id"], self._char_name(member_guid)
        self.st.remove(member_guid)
        target = self.gs.session_of(member_guid)
        if target is not None:
            target.send(0x0861, gp.build_kicked())
            self.show_tag(target, 0, "")
        self.broadcast(gid, gp.MSG_KICKED, gp.build_guild_msg(name))
        log.info("%s guild kick %s from %d", self.s.peer, name, gid)
        return True

    def on_kick(self, payload):
        if not self.kick(gp.parse_member(payload)):
            self.system("You can't kick that member.")

    def set_rank(self, member_guid, rank):
        me, other = self._target(member_guid)
        if other is None or member_guid == self.s.selected_guid or not 0 <= rank <= gp.NEW_MEMBER:
            return False
        if me["rank"] > gp.ADMIN or other["rank"] <= me["rank"]:
            return False
        gid, name = me["guild_id"], self._char_name(member_guid)
        if rank == gp.MASTER:
            if me["rank"] != gp.MASTER:
                return False
            self.st.set_rank(member_guid, gp.MASTER)
            self.st.set_rank(self.s.selected_guid, gp.ADMIN)
            self.broadcast(gid, gp.MSG_MASTER, gp.build_guild_msg(name))
        else:
            if rank <= me["rank"] and me["rank"] != gp.MASTER:
                return False
            self.st.set_rank(member_guid, rank)
            self.broadcast(gid, gp.MSG_RANK, gp.build_guild_msg(self.name, name, "", rank))
        self.s.send(0x0863, gp.build_rise(name, member_guid, rank))
        log.info("%s guild rank %s -> %d", self.s.peer, name, rank)
        return True

    def on_rise(self, payload):
        member, rank = gp.parse_rise(payload)
        if not self.set_rank(member, rank):
            self.system("You can't change that member's rank.")

    def on_remark(self, payload):
        member, remark = gp.parse_u32_str(payload)
        me, other = self._target(member)
        remark = remark[:REMARK_MAX]
        if other is None or (member != self.s.selected_guid and
                             (me["rank"] > gp.ADMIN or other["rank"] <= me["rank"])):
            return self.system("You can't edit that remark.")
        self.st.set_remark(member, remark)
        self.s.send(0x0865, gp.build_remark(remark))

    def on_title(self, payload):
        rank, title = gp.parse_u32_str(payload)
        me = self.me()
        if me is None or me["rank"] != gp.MASTER or not 0 <= rank <= gp.NEW_MEMBER:
            return self.system("Only the guild master can rename ranks.")
        self.st.set_title(me["guild_id"], rank, title.strip()[:NAME_MAX])
        self.s.send(0x086B, gp.build_ack())
        self.push_info(me["guild_id"])

    def set_notice(self, notice):
        me = self.me()
        if me is None or me["rank"] > gp.ADMIN:
            return False
        notice = notice.strip()[:NOTICE_MAX]
        self.st.set_notice(me["guild_id"], notice)
        self.s.send(0x086D, gp.build_ack())
        self.broadcast(me["guild_id"], gp.MSG_NOTICE, gp.build_guild_msg(notice))
        self.push_info(me["guild_id"])
        return True

    def on_tip(self, payload):
        if not self.set_notice(gp.parse_str(payload)):
            self.system("Only the guild master and administrators can change the notice.")

    # -- guild chat -----------------------------------------------------------------
    def chat(self, m) -> bool:
        """Chat type 4 to every online member; False when not in a guild."""
        me = self.me()
        if me is None:
            return False
        body = chat.build_chat_message(character.wire_guid(self.s.selected_guid), self.name,
                                       chat.GUILD, m.text)
        for o in self.gs.online_members(self.st, me["guild_id"]):
            if o is self.s or not o.social.ignores(self.s.selected_guid):
                o.send(0x0421, body)
        return True


def of(session) -> GuildSession:
    gs = getattr(session, '_guild_session', None)
    if gs is None or gs.s is not session:
        gs = session._guild_session = GuildSession(session)
    return gs


def handlers(session) -> dict:
    """C2S guild requests for WorldSession's dispatch table (only while in the world)."""
    def in_world(name):
        def run(payload):
            if session.world_ready and session.selected_guid is not None:
                getattr(of(session), name)(payload)
        return run

    def selected(name):
        # [C] the select response's handler sends 0x0868 right after Game::EnterGame, before
        # the map loads; the reply sets Hero+0x2b40 (the guild id every request carries).
        def run(payload):
            if session.selected_guid is not None:
                getattr(of(session), name)(payload)
            elif session.account is not None:       # no hero yet: "no guild"
                session.send(name == 'on_get_info' and 0x0867 or 0x0869, gp.build_guild_info(None, False))
        return run
    return {0x0866: selected('on_get_info'), 0x0868: selected('on_get_members'),0x0856: in_world('on_create'), 0x0858: in_world('on_quit'),
            0x085A: in_world('on_invite'), 0x085C: in_world('on_invite_answer'),
            0x088C: in_world('on_invite_respon'), 0x0860: in_world('on_kick'),
            0x0862: in_world('on_rise'), 0x0864: in_world('on_remark'),
            0x086A: in_world('on_title'), 0x086C: in_world('on_tip')}
