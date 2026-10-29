#!/usr/bin/env python3
"""Headless game client: log in as a character, run a few actions, print what the server sends.
Checks server behaviour in seconds without PlayCover, screenshots or the owner logging in. The
real client is still needed to see that the client *accepts* the packets (dialogs, UI).

  python3 scripts/play.py XPTest 'say:.spawn 5192 4' 'say:.spawn 5426 2' use:5590 cast:1231 wait:4
  python3 scripts/play.py --host 127.0.0.1 Hero 'say:.profskill'

Actions (run in order; after each, frames are printed until the server goes quiet):
  say:TEXT          chat line (GM commands start with ".")
  use:ENTRY         use the first bag item with this entry (C2S 0x031B)
  cast:SPELL[:GUID] cast a spell at GUID (hex), 'last' (last creature shown) or no target (0x0247)
  target:GUID       select a target (C2S 0x0138); GUID may be 'last' or '@ENTRY' (the last
                    creature of that entry shown), here and in cast/attack/loot/talk/q*
  attack[:GUID]     target and start the auto attack (0x0138 + 0x0137)
  approach[:GUID]   walk to 1.5 m short of a creature (0x0224 MoveInfo): melee reach
  loot[:GUID]       open a corpse (0x0300), take its money and items (0x0301), close it
  ploot[:GUID]      personal loot (world bosses): hello, roll, view, claim (0x0B10 types 0/3/4/5)
  talk:GUID[:QUEST] a quest giver's list or one quest (0x0442); qaccept:GUID:QUEST (0x0446),
                    qfinish:GUID:QUEST[:CHOICE] (0x0447)
  release           release the soul after dying (0x0501)
  vendor:GUID       open a vendor (0x0324); buy:GUID:TAB:SLOT:ENTRY (0x0325); sell:GUID:ENTRY
                    sells the first bag stack of ENTRY (0x0327); equip:ENTRY wears it (0x0319)
  raw:OPCODE:HEX    any C2S packet, e.g. raw:0x0443:6300000000a00400
  wait:SECONDS      just listen (cast times, timers)
  chat:TYPE:TEXT    chat on a channel (0 Speak, 1 Yell, 5 Local, 6 Global, 7 Trade, ...)
  whisper:NAME:TEXT whisper to a player by name
  friend:NAME       add a friend by name (0x051F); ignore:NAME adds to the ignore list
  unfriend:GUID     remove a friend (0x0520, GUID hex as printed by the friend packets)
  mail:NAME:SUBJECT[:BODY[:MONEY[:ENTRYxCOUNT,...]]]  send a letter (0x050E sub-op 2); items
                    come from the bag by entry (the first stack of each)
  mails             list the mailbox; read:ID opens a letter, take:ID takes its money and every
                    attachment (what the client's buttons send), delmail:ID, return:ID.
                    ID may be 'last' (newest letter in the last list shown)
  invite:NAME       invite to a team (0x0406); accept / decline answers an invite (0x0408);
                    leave (0x040A), kick:GUID (0x040D), leader:GUID (0x040E), GUID hex
  gcreate:NAME      create a guild with the bag's Guild Stone (0x0856); ginvite:NAME (0x085A);
                    gaccept / gdecline answer the last guild invite (0x085C); gquit (0x0858);
                    gkick:GUID, grank:GUID:RANK (0 master .. 3 new member), gremark:GUID:TEXT,
                    gtitle:RANK:TEXT, gnotice:TEXT, gmembers (0x0868); GUID = low 32 bits, hex
  local:ZONE        join local channel ZONE (0x0886); pinfo:NAME a player's chat card (0x0425);
                    title:ID shows a title (0x089C), titles lists yours (0x089A)
  A map change (0x004D, e.g. after 'say:.dungeon 14') is answered with 0x004E automatically.
  duel:GUID         ask a player to duel (0x0196; GUID hex, 'bot' = your first party bot);
                    duelout leaves the duel area (0x019F); duelok:GUID / duelno:GUID answer one
                    ('last' = the last request); 'bot' also picks another player once seen
  give:ENTRY[,...]  trade bag items to your first party bot (0x0687 Trade, 0x0688 offer, lock,
                    close); 'give:' alone opens and closes the window (the bot's orders menu)
  arena:TYPE        join the arena queue (0x081C; 0 = 2v2, 1 = 3v3, 2 = 4v4); the enter confirm
                    (0x0824) is answered with 0x0812 like the client; arenaquit:TYPE, giveup
                    (0x0814), arenadata, toplist:TYPE, board:ID (weekly tournament 0x0A70)
  walk:X:Y:Z        report the hero at X Y Z (0x0224 MoveInfo): walks into area triggers
  bus:FROM:TO       ask a teleporter for the price from stop FROM to TO (0x022F, teleport_spot
                    ids; FROM -1 = the hero's zone); busok:FROM:TO confirms and pays (0x0231)
  gossip:GUID:LINK[:KIND[:MENU]]  choose a gossip option (0x0518; kind 2 = a script link)
  summonok / summonno  answer a summon request (0x068C); stones: cast:SPELL:GUID (0 = all)
  ah                tap an auctioneer (0x0806; the server answers 0x0811 when one is in range)
  ahsell:ENTRY:START[:BUYOUT[:HOURS[:COUNT]]]  list the first bag stack of ENTRY (prices in
                    copper, HOURS 12/24/48, COUNT 0 = whole stack)
  ahbrowse[:PAGE]   browse everything; ahmine / ahbids list your auctions / your bids
  ahbid:ID[:AMOUNT] bid (default: the minimum the client would offer); ahbuy:ID buys out;
                    ahcancel:ID. ID may be 'last' (first row of the last list shown)
Two players: run two play.py at once with different --account and character names, e.g. one
with wait:20 while the other whispers.
Output: one line per S2C frame (opcode, name, size) with a short decode for chat, item, spell
and field packets; --hex adds the payload. Logs in with account "test" (default) and any token:
the PC runs with accept_any_token. Using the account the game is logged in on may kick one of
the two sessions.
"""
import argparse
import socket
import struct
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'server'))
from ocserver.protocol import auction as ap, mail as mp, messages as msg, world  # noqa: E402
from ocserver.protocol import personal_loot as plp  # noqa: E402
from ocserver.protocol.framing import HEADER, HEADER_SIZE, C2SEncoder  # noqa: E402
from ocserver.protocol.opcodes import s2c_name  # noqa: E402
from ocserver.protocol.packet import PacketReader, PacketWriter  # noqa: E402


class Client:
    def __init__(self, host, port, show_hex):
        for attempt in range(30):          # a just-started server needs a few seconds to load data
            try:
                self.sock = socket.create_connection((host, port), timeout=10)
                break
            except ConnectionRefusedError:
                if attempt == 29:
                    raise
                time.sleep(1)
        self.enc = C2SEncoder()
        self.buf = b''
        self.show_hex = show_hex
        self.bag = {}            # item guid -> (entry, slot, count)
        self.mails, self.letter = [], None   # last mail list ids, last letter read
        self.auctions = []       # rows of the last auction list
        self.hero = 0
        self.last_unit = 0
        self.units = {}          # creature entry -> guid of the last one shown (@ENTRY in actions)
        self.unit_pos = {}       # creature guid -> position when it was shown
        self.prizes = {}         # corpse guid -> item slots of the last 0x0304 loot window
        self.ploot = {}          # corpse guid -> (loot id, revision) of the last 0x0B11 record
        self.create = 0
        self.verbose = False

    def send(self, op, payload=b''):
        self.sock.sendall(self.enc.encode(op, payload))

    def frame(self, timeout):
        self.sock.settimeout(timeout)
        while True:
            if len(self.buf) >= HEADER_SIZE:
                total, op, _ = HEADER.unpack_from(self.buf)
                if len(self.buf) >= total:
                    body, self.buf = self.buf[HEADER_SIZE:total], self.buf[total:]
                    return op, body
            try:
                data = self.sock.recv(65536)
            except socket.timeout:
                return None
            if not data:
                sys.exit('server closed the connection')
            self.buf += data

    def until(self, wanted, timeout=10, quiet=True):
        end = time.time() + timeout
        while time.time() < end:
            got = self.frame(end - time.time())
            if got is None:
                break
            self.track(*got)
            if not quiet:
                self.show(*got)
            if got[0] == wanted:
                return got[1]
        sys.exit(f'no 0x{wanted:04X} within {timeout}s')

    def settle(self, seconds=None, show=True):
        """Print frames until the server answers a ping (or for `seconds`); returns their opcodes."""
        seen = []
        if seconds is None:
            self.send(0x15, struct.pack('<I', 0x77))
        end = time.time() + (seconds or 10)
        while time.time() < end:
            got = self.frame(end - time.time())
            if got is None:
                return seen
            op, body = got
            if seconds is None and op == 0x16 and body == struct.pack('<I', 0x77):
                return seen
            self.track(op, body)
            seen.append(op)
            if show:
                self.show(op, body)
        return seen

    def track(self, op, body):
        if op == 0x4D and getattr(self, 'in_world', False):    # map change: load "done" at once
            self.send(0x4E)
        if op == 0x824:                                        # arena: ready at once, as the client
            arena_type, match_id, _ = struct.unpack('<IQI', body)
            self.send(0x812, struct.pack('<IBQ', arena_type, 1, match_id))
        if op == 0x197 and len(body) == 8:                     # a duel request: duelok:last answers it
            self.duel_from = struct.unpack('<Q', body)[0]
        if op == 0x94 and len(body) >= 8 and body[4:8] == b'\x0a\x02\x00\x00':
            self.players = getattr(self, 'players', []) + [struct.unpack_from('<Q', body)[0]]
        if op == 0x94 and len(body) >= 96 and (len(body) - 96) % 8 == 0 and body[7] == 0 and body[4:6] == b'\x04\x00':
            guid = struct.unpack_from('<Q', body)[0]
            slot, _, prefix, entry = struct.unpack_from('<4I', body, 8)
            count = struct.unpack_from('<I', body, 8 + 8 * 4)[0]
            n = struct.unpack_from('<I', body, 8 + 14 * 4)[0]     # random prefix stat pairs
            pairs = struct.unpack_from(f'<{2 * n}I', body, 8 + 15 * 4) if n else ()
            self.bag[guid] = (entry, slot, count, prefix, pairs)
        elif op == 0x94 and len(body) >= 8 and body[4:8] == b'\x0a\x04\x00\x00':
            self.last_unit = struct.unpack_from('<Q', body)[0]      # creature guid high word 0x40a
            if len(body) >= 275:                                    # protocol/creature.py: entry at 271
                self.units[struct.unpack_from('<I', body, 271)[0]] = self.last_unit
                self.unit_pos[self.last_unit] = struct.unpack_from('<3f', body, 20)    # x, y, z at 20
        elif op == 0x304 and len(body) >= 13:                       # loot window: u64 corpse, u32 money, u8 n
            self.prizes[struct.unpack_from('<Q', body)[0]] = list(range(body[12]))
        elif op == plp.PERSONAL_LOOT_REPLY and len(body) >= plp.HEADER.size:   # u64 corpse, loot id, revision
            self.ploot[struct.unpack_from('<Q', body, 5)[0]] = (struct.unpack_from('<Q', body, 13)[0],
                                                                 struct.unpack_from('<I', body, 27)[0])
        elif op == 0x9c and len(body) == 8:
            self.bag.pop(struct.unpack('<Q', body)[0], None)
        elif op == 0x31c and len(body) == 16:
            slot, guid, count = struct.unpack('<IQI', body)
            if guid in self.bag:
                self.bag[guid] = (self.bag[guid][0], slot, count) + self.bag[guid][3:]

    def show(self, op, body):
        note = ''
        try:
            r = PacketReader(body)
            if op == 0x421:
                speaker, frm, to = r.u64(), '', ''
                if ((speaker >> 32) & 0x20A) == 0x20A:
                    frm = r.str16()
                elif ((speaker >> 32) & 0x40A) == 0x40A:     # a creature: its String_Creature id
                    frm = f'creature {speaker:#x} (name {r.u32()})'
                target = r.u64()
                if ((target >> 32) & 0x20A) == 0x20A:
                    to = ' -> ' + r.str16()
                note = f'type {r.u32()} {frm}{to}: {r.str16()!r}'
            elif op == plp.PERSONAL_LOOT_REPLY and len(body) >= plp.HEADER.size:
                f = plp.HEADER.unpack_from(body)
                rows = [plp.ROW.unpack_from(body, plp.HEADER.size + i * plp.ROW.size)[1:3] for i in range(f[-1])]
                note = (f'type {f[1]} status {f[2]} eligible {f[3]} state {f[4]} corpse {f[5]:#x} loot {f[6]} '
                        f'view {f[7]} rev {f[10]} money {f[16]} items {rows}')
            elif op == 0x524:                   # protocol/social.py layouts
                note = f'friend={r.u8()} {r.u64():#x}'
            elif op == 0x51a:
                guid, online = r.u64(), r.u8()
                note = f'{guid:#x} {r.str16()} online={online}'
            elif op == 0x523:
                friend = r.u8()
                if friend:
                    r.u32(); r.str16()
                guid = r.u64()
                note = f'friend={friend} {guid:#x} {r.str16()}' + (f' online={r.u8()}' if friend else '')
            elif op == 0x522:
                r.u32(); r.str16()
                names = []
                for _ in range(r.u32()):
                    guid, name, online = r.u64(), r.str16(), r.u8()
                    names.append(f'{name}({guid:#x}{" online" if online else ""})')
                    if online:
                        r.u32(); r.str16(); r.raw(13)
                note = f'friends: {", ".join(names) or "-"}; ignored: {r.u32()}'
            elif op in (0x410, 0x40c):          # protocol/team.py layouts
                if op == 0x410:
                    leader = r.u64(); r.u32(); r.u32(); r.str16()
                    n = r.u32()
                    note = f'leader {leader:#x}: '
                else:
                    n = 1
                names = []
                for _ in range(n):
                    guid, name = r.u64(), r.str16()
                    self.team = getattr(self, 'team', []) + [guid]       # party bots for give: / duel:bot
                    r.raw(11)
                    m, inst, lvl, hp, pw, on = r.u16(), r.u64(), r.u8(), r.u8(), r.u8(), r.u8()
                    r.raw(16)
                    names.append(f'{name}({guid:#x} map {m} inst {inst} lv{lvl} hp{hp}%{"" if on else " offline"})')
                note += ', '.join(names)
            elif op == 0x411:
                mask = r.u32()
                note = f'mask {mask}'
                if mask & 1:
                    note += f' leader {r.u64():#x}'
                if mask & 2:
                    note += f' loot method {r.u32()}'
                if mask & 4:
                    note += f' loot quality {r.u32()}'
                if mask & 8:
                    for _ in range(r.u32()):
                        guid, name = r.u64(), r.str16()
                        m, inst, lvl, hp, pw, on = r.u16(), r.u64(), r.u8(), r.u8(), r.u8(), r.u8()
                        r.raw(16)
                        note += f' {name} map {m} inst {inst} hp{hp}%{"" if on else " offline"}'
            elif op == 0x407:
                note = f'{r.u64():#x} {r.str16()} invites you'
            elif op in (0x867, 0x869):          # protocol/guild.py layouts
                if not r.u32():
                    note = 'no guild'
                else:
                    gid, gname = r.u32(), r.str16()
                    r.raw(44)
                    for _ in range(4):
                        r.str16(); r.u32(); r.u32()
                    count, notice = r.u32(), r.str16()
                    note = f'guild {gid} {gname!r} notice {notice!r} members {count}'
                    if op == 0x869:
                        ms = []
                        for _ in range(r.u32()):
                            remark, rank, mname, lvl = r.str16(), r.u32(), r.str16(), r.u8()
                            r.u16(); r.raw(12); r.u8(); r.u32()
                            online, _g, mguid, _c = r.u8(), r.u8(), r.u32(), r.u8()
                            ms.append(f'{mname}({mguid:#x} rank {rank} lv{lvl}{"" if online else " offline"})')
                        note += ': ' + ', '.join(ms)
            elif op == 0x85d:
                inviter, gname, a1, b1 = r.str16(), r.str16(), r.u32(), r.u32()
                self.guild_invite = (a1, b1)
                note = f'{inviter} invites you to {gname!r}'
            elif op in (0x857, 0x859, 0x85f, 0x861):
                note = f'result {r.i32()}'
            elif op in (0x85b, 0x85e):
                if op == 0x85b:
                    note = f'code {r.i32():#x} {r.str16()}'
                else:
                    note = f'{r.str16()} accepted={r.u32()}'
            elif 0x86e <= op <= 0x876:
                r.u32()
                note = f'guild msg {r.str16()!r} {r.str16()!r} {r.str16()!r} rank {r.u32()}'
            elif op == 0x232:
                note = f'{r.u64():#x} guild tag {r.str16()!r}'
            elif op in (0x887, 0x889):
                r.u8()
                note = f'channel {r.str16()}'
            elif op == 0x426:
                note = f'{r.str16()} gender {r.u8()} class {r.u8()} level {r.u8()} guild {r.str16()!r}'
            elif op == 0x89b:
                r.u64()
                note = 'titles ' + ', '.join(str(r.u32()) for _ in range(r.u32()))
            elif op in (0x89d, 0x89e):
                note = f'{r.u64():#x} title {r.u32()}'
            elif op in (0x40b, 0x412):
                note = (f'{r.u64():#x} ' if op == 0x40b else '') + ('kicked' if r.u8() else 'left/disbanded')
            elif op == 0x4d:
                r.u64()
                note = f'map {r.u16()} at ({r.f32():.1f}, {r.f32():.1f}, {r.f32():.1f})'
            elif op == 0x230:
                note = 'from %d to %d costs %d' % struct.unpack('<III', body[:12])
            elif op == 0x68b:
                note = f'{r.str16()} summons you to map {r.u32()} ({r.f32():.1f}, {r.f32():.1f}, {r.f32():.1f})'
            elif op == 0x68d:
                note = f'{r.u64():#x} {r.str16()} -> {r.u64():#x} {r.str16()} code {r.u32():#x}'
            elif op == 0x502:
                r.u64()
                note = 'at (%.1f, %.1f, %.1f)' % struct.unpack_from('<fff', body, 8)
            elif op == 0xa77:
                r.u32()
                note = r.str16() + ' added you as a friend'
            elif op == 0x50f:
                note = self.show_mail(body)
            elif op == ap.S_LIST:
                total, self.auctions = ap.parse_list(body)
                note = f'{total} auctions: ' + '; '.join(
                    f'#{a.id} {a.entry}x{a.count} by {a.seller} price {a.price} buyout {a.buyout}'
                    f'{" bid by " + a.bidder if a.bidder_guid else ""} {a.seconds_left // 60} min'
                    for a in self.auctions)
            elif op in (ap.S_ADD, ap.S_CANCEL, ap.S_BID, ap.S_BUYOUT):
                note = f'result {r.i32()}'
            elif op == ap.S_SYSTEM_MSG:
                note = 'kind %#x name %d prefix %d count %d' % struct.unpack('<4I', body[:16])
            elif op == 0x94 and len(body) >= 96 and body[4:6] == b'\x04\x00':
                entry, slot, count, prefix, pairs = self.bag.get(struct.unpack_from('<Q', body)[0], (0, 0, 0, 0, ()))
                note = f'item {entry} x{count} slot {slot}'
                if prefix:
                    note += f' prefix {prefix} stats {list(zip(pairs[::2], pairs[1::2]))}'
            elif op == 0x31c:
                note = 'slot %d guid %#x count %d' % struct.unpack('<IQI', body)
            elif op == 0x9c:
                note = '%#x' % struct.unpack('<Q', body)
            elif op in (0x257, 0x258):
                note = f'spell {r.u32()}'
            elif op == 0x251:
                note = 'caster %#x spell %d error %#x' % struct.unpack('<QII', body[:16])
            elif op == 0x24a:
                note = f'caster {r.u64():#x} spell {r.u32()} {r.u32()} ms visual {r.u32()}'
            elif op == 0x24b:
                note = f'caster {r.u64():#x} spell {r.u32()} visual {r.u32()}'
            elif op == 0x94 and body[4:8] == b'\x0a\x04\x00\x00':
                note = f'creature {struct.unpack_from("<Q", body)[0]:#x}'
            elif op in (0x197, 0x199, 0x19c):
                note = f'{r.u64():#x}'
            elif op == 0x94 and body[4:8] == b'\x0a\x02\x00\x00':
                r.raw(8 + 40 + 4 * len(world.UNIT_FIELDS) + 11)      # LocatableObject, Unit (world.py)
                note = f'player {struct.unpack_from("<Q", body)[0]:#x} {r.str16()!r} at ' \
                       f'({", ".join(f"{v:.1f}" for v in struct.unpack_from("<3f", body, 20))})'
            elif 0x223 <= op <= 0x22c and op != 0x225:
                note = 'player %#x moves to (%.1f, %.1f, %.1f)' % struct.unpack_from('<Q3f', body)
            elif op == 0x19a:
                note = f'accepter {r.u64():#x} flag ({r.f32():.1f}, {r.f32():.1f})'
            elif op == 0x1a1:
                note = f'{r.str16()} defeated {r.str16()}'
            elif op == 0x9b:
                note = f'{r.u64():#x} team {r.u32()}'
            elif op in (0x81d, 0x81f):
                note = f'type {r.u32()} code {r.i32():#x}'
            elif op == 0x824:
                note = f'type {r.u32()} match {r.u64()} {r.u32()} s'
            elif op == 0x823:
                note = f'{"start in" if r.u8() & 1 else "time left"} {r.i32()} s'
            elif op == 0x821:
                teams = []
                r.u32()
                for _ in range(2):
                    teams.append(', '.join(f'{r.u64():#x} {r.str16()} c{r.u8()} L{r.u32()}' for _ in range(r.u32())))
                note = f'red [{teams[0]}] blue [{teams[1]}]'
            elif op == 0x820:
                r.u32(); r.u32()
                rows = []
                for _ in range(r.u8()):
                    g, k, t, dmg, heal, kills, alive, pts, chg, rating = (r.u64(), r.u8(), r.u8(), r.u32(), r.u32(),
                                                                          r.u16(), r.u16(), r.u16(), r.i32(), r.u32())
                    rows.append(f'{g:#x} team {t} dmg {dmg} heal {heal} kills {kills} pts {pts} {chg:+d} -> {rating}')
                note = 'winners first: ' + '; '.join(rows)
            elif op in (0x817, 0x819, 0x81b):
                note = body[:24].hex()
            elif op == 0xa71:
                board = r.u16(); r.raw(2 + 48 + 80 + 3)
                left, n, m = r.u32(), r.u16(), r.u16()
                rows = [f'{r.u64():#x} {r.u32()} {r.str16()} c{r.u8()} {r.str16()!r} #{r.u32()}' for _ in range(n + m)]
                note = f'board {board} {left // 3600} h left: ' + '; '.join(rows)
            elif op == 0x9e:
                guid, bits = r.u64(), r.u32()
                words = [r.u32() for _ in range((bits + 31) // 32)]
                idx = [i for i in range(bits) if words[i // 32] >> (i % 32) & 1]
                note = f'{guid:#x} ' + ' '.join(f'f{i}={r.u32()}' for i in idx)
        except (EOFError, struct.error):
            pass
        line = f'  <- 0x{op:04X} {s2c_name(op):<24} {len(body):5d}B {note}'
        if self.show_hex:
            line += ' ' + body[:96].hex()
        print(line)

    def show_mail(self, body):
        sub = PacketReader(body).u32()
        if sub in (mp.LIST, mp.NEW_MAIL):
            _, entries = mp.parse_list(body)
            self.mails = [e.id for e in entries]
            return ('new mail; ' if sub == mp.NEW_MAIL else '') + f'{len(entries)} letters: ' + \
                '; '.join(f'#{e.id} {e.sender}: {e.subject!r}{"" if e.read else " (new)"}'
                          for e in entries)
        if sub == mp.READ:
            c, items = mp.parse_read(body)
            self.letter = (c, items) if c else None
            if c is None:
                return 'read: no such letter'
            return (f'read #{c.id} from {c.name}: {c.subject!r} {c.body!r} money {c.money} '
                    f'items {items} {c.seconds_left // 3600} h left')
        r = PacketReader(body); r.u32()
        names = {mp.WRITE: 'write', mp.TAKE_ITEM: 'take item', mp.DELETE: 'delete',
                 mp.TAKE_MONEY: 'take money'}
        rest = [r.u32() for _ in range(r.remaining() // 4)]
        return f'{names.get(sub, sub)} result {rest[0]:#x} {rest[1:]}'

    def mail_id(self, arg):
        return (self.mails[0] if self.mails else 0) if arg == 'last' else int(arg)

    def login(self, account, name):
        self.send(0x18)
        self.send(0x04, msg.Logon(account, 'tok', 0x79, 'm' * 32, 'c' * 32, '', '2.2.0', 0, 0, 0, 0,
                                  0, 0, 0, 6, 'headless', 'headless').build())
        self.until(0x05)
        self.send(0x4B)
        chars = self.until(0x4C)
        key = struct.pack('<H', len(name.encode())) + name.encode()
        at = chars.find(key)
        if at < 8 and self.create:
            # [C] 0x47 SendCreateCharacter: str16 name, u8 class, u8 gender, u16 race, 5 x u8 looks.
            self.send(0x47, PacketWriter().str16(name).u8(self.create).u8(0).u16(0).raw(bytes(5)).bytes())
            self.until(0x48)
            self.send(0x4B)
            chars = self.until(0x4C)
            at = chars.find(key)
        if at < 8:
            sys.exit(f'no character {name!r} on account {account!r} (--create CLASS makes one)')
        self.hero = struct.unpack_from('<Q', chars, at - 8)[0]
        self.send(0x43, struct.pack('<Q', self.hero))
        self.until(0x4D)                        # CharacterLoadMap
        self.send(0x4E)
        self.until(0x56, timeout=15)            # PlayerFirstPushToWorld
        seen = self.settle(show=self.verbose)
        self.in_world = True
        counts = {op: seen.count(op) for op in dict.fromkeys(seen)}
        print('# world entry: ' + ', '.join(f'0x{op:04X} x{n}' for op, n in counts.items()))
        print(f'# in world as {name} ({self.hero:#x}); bag: '
              + ', '.join(f'{e}x{c}@{s}' for e, s, c, *_ in sorted(self.bag.values(), key=lambda v: v[1])))

    def party_bot(self):
        """The newest party member shown (a party bot), else the first other player seen."""
        players = [p for p in getattr(self, 'players', []) if p != self.hero]
        team = [p for p in getattr(self, 'team', []) if p in players]
        return team[-1] if team else next(iter(players), 0)

    def unit(self, arg):
        """A guid argument: 'last' (last creature shown), '@ENTRY' (last creature of that entry) or hex."""
        if arg == 'last':
            return self.last_unit
        if arg.startswith('@'):
            return self.units.get(int(arg[1:]), 0)
        return int(arg, 16) if arg else 0

    def act(self, action):
        kind, _, arg = action.partition(':')
        print(f'-> {action}')
        if kind == 'say':
            self.send(0x420, PacketWriter().u32(3).u64(0).str16(arg).str16('').bytes())
        elif kind == 'use':
            hits = sorted((s, g) for g, (e, s, *_) in self.bag.items() if e == int(arg) and s >= 21)
            if not hits:
                print(f'   no item {arg} in the bag')
                return
            slot, guid = hits[0]
            self.send(0x31B, struct.pack('<iQIQfff', slot, guid, 1, self.hero, 0, 0, 0))
        elif kind == 'cast':
            spell, _, target = arg.partition(':')
            guid = self.unit(target)
            self.send(0x247, struct.pack('<IQ', int(spell), guid))
        elif kind == 'target':
            self.send(0x138, struct.pack('<Q', self.unit(arg)))
        elif kind == 'attack':
            self.send(0x138, struct.pack('<Q', self.unit(arg or 'last')))
            self.send(0x137)
        elif kind == 'loot':                    # open the corpse, take the money and every item, close
            guid = self.unit(arg or 'last')
            self.send(0x300, struct.pack('<QB', guid, 1))
            self.settle()
            for slot in [-1] + self.prizes.get(guid, []):
                self.send(0x301, struct.pack('<Qi', guid, slot))
            self.settle()
            self.send(0x300, struct.pack('<QB', guid, 0))
        elif kind == 'ploot':                   # what DlgPersonalLoot's flow sends, then its claim
            guid = self.unit(arg or 'last')
            for step, ptype in enumerate((plp.HELLO, plp.ROLL, plp.VIEW, plp.CLAIM), 1):
                target = 0 if ptype == plp.HELLO else guid
                loot_id, revision = self.ploot.get(target, (0, 0))
                self.send(plp.PERSONAL_LOOT, struct.pack('<BBQQIIQHBB', 5, ptype, target, loot_id,
                                                         step, revision, 0, 0, 1, 0))
                self.settle()
        elif kind == 'talk':                    # a quest giver's quests (0x0442), ENTRY to open one
            who, _, quest = arg.partition(':')
            self.send(0x442, struct.pack('<QI', self.unit(who), int(quest or 0)))
        elif kind == 'qaccept':
            who, _, quest = arg.partition(':')
            self.send(0x446, struct.pack('<QI', self.unit(who), int(quest)))
        elif kind == 'qfinish':
            who, quest, choice = (arg.split(':') + ['0'])[:3]
            self.send(0x447, struct.pack('<QIi', self.unit(who), int(quest), int(choice)))
        elif kind == 'release':                 # DlgRevival's release (0x0501)
            self.send(0x501)
        elif kind == 'vendor':                  # open a vendor (0x0324 -> 0x0329 goods)
            self.send(0x324, struct.pack('<Q', self.unit(arg)))
        elif kind == 'buy':                     # buy:GUID:TAB:SLOT:ENTRY (0x0325, count 1)
            who, tab, slot, entry = arg.split(':')
            self.send(0x325, struct.pack('<QIIII', self.unit(who), int(tab), int(slot), int(entry), 1))
        elif kind in ('sell', 'equip'):         # sell:GUID:ENTRY (0x0327) / equip:ENTRY (0x0319, auto slot)
            who, _, entry = arg.rpartition(':')
            hits = sorted((s, g) for g, (e, s, *_) in self.bag.items() if e == int(entry) and s >= 21)
            if not hits:
                print(f'   no item {entry} in the bag')
                return
            slot, guid = hits[0]
            if kind == 'sell':
                self.send(0x327, struct.pack('<QiQ', self.unit(who), slot, guid))
            else:
                self.send(0x319, struct.pack('<iQBi', slot, guid, 0, -1))
        elif kind in ('chat', 'whisper'):
            head, _, text = arg.partition(':')
            t, name = (int(head), '') if kind == 'chat' else (2, head)
            self.send(0x420, PacketWriter().u32(t).u64(0).str16(text).str16(name).bytes())
        elif kind in ('friend', 'ignore'):
            self.send(0x51F, PacketWriter().u32(2).str16(arg).u8(kind == 'friend').bytes())
        elif kind == 'invite':
            self.send(0x406, PacketWriter().u32(2).str16(arg).bytes())
        elif kind in ('accept', 'decline'):
            self.send(0x408, bytes([kind == 'accept']))
        elif kind == 'leave':
            self.send(0x40A)
        elif kind in ('kick', 'leader'):
            self.send(0x40D if kind == 'kick' else 0x40E, struct.pack('<Q', int(arg, 16)))
        elif kind == 'unfriend':
            self.send(0x520, PacketWriter().u64(int(arg, 16)).u8(1).bytes())
        elif kind == 'mail':
            to, subject, body, money, items = (arg.split(':', 4) + ['', '', '', ''])[:5]
            c = mp.MailContent(sender_guid=self.hero & 0xFFFFFFFF, subject=subject, body=body,
                               money=int(money or 0))
            for i, spec in enumerate(x for x in items.split(',') if x):
                entry, _, count = spec.partition('x')
                hit = min(((s, g, n) for g, (e, s, n, *_) in self.bag.items()
                           if e == int(entry) and s >= 21), default=None)
                if hit is None:
                    print(f'   no item {entry} in the bag')
                    return
                c.item_guids[i], c.item_counts[i] = hit[1] & 0xFFFFFFFF, int(count or hit[2])
                c.attach_count = i + 1
            self.send(0x50E, mp.build_write_request(to, c))
        elif kind == 'mails':
            self.send(0x50E, mp.build_list_request(self.hero & 0xFFFFFFFF))
        elif kind in ('read', 'delmail', 'return'):
            op = {'read': mp.READ, 'delmail': mp.DELETE, 'return': mp.RETURN}[kind]
            self.send(0x50E, mp.build_simple_request(op, self.hero & 0xFFFFFFFF, self.mail_id(arg)))
        elif kind == 'take':
            mid, low = self.mail_id(arg), self.hero & 0xFFFFFFFF
            self.send(0x50E, mp.build_simple_request(mp.READ, low, mid))
            self.settle()
            if not self.letter:
                print('   no such letter')
                return
            c, items = self.letter
            if c.money:
                self.send(0x50E, mp.build_simple_request(mp.TAKE_MONEY, low, mid))
            for entry, count in items:
                self.send(0x50E, mp.build_take_item_request(low, mid, 0, entry, count))
        elif kind == 'ah':
            self.send(ap.C_HELLO)
        elif kind == 'ahsell':
            entry, start, buyout, hours, count = (arg.split(':') + ['0', '24', '0'])[:5]
            hit = min(((s, g) for g, (e, s, *_) in self.bag.items() if e == int(entry) and s >= 21),
                      default=None)
            if hit is None:
                print(f'   no item {entry} in the bag')
                return
            self.send(ap.C_ADD, ap.build_add(hit[1], int(count), int(start), int(buyout or 0),
                                             int(hours) * 3600))
        elif kind in ('ahbrowse', 'ahmine', 'ahbids'):
            low = self.hero & 0xFFFFFFFF
            conds = {'ahbrowse': [(ap.C_MIN_LEVEL, 0)], 'ahmine': [(ap.C_SELLER, low)],
                     'ahbids': [(ap.C_BIDDER, low)]}[kind]
            page = int(arg or 1) if kind == 'ahbrowse' else 1
            self.send(ap.C_QUERY, ap.build_query(conds, offset=(page - 1) * ap.PAGE))
        elif kind in ('ahbid', 'ahbuy', 'ahcancel'):
            ident, _, amount = arg.partition(':')
            row = next((a for a in self.auctions if ident == 'last' or a.id == int(ident)), None)
            aid = row.id if row else int(ident) if ident != 'last' else 0
            if kind == 'ahbid':
                amount = int(amount) if amount else ap.min_bid(row.price, bool(row.bidder_guid),
                                                                row.buyout) if row else 0
                self.send(ap.C_BID, ap.build_bid(aid, amount))
            else:
                self.send(ap.C_BUYOUT if kind == 'ahbuy' else ap.C_CANCEL_REQ, ap.build_id(aid))
        elif kind == 'approach':                # walk up to a creature (1.5 m short), as the client does
            guid = self.unit(arg or 'last')
            if guid not in self.unit_pos:
                print(f'   no position for {guid:#x}')
                return
            x, y, z = self.unit_pos[guid]
            self.send(0x224, struct.pack('<Qfff', self.hero, x - 1.5, y, z) + bytes(16))
        elif kind == 'walk':
            x, y, z = (float(v) for v in arg.split(':'))
            self.send(0x224, struct.pack('<Qfff', self.hero, x, y, z) + bytes(16))
        elif kind in ('bus', 'busok'):
            a, _, b = arg.partition(':')
            self.send(0x22F if kind == 'bus' else 0x231, struct.pack('<II', int(a) & 0xFFFFFFFF, int(b)))
        elif kind == 'gossip':
            guid, link, gkind, menu = (arg.split(':') + ['2', '0'])[:4]
            self.send(0x518, struct.pack('<QIII', int(guid, 16), int(link), int(gkind), int(menu)))
        elif kind in ('summonok', 'summonno'):
            self.send(0x68C, bytes([kind == 'summonok']))
        elif kind == 'duel':
            target = self.party_bot() if arg == 'bot' else int(arg, 16)
            self.send(0x196, struct.pack('<Q', target))
        elif kind == 'give':                    # give:ENTRY[,ENTRY...] to your first party bot (bot_gear.py)
            bot = self.party_bot()
            self.send(0x687, struct.pack('<QI', bot, 1))        # Trade on its portrait: the window opens
            self.settle()
            slots = []
            for entry in filter(None, arg.split(',')):
                hit = min((s for e, s, *_ in self.bag.values() if e == int(entry) and s >= 21 and s not in slots),
                          default=None)
                if hit is None:
                    print(f'   no item {entry} in the bag')
                else:
                    slots.append(hit)
            if slots:
                self.send(0x688, struct.pack('<QI6iB', bot, 0, *(slots + [-1] * 6)[:6], 0))
                self.settle()
                self.send(0x687, struct.pack('<QIB', bot, 4, 1))   # lock: done if the bot locked too
                self.settle()
            self.send(0x687, struct.pack('<QI', bot, 5))        # close (an empty window: the orders menu)
        elif kind in ('duelok', 'duelno'):
            asker = getattr(self, 'duel_from', 0) if arg == 'last' else int(arg, 16)
            self.send(0x198, struct.pack('<QBB', asker, kind == 'duelok', 1))
        elif kind == 'duelout':
            self.send(0x19F)
        elif kind in ('arena', 'arenaquit'):
            self.send(0x81C if kind == 'arena' else 0x81E, struct.pack('<I', int(arg or 0)))
        elif kind == 'giveup':
            self.send(0x814)
        elif kind == 'arenadata':
            self.send(0x816, struct.pack('<Q', self.hero))
        elif kind == 'toplist':
            self.send(0x818, struct.pack('<III', int(arg or 0), 0, 20))
        elif kind == 'board':
            self.send(0xA70, struct.pack('<HB', int(arg or 8), 0))
        elif kind == 'gcreate':
            stone = min(((s, g) for g, (e, s, *_) in self.bag.items() if e == 3800 and s >= 21), default=(0, 0))
            self.send(0x856, PacketWriter().str16(arg).u64(stone[1]).u32(0).bytes())
        elif kind == 'ginvite':
            self.send(0x85A, PacketWriter().u32(1).str16(arg).u32(0).bytes())
        elif kind in ('gaccept', 'gdecline'):
            a1, b1 = getattr(self, 'guild_invite', (0, 0))
            self.send(0x85C, struct.pack('<IIB', b1, a1, kind == 'gaccept'))
        elif kind == 'gquit':
            self.send(0x858, struct.pack('<II', self.hero & 0xFFFFFFFF, 0))
        elif kind == 'gkick':
            self.send(0x860, struct.pack('<II', int(arg, 16), 0))
        elif kind == 'grank':
            guid, _, rank = arg.partition(':')
            self.send(0x862, struct.pack('<III', int(guid, 16), int(rank), 0))
        elif kind in ('gremark', 'gtitle'):
            head, _, text = arg.partition(':')
            self.send(0x864 if kind == 'gremark' else 0x86A,
                      PacketWriter().u32(int(head, 16) if kind == 'gremark' else int(head)).str16(text).u32(0).bytes())
        elif kind == 'gnotice':
            self.send(0x86C, PacketWriter().str16(arg).u32(0).bytes())
        elif kind == 'gmembers':
            self.send(0x868)
        elif kind == 'local':
            self.send(0x886, PacketWriter().str16(arg).bytes())
        elif kind == 'pinfo':
            self.send(0x425, PacketWriter().str16(arg).bytes())
        elif kind == 'title':
            self.send(0x89C, struct.pack('<QI', self.hero, int(arg)))
        elif kind == 'titles':
            self.send(0x89A, struct.pack('<Q', self.hero))
        elif kind == 'raw':
            op, _, data = arg.partition(':')
            self.send(int(op, 16), bytes.fromhex(data))
        elif kind == 'wait':
            self.settle(float(arg))
            return
        else:
            sys.exit(f'unknown action {action!r}')
        self.settle()


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('character')
    p.add_argument('actions', nargs='*')
    p.add_argument('--host', default='192.168.0.26')
    p.add_argument('--port', type=int, default=7011)
    p.add_argument('--account', default='test')
    p.add_argument('--create', type=int, default=0, metavar='CLASS',
                   help='create the character if missing (1 warrior, 2 mage, 3 ranger, 4 monk); local servers')
    p.add_argument('-v', '--verbose', action='store_true', help='print every world-entry frame')
    p.add_argument('--hex', action='store_true', help='print payload bytes too')
    a = p.parse_args()
    c = Client(a.host, a.port, a.hex)
    c.create = a.create
    c.verbose = a.verbose
    c.login(a.account, a.character)
    for action in a.actions:
        c.act(action)
    c.send(0x45, struct.pack('<Q', c.hero))     # character logout, so the position is saved


if __name__ == '__main__':
    main()
