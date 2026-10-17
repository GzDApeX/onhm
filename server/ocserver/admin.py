"""Local item catalog and admin HTTP routes; world operations run on its asyncio loop.

[C] Item creation dispatch is HandleObjectCreate @0x100024140; see protocol/item.py.
"""
from concurrent.futures import Future, TimeoutError
import ipaddress
import json
import logging
from pathlib import Path
from urllib.parse import parse_qs, unquote, urlparse

from .assets import ICON_NAME
from .catalog import item_facets, filter_options
from .character_editor import CharacterEditor
import re
from .item_service import spawn_item, delete_bag_item

log = logging.getLogger(__name__)


class AdminService:
    def __init__(self, cfg, db, world):
        self.cfg, self.db, self.world = cfg, db, world
        self.root = Path(cfg.admin_catalog_dir)
        self.items = []
        if hasattr(world, 'item_catalog'):
            self.items = list(world.item_catalog.values())
        elif (self.root / 'items.json').exists():
            self.items = json.loads((self.root / 'items.json').read_text())
        else:
            log.warning('admin catalog missing: run python3 -m ocserver.assets --assets ... --out %s', self.root)
        self.items = [item_facets(r) for r in self.items]
        self.by_id = {r['id']: r for r in self.items}
        self.icons = {r['icon'] for r in self.items if r['icon']}
        self.characters = CharacterEditor(self)

    def on_loop(self, operation):
        """Serialize snapshots and spawns with map-entry replay on the world loop."""
        future = Future()
        def invoke():
            if not future.set_running_or_notify_cancel():
                return
            try:
                future.set_result(operation())
            except Exception as exc:
                future.set_exception(exc)
        if self.world.loop is None or not self.world.loop.is_running():
            raise RuntimeError('world server is unavailable')
        self.world.loop.call_soon_threadsafe(invoke)
        try:
            return future.result(timeout=5)
        except TimeoutError:
            future.cancel()
            raise RuntimeError('world server did not respond')

    def online(self):
        return self.on_loop(lambda: [dict(guid=s.selected_guid, name=s.selected_row['name'])
                                    for s in self.world.sessions
                                    if s.world_ready and s.selected_row is not None])

    def catalog(self, query):
        def value(key, default=''):
            return query.get(key, [default])[0]
        try:
            offset, limit = int(value('offset', '0')), int(value('limit', '60'))
            minimum, maximum = int(value('min_id', '0')), int(value('max_id', '4294967295'))
            if value('section', 'all') not in ('all', 'vanity'):
                raise ValueError()
            rarity = int(value('rarity')) if value('rarity') else None
            klass = int(value('class')) if value('class') else None
            min_level, max_level = int(value('min_level', '0')), int(value('max_level', '4294967295'))
            if (rarity is not None and not 0 <= rarity <= 0xffffffff
                    or klass is not None and klass not in range(5)
                    or not 0 <= min_level <= max_level <= 0xffffffff):
                raise ValueError()
            if offset < 0 or not 1 <= limit <= 200 or minimum < 0 or maximum < minimum:
                raise ValueError()
        except ValueError:
            return 400, {'error': 'invalid pagination or id range'}
        q, prefix = value('q').casefold(), value('prefix')
        rows = [r for r in self.items if (value('section') != 'vanity' or r['vanity']) and minimum <= r['id'] <= maximum
                and (not q or q in r['name'].casefold() or q in str(r['id']))
                and (not prefix or (r['icon'] or '').startswith(prefix))
                and (rarity is None or r['rarity'] == rarity)
                and (klass is None or r['class_mask'] is not None and (
                    r['class_mask'] == 0 or klass != 0 and r['class_mask'] & (1 << klass)))
                and (not value('min_level') and not value('max_level') or
                     r['required_level'] is not None and min_level <= r['required_level'] <= max_level)]
        return 200, dict(items=rows[offset:offset + limit], total=len(rows), offset=offset, limit=limit,
                         missing_icons=sum(not r['icon'] for r in self.items),
                         missing_names=sum(not r['name'] for r in self.items), filters=filter_options(self.items))

    def inventory(self, query):
        target = query.get('character', [''])[0]
        if not target.isdecimal() or len(target) > 10:
            return 400, {'error': 'character id required'}
        def read():
            if self.db.find_character(int(target)) is None:
                return 404, {'error': 'unknown character'}
            rows = [dict(self.by_id.get(r['entry_id'], dict(id=r['entry_id'], name='', icon=None)),
                         item_guid=r['guid'], slot=r['slot'], count=r['count'])
                    for r in self.db.list_items(int(target)) if 21 <= r['slot'] < 141]
            return 200, dict(items=rows, total=len(rows), offset=0, limit=120,
                             missing_names=0, missing_icons=0, filters=filter_options(self.items))
        try:
            return self.on_loop(read)
        except RuntimeError as exc:
            return 503, {'error': str(exc)}

    def delete_item(self, body):
        try:
            request = json.loads(body)
            if not isinstance(request, dict):
                raise ValueError()
            values = [request.get(k) for k in ('character', 'item_guid', 'slot', 'count')]
            if any(type(v) is not int for v in values) or not 0 < values[1] < 1 << 63 or not 0 < values[3] <= 0xffffffff:
                raise ValueError()
        except (ValueError, TypeError, UnicodeDecodeError):
            return 400, {'error': 'integer character, item_guid, slot and positive count required'}
        try:
            return self.on_loop(lambda: delete_bag_item(self.world, self.db, *values))
        except RuntimeError as exc:
            return 503, {'error': str(exc)}

    def spawn(self, body):
        try:
            req = json.loads(body)
            if not isinstance(req, dict):
                raise ValueError()
            entry, count, target = req.get('item_id'), req.get('count'), req.get('character')
            if type(entry) is not int or type(count) is not int or not 0 < count <= 0xffffffff:
                raise ValueError()
            if type(target) not in (str, int) or not target:
                raise ValueError()
        except (ValueError, TypeError, UnicodeDecodeError):
            return 400, {'ok': False, 'error': 'character, integer item_id and positive u32 count required'}
        try:
            return self.on_loop(lambda: spawn_item(self.world, self.db, self.by_id, target, entry, count))
        except RuntimeError as exc:
            return 503, {'ok': False, 'error': str(exc)}



def validate_admin_host(host):
    """Require an explicit loopback/private address; wildcard/public binds are rejected."""
    if host == 'localhost':
        return '127.0.0.1'
    address = ipaddress.ip_address(host)
    if address.version != 4 or address.is_unspecified or address.is_multicast or not (
            address.is_loopback or address.is_private):
        raise ValueError('admin_bind_host must be loopback or an explicit private LAN IPv4 address')
    return host


class AdminRoutes:
    """Mixin used by the existing auth handler and the dedicated local listener."""
    def _admin_route(self, service):
        parsed = urlparse(self.path)
        path = unquote(parsed.path)
        if not path.startswith('/admin'):
            return False
        if service is None:
            self._send_json(404, {'error': 'admin disabled on this listener'})
            return True
        allowed_hosts = {self.server.server_address[0]}
        if self.server.server_address[0] == '127.0.0.1':
            allowed_hosts.add('localhost')
        if urlparse('http://' + self.headers.get('Host', '')).hostname not in allowed_hosts:
            self._send_json(403, {'error': 'invalid admin host'})
            return True
        if self.command == 'POST':
            origin = self.headers.get('Origin')
            if origin and origin != 'http://' + self.headers.get('Host', ''):
                self._send_json(403, {'error': 'cross-origin request rejected'})
                return True
            if self.headers.get_content_type() != 'application/json':
                self._send_json(415, {'error': 'application/json required'})
                return True
            try:
                length = int(self.headers.get('Content-Length', '0'))
                if not 0 < length <= 4096:
                    raise ValueError()
            except ValueError:
                self._send_json(400, {'error': 'invalid request length'})
                return True
            match = re.fullmatch(r'/admin/api/characters/([0-9]{1,10})', path)
            if match:
                self._send_json(*service.characters.edit(int(match[1]), self.rfile.read(length)))
            elif path == '/admin/api/delete-item':
                self._send_json(*service.delete_item(self.rfile.read(length)))
            elif path == '/admin/api/spawn':
                code, body = service.spawn(self.rfile.read(length))
                self._send_json(code, body)
            else:
                self._send_json(404, {'error': 'unknown admin route'})
        elif self.command == 'GET' and path == '/admin/guide':
            self._admin_bytes(200, 'text/html; charset=utf-8', Path(__file__).with_name('guide.html').read_bytes())
        elif self.command == 'GET' and path in ('/admin/character', '/admin/characters'):
            self._admin_bytes(200, 'text/html; charset=utf-8', Path(__file__).with_name('character.html').read_bytes())
        elif self.command == 'GET' and path == '/admin/api/characters':
            self._send_json(*service.characters.list())
        elif self.command == 'GET' and re.fullmatch(r'/admin/api/characters/([0-9]{1,10})', path):
            self._send_json(*service.characters.detail(int(path.rsplit('/', 1)[1])))
        elif self.command == 'GET' and path == '/admin/items':
            self._admin_bytes(200, 'text/html; charset=utf-8', Path(__file__).with_name('admin.html').read_bytes())
        elif self.command == 'GET' and path == '/admin/api/inventory':
            self._send_json(*service.inventory(parse_qs(parsed.query)))
        elif self.command == 'GET' and path == '/admin/api/items':
            self._send_json(*service.catalog(parse_qs(parsed.query)))
        elif self.command == 'GET' and path == '/admin/api/online':
            try:
                self._send_json(200, {'characters': service.online()})
            except RuntimeError as exc:
                self._send_json(503, {'error': str(exc)})
        elif self.command == 'GET' and path.startswith('/admin/icons/'):
            name = path[len('/admin/icons/'):]
            if not ICON_NAME.fullmatch(name) or name not in service.icons:
                self._send_json(404, {'error': 'unknown icon'})
            else:
                try:
                    self._admin_bytes(200, 'image/png', (service.root / 'icons' / name).read_bytes())
                except FileNotFoundError:
                    self._send_json(404, {'error': 'missing icon'})
        else:
            self._send_json(404, {'error': 'unknown admin route'})
        return True

    def _admin_bytes(self, status, content_type, payload):
        self.send_response(status)
        self.send_header('Content-Type', content_type)
        self.send_header('Content-Length', str(len(payload)))
        self.send_header('X-Content-Type-Options', 'nosniff')
        self.send_header('Cache-Control', 'no-store')
        self.send_header('Content-Security-Policy', "default-src 'self'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; img-src 'self'; connect-src 'self'; frame-ancestors 'none'")
        self.end_headers()
        self.wfile.write(payload)
