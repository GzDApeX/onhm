"""Shared HTTP/chat spawning, called only on the world event loop.

Uses confirmed 0x0094/0x0ac8 readers documented in protocol/item.py.
Persistence precedes transport delivery; relog replays committed items.
"""
import logging

from .protocol.character import wire_guid
from .protocol.item import build_inventory_init, build_item_object_create

log = logging.getLogger(__name__)


def spawn_item(world, db, catalog, target, entry, count):
    if type(entry) is not int or type(count) is not int or not 0 < count <= 0xffffffff:
        return 400, {'ok': False, 'error': 'integer item id and positive u32 count required'}
    if entry not in catalog:
        return 404, {'ok': False, 'error': 'unknown item'}
    character = db.find_character(target)
    if character is None:
        return 404, {'ok': False, 'error': 'unknown character'}
    try:
        item = db.add_item(character['guid'], entry, count)
    except OverflowError as exc:
        return 409, {'ok': False, 'error': str(exc)}
    delivered = False
    for session in tuple(world.sessions):
        if session.selected_guid == character['guid'] and session.world_ready:
            try:
                if not getattr(session, 'inventory_initialized', False):
                    session.send(0x0ac8, session.inventory_header() if hasattr(session, 'inventory_header')
                                 else build_inventory_init(wire_guid(character['guid'])))
                    session.inventory_initialized = True
                session.send(0x0094, build_item_object_create(
                    item['guid'], entry, count, item['slot'], raw=catalog[entry].get('raw')))
                delivered = True
            except (ConnectionError, OSError):
                log.exception('item persisted; delivery deferred until relog')
    return 200, dict(ok=True, item_guid=item['guid'], slot=item['slot'], delivered=delivered)


def delete_bag_item(world, db, target, guid, slot, count):
    from .protocol.item import build_item_count, build_object_remove
    character = db.find_character(target)
    if character is None:
        return 404, {'ok': False, 'error': 'unknown character'}
    try:
        remaining = db.delete_bag_item(character['guid'], guid, slot, count)
    except ValueError as exc:
        return 409, {'ok': False, 'error': str(exc)}
    for session in tuple(world.sessions):
        if session.selected_guid == character['guid'] and session.world_ready:
            session.send(0x031c if remaining else 0x009c,
                         build_item_count(slot, guid, remaining) if remaining else build_object_remove(guid))
    return 200, dict(ok=True, item_guid=guid, remaining=remaining)
