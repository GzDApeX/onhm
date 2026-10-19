"""Character admin logic. Reuses GM field/level updates; never touches equipment.

[C] Value updates @0x100025fb0; money field @0x10002b184/0x100117268.
Race/class/appearance edits are offline-only. XP/profession storage stays [U].
"""
import json
import math
from pathlib import Path
import struct

from . import server_tables
from .gm import GMCommands, MAX_LEVEL
from .protocol import character as ch
from .catalog import CLASSES
from .stats_audit import character_stats_audit, equipment_stats_audit


class CharacterEditor:
    def __init__(self, admin):
        self.admin, self.db = admin, admin.db
        path = Path(admin.cfg.admin_catalog_dir) / 'character_options.json'
        self.options = json.loads(path.read_text()) if path.exists() else dict(
            races=[dict(id=k, name=f'Race {k}') for k in (0, 1, 2, 3, 7)],
            classes=[dict(id=k, name=v) for k, v in CLASSES.items()])
        self.options['max_level'] = MAX_LEVEL

    def sessions(self, guid):
        return [s for s in self.admin.world.sessions if s.selected_guid == guid]

    def serialize(self, row):
        keys = ('guid', 'name', 'level', 'race', 'class', 'gender', 'map_id', 'money')
        result = {k: row[k] for k in keys}
        result['account'] = row['account']
        result['appearance'] = list(bytes(row['appearance'] or b''))
        result['online'] = bool(self.sessions(row['guid']))
        return result

    def row(self, guid):
        return next((r for r in self.db.admin_characters() if r['guid'] == guid), None)

    def run(self, operation):
        try:
            return self.admin.on_loop(operation)
        except RuntimeError as exc:
            return 503, {'error': str(exc)}

    def list(self):
        return self.run(lambda: (200, dict(characters=[self.serialize(r) for r in self.db.admin_characters()],
                                          options=self.options)))

    def detail(self, guid):
        def read():
            row = self.row(guid)
            if row is None:
                return 404, {'error': 'unknown character'}
            session = next((s for s in self.sessions(guid) if s.world_ready), None)
            fields = dict(session.hero_fields) if session else {}
            def speed(index):
                bits = fields.get(index)
                if bits is None:
                    return None
                value = struct.unpack('<f', struct.pack('<I', bits))[0]
                return value if math.isfinite(value) else None
            live = dict(hp=fields.get(ch.F_HP), max_hp=fields.get(ch.F_MAX_HP),
                        walk_speed=speed(ch.F_WALK_SPEED), run_speed=speed(ch.F_RUN_SPEED),
                        level=fields.get(ch.F_LEVEL), money=fields.get(ch.F_MONEY)) if session else None
            audit = character_stats_audit(row, session, self.db.list_items(guid), self.admin.world.item_catalog,
                                          start=server_tables.start_stats(self.admin.world, row['race'], row['class']))
            audit['equipment'] = equipment_stats_audit(row, self.db.list_items(guid), self.admin.world.item_catalog)
            return 200, dict(character=self.serialize(row), hero_fields=fields, live=live,
                             stats_audit=audit, options=self.options)
        return self.run(read)

    def edit(self, guid, body):
        try:
            changes = json.loads(body)
            supported = {'level', 'hp', 'max_hp', 'speed', 'walk_speed', 'run_speed',
                         'race', 'class', 'gender', 'appearance', 'money'}
            if not isinstance(changes, dict) or not changes or not set(changes) <= supported:
                raise ValueError('unsupported or empty changes; XP and professions are not available')
            def integer(key, minimum, maximum):
                if key in changes and (type(changes[key]) is not int or not minimum <= changes[key] <= maximum):
                    raise ValueError(f'{key} must be an integer in {minimum}..{maximum}')
            integer('level', 1, MAX_LEVEL)
            integer('hp', 0, 0xffffffff)
            integer('max_hp', 1, 0xffffffff)
            integer('money', 0, 0xffffffff)
            integer('gender', 0, 1)
            for key, choices in (('race', self.options['races']), ('class', self.options['classes'])):
                if key in changes and (type(changes[key]) is not int or changes[key] not in {r['id'] for r in choices}):
                    raise ValueError(f'invalid {key}')
            if 'appearance' in changes:
                values = changes['appearance']
                if not isinstance(values, list) or len(values) != 5 or any(
                        type(v) is not int or not 0 <= v <= 255 for v in values):
                    raise ValueError('appearance requires five integer values in 0..255')
            for key in ('speed', 'walk_speed', 'run_speed'):
                if key in changes and (type(changes[key]) not in (int, float) or
                        not math.isfinite(changes[key]) or not .5 <= changes[key] <= 50):
                    raise ValueError(f'{key} must be finite and in 0.5..50')
            if 'speed' in changes and {'walk_speed', 'run_speed'} & set(changes):
                raise ValueError('use speed or separate walk/run speeds')
        except (ValueError, TypeError, UnicodeDecodeError) as exc:
            return 400, {'error': str(exc)}

        def apply():
            row = self.row(guid)
            if row is None:
                return 404, {'error': 'unknown character'}
            sessions = self.sessions(guid)
            ready = [s for s in sessions if s.world_ready]
            identity = {'race', 'class', 'gender', 'appearance'} & set(changes)
            transient = {'hp', 'max_hp', 'speed', 'walk_speed', 'run_speed'} & set(changes)
            if sessions and identity:
                return 409, {'error': 'log out this character before changing identity or appearance'}
            if transient and not ready:
                return 409, {'error': 'HP and speed changes require a character fully logged into the world'}
            # Validate the whole request before writing any part of it.
            if {'hp', 'max_hp'} & set(changes):
                for session in ready:
                    hp = changes.get('hp', session.hero_fields.get(ch.F_HP, 100))
                    maximum = changes.get('max_hp', session.hero_fields.get(ch.F_MAX_HP, 100))
                    if hp > maximum:
                        return 400, {'error': 'HP cannot exceed max HP; set both values when lowering the maximum'}
            saved = {k: v for k, v in changes.items() if k in identity or k in ('level', 'money')}
            if 'appearance' in saved:
                saved['appearance'] = bytes(saved['appearance'])
            if saved:
                self.db.update_character(guid, saved)
            live_keys = set()
            values = {}
            for key, index in (('hp', ch.F_HP), ('max_hp', ch.F_MAX_HP), ('money', ch.F_MONEY)):
                if key in changes:
                    values[index] = changes[key]
            for key, index in (('walk_speed', ch.F_WALK_SPEED), ('run_speed', ch.F_RUN_SPEED)):
                value = changes.get(key, changes.get('speed'))
                if value is not None:
                    values[index] = ch.f32_bits(value)
            for session in ready:
                commands = GMCommands(session)
                if 'level' in changes:
                    commands.set_level(changes['level'], persist=False)
                    live_keys.add('level')
                if values:
                    commands.set_fields(values)
                    live_keys.update(set(changes) & {'hp', 'max_hp', 'money', 'speed', 'walk_speed', 'run_speed'})
                session.selected_row = self.db.get_character(guid)
            return 200, dict(ok=True, saved=sorted(saved), applied_live=sorted(live_keys),
                             next_login=sorted(set(saved) - live_keys), live_only=sorted(transient))
        return self.run(apply)
