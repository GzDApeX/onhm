#!/bin/sh
# Push the current branch to GitHub, then update + restart the server on the Windows PC.
#   scripts/deploy.sh            push, pull on the PC, restart, check the ports answer
#   scripts/deploy.sh --logs     same, then follow the PC's server log (Ctrl-C to stop)
# The PC is the ssh host alias "onhm-pc" (see ~/.ssh/config); override with ONHM_PC=user@host.
# ONHM_PC_DIR is the clone's path relative to the PC user's home (default: onhm).
set -e
PC=${ONHM_PC:-onhm-pc}
PC_DIR=${ONHM_PC_DIR:-onhm}
PC_IP=${ONHM_PC_IP:-192.168.0.26}
cd "$(dirname "$0")/.."

# /usr/bin/git refuses to run until the Xcode license is accepted; fall back to the CLT git.
GIT=git
git --version >/dev/null 2>&1 || GIT=/Library/Developer/CommandLineTools/usr/bin/git

if [ -n "$($GIT status --porcelain)" ]; then
  echo "Uncommitted changes - commit them first (the PC only gets what's pushed):"
  $GIT status --short
  exit 1
fi
$GIT push --quiet
echo "pushed $($GIT log -1 --oneline)"

ssh "$PC" "cd /d %USERPROFILE%\\$PC_DIR && windows\\deploy_remote.bat"

sleep 3
for port in 7011 8080; do
  nc -z -G 3 "$PC_IP" "$port" 2>/dev/null && echo "port $port up" || echo "port $port NOT answering yet"
done

[ "$1" = "--logs" ] && exec ssh -t "$PC" "powershell -NoProfile -Command Get-Content -Wait -Tail 40 \$env:USERPROFILE\\$PC_DIR\\windows\\logs_server.out"
exit 0
