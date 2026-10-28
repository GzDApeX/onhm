#!/bin/sh
# Throwaway local world server for headless checks with scripts/play.py: 127.0.0.1:7111, a fresh
# temp DB, no auth/admin HTTP, gameplay on. Runs in the foreground (Ctrl-C stops it).
#   sh scripts/local_server.sh &; sleep 5        # loading the game data takes a few seconds
#   python3 scripts/play.py --host 127.0.0.1 --port 7111 --create 1 Crafter 'say:.profskill 300'
DIR=${TMPDIR:-/tmp}/onhm_local
rm -rf "$DIR" && mkdir -p "$DIR"
cat > "$DIR/config.json" <<JSON
{"bind_host": "127.0.0.1", "game_port": 7111, "db_path": "$DIR/db.sqlite3",
 "capture_dir": "$DIR/captures", "auto_register": true, "accept_any_token": true,
 "auth_enabled": false, "admin_enabled": false, "gameplay_enabled": true,
 "world_bots_enabled": true}
JSON
cd "$(dirname "$0")/../server" && exec python3 -m ocserver --config "$DIR/config.json"
