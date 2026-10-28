"""Player-to-player trade. Wire layouts [C]:

C2S 0x0687 SendPlayerTrade{Request,Accept,Refuse,Confirm,Cancel} @0x100071304..0x100071734:
    u64 partner guid, u32 action (1 request, 2 accept, 3 refuse, 4 confirm + u8 locked, 5 cancel).
    DlgTrade's lock button toggles the hero's lock and sends 4; its close button sends 5.
C2S 0x0688 SendPlayerTradeUpdate @0x100071828 (FUN_100071940): u64 partner, u32 money (copper,
    gold x 10000 + silver x 100: DlgTrade::MessageInputCallback), 6 x i32 bag slot (-1 empty),
    u8 locked (the client clears it before sending).
S2C 0x0685 HandlePlayerTradeStatus @0x100071c3c: u64 other guid, u32 status:
    1 incoming request (DlgTrade::TradeRequest asks the player), 2 the trade window opens with
    that player, 3 refused (string 0x40f), 4 + u8: the other side's lock (0 also unlocks ours),
    5 cancelled (0x410), 6 + u32: failed (0x411), 7: done (0x412 "Trade Successful").
S2C 0x0686 HandlePlayerTradeUpdate @0x100071f90: u64 other guid, u32 money, u32 n,
    n x (u32 window index 0..5, u64 item guid + Item::LoadFromCreatePacket body).
Policy [I]: both players online on the same map within TRADE_RANGE; any change to an offer unlocks
both sides; when both are locked the trade runs at once, all or nothing (the bag space and every
offered item and the money are checked again). Equipped items cannot be offered. Party bots
cannot trade (they have no bags).
"""
import logging
import math
import struct

from .protocol import character as ch
from .protocol.item import BAG_END, BAG_START, build_item_object_create, build_object_remove
from .protocol.packet import PacketReader, PacketWriter

log = logging.getLogger("ocserver.trade")

REQUEST, ACCEPT, REFUSE, CONFIRM, CANCEL = 1, 2, 3, 4, 5
S_REQUEST, S_OPEN, S_REFUSED, S_LOCK, S_CANCELLED, S_FAILED, S_DONE = 1, 2, 3, 4, 5, 6, 7
WINDOW = 6
TRADE_RANGE = 30.0


def build_status(guid, status, extra=None):
    w = PacketWriter().u64(guid).u32(status)
    if status == S_LOCK:
        w.u8(1 if extra else 0)
    elif status == S_FAILED:
        w.u32(extra or 0)
    return w.bytes()


def parse_update(payload):
    partner, money = struct.unpack_from('<QI', payload)
    slots = list(struct.unpack_from('<6i', payload, 12))
    return partner, money, slots


def build_offer(guid, money, items):
    """items: [(window index, create packet incl. guid)]"""
    w = PacketWriter().u64(guid).u32(money).u32(len(items))
    for index, packet in items:
        w.u32(index).raw(packet)
    return w.bytes()


class Side:
    def __init__(self, session):
        self.s = session
        self.guid = ch.wire_guid(session.selected_guid)
        self.money = 0
        self.slots = [-1] * WINDOW
        self.locked = False


class Trade:
    def __init__(self, a, b):
        self.sides = {a.guid: a, b.guid: b}

    def other(self, side):
        return next(s for g, s in self.sides.items() if g != side.guid)


class Trades:
    def __init__(self, server):
        self.server = server
        self.by_guid = {}       # wire guid -> Trade
        self.requests = {}      # target wire guid -> requester wire guid

    @staticmethod
    def of(server):
        if getattr(server, 'trades', None) is None:
            server.trades = Trades(server)
        return server.trades


def online(server, guid):
    return next((o for o in server.sessions if o.world_ready and o.selected_guid is not None
                 and ch.wire_guid(o.selected_guid) == guid), None)


class PlayerTrade:
    def __init__(self, session):
        self.s = session

    @property
    def trades(self):
        return Trades.of(self.s.server)

    def me(self):
        return ch.wire_guid(self.s.selected_guid)

    def close(self, trade):
        for g in trade.sides:
            self.trades.by_guid.pop(g, None)

    def on_status(self, payload):
        if self.s.selected_guid is None or not self.s.world_ready:
            return
        r = PacketReader(payload)
        partner, action = r.u64(), r.u32()
        flag = bool(r.u8()) if action == CONFIRM and r.remaining() else False
        other = online(self.s.server, partner)
        me = self.me()
        from . import bot_gear
        if bot_gear.on_status(self.s, partner, action, flag):   # a party bot: gear for it (bot_gear.py)
            return
        if action == REQUEST:
            from .bot_menu import on_trade
            if on_trade(self.s, partner):            # someone else's bot: nothing to trade
                return
            if other is None or other is self.s or me in self.trades.by_guid or partner in self.trades.by_guid \
                    or other.map_id != self.s.map_id or math.dist(other.hero_pos, self.s.hero_pos) > TRADE_RANGE:
                log.info('%s trade request to %#x refused (absent, busy or far)', self.s.peer, partner)
                return self.s.send(0x0685, build_status(partner, S_REFUSED))
            self.trades.requests[partner] = me
            other.send(0x0685, build_status(me, S_REQUEST))
        elif action == ACCEPT:
            if other is None or self.trades.requests.pop(me, None) != partner or partner in self.trades.by_guid:
                return self.s.send(0x0685, build_status(partner, S_CANCELLED))
            trade = Trade(Side(other), Side(self.s))
            for g in trade.sides:
                self.trades.by_guid[g] = trade
            other.send(0x0685, build_status(me, S_OPEN))
            self.s.send(0x0685, build_status(partner, S_OPEN))
            log.info('%s trade opened with %#x', self.s.peer, partner)
        elif action == REFUSE:
            if self.trades.requests.get(me) == partner:
                del self.trades.requests[me]
            if other is not None:
                other.send(0x0685, build_status(me, S_REFUSED))
        elif action == CANCEL:
            trade = self.trades.by_guid.get(me)
            if trade is not None:
                self.close(trade)
                for side in trade.sides.values():
                    if side.guid != me:
                        side.s.send(0x0685, build_status(me, S_CANCELLED))
                log.info('%s trade cancelled', self.s.peer)
        elif action == CONFIRM:
            trade = self.trades.by_guid.get(me)
            if trade is None:
                return
            side = trade.sides[me]
            side.locked = flag
            mate = trade.other(side)
            mate.s.send(0x0685, build_status(me, S_LOCK, flag))
            if side.locked and mate.locked:
                self.execute(trade)

    def on_update(self, payload):
        if self.s.selected_guid is None:
            return
        from . import bot_gear
        if bot_gear.on_update(self.s, payload):
            return
        trade = self.trades.by_guid.get(self.me())
        if trade is None:
            return
        partner, money, slots = parse_update(payload)
        side = trade.sides[self.me()]
        mate = trade.other(side)
        rows = {r['slot']: r for r in self.s.db.list_items(self.s.selected_guid)}
        clean = []
        for slot in slots:
            ok = BAG_START <= slot < BAG_END and slot in rows and slot not in clean
            clean.append(slot if ok else -1)
        side.money = min(money, self.money(self.s))
        side.slots = clean
        for s in trade.sides.values():
            s.locked = False
        mate.s.send(0x0686, build_offer(side.guid, side.money, self.offer_items(self.s, side, rows)))
        mate.s.send(0x0685, build_status(side.guid, S_LOCK, False))
        log.info('%s trade offer: %d money, slots %s', self.s.peer, side.money, [s for s in clean if s >= 0])

    @staticmethod
    def money(session):
        return session.hero_fields.get(ch.F_MONEY, 0)

    @staticmethod
    def offer_items(session, side, rows):
        catalog = getattr(session.server, 'item_catalog', {}) or {}
        out = []
        for index, slot in enumerate(side.slots):
            row = rows.get(slot)
            if row is not None:
                out.append((index, build_item_object_create(
                    row['guid'], row['entry_id'], row['count'], row['slot'],
                    raw=(catalog.get(row['entry_id']) or {}).get('raw'), prefix=session.item_prefix(row))))
        return out

    def execute(self, trade):
        a, b = trade.sides.values()
        self.close(trade)

        def offered(side):
            rows = {r['slot']: r for r in side.s.db.list_items(side.s.selected_guid)}
            return [rows[s] for s in side.slots if s >= 0 and s in rows]

        goods = {a.guid: offered(a), b.guid: offered(b)}
        ok = all(s.s.world_ready and self.money(s.s) >= s.money for s in (a, b))
        for giver, taker in ((a, b), (b, a)):
            free = self.free_slots(taker.s, len(goods[taker.guid]))
            ok = ok and len(free) >= len(goods[giver.guid])
        if not ok:
            for side in (a, b):
                side.s.send(0x0685, build_status(trade.other(side).guid, S_FAILED, 0))
            return log.info('trade %#x <-> %#x failed (bag space, items or money)', a.guid, b.guid)
        moves = []
        for giver, taker in ((a, b), (b, a)):
            free = self.free_slots(taker.s, len(goods[taker.guid]))
            for row, slot in zip(goods[giver.guid], free):
                moves.append((giver, taker, row, slot))
        db = a.s.db
        with db._lock, db.conn:
            for giver, taker, row, slot in moves:
                db.conn.execute('UPDATE items SET slot = ? WHERE guid = ?', (-1 - row['slot'], row['guid']))
            for giver, taker, row, slot in moves:
                db.conn.execute('UPDATE items SET character_guid = ?, slot = ? WHERE guid = ?',
                                (taker.s.selected_guid, slot, row['guid']))
        catalog = getattr(a.s.server, 'item_catalog', {}) or {}
        for giver, taker, row, slot in moves:
            giver.s.send(0x009C, build_object_remove(row['guid']))
            taker.s.send(0x0094, build_item_object_create(
                row['guid'], row['entry_id'], row['count'], slot,
                raw=(catalog.get(row['entry_id']) or {}).get('raw'), prefix=taker.s.item_prefix(row)))
        for giver, taker in ((a, b), (b, a)):
            if giver.money:
                self.set_money(giver.s, self.money(giver.s) - giver.money)
                self.set_money(taker.s, self.money(taker.s) + giver.money)
        for side in (a, b):
            side.s.send(0x0685, build_status(trade.other(side).guid, S_DONE))
        log.info('trade %#x <-> %#x done: %d / %d items, %d / %d money', a.guid, b.guid,
                 len(goods[a.guid]), len(goods[b.guid]), a.money, b.money)

    @staticmethod
    def free_slots(session, leaving):
        """Bag slots free for incoming items, counting the `leaving` offered ones as freed later [I:
        only already-empty slots are used]."""
        used = {r['slot'] for r in session.db.list_items(session.selected_guid)}
        size = session.storage.sizes()[0]
        return [s for s in range(BAG_START, min(BAG_END, BAG_START + size)) if s not in used]

    @staticmethod
    def set_money(session, value):
        session.db.update_character(session.selected_guid, {'money': value})
        session.gm.set_fields({ch.F_MONEY: value})


def of(session):
    if getattr(session, '_trade', None) is None or session._trade.s is not session:
        session._trade = PlayerTrade(session)
    return session._trade


def handlers(session) -> dict:
    return {
        0x0687: lambda p: of(session).on_status(p),
        0x0688: lambda p: of(session).on_update(p),
    }
