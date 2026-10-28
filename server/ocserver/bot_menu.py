"""Controlling party bots from the client's own UI, without chat commands.

The client has no party-bot UI, and gossip text is the client's own (0x0517 sends a String_Menu id,
DlgNPCChat::SetChat(uint) @0x100281960 reads the text from the table), so the bot menus reuse
String_Menu entries whose options fit. Entry points [C]:
  * Target a bot, portrait menu -> Trade: DlgTopBar::_DoInteractive @0x100313188 case 0xb sends
    0x0687 kind 1 (trade request) with the bot's guid. The server opens the trade window with the
    bot to give it gear (bot_gear.py); closing it without putting anything in answers with the
    ORDERS chat window on the bot's guid (0x0517 HandleGossip @0x10005ec30 takes any guid).
  * Portrait / team window -> Invite on one of your bots (0x0406 by guid): the CLASS chat window;
    the pick replaces that bot with a bot of the picked class (same level).
  * Team window -> Invite by name (0x0406 kind 2, DlgTeamSetting's "Invite :" box) with a class
    name (warrior, mage, ranger, monk) adds a bot of that class; "party" or "bots" fills the
    group to tank + healer + 2 dps (`.bot party`).
  * Team window / party frame -> Kick a bot (0x040D): the bot leaves (`.bot remove`).
  * Promote a bot to leader (0x040E): refused, bots don't lead.
Options with `script=N` come back as 0x0518 (bot guid, N, 2, 0) (DlgNPCChat::HyperlinkCallback
@0x100281720: DlgNPCChat+0x290 is the guid HandleGossip stored, looked up with ObjectMgr::GetUnit,
which a bot is); options without a script close the window on the client and send nothing.

Policy [I], the menus (String_Menu_en):
  ORDERS 8492 "you are?": 1 "attack with my weapon" = clear (the tank leads and pulls the packs
    near you), 2 "attack with my spell" = stop pulling (fight only what fights you), 3 "protect my
    friend" = follow me, 4 "heal my friend" = stay here (hold these places).
  CLASS 8488 (its line about Star Tokens is the client's; nothing is charged): 1 "None stand
    before my might!" warrior, 2 "Shadows and a good knife..." ranger, 3 "The secrets of the
    arcane..." mage, 4 "With weapon and shield..." warrior (tank), 5 "To heal and cure..." monk;
    "Hmmm... Can you hold on" closes. Picking the bot's own class takes back the gear you gave it
    (bot_gear.reset).
Every choice answers with a system line saying what the bots do now.
"""
import logging

from . import bots as bt
from .protocol import npc as proto

log = logging.getLogger(__name__)

ORDERS, CLASS = 8492, 8488
ORDER_OF = {1: 'clear', 2: 'stop', 3: 'follow', 4: 'stay'}
CLASS_OF = {1: 1, 2: 3, 3: 2, 4: 1, 5: 4}
CLASS_WORDS = dict(bt.CLASSES, tank=1, healer=4, priest=4, hunter=3, wizard=2)
PARTY_WORDS = ('party', 'bots', 'group')


def my_bot(session, guid):
    if session.selected_guid is None or not bt.is_bot_guid(guid):
        return None
    return next((b for b in bt.Bots.of(session.server).mine(session) if b.guid == guid), None)


def system(session, text):
    session.party.system(text)


def open_menu(session, bot, menu):
    session.bot_menu = (bot.guid, menu)
    session.send(0x0517, proto.build_gossip(bot.guid, menu))
    log.info('%s bot menu %d on %s', session.peer, menu, bot.name)


def on_trade(session, guid):
    """0x0687 trade request with a bot that is not the master's (bot_gear.py handles those):
    True when it was a bot (nothing to trade)."""
    return bt.is_bot_guid(guid)


def on_invite(session, guid=0, name=''):
    """0x0406: True when handled here (a bot guid, or a class / party word as the name)."""
    manager = bt.Bots.of(session.server)
    if guid and bt.is_bot_guid(guid):
        bot = my_bot(session, guid)
        if bot is not None:
            open_menu(session, bot, CLASS)
        return True
    word = (name or '').strip().lower()
    if guid or not word or any(session.db.find_character(n) is not None for n in {name.strip(), word.capitalize()}):
        return False                         # a real player's name wins
    try:
        if word in PARTY_WORDS:
            added = manager.fill_party(session)
            system(session, ', '.join(f'{b.name} ({bt.ROLE_OF[b.klass]})' for b in added) + ' joined your group.'
                   if added else 'Your group already has its tank, healer and damage.')
            return True
        if word in CLASS_WORDS:
            bot = manager.add(session, CLASS_WORDS[word])
            system(session, f'{bot.name} the {class_name(bot.klass)} joined your group.')
            return True
    except ValueError as e:
        system(session, str(e).capitalize() + '.')
        return True
    return False


def class_name(klass):
    return next(n for n, k in bt.CLASSES.items() if k == klass)


def on_kick(session, guid):
    bot = my_bot(session, guid)
    if bot is None:
        return False
    bt.Bots.of(session.server).remove(session, bot)
    system(session, f'{bot.name} left your group.')
    return True


def on_choose(session, guid, link, kind, _menu):
    """0x0518 on a bot's menu."""
    bot = my_bot(session, guid)
    shown = getattr(session, 'bot_menu', None)
    session.send(0x0517, proto.build_gossip(guid, 0))       # close (the client closes too)
    session.bot_menu = None
    if bot is None or shown is None or shown[0] != guid or kind != proto.GOSSIP_KIND_SCRIPT:
        return
    manager = bt.Bots.of(session.server)
    try:
        if shown[1] == ORDERS and link in ORDER_OF:
            system(session, manager.order(session, ORDER_OF[link]))
        elif shown[1] == CLASS and link in CLASS_OF:
            replace(session, bot, CLASS_OF[link])
    except ValueError as e:
        system(session, str(e).capitalize() + '.')


def replace(session, bot, klass):
    """Swap `bot` for a bot of `klass` at the same level and formation slot."""
    manager = bt.Bots.of(session.server)
    if bot.klass == klass:
        from . import bot_gear
        if bot_gear.given(session.db, session.selected_guid, bot.name):
            return system(session, bot_gear.reset(session, bot.name))
        return system(session, f'{bot.name} already is a {class_name(klass)}.')
    level, auto, slot = bot.level, bot.auto, bot.slot
    manager.remove(session, bot)
    new = manager.add(session, klass, level=level)
    new.auto = auto
    mine = manager.mine(session)
    mine.remove(new)
    mine.insert(min(slot, len(mine)), new)
    for i, b in enumerate(mine):
        b.slot = i
    system(session, f'{bot.name} left; {new.name} the {class_name(klass)} joined your group.')
    log.info('%s replaced bot %s with %s (class %d)', session.peer, bot.name, new.name, klass)

