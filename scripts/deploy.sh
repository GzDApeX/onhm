#!/bin/sh
# Push to GitHub and have the Windows PC update now instead of on its next one-minute check.
# The PC's updater (C:\OAC_SERVER\deploy\oac.ps1, "OAC Server AutoUpdate" task) tests the new
# code in a staging checkout, then restarts the server; a failing commit is skipped.
#   scripts/deploy.sh            push + update the PC + show its status
#   scripts/deploy.sh --logs     same, then follow the PC's server log (Ctrl-C to stop)
# The PC is the ssh host alias "onhm-pc" (~/.ssh/config); override with ONHM_PC=user@host.
set -e
PC=${ONHM_PC:-onhm-pc}
OAC='powershell -NoProfile -ExecutionPolicy Bypass -File C:\OAC_SERVER\deploy\oac.ps1'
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

ssh -n "$PC" "$OAC update; $OAC status"

[ "$1" = "--logs" ] && exec ssh -t "$PC" 'Get-Content -Wait -Tail 40 C:\OAC_SERVER\repo\windows\logs_server.out'
exit 0
