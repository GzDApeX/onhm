"""In-game GM commands, typed into the normal chat box (".level 10").

The client has no GM UI we can drive without modding its Flash UI, so commands ride on the chat
leg: C2S 0x0420 in, S2C 0x0421 replies (as a "GM" speaker in the same channel), and the effects
use packets reversed from the client:
  0x009E ObjectValueUpdate  - change hero update fields live (level, hp, speed)
  0x00A1 GetExp             - level-up effect / "+N XP" text
Local single-player server: every logged-in account may use them (cfg.gm_enabled).
"""
import math
import logging
import struct

from . import progression, server_tables
from .protocol import character, chat, world

log = logging.getLogger("ocserver.gm")

PREFIX = "."
MAX_LEVEL = 80        # [I] GM/editor ceiling; XP stops at progression's data cap (70).
                      # 0x0E MaxLevelInfo is DlgStore::CallBackMaxFreeLevel, not a level cap.
GM_NAME = "GM"


class GMCommands:
    def __init__(self, session):
        self.s = session

    # -- plumbing ---------------------------------------------------------
    def reply(self, text: str, chat_type: int):
        hero = character.wire_guid(self.s.selected_guid) if self.s.selected_guid else 0
        # Speaker = the hero's own guid so the client resolves it as a player line. [I]
        self.s.send(0x0421, chat.build_chat_message(hero, GM_NAME, chat_type, text))

    def set_fields(self, values: dict[int, int]):
        self.s.hero_fields.update(values)
        self.s.send(0x009E, world.build_value_update(character.wire_guid(self.s.selected_guid),
                                                     values))

    def handle(self, msg: chat.ChatIn) -> bool:
        """Returns True if the message was a GM command (and so must not be treated as chat)."""
        text = msg.text.strip()
        if not text.startswith(PREFIX) or self.s.selected_guid is None:
            return False
        parts = text[len(PREFIX):].split()
        if not parts:
            return False
        cmd, args = parts[0].lower(), parts[1:]
        fn = getattr(self, "cmd_" + cmd, None)
        log.info("%s GM %r %s", self.s.peer, cmd, args)
        if fn is None:
            self.reply(f"Unknown command .{cmd} - try .help", msg.type)
            return True
        try:
            fn(args, msg.type)
        except (ValueError, IndexError) as exc:
            # A command's own explanation ("no X spawn on map 1") beats the usage line; bare
            # ValueErrors and int()/float() parse errors still show the usage.
            reason = str(exc) if isinstance(exc, ValueError) else ''
            if reason and not reason.startswith(('invalid literal', 'could not convert')):
                self.reply(reason, msg.type)
            else:
                self.reply(f"Usage: {fn.__doc__}", msg.type)
        return True

    # -- commands ---------------------------------------------------------
    def cmd_help(self, args, t):
        """.help"""
        names = sorted(n[4:] for n in dir(self) if n.startswith("cmd_"))
        self.reply("Commands: " + ", ".join("." + n for n in names), t)

    def cmd_admin(self, args, t):
        """.admin [items|character|guide] - in-game admin menu"""
        page = args[0].lower() if args else ''
        if page == 'skills':
            self.reply('Skills: .skills lists your starter spells; select a creature and use the action bar or .cast <id>.', t)
        elif page == 'world':
            self.reply('World: .enemies lists nearby wildlife; .mobs <name> searches templates; .mob <id> spawns one nearby.', t)
            self.reply('Training: .dummies places every dummy around you.', t)
            self.reply('Gathering: .node [ore|herb] places a gather node beside you.', t)
            self.reply('Travel: .tele <x> <y> <z> | .tele <npc or creature name> | .tele home', t)
            self.reply('Portals: .travel lists the area triggers on this map; .travel <spot id or name> goes to a teleport spot.', t)
            self.reply("Dungeons: .dungeon lists them; .dungeon <id or name> enters your or your group's instance; .dungeon leave.", t)
        elif page == 'items':
            self.reply('Bag: .bag lists slots; .delete <slot> [count] removes items, saved across relog.', t)
            self.reply("Items: .items <name> to search; .spawn <item id> [count] to give yourself an item.", t)
            self.reply("Equip from your bag as usual. .gear lists worn items; .refreshgear reloads their appearance.", t)
        elif page == 'character':
            self.reply("Character: .character | .level <1-80> | .money [base units]", t)
            self.reply("Live stats: .hp <max HP> | .heal | .speed <0.5-50>. Identity edits need logout and the browser Character page.", t)
        elif page == 'guide':
            self.reply("Local private server. Admin commands work in normal chat; no extra app install needed.", t)
            base = f"http://{self.s.cfg.admin_bind_host}:{self.s.cfg.admin_port}"
            self.reply(f"Browser: {base}/admin/character | /admin/items | /admin/guide", t)
        elif not page:
            self.reply("ADMIN MENU: .admin items | .admin character | .admin skills | .admin world | .admin guide", t)
            self.reply("Quick start: .items staff -> .spawn <id> -> equip from your bag. Type .help for all commands.", t)
        else:
            raise ValueError

    def cmd_menu(self, args, t):
        """.menu [items|character|guide] - alias for .admin"""
        self.cmd_admin(args, t)

    def cmd_items(self, args, t):
        """.items <name or id> - show up to five catalog matches"""
        from .catalog import item_facets
        query = ' '.join(args).strip().casefold()
        if not query:
            raise ValueError
        rows = [r for r in self.s.server.item_catalog.values()
                if query in (r.get('name') or '').casefold() or query in str(r['id'])]
        rows.sort(key=lambda r: (str(r['id']) != query, not (r.get('name') or '').casefold().startswith(query), r['id']))
        if not rows:
            self.reply("No matching items. Try a shorter name or an item ID.", t)
            return
        for row in rows[:5]:
            info = item_facets(row)
            self.reply(f"#{row['id']} {row.get('name') or 'Unnamed item'} [{info['rarity_name']}]", t)
        self.reply(f"{len(rows)} matches. Use .spawn <id> [count]" + ("; refine your search for more." if len(rows) > 5 else "."), t)

    def cmd_spawn(self, args, t):
        """.spawn <item id> [count] - saved item in your bag"""
        from .item_service import spawn_item
        if len(args) not in (1, 2):
            raise ValueError
        entry, count = int(args[0]), int(args[1]) if len(args) == 2 else 1
        if not getattr(self.s, 'world_ready', False):
            self.reply("Finish entering the world before spawning items.", t)
            return
        status, result = spawn_item(self.s.server, self.s.db, self.s.server.item_catalog,
                                    self.s.selected_guid, entry, count)
        if status != 200:
            self.reply(result['error'], t)
            return
        name = self.s.server.item_catalog[entry].get('name') or f'Item {entry}'
        self.reply(f"Saved {name} x{count} in bag slot {result['slot']}.", t)

    def cmd_bag(self, args, t):
        """.bag - list bag slots, counts and item IDs"""
        if args:
            raise ValueError
        rows = [r for r in self.s.db.list_items(self.s.selected_guid) if 21 <= r['slot'] < 141]
        for row in rows[:12]:
            name = self.s.server.item_catalog.get(row['entry_id'], {}).get('name') or f"Item {row['entry_id']}"
            self.reply(f"Slot {row['slot']}: {name} x{row['count']} (#{row['entry_id']})", t)
        self.reply(f"{len(rows)} occupied bag slots. .delete <slot> [count] deletes from your bag.", t)

    def cmd_delete(self, args, t):
        """.delete <bag slot> [count] - delete a stack or part of it"""
        from .item_service import delete_bag_item
        if len(args) not in (1, 2):
            raise ValueError
        slot = int(args[0])
        row = next((r for r in self.s.db.list_items(self.s.selected_guid) if r['slot'] == slot), None)
        if row is None or not 21 <= slot < 141:
            self.reply('Choose an occupied bag slot; equipped items must be unequipped first.', t)
            return
        count = int(args[1]) if len(args) == 2 else row['count']
        status, result = delete_bag_item(self.s.server, self.s.db, self.s.selected_guid,
                                        row['guid'], slot, count)
        self.reply(f"Deleted {count}; {result['remaining']} remaining." if status == 200 else result['error'], t)

    def _gameplay(self):
        gameplay = getattr(self.s, 'gameplay', None)
        if gameplay is None or not self.s.world_ready:
            raise ValueError('local gameplay is not enabled or character not ready')
        return gameplay

    def cmd_skills(self, args, t):
        """.skills - show your supported local starter skills"""
        gameplay = self._gameplay()
        for entry in sorted(gameplay.known):
            self.reply(f"#{entry}: {gameplay.spells[entry]['name']}", t)
        self.reply('Starter skills are on the action bar. Target a nearby creature and tap a skill. .cast <id> also casts at your selected target.', t)

    def cmd_cast(self, args, t):
        """.cast <spell id> [creature guid] - cast a learned starter skill"""
        if len(args) not in (1, 2):
            raise ValueError
        gameplay = self._gameplay()
        gameplay.cast(int(args[0]), int(args[1], 0) if len(args) == 2 else gameplay.target)

    def cmd_mobs(self, args, t):
        """.mobs <name or id> - find creature templates"""
        gameplay = self._gameplay()
        query = ' '.join(args).strip().casefold()
        if not query:
            raise ValueError
        rows = [r for r in gameplay.templates.values() if query in r['name'].casefold() or query == str(r['id'])]
        for row in rows[:5]:
            self.reply(f"#{row['id']} {row['name']}", t)
        self.reply(f"{len(rows)} templates. .mob <id> spawns one beside you.", t)

    def cmd_mob(self, args, t):
        """.mob <creature template id> [hp] - spawn one nearby local creature (hp: start it that low)"""
        if len(args) not in (1, 2):
            raise ValueError
        gameplay = self._gameplay()
        entry = int(args[0])
        try:
            guid = gameplay.add_creature(entry, replace_farthest=True)
        except ValueError as exc:
            self.reply(str(exc), t)
            return
        if len(args) == 2:
            mob = gameplay.creatures[guid]
            mob['hp'] = max(1, min(int(args[1]), mob['hp']))
        self.reply(f"Spawned {gameplay.creatures[guid]['name']} (guid {guid}). Target it and use a skill.", t)

    def cmd_node(self, args, t):
        """.node [ore|herb|<proto>] - place a gather node beside you (gathering.py)"""
        from .gathering import GM_ALIASES
        gameplay = self._gameplay()
        name = args[0].lower() if args else 'ore'
        if len(args) > 1:
            raise ValueError
        entry = GM_ALIASES.get(name) or int(name)
        x, y, z = self.s.hero_pos
        guid = gameplay.gathering.add_node(entry, (x + 3, y, z))
        kind = gameplay.gathering.field.kinds[entry]
        self.reply(f"Placed {kind['name']} (guid {guid:#x}). Tap it to gather.", t)

    def cmd_dummies(self, args, t):
        """.dummies - place every training dummy around you (they reset instead of dying)"""
        gameplay = self._gameplay()
        entries = gameplay.spawn_dummies()
        self.reply(f"Placed {len(entries)} dummies around you (ids {', '.join(map(str, entries))}).", t)
        self.reply("Target one and use a skill; dummies reset to full HP instead of dying.", t)

    def cmd_enemies(self, args, t):
        """.enemies - list nearby spawned local creatures"""
        gameplay = self._gameplay()
        for guid, mob in list(gameplay.creatures.items())[:12]:
            self.reply(f"{mob['name']}: HP {mob['hp']}/{mob['max_hp']}, guid {guid}", t)
        self.reply(f"{len(gameplay.creatures)} nearby creatures. .mobs <name> searches templates.", t)

    def cmd_character(self, args, t):
        """.character - show your current character and admin controls"""
        if args:
            raise ValueError
        row = self.s.db.get_character(self.s.selected_guid)
        fields = self.s.hero_fields
        level = fields.get(character.F_LEVEL, row['level'])
        self.reply(f"{row['name']} | level {level} | HP {fields.get(character.F_HP, 0)}/{fields.get(character.F_MAX_HP, 0)}", t)
        def speed(index):
            return struct.unpack('<f', struct.pack('<I', fields.get(index, 0)))[0]
        self.reply(f"Walk {speed(character.F_WALK_SPEED):g}, run {speed(character.F_RUN_SPEED):g} | money {row['money']} base units", t)
        self.reply(".admin character lists editing commands. Race/class/appearance are edited offline on the Mac.", t)

    def cmd_stats(self, args, t):
        """.stats [mob <template id>] - inspect values and their verification status"""
        from .stats_audit import character_stats_audit, creature_stats_audit
        if args:
            if len(args) != 2 or args[0].lower() != 'mob':
                raise ValueError
            game = self._gameplay()
            entry = int(args[1])
            try:
                audit = creature_stats_audit(game, entry)
            except ValueError as exc:
                self.reply(str(exc), t)
                return
            self.reply(f"#{entry} {audit['name']}: prototype level {audit['prototype_level']}, HP {audit['prototype_hp']}. Original stats UNVERIFIED.", t)
            raw = audit['raw_candidates']
            self.reply('Raw table columns: ' + ', '.join(f'{key}={value}' for key, value in raw.items()), t)
            self.reply('These columns are candidates, not verified stat meanings. This command does not spawn anything.', t)
            return
        row = self.s.db.get_character(self.s.selected_guid)
        audit = character_stats_audit(row, self.s, self.s.db.list_items(self.s.selected_guid),
                                      getattr(self.s.server, 'item_catalog', {}),
                                      start=server_tables.start_stats(self.s.server, row['race'], row['class']))
        hp = audit['health']
        res, attrs = audit['resource'], audit['attributes']
        self.reply(f"{row['name']}: level {row['level']}; HP {hp['current']}/{hp['maximum']}, "
                   f"{res['name']} {res['current']}/{res['maximum']}. Original stats UNVERIFIED.", t)
        if attrs['primary_values']:
            from . import hero_buffs, hero_stats as hs
            a = self.s._hero_stats()['attributes']           # with buffs and passive talents
            self.reply(f"Str {a[hs.STRENGTH]}, Agi {a[hs.AGILITY]}, Sta {a[hs.STAMINA]}, Wis {a[hs.WISDOM]}, "
                       f"armour {a[hs.ARMOR]}, AP {a[hs.ATTACK_POWER]}, crit {a[hs.CRIT_CHANCE]:.1%}.", t)
            for line in hero_buffs.describe(self.s):
                self.reply('Buff: ' + line, t)
        self.reply('Level-1 base stats are playercreateinfo data (APK) where present, growth per level is [I]; gear stat bonuses are read from item data. '
                   'Combat uses prototype damage, not original formulas.', t)

    def cmd_money(self, args, t):
        """.money [0-4294967295] - saved primary currency in client base units"""
        if len(args) > 1:
            raise ValueError
        if not args:
            self.reply(f"Money: {self.s.db.get_character(self.s.selected_guid)['money']} base units", t)
            return
        value = int(args[0])
        if not 0 <= value <= 0xffffffff:
            raise ValueError
        self.s.db.update_character(self.s.selected_guid, {'money': value})
        self.set_fields({character.F_MONEY: value})
        self.s.selected_row = self.s.db.get_character(self.s.selected_guid)
        self.reply(f"Money saved: {value} base units.", t)

    def cmd_profskill(self, args, t):
        """.profskill [0-65535] - saved profession skill (Bronze Boots handbook needs 200)"""
        from .quests import F_PROFESSION_SKILL
        if len(args) > 1:
            raise ValueError
        if not args:
            self.reply(f"Profession skill: {self.s.db.get_character(self.s.selected_guid)['profession_skill']}", t)
            return
        value = int(args[0])
        if not 0 <= value <= 0xffff:      # [I] cap; the client's own maximum is [U]
            raise ValueError
        self.s.db.update_character(self.s.selected_guid, {'profession_skill': value})
        self.set_fields({F_PROFESSION_SKILL: value})
        self.s.selected_row = self.s.db.get_character(self.s.selected_guid)
        self.reply(f"Profession skill saved: {value}.", t)

    def cmd_talents(self, args, t):
        """.talents - learned talents and unspent points (learn them in the Talent window)"""
        if args:
            raise ValueError
        g = self._gameplay()
        if not g.book:
            raise ValueError('Talents need skills.json (spell_data.py).')
        for line in g.talents.describe() or ['No talents learned.']:
            self.reply(line, t)
        self.reply(f"Unspent talent points: {g.talents.unspent()}", t)

    def cmd_talentreset(self, args, t):
        """.talentreset - forget all talents and refund the points"""
        if args:
            raise ValueError
        g = self._gameplay()
        if not g.book:
            raise ValueError('Talents need skills.json (spell_data.py).')
        g.talents.reset()
        self.reply(f"Talents reset; {g.talents.unspent()} points to spend.", t)

    def cmd_gear(self, args, t):
        """.gear - list equipped items"""
        if args:
            raise ValueError
        rows = [r for r in self.s.db.list_items(self.s.selected_guid) if 0 <= r['slot'] < 20]
        if not rows:
            self.reply("No equipped items. Spawn an item, then equip it from the bag.", t)
        for row in rows:
            name = self.s.server.item_catalog.get(row['entry_id'], {}).get('name') or f"Item {row['entry_id']}"
            self.reply(f"Slot {row['slot']}: #{row['entry_id']} {name}", t)

    def cmd_refreshgear(self, args, t):
        """.refreshgear - resend your saved equipment appearance"""
        from .protocol.item import build_equip_appearance
        if args:
            raise ValueError
        # [C] HandleEquipAppearance @0x10004e358; same builder as normal equip.
        self.s.send(0x0315, build_equip_appearance(character.wire_guid(self.s.selected_guid), self.s._equip_block()))
        self.reply("Equipment appearance refreshed from your saved gear.", t)

    def cmd_level(self, args, t):
        """.level <1-80>"""
        new = int(args[0])
        if not 1 <= new <= MAX_LEVEL:
            raise ValueError
        old = self.set_level(new)
        self.reply(f"Level {old} -> {new}", t)

    def set_level(self, new, persist=True):
        """Shared level editor; 0x9E field 3 + 0xA1 only on an increase.

        [C] readers: HandleObjectValueUpdate @0x100025fb0,
        HandleGetExp @0x100025e74. A changed level restarts the XP bar (fields 57/58) at 0
        of the new level's requirement ([I] curve, progression.py).
        """
        if type(new) is not int or not 1 <= new <= MAX_LEVEL:
            raise ValueError('invalid level')
        old = self.s.hero_fields.get(character.F_LEVEL, 1)
        if persist:
            self.s.db.set_character_level(self.s.selected_guid, new)
        values = {character.F_LEVEL: new}
        if new != old:
            self.s.db.set_character_xp(self.s.selected_guid, 0)
            values.update({character.F_XP: 0, character.F_REQUIRED_XP:
                           progression.required_xp(new, getattr(
                               self.s, 'level_cap', progression.DEFAULT_LEVEL_CAP))})
        self.set_fields(values)
        if new > old:
            self.s.send(0x00A1, world.build_get_exp(0, level_up=True))
        if new != old and self.s.world_ready:
            # [I] hero_stats.py: max HP/resource and attributes follow the level; a level-up refills.
            self.s.refresh_hero_stats(refill=new > old)
            gameplay = getattr(self.s, 'gameplay', None)
            if gameplay:
                gameplay.on_level_changed()
        return old

    def cmd_levelup(self, args, t):
        """.levelup [n]"""
        n = int(args[0]) if args else 1
        cur = self.s.hero_fields.get(character.F_LEVEL, 1)
        self.cmd_level([str(min(MAX_LEVEL, cur + n))], t)

    def cmd_speed(self, args, t):
        """.speed <0.5-50>"""
        v = float(args[0])
        if not 0.5 <= v <= 50:
            raise ValueError
        bits = character.f32_bits(v)
        self.set_fields({character.F_WALK_SPEED: bits, character.F_RUN_SPEED: bits})
        self.reply(f"Speed {v}", t)

    def cmd_hp(self, args, t):
        """.hp <max hp>"""
        v = int(args[0])
        if not 1 <= v <= 0xffffffff:
            raise ValueError
        self.set_fields({character.F_HP: v, character.F_MAX_HP: v})
        self.reply(f"HP {v}/{v}", t)

    def cmd_heal(self, args, t):
        """.heal"""
        mx = self.s.hero_fields.get(character.F_MAX_HP, 100)
        self.set_fields({character.F_HP: mx})
        self.reply("Healed", t)

    def cmd_tele(self, args, t):
        """.tele <x> <y> <z> | .tele <npc or creature name> | .tele home - move on this map"""
        gameplay = self._gameplay()
        if gameplay.combat.hero_dead:
            raise ValueError('you are dead; release or revive first')
        if len(args) == 3:
            pos = tuple(float(v) for v in args)
            label = 'there'
        elif args and args[0].lower() == 'home':
            pos, label = gameplay.combat.respawn_point(), 'the respawn point'
        elif args:
            name = ' '.join(args).lower()
            rows = [(r, gameplay.templates[r['entry']]['name']) for r in gameplay.spawns
                    if r['map'] == self.s.map_id and r['entry'] in gameplay.templates
                    and name in gameplay.templates[r['entry']]['name'].lower()]
            if not rows:
                raise ValueError(f'no "{name}" spawn on map {self.s.map_id}')
            hero = self.s.hero_pos
            row, label = min(rows, key=lambda rn: math.dist(hero, (rn[0]['x'], rn[0]['y'], rn[0]['z'])))
            pos = (row['x'] + 2.0, row['y'], row['z'])      # stand beside it, not inside it
        else:
            raise ValueError
        if not all(math.isfinite(v) for v in pos):
            raise ValueError('invalid position')
        gameplay.combat.teleport(pos)
        self.reply(f"Teleported to {label} ({pos[0]:.1f}, {pos[1]:.1f}, {pos[2]:.1f}).", t)

    def cmd_gps(self, args, t):
        """.gps"""
        x, y, z = self.s.hero_pos
        inst = f"  instance {self.s.instance.id}" if getattr(self.s, "instance", None) else ""
        self.reply(f"map {self.s.map_id}{inst}  x {x:.1f}  y {y:.1f}  z {z:.1f}", t)

    def cmd_travel(self, args, t):
        """.travel | .travel <teleport spot id or name> - area triggers and teleport spots"""
        travel = self.s.travel
        data = travel.data
        if not args:
            here = sorted(data.triggers.get(self.s.map_id, ()), key=lambda tr: math.dist(self.s.hero_pos, tr['pos']))
            if not here:
                self.reply(f'No area triggers on map {self.s.map_id}.', t)
            for tr in here[:8]:
                spot = data.spots.get(tr['spot']) or {}
                dest = spot.get('name') or tr['name']
                x, y, z = tr['pos']
                self.reply(f"{tr['name']} at ({x:.0f}, {y:.0f}, {z:.0f}) r {tr['radius']:g}, "
                           f"{math.dist(self.s.hero_pos, tr['pos']):.0f} m -> {dest}", t)
            return
        spot = data.find_spot(' '.join(args))
        if spot is None:
            raise ValueError('no such teleport spot')
        if not travel.go_spot(spot):
            raise ValueError('refused')
        self.reply(f"Travelling to {data.spots[spot]['name']}.", t)

    def cmd_bot(self, args, t):
        """.bot party | .bot auto on|off | .bot clear | .bot stop | .bot follow | .bot stay | .bot add <warrior|mage|ranger|monk> [name] | .bot remove [name|all] | .bot list | .bot talents [name] | .bot gear [name] [reset] | .bot gear reset - party bots"""
        from .bots import Bots, CLASSES
        bots = Bots.of(self.s.server)
        sub = args[0].lower() if args else 'list'
        if sub == 'auto' and len(args) == 2 and args[1].lower() in ('on', 'off'):
            me = __import__('ocserver.protocol.character', fromlist=['wire_guid']).wire_guid(self.s.selected_guid)
            (bots.auto_off.discard if args[1].lower() == 'on' else bots.auto_off.add)(me)
            self.reply("Dungeons now fill your group with bots." if args[1].lower() == 'on'
                       else "Dungeons no longer add bots to your group.", t)
        elif sub in ('clear', 'stop', 'follow', 'stay'):
            if sub == 'stop' and not bots.mine(self.s):
                bots.set_clearing(self.s, False)
                return self.reply("Your bots stop pulling.", t)
            self.reply(bots.order(self.s, sub), t)
        elif sub == 'party':
            added = bots.fill_party(self.s)
            names = {1: 'tank', 4: 'healer', 2: 'damage', 3: 'damage'}
            self.reply(', '.join(f"{b.name} ({names[b.klass]})" for b in added) + ' joined your group.'
                       if added else 'Your group already has its tank, healer and damage.', t)
        elif sub == 'add' and len(args) in (2, 3) and args[1].lower() in CLASSES:
            bot = bots.add(self.s, CLASSES[args[1].lower()], args[2].capitalize() if len(args) == 3 else None)
            self.reply(f"{bot.name} the {args[1].lower()} joined your group.", t)
        elif sub == 'remove':
            mine = bots.mine(self.s)
            who = args[1].lower() if len(args) > 1 else 'all'
            gone = [b for b in mine if who == 'all' or b.name.lower() == who]
            if not gone:
                raise ValueError(f'no bot {who}')
            for b in gone:
                bots.remove(self.s, b)
            self.reply(f"Removed {', '.join(b.name for b in gone)}.", t)
        elif sub == 'talents':
            from . import bot_talents
            book = self.s.gameplay.book if self.s.gameplay is not None else None
            who = args[1].lower() if len(args) > 1 else None
            shown = [b for b in bots.mine(self.s) if who is None or b.name.lower() == who]
            if not shown or not book:
                raise ValueError('no bots with talents: .bot party first')
            for b in shown:
                kit = sorted({s.name for spells in b.book.values() for s in spells})
                self.reply(f"{b.name} ({b.role}, level {b.level}, {sum(b.talents.values())} points): "
                           + ', '.join(bot_talents.describe(book, b.talents)), t)
                self.reply(f"{b.name} casts: " + ', '.join(kit), t)
        elif sub == 'gear':
            from . import bot_gear
            if len(args) == 3 and args[2].lower() == 'reset':
                return self.reply(bot_gear.reset(self.s, args[1]), t)
            if len(args) == 2 and args[1].lower() == 'reset':          # every bot's gifts
                for row in bot_gear.kept(self.s.db, self.s.selected_guid):
                    self.reply(bot_gear.reset(self.s, row['name']), t)
                return
            if len(args) > 2:
                raise ValueError
            for line in bot_gear.describe(self.s, args[1] if len(args) == 2 else None):
                self.reply(line, t)
        elif sub == 'list':
            mine = bots.mine(self.s)
            self.reply(', '.join(f"{b.name} (level {b.level}, class {b.klass})" for b in mine) or
                       "No bots. .bot add <warrior|mage|ranger|monk> [name]", t)
        else:
            raise ValueError

    def cmd_worldbots(self, args, t):
        """.worldbots [on|off|count <0-50>|density <0-1>|near] - roaming world bots (world_bots.py)"""
        import math
        from .world_bots import WorldBots
        wb = WorldBots.of(self.s.server)
        sub = args[0].lower() if args else ''
        if sub in ('on', 'off'):
            wb.set_enabled(sub == 'on')
            wb.entered(self.s)
        elif sub == 'count' and len(args) == 2:
            wb.set_count(int(args[1]))                       # exactly N per zone
            wb.entered(self.s)
        elif sub == 'density' and len(args) == 2:
            wb.set_count(wb.per_zone, float(args[1]))       # bots per hunting spot
            wb.entered(self.s)
        elif sub == 'near':
            near = sorted(((math.dist(b.pos, self.s.hero_pos), b) for b in wb.bots if b.map_id == self.s.map_id),
                          key=lambda p: p[0])[:8]
            names = {1: 'warrior', 2: 'mage', 3: 'ranger', 4: 'monk'}
            return self.reply('; '.join(f"{b.name} {b.level} {names[b.klass]} {d:.0f} m {(b.goal or ('',))[0]}"
                                        for d, b in near) or 'No world bots on this map.', t)
        elif sub:
            raise ValueError
        zones = {id(b.zone) for b in wb.bots}
        seen = sum(1 for b in wb.bots if b.viewers)
        self.reply(f"World bots {'on' if wb.enabled else 'off'}: {len(wb.bots)} in {len(zones)} zones "
                   f"(at least {wb.per_zone} per zone, {wb.density:g} per hunting spot), {seen} near heroes.", t)

    def cmd_guild(self, args, t):
        """.guild | .guild create <name> | .guild leave - guilds (create needs no Guild Stone here)"""
        from . import guilds
        g = guilds.of(self.s)
        sub = args[0].lower() if args else ''
        if sub == 'create' and len(args) > 1:
            if g.create(' '.join(args[1:]), need_stone=False) <= 0:
                raise ValueError('no guild created: already in one, or the name is taken or too short/long')
        elif sub == 'leave':
            if not g.leave():
                raise ValueError('you are not in a guild')
        elif not args:
            gid, name = guilds.tag(self.s)
            info = guilds.guild_info(self.s, gid) if gid else None
            self.reply(f"{name}: {len(info.members)} members, notice {info.notice!r}" if info
                       else "No guild. .guild create <name>", t)
        else:
            raise ValueError

    def cmd_title(self, args, t):
        """.title | .title add <id> | .title <id> (show it; 0 = none) - player titles"""
        from . import titles
        ts = titles.of(self.s)
        names = titles.title_names()
        if not args:
            mine = titles.owned(self.s.db, self.s.selected_guid)
            self.reply("Titles: " + (", ".join(f"{i} {names.get(i, '?')}" for i in mine) or "none") +
                       f" (1-{max(names, default=0)}: .title add <id>)", t)
        elif args[0].lower() == 'add' and len(args) == 2:
            if not ts.give(int(args[1])):
                raise ValueError('unknown title, or you have it already')
        elif len(args) == 1:
            if not ts.change(int(args[0])):
                raise ValueError('you don\'t have that title')
        else:
            raise ValueError

    def cmd_dungeon(self, args, t):
        """.dungeon | .dungeon <map id or name> | .dungeon leave | .dungeon entrance <id> - instances"""
        from .instances import DUNGEONS, Instances, find_dungeon
        instances = Instances.of(self.s.server)
        if not args:
            for d in sorted(DUNGEONS.values(), key=lambda d: d.min_level):
                self.reply(f"{d.map_id}: {d.name} (level {d.min_level}, entrance on map {d.parent})", t)
            return
        word = args[0].lower()
        if word == 'leave':
            if not instances.leave(self.s):
                raise ValueError('you are not in a dungeon')
            return
        if word == 'entrance':
            d = find_dungeon(' '.join(args[1:]))
            if d is None:
                raise ValueError('no such dungeon; .dungeon lists them')
            self.s.travel.go(d.parent, d.outside)
            return
        d = find_dungeon(' '.join(args))
        if d is None:
            raise ValueError('no such dungeon; .dungeon lists them')
        inst = instances.enter(self.s, d)
        log.info('%s GM dungeon %s instance %d', self.s.peer, d.name, inst.id)

    def cmd_mount(self, args, t):
        """.mount all | .mount <name or spell id> | .mount off | .mount list - learn and ride mounts"""
        from . import mounts as mt
        m = mt.of(self.s)
        data = m.data['mounts']
        if not args or args[0].lower() == 'list':
            known = m.known()
            names = [f"{sid} {row['name']}" for sid, row in sorted(data.items()) if sid in known]
            self.reply(f"{len(names)}/{len(data)} mounts known" + (": " + ", ".join(names[:30]) if names else ""), t)
            return
        word = ' '.join(args).lower()
        if word == 'off':
            m.dismount()
            return
        if word == 'all':
            new = sorted((set(data) | set(m.data['riding'])) - m.known())
            if new:
                m.teach(new, announce=False)
            self.reply(f"You know all {len(data)} mounts and every riding skill.", t)
            return
        hits = [sid for sid, row in data.items() if word == str(sid) or word in row['name'].lower()]
        if not hits:
            raise ValueError('no such mount; .mount list shows the ones you know')
        m.cast(sorted(hits)[0], learned=True)
