import json
from dataclasses import dataclass, field, fields
from pathlib import Path


@dataclass
class Config:
    # Localhost by default. Set to "0.0.0.0" (or a LAN IP) only to test from an iOS device.
    bind_host: str = "127.0.0.1"
    # Port the client uses for the world server in every whitelisted endpoint (0x1b63).
    game_port: int = 7011
    db_path: str = "data/ocserver.sqlite3"
    capture_dir: str = "logs/captures"
    # Restart handover (ocserver/handover.py): windows/oac.ps1 creates this file to make the
    # running server free its ports for the new process while players stay connected.
    handover_file: str = "logs/handover.request"
    log_level: str = "INFO"
    # Local single-player convenience: create the account on first Logon and
    # accept any token. Never enable on a network you do not control.
    auto_register: bool = True
    accept_any_token: bool = True
    default_account_level: int = 0

    # --- HTTP auth endpoint (onhm_ios_auth /auth/login + getserverinfo policy) ---
    # Reversed in PROTOCOL.md §3 / FINDINGS §3.8. The re-keyed client points its auth base URL here.
    auth_enabled: bool = True
    auth_port: int = 8080                    # must match the port baked into the re-keyed auth URL
    auth_bind_host: str = ""                 # "" → reuse bind_host
    # Local convenience: accept any username/password (single-player). Set False to require a match
    # against an account row's stored password-less token flow (not implemented; test accounts only).
    auth_accept_any_login: bool = True
    token_ttl_seconds: int = 86400
    # Host the device actually connects to for the world/lobby server. Returned in the
    # XPlayerLib online-handshake legs (getlobbyinfo.domain etc.). "" → reuse bind_host,
    # which is wrong for a real device, so set this to the Mac's LAN IP (e.g. 192.168.0.215).
    advertise_host: str = ""
    # Game group id the client sends on every web-API call (?ggi=51141). [C] 0x100c9... template.
    ggi: str = "51141"
    # Startup policy (signed by local_keys/policy_ec_private.pem from make_local_keys.py).
    policy_private_key: str = "local_keys/policy_ec_private.pem"
    policy_environment: str = "local"        # [C] embedded template value @ 0x100c91c1f
    policy_schema: str = "1"
    policy_min_version_code: str = "200202"
    policy_latest_version_code: str = "200202"
    policy_security_epoch: str = "1"
    # The client caps the policy validity window at 900s and ties it to the device clock, so this
    # must stay <= 900 and the server (Mac) clock must match the phone's clock within ~a minute.
    policy_window_seconds: int = 300

    # Experimental local combat policy; enabled explicitly in config.json.
    gameplay_enabled: bool = False
    gameplay_data_path: str = "data/catalog/gameplay.json"
    gameplay_spawn_radius: float = 120.0
    gameplay_max_creatures: int = 12
    # [I policy] NPCs (npcs.py) have their own limit so towns do not use up the wildlife slots;
    # up to 122 NPC spawns lie within 120 units of one another (Bellshoal-size towns).
    gameplay_max_npcs: int = 64
    bots_auto_fill: bool = True         # bots.py: dungeons fill a short group with party bots
    # world_bots.py: roaming bots in every open-world zone (`.worldbots on|off|count N` at runtime);
    # they only think near a hero, so the cost grows with the heroes online, not the population.
    # Off by default (tests count packets); config.windows.json and local_server.sh turn it on.
    world_bots_enabled: bool = False
    world_bots_per_zone: int = 4         # at least this many per zone
    world_bots_density: float = 0.12     # bots per hunting spot (starter spots count 3x)
    # [I policy] Vendor stock. No shipped table links a vendor to a sell program, so the
    # stock is local configuration: {"<creature entry>": [program id, ...]} (one tab each,
    # programs from creature_machant_sell_program). Unlisted vendors open with an empty list.
    gameplay_vendor_programs: dict = field(default_factory=dict)
    # [I policy] Festival ids (tables/festival: 1 Winter Solstice, 2 Anniversary, 509 Halloween, ...)
    # whose creatures spawn. creature_proto col 64 names a creature's festival (176 templates,
    # 1587 spawn rows: snowmen, event bosses, merchants); empty = no event is running.
    active_festivals: list = field(default_factory=list)
    # Hostile creatures aggro, chase, swing at the hero and leash home (combat.py, [I] policy).
    creature_ai_enabled: bool = True

    admin_enabled: bool = True
    admin_bind_host: str = "127.0.0.1"
    admin_port: int = 8080
    admin_catalog_dir: str = "data/catalog"

    # --- world entry (reversed in PROTOCOL.md §4; sequence/fields are unverified [U]) ---
    # Must be a row id of tables/map_info.tbl (ids 1..36, 100; 0 is NOT valid). Default: map 1
    # "High Forest" (world/land1.wld) at its map_graveyard.tbl point id 2 (flag 1). [C] values
    # from the client's tables; [U] whether this is the intended starting spot for every race.
    spawn_map_id: int = 1
    spawn_x: float = -298.7
    spawn_y: float = 8.0
    spawn_z: float = 24.2
    # Hero ObjectCreate (0x94), reversed from the client's create-packet reader chain
    # (protocol/world.py). Required: without it the client drops the session after map load.
    send_hero_object: bool = True
    # Base movement speeds (update fields 19/21, f32). [I] values; tune in config.json.
    # The touch joystick moves in the 0x20 ("walk") state, which uses field 19, so this is
    # the speed you actually play at (2.5 felt very slow on device, 2026-10-17 18:18).
    walk_speed: float = 7.0
    # ".command" GM lines typed in chat (gm.py). Local single-player: every account may use them.
    gm_enabled: bool = True
    run_speed: float = 7.0
    extra: dict = field(default_factory=dict)

    @classmethod
    def load(cls, path: str | None) -> "Config":
        if not path:
            return cls()
        data = json.loads(Path(path).read_text())
        known = {f.name for f in fields(cls)}
        unknown = {k: v for k, v in data.items() if k not in known}
        cfg = cls(**{k: v for k, v in data.items() if k in known})
        cfg.extra.update(unknown)
        return cfg
