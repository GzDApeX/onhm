"""In-game mail between characters, online or offline (wire formats: protocol/mail.py).

Policy here is [I] unless noted: a letter lives 30 days; when it runs out, one that still holds
money or items goes back to its sender (once), anything else is deleted. A mailbox holds at most
20 letters, the most the client lists [C]. Sending is free. Attached items leave the sender's bag
when the letter is sent (the client's own 0x009C/0x031C removals) and are stored as (entry,
count); taking one puts a fresh stack in the bag like loot does. Mail to yourself is refused.
"""
import json
import logging
import time

from .item_service import delete_bag_item
from .protocol import character as ch
from .protocol import mail as mp
from .protocol.item import BAG_START, BAG_END, build_inventory_init, build_item_object_create

log = logging.getLogger("ocserver.mail")

LIFETIME = 30 * 86400
MAILBOX_SIZE = mp.MAX_LIST
MAX_SUBJECT, MAX_BODY = 64, 1024


def items_of(row):
    return [tuple(i) for i in json.loads(row["items"])]


def entries(db, owner_guid):
    return [mp.Entry(r["id"], r["type"], r["sender"], r["subject"], r["is_read"])
            for r in db.list_mail(owner_guid)[:mp.MAX_LIST]]


def find_session(server, guid):
    return next((o for o in server.sessions
                 if o.world_ready and o.selected_guid == guid), None)


class Mail:
    def __init__(self, session):
        self.s = session

    @property
    def guid(self):
        return self.s.selected_guid

    def reply(self, op, code, *words):
        self.s.send(0x050F, mp.build_result(op, code, *words))

    def money(self):
        return self.s.hero_fields.get(ch.F_MONEY, 0)

    def set_money(self, value):
        self.s.db.update_character(self.guid, {"money": value})
        self.s.gm.set_fields({ch.F_MONEY: value})

    # -- requests ----------------------------------------------------------------------
    def on_packet(self, payload):
        req = mp.parse_request(payload)
        handler = {mp.LIST: self.on_list, mp.READ: self.on_read, mp.WRITE: self.on_write,
                   mp.TAKE_ITEM: self.on_take_item, mp.DELETE: self.on_delete,
                   mp.TAKE_MONEY: self.on_take_money, mp.RETURN: self.on_return}.get(req.op)
        if handler is None:
            log.info("%s mail sub-op %d not handled", self.s.peer, req.op)
            return
        handler(req)

    def on_list(self, req=None):
        self.expire()
        self.s.send(0x050F, mp.build_list(entries(self.s.db, self.guid)))

    def on_read(self, req):
        row = self.s.db.get_mail(self.guid, req.mail_id)
        if row is None:
            return self.s.send(0x050F, mp.build_read(None))
        if not row["is_read"]:
            self.s.db.update_mail(row["id"], is_read=1)
        items = items_of(row)
        content = mp.MailContent(
            id=row["id"], type=row["type"], sender_guid=row["sender_guid"] & 0xFFFFFFFF,
            name=row["sender"], subject=row["subject"], body=row["body"],
            attach_count=len(items), money=row["money"],
            seconds_left=max(0, row["expires_at"] - int(time.time())),
            returnable=int(not row["returned"] and row["sender_guid"] != self.guid))
        self.s.send(0x050F, mp.build_read(content, items))

    def on_write(self, req):
        c = req.content
        target = self.s.db.find_character(req.recipient.strip()) if req.recipient.strip() else None
        if target is None:
            return self.reply(mp.WRITE, mp.ERR_NO_CHARACTER)
        if target["guid"] == self.guid:
            return self.reply(mp.WRITE, mp.ERR_NOT_SENT)
        if self.s.db.count_mail(target["guid"]) >= MAILBOX_SIZE:
            return self.reply(mp.WRITE, mp.ERR_MAILBOX_FULL)
        if c.money < 0 or c.money > self.money():
            return self.reply(mp.WRITE, mp.ERR_NO_MONEY)
        # Every attachment must still be in the bag before anything is taken.
        bag = {r["guid"] & 0xFFFFFFFF: r for r in self.s.db.list_items(self.guid)
               if BAG_START <= r["slot"] < BAG_END}
        picks = []
        for low, count in zip(c.item_guids, c.item_counts):
            if not low:
                continue
            row = bag.pop(low, None)
            if row is None:
                return self.reply(mp.WRITE, mp.ERR_NOT_SENT)
            picks.append((row, count if 0 < count <= row["count"] else row["count"]))
        items = []
        for row, count in picks:
            status, result = delete_bag_item(self.s.server, self.s.db, self.guid,
                                             row["guid"], row["slot"], count)
            if status != 200:
                log.warning("%s mail attachment %#x lost its stack: %s", self.s.peer,
                            row["guid"], result.get("error"))
                continue
            items.append([row["entry_id"], count])
        if c.money:
            self.set_money(self.money() - c.money)
        name = self.s.selected_row["name"] if self.s.selected_row else ""
        mail_id = self.s.db.add_mail(target["guid"], self.guid, name, c.subject[:MAX_SUBJECT],
                                     c.body[:MAX_BODY], c.money, items,
                                     int(time.time()) + LIFETIME)
        self.reply(mp.WRITE, mp.OK)
        log.info("%s mail %d %s -> %s money=%d items=%s", self.s.peer, mail_id, name,
                 target["name"], c.money, items)
        self.notify(target["guid"])

    def on_take_item(self, req):
        row = self.s.db.get_mail(self.guid, req.mail_id)
        items = items_of(row) if row else []
        # The client sends entry + count of the kind-0 attachment it was shown [C]; match both,
        # then the entry alone.
        i = next((i for i, (e, n) in enumerate(items) if (e, n) == (req.entry, req.count)), None)
        if i is None:
            i = next((i for i, (e, _) in enumerate(items) if e == req.entry), None)
        if i is None:
            return
        entry, count = items[i]
        try:
            item = self.s.db.add_item(self.guid, entry, count)
        except OverflowError:
            return self.reply(mp.TAKE_ITEM, mp.ERR_BAG_FULL)
        except ValueError as exc:
            log.info("%s mail item %d not given: %s", self.s.peer, entry, exc)
            return
        del items[i]
        self.s.db.update_mail(row["id"], items=items)
        if not self.s.inventory_initialized:
            self.s.send(0x0ac8, build_inventory_init(ch.wire_guid(self.guid)))
            self.s.inventory_initialized = True
        raw = (getattr(self.s.server, "item_catalog", {}).get(entry) or {}).get("raw")
        self.s.send(0x0094, build_item_object_create(item["guid"], entry, count, item["slot"], raw=raw))
        self.reply(mp.TAKE_ITEM, mp.OK, req.item_guid, entry, row["id"])
        log.info("%s took mail %d item %d x%d", self.s.peer, row["id"], entry, count)

    def on_take_money(self, req):
        row = self.s.db.get_mail(self.guid, req.mail_id)
        if row is None or row["money"] <= 0:
            return
        self.s.db.update_mail(row["id"], money=0)
        self.set_money(self.money() + row["money"])
        self.reply(mp.TAKE_MONEY, mp.OK, row["id"])
        log.info("%s took %d money from mail %d", self.s.peer, row["money"], row["id"])

    def on_delete(self, req):
        if self.s.db.delete_mail(self.guid, req.mail_id):
            self.reply(mp.DELETE, mp.OK)

    def on_return(self, req):
        row = self.s.db.get_mail(self.guid, req.mail_id)
        if row is None or row["returned"] or row["sender_guid"] == self.guid:
            return
        self.send_back(row)

    # -- helpers -----------------------------------------------------------------------
    def send_back(self, row):
        sender = self.s.db.find_character(row["sender_guid"])
        if sender is None:
            self.s.db.delete_mail(row["owner_guid"], row["id"])
            return
        name = self.s.selected_row["name"] if self.s.selected_row else row["sender_name"]
        self.s.db.update_mail(row["id"], owner_guid=sender["guid"], sender_guid=row["owner_guid"],
                              sender_name=name, is_read=0, returned=1,
                              expires_at=int(time.time()) + LIFETIME)
        log.info("%s mail %d returned to %s", self.s.peer, row["id"], sender["name"])
        self.notify(sender["guid"])

    def expire(self):
        now = int(time.time())
        for row in self.s.db.list_mail(self.guid):
            if row["expires_at"] > now:
                continue
            if (row["money"] or items_of(row)) and not row["returned"]:
                self.send_back(row)
            else:
                self.s.db.delete_mail(self.guid, row["id"])

    def notify(self, guid):
        """New-mail notice (sub-op 8 [I]) to the recipient when they are online."""
        other = find_session(self.s.server, guid)
        if other is not None:
            other.send(0x050F, mp.build_list(entries(self.s.db, guid), mp.NEW_MAIL))


def handlers(session) -> dict:
    """C2S 0x050E for WorldSession's dispatch table (only while in the world)."""
    m = Mail(session)

    def run(payload):
        if session.world_ready and session.selected_guid is not None:
            m.on_packet(payload)
    return {0x050E: run}
