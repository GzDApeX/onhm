"""Per-connection world session: decode frames, dispatch by opcode, capture traffic."""
import json
import logging
import math
import struct
import time
from pathlib import Path

from . import (auction, channels, dungeon_mode, gm, groups, guilds, hero_stats, instances, loot, mail, menu_replies,
               npcs, progression, quests, server_tables, services, social, talents, titles, travel)
from .protocol import chat, character, spell, world, messages as msg
from .protocol.framing import FrameDecoder, encode_s2c
from .protocol.opcodes import c2s_name, s2c_name

log = logging.getLogger("ocserver.session")

# Opcodes (C2S) the client sends during login that need no reply yet.
# Logged so captures show them, but answered later when their formats are known.
# [C] No S2C handler in CGameSession::InitPacketHandlerTable answers these fire-and-forget
# requests: SendIsEnterPVPZone 0x01A2, SendDisableTutorial 0x050C,
# Hero::SendAirAutorunLand 0x0AE1, Hero::BeginAirAutorunAirborne 0x0AE2.
QUIET_C2S = {0x0018, 0x01A2, 0x050C, 0x0AE1, 0x0AE2}


class Capture:
    """Append-only JSONL capture of every frame, one file per connection."""

    def __init__(self, directory: str, peer: str):
        Path(directory).mkdir(parents=True, exist_ok=True)
        stamp = time.strftime("%Y%m%d-%H%M%S")
        safe_peer = peer.replace(":", "_").replace("[", "").replace("]", "")
        self.path = Path(directory) / f"{stamp}_{safe_peer}.jsonl"
        self.fh = self.path.open("a", buffering=1)

    def record(self, direction: str, opcode: int, payload: bytes, check: int | None = None):
        name = c2s_name(opcode) if direction == "C2S" else s2c_name(opcode)
        self.fh.write(json.dumps({
            "t": round(time.time(), 3), "dir": direction, "op": f"0x{opcode:04X}",
            "name": name, "check": check, "len": len(payload), "hex": payload.hex(),
        }) + "\n")

    def close(self):
        self.fh.close()


class WorldSession:
    def __init__(self, server, writer, peer: str):
        self.server = server
        self.cfg = server.cfg
        self.db = server.db
        self.writer = writer
        self.peer = peer
        self.decoder = FrameDecoder()
        self.capture = Capture(self.cfg.capture_dir, peer)
        self.closed = False         # set by close(): late timers (dungeon_mode.after_entry...) send nothing
        self.account = None
        self.selected_guid = None
        self.selected_row = None
        self.map_id = None
        self.world_ready = False
        self.inventory_initialized = False
        self.hero_fields: dict[int, int] = {}     # live hero update fields (for GM edits)
        self.hero_pos = (0.0, 0.0, 0.0)
        self.spawn_pos = (0.0, 0.0, 0.0)          # where select placed the hero (0x44/0x4D/0x4F)
        self.level_cap = progression.level_cap(getattr(server, 'gameplay_data', None))
        self.gm = gm.GMCommands(self)
        self.social = social.Social(self)
        self.party = groups.Party(self)
        self.instance = None                       # instances.Instance while in a dungeon
        self.travel = travel.Travel(self)          # area triggers, teleporters, summoning stones
        self.gameplay = None
        if self.cfg.gameplay_enabled and getattr(server, 'gameplay_data', None):
            from .gameplay import Gameplay
            self.gameplay = Gameplay(self, server.gameplay_data)
        self.handlers = {
            0x0004: self.on_logon,
            0x0015: self.on_ping,
            0x022D: self.on_map_ping,
            0x004B: self.on_req_list_character,
            0x0047: self.on_create_character,
            0x0049: self.on_delete_character,
            0x0043: self.on_select_character,
            0x0045: self.on_logout_character,
            0x0006: self.on_logout,
            0x004E: self.on_load_map_finish,
            0x0420: self.on_chat,
            0x0319: self.on_equip_item,
            0x0313: self.on_swap_item,
            0x0310: lambda p: self.storage.on_upgrade(p),
            0x0A07: lambda p: self.dungeon_queue.on_join(p),
            0x0A0C: lambda p: self.dungeon_queue.on_confirm(p),
            0x0A0D: lambda p: self.dungeon_queue.on_quit(p),
            0x032A: lambda p: self.storage.on_sort(p),
            0x0318: self.on_destroy_item,
            0x031B: self.on_use_item,
            0x0224: self.on_player_state,
            # [C] SendPlayerState @0x10003c608 and SendStartTurn @0x10003c4e8
            # all serialize the same MoveInfo prefix via write @0x1003d96d4.
            0x0223: self.on_player_state,
            0x0229: self.on_player_state,
            0x022a: self.on_player_state,
            0x022b: self.on_player_state,
            0x022c: self.on_player_state,
            # [C] Hero::SendLandingOnGround @0x1001107f0 writes the same MoveInfo.
            0x0226: self.on_player_state,
            0x0247: self.on_spell_cast,
            0x0242: self.on_set_action,
            0x0138: self.on_change_target,
            0x0137: self.on_start_attack,
            0x0098: self.on_request_player_attribute,
            0x0501: self.on_release_soul,
            0x002B: self.on_rune_consumption,
        }
        self.handlers.update(menu_replies.handlers(self))
        self.handlers.update(npcs.handlers(self))
        self.handlers.update(loot.handlers(self))
        self.handlers.update(quests.handlers(self))
        self.handlers.update(talents.handlers(self))
        self.handlers.update(social.handlers(self))
        self.handlers.update(mail.handlers(self))
        self.handlers.update(auction.handlers(self))
        self.handlers.update(groups.handlers(self))
        self.handlers.update(instances.handlers(self))
        self.handlers.update(travel.handlers(self))
        self.handlers.update(dungeon_mode.handlers(self))  # difficulty, finder rewards, teleporter
        from . import arena, leaderboard, pvp
        self.handlers.update(pvp.handlers(self))            # duels, PvP zones
        self.handlers.update(arena.handlers(self))          # arena queue, matches, top lists
        self.handlers.update(leaderboard.handlers(self))    # weekly tournaments
        self.handlers.update(guilds.handlers(self))
        self.handlers.update(channels.handlers(self))
        self.handlers.update(titles.handlers(self))
        self.handlers.update(services.handlers(self))
        # items and economy (workstream 5); economy/bank wrap npcs.py's 0x0324/0x0325 and 0x0313
        from . import bank, black_market, economy, gems, group_loot, lotto, trade
        self.handlers.update(economy.handlers(self, self.handlers))
        self.handlers.update(bank.handlers(self, self.handlers))
        for module in (gems, trade, group_loot, lotto, black_market):
            self.handlers.update(module.handlers(self))
        # scripted content: festivals, achievements, mounts, talent presets, air autorun (wrap
        # 0x004E / use item / cast / attack / award_kill / send; achievements replaces 0x0898)
        from . import achievements, airborne, festivals, mounts, talent_presets
        for module in (festivals, achievements, mounts, talent_presets):
            self.handlers.update(module.handlers(self, self.handlers))
        self.handlers.update(airborne.handlers(self))
        # dungeon bosses and events (wraps Gameplay.hit/refresh/reset, the AI tick and evade)
        from . import dungeon_scripts
        self.handlers.update(dungeon_scripts.handlers(self, self.handlers))
        # roaming world bots (wraps 0x004E, send and close)
        from . import world_bots
        self.handlers.update(world_bots.handlers(self, self.handlers))
        # players see each other (last: wraps the movement/map/logout handlers, send and close)
        from . import visibility
        self.handlers.update(visibility.handlers(self, self.handlers))

    # -- transport --------------------------------------------------------
    def send(self, opcode: int, payload: bytes = b""):
        if self.closed:
            return
        self.capture.record("S2C", opcode, payload)
        log.debug("%s <- %s (0x%04X) %d bytes", self.peer, s2c_name(opcode), opcode, len(payload))
        self.writer.write(encode_s2c(opcode, payload))

    def feed(self, data: bytes):
        for opcode, check, payload in self.decoder.feed(data):
            self.capture.record("C2S", opcode, payload, check)
            handler = self.handlers.get(opcode)
            if handler is None:
                level = logging.DEBUG if opcode in QUIET_C2S else logging.INFO
                log.log(level, "%s -> unhandled %s (0x%04X) %d bytes: %s", self.peer,
                        c2s_name(opcode), opcode, len(payload), payload[:64].hex())
                continue
            log.debug("%s -> %s (0x%04X) %d bytes", self.peer, c2s_name(opcode), opcode, len(payload))
            try:
                handler(payload)
            except EOFError as exc:
                log.warning("%s malformed %s: %s; payload=%s", self.peer, c2s_name(opcode), exc, payload.hex())

    def close(self):
        from . import hero_buffs
        hero_buffs.save(self)
        self.social.leave()
        self._leave_party()
        self.save_character()
        instances.Instances.of(self.server).logout(self)
        if self.gameplay:
            self.gameplay.close()
        self.closed = True
        self.capture.close()

    # -- character persistence ----------------------------------------------
    def save_character(self):
        """Persist the selected hero's map + latest MoveInfo position."""
        if self.selected_guid is None or self.map_id not in world.MAP_IDS:
            return
        # Inside a dungeon instance the hero is saved at its entrance (instances.py).
        map_id, pos = ((self.instance.dungeon.parent, self.instance.dungeon.outside)
                       if self.instance is not None else (self.map_id, self.hero_pos))
        if not all(math.isfinite(v) for v in pos):
            return
        self.db.save_character_position(self.selected_guid, map_id, *pos)
        log.info("%s saved guid=%d map=%d pos=(%.1f, %.1f, %.1f)", self.peer,
                 self.selected_guid, map_id, *pos)

    def _leave_party(self):
        if self.selected_guid is not None and getattr(self.server, "bots", None) is not None:
            self.server.bots.remove_all(self)               # bots live while their master does
        if self.selected_guid is not None and getattr(self.server, "groups", None) is not None:
            self.server.groups.left(self)

    def leave_world(self):
        """Save, then drop the per-character world state so another character can be selected."""
        from . import hero_buffs
        hero_buffs.save(self)
        self.hero_buffs, self._buffs_loaded = {}, None
        self.social.leave()
        self._leave_party()
        self.save_character()
        instances.Instances.of(self.server).logout(self)
        if self.gameplay:
            self.gameplay.reset()
        self.selected_guid = self.selected_row = self.map_id = None
        self.world_ready = self.inventory_initialized = False
        self.hero_fields = {}
        self.hero_pos = self.spawn_pos = (0.0, 0.0, 0.0)

    # -- handlers ---------------------------------------------------------
    def on_ping(self, payload: bytes):
        self.send(0x0016, msg.build_pong(msg.parse_ping(payload)))

    def on_map_ping(self, payload: bytes):
        # MapPong layout INFERRED to mirror Pong (u32 echo); verify with _HandleMapPong.
        self.send(0x022E, msg.build_pong(msg.parse_ping(payload)))

    def on_logon(self, payload: bytes):
        logon = msg.Logon.parse(payload)
        log.info("%s Logon account=%r proto=%d platform=%d gllive=%r", self.peer,
                 logon.account, logon.proto_version, logon.platform, logon.gllive_version)
        account = self.db.get_account(logon.account)
        if account is None and self.cfg.auto_register:
            account = self.db.create_account(logon.account, logon.token, self.cfg.default_account_level)
            log.info("%s auto-registered account %r", self.peer, logon.account)
        if account is None or not (self.cfg.accept_any_token or account["token"] == logon.token):
            log.info("%s Logon rejected for %r", self.peer, logon.account)
            self.send(0x0005, msg.build_login_resp(msg.GERR_TOKEN_EXPIRED))
            return
        self.account = account
        self.db.touch_login(account["id"])
        self.send(0x0005, msg.build_login_resp(msg.GERR_OK, account["level"]))

    def _rows_to_characters(self):
        from .protocol import item as it
        return [character.Character(guid=r["guid"], name=r["name"], race=r["race"],
                                    klass=r["class"], gender=r["gender"], level=r["level"],
                                    map_id=r["map_id"], appearance=bytes(r["appearance"] or b""),
                                    display=dict(zip(it.EQUIP_BLOCK_OFFSETS, self._equip_block(r["guid"]))))
                for r in self.db.list_characters(self.account["id"])]

    def _send_character_list(self):
        self.send(0x004C, character.build_character_list(self._rows_to_characters()))

    def on_req_list_character(self, payload: bytes):
        if self.account is None:
            log.warning("%s ReqListCharacter before Logon", self.peer)
            return
        # Record shape is reversed (character.py); numeric field *meanings* are unverified [U].
        self._send_character_list()

    def on_create_character(self, payload: bytes):
        if self.account is None:
            log.warning("%s CreateCharacter before Logon", self.peer)
            return
        req = character.parse_create_request(payload)
        appearance = bytes(req["appearance"])
        try:
            row = self.db.create_character(self.account["id"], req["name"], req["race"],
                                           req["klass"], gender=req["gender"], appearance=appearance)
            log.info("%s created character %r (guid=%d race=%d class=%d gender=%d)", self.peer,
                     req["name"], row["guid"], req["race"], req["klass"], req["gender"])
            self._apply_start_kit(row)
            self.send(0x0048, msg.PacketWriter().u32(msg.GERR_OK).bytes())  # [U] create-ok code
        except Exception as exc:  # e.g. UNIQUE name collision
            log.info("%s create failed for %r: %s", self.peer, req["name"], exc)
            self.send(0x0048, msg.PacketWriter().u32(msg.GERR_TOKEN_EXPIRED).bytes())  # [U] placeholder error
        self._send_character_list()

    def _apply_start_kit(self, row):
        """New characters only: playercreateinfo's start map and position, starting gear (worn
        where the client's own slot rule puts it, the rest in the bag), spells and action bars
        (server_tables.py). Existing characters keep what they have. Without a row for the
        race/class the configured start point applies on first entry, as before."""
        kit = server_tables.player_create(server_tables.load_server_tables(self.server),
                                          row["race"], row["class"]) if self.cfg.gameplay_enabled else None
        if kit is None:
            return
        from .protocol import item as it
        guid = row["guid"]
        if kit["map"] in world.MAP_IDS and all(math.isfinite(v) for v in kit["pos"]):
            self.db.save_character_position(guid, kit["map"], *kit["pos"])
        catalog = getattr(self.server, "item_catalog", {}) or {}
        occupied = set()
        for entry, count in kit["items"]:
            if catalog and entry not in catalog:
                continue
            raw = (catalog.get(entry) or {}).get("raw") or {}
            try:
                item = self.db.add_item(guid, entry, count)
            except (OverflowError, ValueError) as exc:
                log.info("%s start item %d skipped: %s", self.peer, entry, exc)
                continue
            slot = it.equip_slot_for(raw, occupied) if count == 1 and it.can_equip(raw) else None
            if slot is not None and slot not in occupied:   # [I] a second same-slot item stays in the bag
                self.db.move_item(guid, item["guid"], slot)
                occupied.add(slot)
        for spell_id in kit["spells"]:
            self.db.learn_spell(guid, spell_id, row["class"])
        for slot, spell_id in kit["bars"]:
            self.db.set_character_action(guid, slot, spell_id, 0, 0)
        log.info("%s start kit for %r: map %d at %s, %d items, %d spells", self.peer, row["name"],
                 kit["map"], kit["pos"], len(kit["items"]), len(kit["spells"]))

    def on_delete_character(self, payload: bytes):
        if self.account is None:
            return
        # 0x49 request layout [U]: assume u64 guid (+ name). Parse guid defensively.
        try:
            guid = character.db_guid(msg.PacketReader(payload).u64())
        except EOFError:
            return
        self.db.delete_character(guid, self.account["id"])
        log.info("%s deleted character guid=%d", self.peer, guid)
        self._send_character_list()

    def on_select_character(self, payload: bytes):
        if self.account is None:
            return
        guid = character.parse_select_request(payload)
        row = self.db.get_character(guid)
        if row is None or row["account_id"] != self.account["id"]:
            log.info("%s select of unknown guid=%d", self.peer, guid)
            return
        self.leave_world()       # a select while in the world saves the previous hero first
        self.selected_guid = guid
        self.selected_row = row
        # New characters are stored with map_id 0, which is not a map_info.tbl row; use the
        # configured spawn (a graveyard point read from tables/map_graveyard.tbl).
        saved = (row["x"], row["y"], row["z"])
        if row["map_id"] in world.MAP_IDS and all(math.isfinite(v) for v in saved):
            self.map_id, pos = row["map_id"], saved
        else:
            self.map_id = self.cfg.spawn_map_id
            pos = (self.cfg.spawn_x, self.cfg.spawn_y, self.cfg.spawn_z)
        self.spawn_pos = self.hero_pos = pos
        self.send(0x0044, character.build_character_login_resp(
            msg.GERR_OK, guid, self.map_id, *pos, name=row["name"]))
        # Tell the client which map to load + where to spawn (0x4D). [U] sequence.
        self.send(0x004D, world.build_load_map(character.wire_guid(guid), self.map_id, *pos))
        log.info("%s selected guid=%d -> CharacterLoginResp + LoadMap map=%d pos=%s",
                 self.peer, guid, self.map_id, pos)

    def on_logout_character(self, payload: bytes):
        # 0x45 back to character select; the client then asks for the list again (0x4B).
        try:
            guid = character.parse_logout_request(payload)
        except EOFError:
            guid = None
        if guid != self.selected_guid:
            log.info("%s LogoutCharacter guid=%d, selected=%s", self.peer, guid, self.selected_guid)
        self.leave_world()
        self.send(0x0046, character.build_character_logout_resp())

    def on_logout(self, payload: bytes):
        # 0x06 full logout; the client drops the session itself (Game::SetLogout).
        self.leave_world()
        self.send(0x0007, character.build_logout_resp())

    def on_load_map_finish(self, payload: bytes):
        # 0x4E: client finished loading the map -> enter it, create the hero, hand over control.
        if self.selected_guid is None:
            return
        g = character.wire_guid(self.selected_guid)
        pos = self.spawn_pos
        self.send(0x004F, world.build_enter_map_resp(g, self.map_id, *pos))
        if self.cfg.send_hero_object:
            # Without this the client has a map but ObjectMgr::GetHero() stays null and it
            # drops the session ~12s later (device, 2026-10-17 17:55).
            r = self.selected_row
            # [I] class/level/gear formulas (hero_stats.py); a hero enters with full HP/resource.
            stats = self._hero_stats(r["level"])
            fields = {character.F_LEVEL: r["level"], character.F_GENDER: r["gender"],
                      character.F_RACE: r["race"], character.F_CLASS: r["class"],
                      character.F_DISPLAY_ID: character.player_display_id(r["race"], r["gender"]),
                      character.F_MONEY: r["money"],
                      # [C] XP bar pair (ChrBasePage::UpdateProperty @0x10019f268); curve [I].
                      character.F_XP: progression.clamp_xp(r["level"], r["xp"], self.level_cap),
                      character.F_REQUIRED_XP: progression.required_xp(r["level"], self.level_cap),
                      character.F_HP: stats["max_hp"], character.F_MAX_HP: stats["max_hp"],
                      character.F_RESOURCE: stats["max_resource"],
                      character.F_MAX_RESOURCE: stats["max_resource"],
                      # [I] typical walk/run speeds; 0 means the hero cannot move.
                      character.F_WALK_SPEED: character.f32_bits(self.cfg.walk_speed),
                      character.F_RUN_SPEED: character.f32_bits(self.cfg.run_speed)}
            for idx, v in zip(character.F_APPEARANCE, bytes(r["appearance"] or b"")):
                fields[idx] = v
            fields.update(dungeon_mode.exhaustion_fields(self))     # legend runs left today
            guild_id, guild_name = guilds.tag(self)
            fields[guilds.F_GUILD] = guild_id
            self.hero_fields = dict(fields)
            self.hero_pos = pos
            self.send(0x0094, world.build_hero_object_create(
                g, self.map_id, *pos, name=r["name"], fields=fields,
                equip=self._equip_block(), attributes=hero_stats.pack_attributes(stats["attributes"]),
                quests=self.gameplay.quests.log_records() if self.gameplay else (),
                instance=self.instance.id if self.instance is not None else 0,
                facing=self.travel.take_arrival_facing(), guild_name=guild_name,
                title=titles.current(self.db, self.selected_guid)))
            # Spell book + tutorials-complete + skill bar; without it the HUD stays hidden.
            self.send(0x0246, self.gameplay.prepare() if self.gameplay else spell.build_spell_init())
        if self.cfg.send_hero_object:
            from .protocol.item import build_item_object_create, build_inventory_init
            from . import gems
            inventory = self.db.list_items(self.selected_guid)
            if inventory:
                self.send(0x0ac8, self.inventory_header())
                self.inventory_initialized = True
            for item in inventory:
                self.send(0x0094, build_item_object_create(
                    item["guid"], item["entry_id"], item["count"], item["slot"],
                    raw=getattr(self.server, 'item_catalog', {}).get(item["entry_id"], {}).get('raw'),
                    prefix=self.item_prefix(item), sockets=gems.sockets_for(self, item)))
            self.world_ready = True
        if self.world_ready:
            self.travel.arrived()   # standing in a trigger on arrival does not fire it
            self.social.enter()     # 0x0522 friends list after the hero exists (needs Hero)
            groups.Groups.of(self.server).entered(self)     # party frames (0x0410)
            if getattr(self.server, "bots", None) is not None or getattr(self, "instance", None) is not None:
                from .bots import Bots
                Bots.of(self.server).entered(self)          # party bots; dungeons fill the group
            guilds.of(self).entered()                       # the bots' guild name tags
            services.entered(self)                          # daily login bonus (0x0A01)
            dungeon_mode.entered(self)                      # dungeon mode, finder state
            from . import hero_buffs
            hero_buffs.entered(self)                        # saved buffs, their icons again
        self.send(0x0056, world.build_first_push_to_world(1))
        if self.gameplay:
            self.server.loop.call_soon(self.gameplay.enter)
        log.info("%s LoadMapFinish -> EnterMapResp + %sFirstPushToWorld", self.peer,
                 "hero ObjectCreate + " if self.cfg.send_hero_object else "")

    def on_chat(self, payload: bytes):
        # 0x0420 SendChatMessage. Lines starting with "." are GM commands (gm.py).
        m = chat.parse_chat(payload)
        if self.cfg.gm_enabled and self.gm.handle(m):
            return
        log.info("%s chat type=%d %r", self.peer, m.type, m.text)
        if self.world_ready and self.selected_guid is not None:
            self.social.chat(m)

    def on_spell_cast(self, payload):
        # [C] SendSpellCast @0x100068dcc (0x247): u32 spell, u64 target.
        if self.gameplay and self.world_ready:
            reader = msg.PacketReader(payload)
            self.gameplay.cast(reader.u32(), reader.u64())

    def on_set_action(self, payload):
        # [C] SendSetActionBar @0x100069028: four u32 values.
        if self.gameplay and self.world_ready:
            reader = msg.PacketReader(payload)
            self.gameplay.set_action(reader.u32(), reader.u32(), reader.u32(), reader.u32())

    def on_change_target(self, payload):
        # [C] SendChangeTarget @0x1000376f8: u64 target.
        if self.gameplay and self.world_ready:
            target = msg.PacketReader(payload).u64()
            self.gameplay.target = target if target in self.gameplay.creatures else 0

    def on_start_attack(self, payload):
        # [C] SendStartAttack @0x10003760c on the saved SendChangeTarget target: the swing loop
        # (autoattack.py; 0x013B start, 0x013E per swing, 0x013D stop).
        if self.gameplay and self.world_ready:
            from . import autoattack
            autoattack.of(self.gameplay).start()

    def on_release_soul(self, payload):
        # [C] SendReleaseSoul @0x1000623a4 (0x501, empty) from DlgRevival -> 0x502 revive.
        if self.gameplay and self.world_ready:
            self.gameplay.combat.release_soul()

    REVIVE_HERE = 2   # [C] RuneStoneConsumptionType sent by DlgRevival's "revive here"

    def on_rune_consumption(self, payload):
        # [C] SendRuneConsumptionRequest @0x10003f3c0: u32 RuneStoneConsumptionType (< 15).
        kind = msg.PacketReader(payload).u32() if len(payload) >= 4 else -1
        if kind == self.REVIVE_HERE and self.gameplay and self.world_ready:
            self.gameplay.combat.revive_here()
        else:
            log.info("%s rune consumption type %s ignored (only revive-here is handled)", self.peer, kind)

    def on_player_state(self, payload: bytes):
        # [C] Shared MoveInfo prefix: guid, position xyz (write @0x1003d96d4).
        r = msg.PacketReader(payload)
        guid = r.u64()
        pos = (r.f32(), r.f32(), r.f32())
        if self.selected_guid is not None and guid == character.wire_guid(self.selected_guid) and all(math.isfinite(v) for v in pos):
            self.hero_pos = pos
            # MoveInfo after the position [C data, captures]: f32 facing, u32 0, u8 moving, then
            # (moving) f32 speed, f32 x3 direction: the way the hero runs is "forward" for the
            # bots' formation (bots.py).
            if len(payload) >= 24:
                self.hero_orientation = struct.unpack_from('<f', payload, 20)[0]
            if len(payload) >= 45 and payload[28]:
                dx, _dy, dz = struct.unpack_from('<3f', payload, 33)
                norm = math.hypot(dx, dz)
                if norm > 0.1 and math.isfinite(norm):
                    self.hero_facing = (dx / norm, dz / norm)
            self.travel.moved()

    # -- hero stats ---------------------------------------------------------
    STATS_CACHE_SECONDS = 1.0       # [I] combat reads the hero's stats every swing and cast

    def _hero_stats(self, level: int | None = None) -> dict:
        """The hero's stats (gear, prefixes, sets, buffs, talents). Kept for STATS_CACHE_SECONDS;
        refresh_hero_stats (every gear, level, buff and talent change) recomputes at once."""
        if level is None:
            level = self.hero_fields.get(character.F_LEVEL, self.selected_row["level"])
        cached = getattr(self, '_stats_cache', None)
        now = time.monotonic()
        if cached is not None and cached[0] == (self.selected_guid, level) and now - cached[1] < self.STATS_CACHE_SECONDS:
            stats = cached[2]
            return dict(stats, attributes=list(stats['attributes']))
        stats = self._compute_hero_stats(level)
        self._stats_cache = ((self.selected_guid, level), now, stats)
        return dict(stats, attributes=list(stats['attributes']))

    def _compute_hero_stats(self, level: int) -> dict:
        from .protocol import item as it
        worn = [r for r in self.db.list_items(self.selected_guid) if it.EQUIP_START <= r["slot"] < it.EQUIP_END]
        equipped = {r["slot"]: self._raw(r["entry_id"]) for r in worn}
        extra = [pair for r in worn for pair in (self.item_prefix(r) or (0, ()))[1]]
        from . import gems
        extra += [pair for r in worn for pair in gems.gem_stats(self, r)]       # embedded gems
        # [I] timed buffs (scrolls, food, buff spells) and passive talents: hero_buffs.py
        from . import hero_buffs
        book = getattr(self.gameplay, 'book', None) if self.gameplay else None
        self.set_spells = hero_buffs.set_bonus_spells(book, equipped.values())    # item set bonuses
        self.gem_spells = gems.proc_spells(self, worn, book)                     # Legendary gem procs
        effects = hero_buffs.active(self) + [e for s in self.set_spells for e in hero_buffs.stat_effects(s.effects)]
        stats, self.hero_extras = hero_buffs.compute(
            self.selected_row["class"], level, equipped, server_tables.start_stats(
                self.server, self.selected_row["race"], self.selected_row["class"]), extra, effects)
        return stats

    def item_prefix(self, row):
        """(name id, stat pairs) of a db item row's random prefix, or None."""
        prefix = row["prefix"] if "prefix" in row.keys() else 0
        if not prefix:
            return None
        return server_tables.prefix_stats(server_tables.load_server_tables(self.server), prefix,
                                          self._raw(row["entry_id"]))

    def refresh_hero_stats(self, refill: bool = False, send_attributes: bool = True) -> dict:
        """Recompute after a level or gear change: 0x9E for changed HP/resource fields, then
        (unless the caller sends the block itself in 0x315/0x31A) 0x0099 with the attributes.
        [I] current HP/resource stay put, clamped to the new maximum; full stays full, and
        refill (level-up) fills both."""
        self._stats_cache = None
        stats = self._hero_stats()
        values = {}
        for cur_f, max_f, new_max in ((character.F_HP, character.F_MAX_HP, stats["max_hp"]),
                                      (character.F_RESOURCE, character.F_MAX_RESOURCE, stats["max_resource"])):
            old_max = self.hero_fields.get(max_f, 0)
            cur = self.hero_fields.get(cur_f, 0)
            new_cur = new_max if refill or cur >= old_max else min(cur, new_max)
            if old_max != new_max:
                values[max_f] = new_max
            if cur != new_cur:
                values[cur_f] = new_cur
        if values and self.world_ready:
            self.gm.set_fields(values)
        if send_attributes and self.world_ready:
            self.send(0x0099, hero_stats.build_player_attribute_respon(stats["attributes"]))
        return stats

    def on_request_player_attribute(self, payload: bytes):
        # [C] SendRequestPlayerAttribute @0x10001d330: u64 guid. The 0x0099 reply always loads
        # into the hero (HandlePlayerAttributeRespon @0x100020814), so only the hero is answered.
        guid = msg.PacketReader(payload).u64()
        if self.world_ready and guid == character.wire_guid(self.selected_guid):
            self.send(0x0099, hero_stats.build_player_attribute_respon(self._hero_stats()["attributes"]))
        else:
            log.info("%s attribute request for %#x not answered (not the hero)", self.peer, guid)

    # -- equipment ----------------------------------------------------------
    def _raw(self, entry_id: int) -> dict:
        return getattr(self.server, "item_catalog", {}).get(entry_id, {}).get("raw") or {}

    def _equip_block(self, char_guid: int | None = None) -> list[int]:
        from .protocol import item as it
        equipped = {r["slot"]: (r["entry_id"], self._raw(r["entry_id"]))
                    for r in self.db.list_items(self.selected_guid if char_guid is None else char_guid)
                    if it.EQUIP_START <= r["slot"] < it.EQUIP_END}
        return it.equip_block(equipped)

    def _move(self, item_row, dst: int):
        """Persist + tell the client: 0x0314 swap, 0x0315 appearance, 0x031A OK."""
        from .protocol import item as it
        g = character.wire_guid(self.selected_guid)
        src = item_row["slot"]
        other = self.db.move_item(self.selected_guid, item_row["guid"], dst)
        self.send(0x0314, it.build_item_swap_slot(item_row["guid"], src, other or 0, dst))
        stats = self.refresh_hero_stats(send_attributes=False)
        attributes = hero_stats.pack_attributes(stats["attributes"])
        self.send(0x0315, it.build_equip_appearance(g, self._equip_block(), attributes))
        self.send(0x031A, it.build_equip_respon(0x6000, attributes))
        log.info("%s moved item %#x (entry %d) slot %d -> %d%s", self.peer, item_row["guid"],
                 item_row["entry_id"], src, dst, f" (swapped {other:#x})" if other else "")

    def on_equip_item(self, payload: bytes):
        from .protocol import item as it
        if self.selected_guid is None:
            return
        src, guid, flag, dst = it.parse_equip_item(payload)
        rows = {r["guid"]: r for r in self.db.list_items(self.selected_guid)}
        row = rows.get(guid)
        if row is None:
            log.info("%s equip of unknown item %#x", self.peer, guid)
            self.send(0x031A, it.build_equip_respon(0x6001))   # [U] generic failure code
            return
        raw = self._raw(row["entry_id"])
        if dst < 0:
            if it.EQUIP_START <= row["slot"] < it.EQUIP_END:     # already worn -> unequip
                dst = self.db.next_free_slot(self.selected_guid)
            else:
                occupied = {r["slot"] for r in rows.values()}
                dst = it.equip_slot_for(raw, occupied)
        if dst is None or (dst < it.EQUIP_END and not it.can_equip(raw)):
            log.info("%s cannot equip entry %d (raw col1=%s col11=%s)", self.peer,
                     row["entry_id"], raw.get("1"), raw.get("11"))
            self.send(0x031A, it.build_equip_respon(0x6001))
            return
        if not self._hands_free(raw, dst, row):
            return
        self._move(row, dst)

    def _hands_free(self, raw, dst, row):
        """Before an item goes to equipment slot `dst`: it must fit that slot, and a two-hander
        and an off-hand item never share the hands (the other one goes back to the bag; refused
        when the bag is full). True when the move may go ahead."""
        from .protocol import item as it
        if not (it.EQUIP_START <= dst < it.EQUIP_END):
            return True
        if dst not in it.valid_slots(raw):
            log.info("%s entry %d does not fit slot %d", self.peer, row["entry_id"], dst)
            self.send(0x031A, it.build_equip_respon(0x6001))
            return False
        worn = {r["slot"]: r for r in self.db.list_items(self.selected_guid)
                if it.EQUIP_START <= r["slot"] < it.EQUIP_END and r["guid"] != row["guid"]}
        clash = None
        if dst == it.MAIN_HAND_SLOT and it.is_two_handed(raw):
            clash = worn.get(it.OFF_HAND_SLOT)
        elif dst == it.OFF_HAND_SLOT:
            main = worn.get(it.MAIN_HAND_SLOT)
            if main is not None and it.is_two_handed(self._raw(main["entry_id"])):
                clash = main
        if clash is None:
            return True
        free = self.db.next_free_slot(self.selected_guid)
        if free is None:
            self.party.system("Your bag is full.")
            self.send(0x031A, it.build_equip_respon(0x6001))
            return False
        self._move(clash, free)                     # off the other hand first
        return True

    def on_destroy_item(self, payload):
        from .protocol.item import parse_destroy_item
        from .item_service import delete_bag_item
        if not self.world_ready:
            return
        guid, slot, count = parse_destroy_item(payload)
        status, result = delete_bag_item(self.server, self.db, self.selected_guid, guid, slot, count)
        if status != 200:
            log.info('%s bag delete rejected: %s', self.peer, result['error'])

    def on_use_item(self, payload):
        # [C] SendUseItem @0x10004b568 (0x31B): handbooks (crafting.py), potions/food/scrolls (consumables.py).
        from .crafting import parse_use_item
        if self.gameplay and self.world_ready:
            slot, guid, _mask, target, _pos = parse_use_item(payload)
            row = next((r for r in self.db.list_items(self.selected_guid)
                        if r["slot"] == slot and r["guid"] == guid), None)
            if row is not None and self.gameplay.quests.objects.use_item(row, target):
                return                                  # quest items (quest_objects.py)
            self.gameplay.crafting.use_item(slot, guid)

    def inventory_header(self):
        """0x0AC8 body with this hero's bag/bank sizes (storage.py)."""
        from .protocol.item import build_inventory_init
        return build_inventory_init(character.wire_guid(self.selected_guid), self.storage.sizes())

    @property
    def dungeon_queue(self):
        from .dungeon_queue import DungeonQueue
        if getattr(self, '_dungeon_queue', None) is None:
            self._dungeon_queue = DungeonQueue(self)
        return self._dungeon_queue

    @property
    def storage(self):
        from .storage import Storage
        if getattr(self, '_storage', None) is None or self._storage.s is not self:
            self._storage = Storage(self)
        return self._storage

    def on_swap_item(self, payload: bytes):
        # 0x0313 drag between slots (bag <-> bag, bag <-> equipment).
        from .protocol import item as it
        if self.selected_guid is None:
            return
        src, dst = it.parse_swap_item(payload)
        row = next((r for r in self.db.list_items(self.selected_guid) if r["slot"] == src), None)
        if row is None or not (0 <= dst < it.BAG_END):
            return
        if dst < it.EQUIP_END and not it.can_equip(self._raw(row["entry_id"])):
            self.send(0x031A, it.build_equip_respon(0x6001))
            return
        if not self._hands_free(self._raw(row["entry_id"]), dst, row):
            return
        self._move(row, dst)
