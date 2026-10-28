"""Groups (parties; the client calls them teams): invite, accept/decline, leave, kick, leader,
loot settings, the party frames, shared kill XP and shared corpses.

Wire formats: protocol/team.py. Policy here is [I] unless noted.

A group is server state (`Groups`, one per server) holding members by wire guid. A member is
anything with the `Member` interface below: `PlayerMember` wraps a logged-in session; a
server-controlled party member (the planned dungeon bots) only has to provide the same few
attributes and methods, so nothing here assumes a client is attached.

Rules [I]:
  - Four members (the client has three mate frames, DlgTeam). Only the leader invites, kicks,
    passes the lead and changes the loot settings. Errors go to the sender's chat as a System
    line worded like the client's own strings ("Team is full", "Player already has a team", ...).
  - An invite waits INVITE_SECONDS for an answer; a decline tells the inviter in chat.
  - A member who logs out stays in the group, shown offline (online byte 0); logging back in
    re-sends the group. A group whose members are all offline, or that is down to one member,
    is disbanded. A leader who leaves passes the lead to the next member.
  - Party frames: every STATE_SECONDS the members whose level/HP/power/map/position changed
    are sent to the group in one 0x0411 TeamUpdate.
  - Kill XP: members on the same map and instance within SHARE_RANGE of the killer (killer
    included) share progression.group_kill_xp. Loot: the corpse is shared too; each such
    member's copy of the creature dies with it and any of them can open it, the first to take
    an item or the money gets it (free for all; the loot method/quality is stored and shown,
    but every method behaves like free for all for now).
"""
import logging
import math

from . import progression
from .protocol import chat, character as ch, team as tp

log = logging.getLogger("ocserver.groups")

MAX_MEMBERS = 4
INVITE_SECONDS = 60.0
STATE_SECONDS = 2.0
SHARE_RANGE = 60.0          # metres from the killer
SYSTEM = "System"


class Member:
    """What a group needs from a member. Bots implement this without a session."""
    guid = 0                # wire guid
    name = ""
    online = True

    def info(self) -> tp.Member:
        raise NotImplementedError

    def send(self, opcode, payload=b""):
        pass

    def system(self, text):
        pass

    def same_place(self, other) -> bool:
        """Same map and instance, and close enough to share a kill."""
        return False


class PlayerMember(Member):
    def __init__(self, session):
        self.s = session
        self.guid = ch.wire_guid(session.selected_guid)
        self.name = session.selected_row["name"]
        self.last = None            # last tp.Member sent (offline members keep it)

    @property
    def online(self):
        return self.s is not None and self.s.world_ready and self.s.selected_guid is not None

    def info(self) -> tp.Member:
        if not self.online:
            info = self.last or tp.Member(self.guid, self.name)
            info.online = False
            return info
        s, f, row = self.s, self.s.hero_fields, self.s.selected_row

        def pct(cur, top):
            return max(0, min(100, round(100 * f.get(cur, 0) / f[top]))) if f.get(top) else 100
        x, y, z = s.hero_pos
        self.last = tp.Member(self.guid, self.name, race=row["race"], klass=row["class"],
                              gender=row["gender"], level=f.get(ch.F_LEVEL, row["level"]),
                              hp_pct=pct(ch.F_HP, ch.F_MAX_HP),
                              power_pct=pct(ch.F_RESOURCE, ch.F_MAX_RESOURCE),
                              online=True, map_id=s.map_id or 0, instance=instance_id(s),
                              x=x, y=y, z=z)
        return self.last

    def send(self, opcode, payload=b""):
        if self.online:
            self.s.send(opcode, payload)

    def system(self, text):
        if self.online:
            self.s.send(0x0421, chat.build_chat_message(self.guid, SYSTEM, chat.SPEAK, text))

    def same_place(self, other) -> bool:
        if not (self.online and other.online):
            return False
        if not isinstance(other, PlayerMember):          # a party bot (bots.py) knows its own place
            return other.same_place(self)
        a, b = self.s, other.s
        return (a.map_id == b.map_id and instance_id(a) == instance_id(b)
                and math.dist(a.hero_pos, b.hero_pos) <= SHARE_RANGE)


def instance_id(session) -> int:
    inst = getattr(session, "instance", None)
    return inst.id if inst is not None else 0


class Group:
    _serial = 0

    def __init__(self, leader: Member):
        Group._serial += 1
        self.id = Group._serial
        self.leader = leader.guid
        self.members = {leader.guid: leader}     # insertion order = join order
        self.loot_method = 0                     # [U] the client's 3 method names
        self.loot_quality = 3                    # "Excellent" (string 0x1fe + 3) [I] default
        self.sent = {}                           # guid -> last tp.Member sent in an update

    def infos(self):
        return [m.info() for m in self.members.values()]

    def broadcast(self, opcode, payload, skip=None):
        for m in self.members.values():
            if m is not skip:
                m.send(opcode, payload)

    def create_packet(self, viewer=None):
        """The member list for `viewer`, without the viewer itself: the client draws every
        listed member in its three mate frames (DlgTeam), so listing the hero put the player's
        own name in the party frames (seen with bots, 2026-10-20) [I]."""
        return tp.build_create(self.leader, self.loot_method, self.loot_quality,
                               [i for i in self.infos() if viewer is None or i.guid != viewer.guid])

    def full(self):
        return len(self.members) >= MAX_MEMBERS


class Groups:
    """Server-wide registry: groups, pending invites, the party-frame ticker."""

    def __init__(self, server):
        self.server = server
        self.by_member = {}         # wire guid -> Group
        self.invites = {}           # invitee wire guid -> (inviter wire guid, expires)
        self.timer = None

    @staticmethod
    def of(server):
        groups = getattr(server, "groups", None)
        if groups is None:
            groups = server.groups = Groups(server)
        return groups

    def now(self):
        loop = getattr(self.server, "loop", None)
        return loop.time() if loop is not None else 0.0

    def group_of(self, guid):
        return self.by_member.get(guid)

    # -- membership --------------------------------------------------------------
    def add(self, group, member):
        group.members[member.guid] = member
        self.by_member[member.guid] = group
        if len(group.members) == 2:          # new group: the leader gets the whole list too
            for m in group.members.values():
                m.send(tp.CREATE, group.create_packet(m))
        else:
            member.send(tp.CREATE, group.create_packet(member))
            group.broadcast(tp.MEMBER_ADD, tp.build_member_add(member.info()), skip=member)
        group.sent = {g: m.info() for g, m in group.members.items()}
        self._start()
        log.info("group %d: %s joined (%d members)", group.id, member.name, len(group.members))

    def remove(self, guid, kicked=False):
        group = self.by_member.pop(guid, None)
        if group is None:
            return
        member = group.members.pop(guid)
        group.sent.pop(guid, None)
        member.send(tp.DISBAND, tp.build_disband(kicked))
        group.broadcast(tp.MEMBER_QUIT, tp.build_member_quit(guid, kicked))
        log.info("group %d: %s %s", group.id, member.name, "kicked" if kicked else "left")
        if len(group.members) < 2 or not any(m.online for m in group.members.values()):
            return self.disband(group)
        if group.leader == guid:
            self.set_leader(group, next(iter(group.members)))

    def disband(self, group):
        for guid, m in list(group.members.items()):
            self.by_member.pop(guid, None)
            m.send(tp.DISBAND, tp.build_disband(False))
        group.members.clear()
        log.info("group %d disbanded", group.id)

    def set_leader(self, group, guid):
        group.leader = guid
        group.broadcast(tp.UPDATE, tp.build_update(leader=guid))

    # -- login / logout ----------------------------------------------------------
    def entered(self, session):
        """A hero entered the world (login or map change): rebind it and re-send its group."""
        guid = ch.wire_guid(session.selected_guid)
        group = self.by_member.get(guid)
        if group is None:
            return
        member = group.members[guid]
        if isinstance(member, PlayerMember):
            member.s = session
        session.party.member = member
        member.send(tp.CREATE, group.create_packet(member))
        self.push(group, force=True)

    def left(self, session):
        """Logout: the member stays, offline; a group with nobody online is dissolved."""
        guid = ch.wire_guid(session.selected_guid)
        self.invites.pop(guid, None)
        group = self.by_member.get(guid)
        if group is None:
            return
        member = group.members[guid]
        member.info()                 # keep the last state for the offline frame
        if isinstance(member, PlayerMember):
            member.s = None
        if not any(m.online for m in group.members.values()):
            return self.disband(group)
        self.push(group)

    # -- party frames --------------------------------------------------------------
    def _start(self):
        loop = getattr(self.server, "loop", None)
        if self.timer is None and loop is not None:
            self.timer = loop.call_later(STATE_SECONDS, self.tick)

    def tick(self):
        self.timer = None
        groups = {id(g): g for g in self.by_member.values()}
        for group in groups.values():
            self.push(group)
        if self.by_member:
            self._start()

    def push(self, group, force=False):
        changed = []
        for guid, m in group.members.items():
            info = m.info()
            if force or group.sent.get(guid) != info:
                changed.append(info)
                group.sent[guid] = info
        for m in group.members.values():
            others = [i for i in changed if i.guid != m.guid]
            if others:
                m.send(tp.UPDATE, tp.build_update(members=others))

    # -- kills -----------------------------------------------------------------------
    def nearby(self, session):
        """Members sharing a kill with this session's hero: (member, session) incl. the killer."""
        guid = ch.wire_guid(session.selected_guid)
        group = self.by_member.get(guid)
        me = group.members.get(guid) if group else None
        if me is None:
            return []
        return [m for m in group.members.values() if m is me or me.same_place(m)]


class Party:
    """One session's side: the C2S handlers and the kill hooks gameplay calls."""

    def __init__(self, session):
        self.s = session
        self.member = None

    @property
    def groups(self):
        return Groups.of(self.s.server)

    def me(self):
        if self.member is None or getattr(self.member, "s", None) is not self.s:
            group = self.groups.group_of(ch.wire_guid(self.s.selected_guid))
            self.member = group.members.get(ch.wire_guid(self.s.selected_guid)) if group else None
        return self.member or PlayerMember(self.s)

    def group(self):
        return self.groups.group_of(ch.wire_guid(self.s.selected_guid))

    def system(self, text):
        self.me().system(text)

    def find_online(self, guid=0, name=""):
        for o in self.s.server.sessions:
            if o.world_ready and o.selected_guid is not None and o is not self.s:
                if (guid and ch.wire_guid(o.selected_guid) == guid) or \
                   (not guid and name and o.selected_row["name"].lower() == name.lower()):
                    return o
        return None

    # -- C2S ---------------------------------------------------------------------------
    def on_invite(self, payload):
        req = tp.parse_invite(payload)
        from .bot_menu import on_invite
        if on_invite(self.s, guid=req.guid, name=req.name):     # bots: class menu / add by class name
            return
        target = self.find_online(guid=req.guid, name=req.name)
        if target is None:
            row = self.s.db.find_character(req.name if req.name else req.guid & 0xFFFFFFFF)
            if row is None:
                return self.system(f"Player [{req.name or '?'}] does not exist.")
            return self.system(f"Player [{row['name']}] is offline.")
        groups, group = self.groups, self.group()
        me, them = ch.wire_guid(self.s.selected_guid), ch.wire_guid(target.selected_guid)
        if group is not None and group.leader != me:
            return self.system("Not the team leader")
        if group is not None and group.full():
            return self.system("Team is full")
        if groups.group_of(them) is not None:
            return self.system("Player already has a team")
        pending = groups.invites.get(them)
        if pending and pending[1] > groups.now():
            return self.system(f"Player [{target.selected_row['name']}] has been invited already.")
        groups.invites[them] = (me, groups.now() + INVITE_SECONDS)
        target.send(tp.INVITE, tp.build_invite(me, self.s.selected_row["name"]))
        self.s.send(tp.INVITE_SENT)
        log.info("%s team invite %s -> %s", self.s.peer, self.s.selected_row["name"],
                 target.selected_row["name"])

    def on_accept(self, payload):
        accept = tp.parse_accept(payload)
        groups = self.groups
        me = ch.wire_guid(self.s.selected_guid)
        inviter_guid, expires = groups.invites.pop(me, (0, 0))
        inviter = self.find_online(guid=inviter_guid) if inviter_guid else None
        if inviter is None or expires < groups.now():
            return self.system("The invitation is no longer valid.") if accept else None
        if not accept:
            return inviter.party.system(f"{self.s.selected_row['name']} declined your invitation.")
        if groups.group_of(me) is not None:
            return
        group = groups.group_of(inviter_guid)
        if group is None:
            leader = inviter.party.me()
            group = Group(leader)
            groups.by_member[leader.guid] = group
            inviter.party.member = leader
        elif group.full():
            return self.system("Team is full")
        self.member = PlayerMember(self.s)
        groups.add(group, self.member)

    def on_quit(self, payload):
        self.groups.remove(ch.wire_guid(self.s.selected_guid))

    def _leader_group(self):
        group = self.group()
        if group is None:
            self.system("You aren't on a team.")
            return None
        if group.leader != ch.wire_guid(self.s.selected_guid):
            self.system("Only a team leader can perform this action.")
            return None
        return group

    def on_kick(self, payload):
        guid = tp.parse_guid(payload)
        group = self._leader_group()
        if group is None or guid not in group.members:
            return
        from .bot_menu import on_kick
        if on_kick(self.s, guid):                 # a party bot leaves for good (bot_menu.py)
            return
        if guid == group.leader:
            return self.groups.remove(guid)
        self.groups.remove(guid, kicked=True)

    def on_leader(self, payload):
        guid = tp.parse_guid(payload)
        group = self._leader_group()
        from .bots import is_bot_guid
        if group is not None and is_bot_guid(guid):
            return self.system("Bots can't lead the team.")
        if group is not None and guid in group.members and guid != group.leader:
            self.groups.set_leader(group, guid)

    def on_loot_method(self, payload):
        group = self._leader_group()
        if group is not None:
            group.loot_method = tp.parse_u32(payload)
            group.broadcast(tp.UPDATE, tp.build_update(loot_method=group.loot_method))

    def on_loot_quality(self, payload):
        group = self._leader_group()
        if group is not None:
            group.loot_quality = tp.parse_u32(payload)
            group.broadcast(tp.UPDATE, tp.build_update(loot_quality=group.loot_quality))

    # -- gameplay hooks ------------------------------------------------------------------
    def kill_xp(self, mob):
        """XP for a kill by this hero: shared with nearby members when grouped. Grants the other
        members' share here and returns the killer's own amount."""
        members = [m for m in self.groups.nearby(self.s) if isinstance(m, PlayerMember)] \
            if self.group() else []
        if len(members) < 2:
            return None
        levels = [m.s.hero_fields.get(ch.F_LEVEL, 1) for m in members]
        mine = 0
        for m, amount in zip(members, progression.group_kill_xp(mob["level"], levels, mob.get("rank", 0))):
            if m.s is self.s:
                mine = amount
            elif m.s.gameplay and m.s.hero_fields.get(ch.F_LEVEL, 1) < m.s.level_cap:
                m.s.gameplay.grant_xp(amount, f"group kill of {mob['name']} (level {mob['level']})")
        return mine

    def share_kill(self, guid, corpse):
        """The other nearby members' copy of the creature dies too and shows the same corpse."""
        if self.group() is None:
            return
        for m in self.groups.nearby(self.s):
            if isinstance(m, PlayerMember) and m.s is not self.s and m.s.gameplay:
                m.s.gameplay.corpses.share(guid, corpse)


def handlers(session) -> dict:
    """C2S team requests for WorldSession's dispatch table (only while in the world)."""
    def in_world(fn):
        def run(payload):
            if session.world_ready and session.selected_guid is not None:
                fn(payload)
        return run
    p = session.party
    return {tp.C_INVITE: in_world(p.on_invite), tp.C_ACCEPT: in_world(p.on_accept),
            tp.C_QUIT: in_world(p.on_quit), tp.C_KICK: in_world(p.on_kick),
            tp.C_LEADER: in_world(p.on_leader), tp.C_LOOT_METHOD: in_world(p.on_loot_method),
            tp.C_LOOT_QUALITY: in_world(p.on_loot_quality)}
