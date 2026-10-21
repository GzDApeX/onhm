"""Player-to-player chat (whispers, channels) and the friends / ignore list.

Wire formats: protocol/chat.py (0x0420/0x0421) and protocol/social.py (0x051x/0x052x, 0x0A77).
Policy here is [I] unless noted: Speak, Yell and expressions reach players on the same
map (no distance check yet), Local the sender's local channel (channels.py; the map without one),
Global, Trade and Custom every player in the world, Team the sender's group (groups.py) and Guild
the sender's guild (guilds.py). A player on someone's ignore list reaches
neither their chat nor their whispers. Errors come back as a line from "System" in the
sender's chat, worded like the client's own strings (0x351/0x353 in string.bin en.bar).
"""
import logging

from . import channels, guilds
from .protocol import chat, character, social as sp

log = logging.getLogger("ocserver.social")

FRIEND, IGNORE = 0, 1
GS_ID, GS_NAME = 1, "ONHM"      # one game server; only equality matters to the client [I]
SYSTEM = "System"
MAP_CHANNELS = {chat.SPEAK, chat.YELL, chat.LOCAL, chat.EXPRESSION}
WORLD_CHANNELS = {chat.GLOBAL, chat.TRADE, chat.CUSTOM}


def db_guid(wire_guid: int) -> int:
    return wire_guid & 0xFFFFFFFF


class Social:
    def __init__(self, session):
        self.s = session
        self.announced = None       # db guid we told friends is online

    # -- helpers -------------------------------------------------------------
    @property
    def guid(self):
        return self.s.selected_guid

    @property
    def name(self):
        return self.s.selected_row["name"] if self.s.selected_row else ""

    def wire(self):
        return character.wire_guid(self.guid)

    def online(self):
        """Other sessions with a hero in the world."""
        return [o for o in self.s.server.sessions
                if o is not self.s and o.world_ready and o.selected_guid is not None]

    def find_online(self, guid=0, name=""):
        for o in self.online():
            if (guid and o.selected_guid == db_guid(guid)) or \
               (not guid and name and o.social.name.lower() == name.lower()):
                return o
        return None

    def extend(self):
        row, fields = self.s.selected_row, self.s.hero_fields
        x, y, _ = self.s.hero_pos
        return sp.Extend(fields.get(character.F_LEVEL, row["level"]), row["race"], row["class"],
                         self.s.map_id or 0, x, y, row["gender"])

    def entry(self, other_guid, name):
        o = self.find_online(guid=character.wire_guid(other_guid))
        return sp.Entry(character.wire_guid(other_guid), name, o.social.extend() if o else None)

    def ignores(self, other_guid):
        return self.s.db.social_kind(self.guid, other_guid) == IGNORE

    def system(self, text):
        self.s.send(0x0421, chat.build_chat_message(self.wire(), SYSTEM, chat.SPEAK, text))

    # -- world entry / exit ----------------------------------------------------
    def enter(self):
        """Send the lists and tell online friends-of-me that this hero is online."""
        friends, ignored = [], []
        for r in self.s.db.list_social(self.guid):
            (friends if r["kind"] == FRIEND else ignored).append(self.entry(r["other_guid"], r["name"]))
        self.s.send(0x0522, sp.build_social_update(GS_ID, GS_NAME, friends, ignored))
        if self.announced == self.guid:      # a map change (instances.py), not a login
            return
        self.announced = self.guid
        self._announce(sp.Entry(self.wire(), self.name, self.extend()))

    def leave(self):
        if self.announced is None:
            return
        guid, self.announced = self.announced, None
        self._announce(sp.Entry(character.wire_guid(guid), self.name), guid)

    def _announce(self, entry, guid=None):
        watchers = set(self.s.db.social_watchers(guid or self.guid))
        body = sp.build_online_status(entry, GS_ID, GS_NAME)
        for o in self.online():
            if o.selected_guid in watchers:
                o.send(0x051A, body)

    # -- chat ------------------------------------------------------------------
    def chat(self, m):
        if m.type == chat.WHISPER:
            return self.whisper(m)
        if m.type in MAP_CHANNELS or m.type in WORLD_CHANNELS:
            body = chat.build_chat_message(self.wire(), self.name, m.type, m.text)
            self.s.send(0x0421, body)
            for o in self.online():
                if (m.type in WORLD_CHANNELS or
                        (channels.same_local(self.s, o) if m.type == chat.LOCAL else o.map_id == self.s.map_id)) \
                        and not o.social.ignores(self.guid):
                    o.send(0x0421, body)
            return
        if m.type == chat.TEAM and self.s.party.group() is not None:
            body = chat.build_chat_message(self.wire(), self.name, m.type, m.text)
            for member in self.s.party.group().members.values():
                member.send(0x0421, body)            # groups.py; offline members drop it
            return
        if m.type == chat.GUILD and guilds.of(self.s).chat(m):
            return
        self.system({chat.TEAM: "You are not in a team.",
                     chat.GUILD: "You are not in a guild."}.get(m.type, "That channel is not available."))

    def whisper(self, m):
        # [C] SendChatMessage: u64 target guid and the target name (DlgChatText::BeginInput).
        target = self.find_online(guid=m.target) if m.target else None
        target = target or self.find_online(name=m.target_name)
        if target is None:
            row = self.s.db.find_character(m.target_name) if m.target_name else (
                self.s.db.find_character(db_guid(m.target)) if m.target else None)
            if row is None:
                return self.system(f"Player [{m.target_name or '?'}] does not exist.")
            return self.system(f"Player [{row['name']}] is offline.")
        if target.selected_guid == self.guid:
            return
        body = chat.build_chat_message(self.wire(), self.name, chat.WHISPER, m.text,
                                       target.social.wire(), target.social.name)
        self.s.send(0x0421, body)               # client shows "To <name>: ..."
        if not target.social.ignores(self.guid):
            target.send(0x0421, body)
        log.info("%s whisper %s -> %s", self.s.peer, self.name, target.social.name)

    # -- friends / ignore list -------------------------------------------------
    def on_add(self, payload):
        req = sp.parse_social_add(payload)
        row = self.s.db.find_character(db_guid(req.guid) if req.guid else req.name)
        if row is None:
            return self.system(f"Player [{req.name or '?'}] does not exist.")
        if row["guid"] == self.guid:
            return
        kind = FRIEND if req.is_friend else IGNORE
        prev = self.s.db.social_kind(self.guid, row["guid"])
        self.s.db.set_social(self.guid, row["guid"], kind)
        entry = self.entry(row["guid"], row["name"])
        if prev is not None and prev != kind:    # moved between the lists: drop the old copy [I]
            self.s.send(0x0524, sp.build_social_del_resp(prev == FRIEND, entry.guid))
        self.s.send(0x0523, sp.build_social_add_resp(req.is_friend, entry, GS_ID, GS_NAME))
        log.info("%s social add %s kind=%d", self.s.peer, row["name"], kind)
        other = self.find_online(guid=entry.guid)
        if kind == FRIEND and other and self.s.db.social_kind(row["guid"], self.guid) != FRIEND:
            other.send(0x0A77, sp.build_add_friend_msg(self.name))

    def on_del(self, payload):
        guid, is_friend = sp.parse_social_del(payload)
        self.s.db.delete_social(self.guid, db_guid(guid), FRIEND if is_friend else IGNORE)
        self.s.send(0x0524, sp.build_social_del_resp(is_friend, guid))

    def on_extend_update(self, payload):
        entries = [self.entry(r["other_guid"], r["name"])
                   for r in self.s.db.list_social(self.guid) if r["kind"] == FRIEND]
        self.s.send(0x051C, sp.build_extend_update([e for e in entries if e.extend]))


def handlers(session) -> dict:
    """C2S social requests for WorldSession's dispatch table (only while in the world)."""
    def in_world(fn):
        def run(payload):
            if session.world_ready and session.selected_guid is not None:
                fn(payload)
        return run
    s = session.social
    return {0x051F: in_world(s.on_add), 0x0520: in_world(s.on_del),
            0x051B: in_world(s.on_extend_update)}
