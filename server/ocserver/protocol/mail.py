"""In-game mail packets (MailSystem, DlgMailBox / DlgMailRead / DlgMailWrite / DlgMailAttach).

Tags: [C] read from the client code at the address given, [I] inferred, [U] unknown.

Every request is C2S 0x050E with a u32 sub-op first; every reply is S2C 0x050F with a u32 sub-op
first, read by MailSystem::HandleMailPacket @0x10015ec34 (CGameSession::HandleMail @0x10005eb00
tail-calls it).                                                                            [C]

C2S 0x050E
  0  SendGetMailListRequest @0x1001600b8      u32 0, u8 flag [U], u32 hero guid low        [C]
  1  SendReceiveMailRequest @0x10015ff48      u32 1, u32 hero low, u32 mail id (open)      [C]
  2  SendWriteMailRequest @0x1001608e0        u32 2, str16 recipient, MailContent          [C]
  5  SendReceiveMailAttachRequest @0x100160670  u32 5, u32 hero low, u32 mail id,
       u32 item guid low (Item+8), u32 entry (Item+0x24), u32 count (update field 3);
       DlgMailRead::onClicked @0x10027189c sends one per attachment ("take all").           [C]
  6  SendDeleteMailRequest @0x100160220       u32 6, u32 hero low, u32 mail id             [C]
  7  SendReceiveMoneyRequest @0x100160500     u32 7, u32 hero low, u32 open mail id        [C]
 11  SendReturnMailRequest @0x100160390       u32 11, u32 hero low, u32 mail id; the client
       then closes the letter and asks for the list itself (no reply is read).              [C]

MailContent (MailSystem+0x508, 0xc4+ bytes), written by FUN_100160c74 and read back by
FUN_10015f6f4 in the same order: u32 [0], u32 [1], u32 [0x1c], u32 [2], str16 (+0x10),
str16 (+0x28), str16 (+0x40), u32 [0x16..0x1b], u32 [0x1d..0x30]  (indices are u32 words).  [C]
  [0]    mail id (SendReceiveMoneyRequest sends MailSystem+0x508)                           [C]
  [1]    type: 0 = from a player (Reply enabled only when 0, DlgMailRead::SetMailContent
         @0x100271e28); 1..10 are system mails whose sender is a String_Mail line           [C]
  [2]    sender guid low (the write request fills the hero's own)                           [C]
  +0x10  name: the recipient in a write request, the sender when read ("From %s")          [C]/[I]
  +0x28  subject, +0x40 body (DlgMailRead shows +0x530 / +0x548 of MailSystem)              [C]
  [0x16] attachment count (HandleMailPacket loops over it)                                  [C]
  [0x17] seconds left, shown as "Time left: %s" (string 0x2d0)                              [C]
  [0x18] [U] 0;  [0x1a], [0x1b] [U] 0
  [0x19] money (write: the money dialog's amount; read: shown with SetPriceProtectLength)  [C]
  [0x1c] non-zero enables the Return button (DlgMailRead +0x298)                            [C]
  [0x1d..0x21] write: attached item guid lows (Item+8), 0 when empty                        [C]
  [0x22..0x26] write: the attachment slot's second word, 0xffffffff when empty;
               taken as the count to send [I]
  [0x27..0x2b] [U] 0;  [0x2c..0x30] [U] the write fills them from DAT_100d11120

S2C 0x050F
  0  list: u32 n (client keeps <= 20), n x entry. Entry (FUN_10015f470, stride 0x40):
       u32 id, u32 type, str16 sender, str16 subject, u32 read (1 = opened icon,
       DlgMailBox::displayCallback @0x10026e8dc; set by the client when it reads the
       letter), u32 [U] 0. Ends in DlgMailBox::SetMailListInfo + DlgHUD::NotifyNewLetter.   [C]
  8  same body as 0 without refreshing the mailbox window: used as the new-mail notice [I]
  1  read: u32 result (0x1000 = no letter [C]; anything else shows it), MailContent, then
       per attachment u32 kind: 0 -> u32 entry, u32 count (item made from the prototype);
       1 -> u64 guid of an item the client already has.                                    [C]
  2  write result: u32 code. 0 "Sent Successfully" (0x2d1) and the list is re-requested;
       0x5003 "...character doesn't exist" (0x2d3); 0x500f "...mailbox is full" (0x8c3);
       0x6010 "Not enough money" (0x306); 0x5007 GetErrorMessage; others "Not Sent" (0x2d2). [C]
  5  take attachment result: u32 code; 0 -> u32 guid low, u32 entry, u32 mail id
       (DlgMailAttach::RemoveAttach @0x10026c590 by guid or entry, then the letter is re-read);
       0x6001 -> "My bag is full" (0x195).                                                  [C]
  6  delete result: u32 code; 0 closes the letter and re-requests the list.                 [C]
  7  take money result: u32 code, u32 mail id; 0 clears the money and re-reads the letter.  [C]
"""
from dataclasses import dataclass, field

from .packet import PacketReader, PacketWriter

LIST, READ, WRITE, TAKE_ITEM, DELETE, TAKE_MONEY, RETURN, NEW_MAIL = 0, 1, 2, 5, 6, 7, 11, 8
TYPE_PLAYER = 0
MAX_ATTACH = 5                              # [C] five (guid, count) slots in MailContent
MAX_LIST = 20                               # [C] HandleMailPacket caps the list at 0x14
NO_LETTER = 0x1000                          # [C] read result that shows nothing
OK = 0
ERR_NO_CHARACTER, ERR_MAILBOX_FULL, ERR_NO_MONEY, ERR_NOT_SENT = 0x5003, 0x500F, 0x6010, 0x5001
ERR_BAG_FULL = 0x6001
ATTACH_PROTO, ATTACH_GUID = 0, 1


@dataclass
class MailContent:
    id: int = 0
    type: int = TYPE_PLAYER
    sender_guid: int = 0                    # [2]
    name: str = ""
    subject: str = ""
    body: str = ""
    attach_count: int = 0                   # [0x16]
    seconds_left: int = 0                   # [0x17]
    money: int = 0                          # [0x19]
    returnable: int = 0                     # [0x1c]
    item_guids: list = field(default_factory=lambda: [0] * MAX_ATTACH)        # [0x1d..0x21]
    item_counts: list = field(default_factory=lambda: [0xFFFFFFFF] * MAX_ATTACH)  # [0x22..0x26]
    w18: int = 0
    w1a: int = 0
    w1b: int = 0
    tail: list = field(default_factory=lambda: [0] * 10)                      # [0x27..0x30]


def write_content(w: PacketWriter, c: MailContent) -> PacketWriter:
    w.u32(c.id).u32(c.type).u32(c.returnable).u32(c.sender_guid)
    w.str16(c.name).str16(c.subject).str16(c.body)
    for v in (c.attach_count, c.seconds_left, c.w18, c.money, c.w1a, c.w1b,
              *c.item_guids, *c.item_counts, *c.tail):
        w.u32(v & 0xFFFFFFFF)
    return w


def read_content(r: PacketReader) -> MailContent:
    c = MailContent(id=r.u32(), type=r.u32())
    c.returnable, c.sender_guid = r.u32(), r.u32()
    c.name, c.subject, c.body = r.str16(), r.str16(), r.str16()
    c.attach_count, c.seconds_left, c.w18, c.money, c.w1a, c.w1b = (r.u32() for _ in range(6))
    c.item_guids = [r.u32() for _ in range(MAX_ATTACH)]
    c.item_counts = [r.u32() for _ in range(MAX_ATTACH)]
    c.tail = [r.u32() for _ in range(10)]
    return c


# -- C2S ----------------------------------------------------------------------------------
@dataclass
class Request:
    op: int
    hero: int = 0
    mail_id: int = 0
    recipient: str = ""
    content: MailContent | None = None
    item_guid: int = 0
    entry: int = 0
    count: int = 0
    flag: int = 0


def parse_request(payload: bytes) -> Request:
    r = PacketReader(payload)
    op = r.u32()
    if op == LIST:
        flag = r.u8()
        return Request(op, hero=r.u32(), flag=flag)
    if op == WRITE:
        name = r.str16()
        c = read_content(r)
        return Request(op, hero=c.sender_guid, recipient=name, content=c)
    hero = r.u32()
    if op == TAKE_ITEM:
        return Request(op, hero, r.u32(), item_guid=r.u32(), entry=r.u32(), count=r.u32())
    return Request(op, hero, r.u32())


def build_list_request(hero_low, flag=0):
    return PacketWriter().u32(LIST).u8(flag).u32(hero_low).bytes()


def build_simple_request(op, hero_low, mail_id):
    return PacketWriter().u32(op).u32(hero_low).u32(mail_id).bytes()


def build_take_item_request(hero_low, mail_id, item_guid, entry, count):
    return PacketWriter().u32(TAKE_ITEM).u32(hero_low).u32(mail_id).u32(item_guid) \
        .u32(entry).u32(count).bytes()


def build_write_request(recipient, content: MailContent):
    return write_content(PacketWriter().u32(WRITE).str16(recipient), content).bytes()


# -- S2C ----------------------------------------------------------------------------------
@dataclass
class Entry:
    id: int
    type: int
    sender: str
    subject: str
    read: int = 0
    extra: int = 0                          # [U] entry+0x3c


def build_list(entries, op=LIST):
    w = PacketWriter().u32(op).u32(len(entries))
    for e in entries:
        w.u32(e.id).u32(e.type).str16(e.sender).str16(e.subject).u32(e.read).u32(e.extra)
    return w.bytes()


def parse_list(body: bytes):
    r = PacketReader(body)
    op, n = r.u32(), r.u32()
    return op, [Entry(r.u32(), r.u32(), r.str16(), r.str16(), r.u32(), r.u32()) for _ in range(n)]


def build_read(content: MailContent | None, items=()):
    """items: (entry, count) pairs, sent as kind-0 attachments; content None = no letter."""
    if content is None:
        return PacketWriter().u32(READ).u32(NO_LETTER).bytes()
    w = write_content(PacketWriter().u32(READ).u32(OK), content)
    for entry, count in items:
        w.u32(ATTACH_PROTO).u32(entry).u32(count)
    return w.bytes()


def parse_read(body: bytes):
    r = PacketReader(body)
    r.u32()
    if r.u32() == NO_LETTER:
        return None, []
    c = read_content(r)
    items = []
    for _ in range(c.attach_count):
        if r.u32() == ATTACH_PROTO:
            items.append((r.u32(), r.u32()))
        else:
            items.append(('guid', r.u64()))
    return c, items


def build_result(op, code, *words):
    w = PacketWriter().u32(op).u32(code)
    for v in words:
        w.u32(v)
    return w.bytes()
