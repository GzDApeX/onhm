#!/bin/sh
# Start the local world server (TCP 7011) and the HTTP auth endpoint (POST /auth/login +
# GET ?action=getserverinfo policy, default 127.0.0.1:8080). Extra args pass through, e.g.
# --host 0.0.0.0 for LAN testing, --auth-port 8443, or --no-auth to skip the HTTP endpoint.
#
# The auth server signs the startup policy with server/local_keys/policy_ec_private.pem. Generate it
# (and the matching patch spec) first if missing:
#   python3 -I ../re/tools/make_local_keys.py --auth-url http://127.0.0.1:8080
cd "$(dirname "$0")/../server" || exit 1
[ -f config.json ] || cp config.example.json config.json
[ -f data/ocserver.sqlite3 ] || cp data/ocserver.seed.sqlite3 data/ocserver.sqlite3
exec python3 -m ocserver --config config.json "$@"
