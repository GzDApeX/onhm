#!/bin/sh
# Build a re-keyed ONHMClient.app for LOCAL play, from an extracted copy.
# Never touches the original .ipa. Output is UNSIGNED; you sign it yourself (see docs/PATCHING.md).
#
# Usage:
#   scripts/build_patched_app.sh <path-to-extracted-Payload-dir> [world_host]
# Example:
#   unzip -q -o ~/Downloads/ONHM-2.2.2-production-Full.ipa -d build/ipa
#   scripts/build_patched_app.sh build/ipa/Payload 127.0.0.1
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
PAYLOAD="${1:?usage: build_patched_app.sh <Payload dir> [world_host] [auth_url] [api_url]}"
HOST="${2:-127.0.0.1}"
AUTH_URL="${3:-http://127.0.0.1:8080}"
API_URL="${4:-http://127.0.0.1:8080/ope/iphone_subscription_player.php}"
BIN="$PAYLOAD/ONHMClient.app/ONHMClient"
[ -f "$BIN" ] || { echo "no ONHMClient at $BIN"; exit 1; }

KEYS="$ROOT/server/local_keys"
python3 -I "$ROOT/re/tools/make_local_keys.py" --world-host "$HOST" \
    --auth-url "$AUTH_URL" --api-url "$API_URL" --out-dir "$KEYS"
python3 -I "$ROOT/re/tools/patch_client.py" "$BIN" "$KEYS/patch_spec.json" "$BIN.patched"
mv "$BIN.patched" "$BIN"
chmod +x "$BIN"
echo
echo "Re-keyed $BIN (world host $HOST, auth $AUTH_URL, local policy key)."
echo "Next: code-sign the .app and package/install it yourself (docs/PATCHING.md)."
echo "The private policy key is at $KEYS/policy_ec_private.pem (used by the local auth server)."
