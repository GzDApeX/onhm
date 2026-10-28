"""Personal loot: the client's own loot window for the level-70 world bosses (wire layouts and
client addresses: protocol/personal_loot.py).

The hello on every map entry is answered with status 0 while gameplay is on, which switches the
client's flow on; without gameplay it is refused as before and every corpse uses 0x0300. The
offer behind the window is the corpse's own loot dict (loot.py): it was rolled for this hero
alone, also for group members whose copy of the boss died with it (Corpses.share re-rolls), so
the window and a 0x0300 fallback show and take the same items. Bots have no session and get
nothing. A claim takes every item and the money; what does not fit in the bag stays offered.
Reroll (30 Hero Emblems in the client) is not offered: the reply keeps its button hidden [I].
"""
import itertools
import logging
import math

from .protocol import personal_loot as proto

log = logging.getLogger(__name__)

CLAIM_RANGE = 10.0          # [C] ::Receive only asks for a view within 10 yards; [I] claims too
_loot_ids = itertools.count(1)


def offer(corpse):
    """The corpse's personal-loot record ids, made on first use."""
    return corpse.setdefault('offer', dict(loot_id=next(_loot_ids), revision=1))


def rows(corpse):
    loot = corpse['loot']
    counts = loot.get('counts') or [1] * len(loot['items'])
    return [(e, c) for e, c in zip(loot['items'], counts) if e is not None]


def build_record(version, kind, request, guid, corpse):
    record, items = offer(corpse), rows(corpse)
    money = corpse['loot']['money'] or 0
    claimed = not items and not money
    return proto.build(version, kind, request, guid, record['loot_id'], eligible=1,
                       state=proto.STATE_CLAIMED if claimed else proto.STATE_OPEN,
                       view=proto.VIEW_PERSONAL, revision=record['revision'],
                       pending=proto.PENDING_SETTLED if claimed else proto.PENDING_NONE,
                       has_offer=1, money=money, rows=items)


class PersonalLoot:
    def __init__(self, session):
        self.s = session

    def corpses(self):
        game = self.s.gameplay
        return game.corpses if game is not None and self.s.world_ready else None

    def on_request(self, payload):
        if len(payload) < 26 or payload[0] not in (4, 5):
            return
        req = proto.parse(payload)
        version, kind, guid = req['version'], req['kind'], req['guid']
        if kind == proto.HELLO:
            status = proto.STATUS_OK if self.s.gameplay is not None else proto.STATUS_REFUSED
            return self.s.send(proto.PERSONAL_LOOT_REPLY, proto.build(version, kind, req['request'], status=status))
        corpses = self.corpses()
        corpse = corpses.corpses.get(guid) if corpses is not None else None
        if corpse is None or not corpse.get('personal'):
            return self.s.send(proto.PERSONAL_LOOT_REPLY, proto.build(
                version, kind, req['request'], guid, status=proto.STATUS_REFUSED))
        if kind == proto.CLAIM:
            self.claim(corpses, guid, corpse)
        self.s.send(proto.PERSONAL_LOOT_REPLY, build_record(version, kind, req['request'], guid, corpse))

    def claim(self, corpses, guid, corpse):
        if math.dist(self.s.hero_pos, corpse['pos']) > CLAIM_RANGE:
            return
        loot = corpse['loot']
        counts = loot.get('counts') or [1] * len(loot['items'])
        prefixes = loot.get('prefixes') or [0] * len(loot['items'])
        taken = []
        for slot, entry in enumerate(loot['items']):
            if entry is None:
                continue
            if not corpses.give(entry, counts[slot], prefixes[slot]):
                break
            loot['items'][slot] = None
            taken.append((entry, counts[slot]))
        if loot['money']:
            npcs = self.s.gameplay.npcs
            npcs.set_money(npcs.money() + loot['money'])
        log.info('%s claimed personal loot of %s (%#x): money %d, items %s', self.s.peer,
                 corpse.get('name', ''), guid, loot['money'] or 0, taken)
        loot['money'] = 0
        offer(corpse)['revision'] += 1


def of(session):
    if getattr(session, '_personal_loot', None) is None:
        session._personal_loot = PersonalLoot(session)
    return session._personal_loot


def handlers(session) -> dict:
    return {proto.PERSONAL_LOOT: lambda p: of(session).on_request(p)}
