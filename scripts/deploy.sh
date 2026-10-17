#!/bin/sh
# Push to GitHub and have the Windows PC update now instead of on its next one-minute check.
# The PC's updater (windows/oac.ps1, installed as C:\OAC_SERVER\deploy\oac.ps1 and run by the
# "OAC Server AutoUpdate" task) tests the new code in a staging checkout, then restarts the
# server; a failing commit is skipped.
#   scripts/deploy.sh            push + update the PC + show its status
#   scripts/deploy.sh --logs     same, then follow the PC's server log (Ctrl-C to stop)
# The PC is the ssh host alias "onhm-pc" (~/.ssh/config); override with ONHM_PC=user@host.
set -e
PC=${ONHM_PC:-onhm-pc}
OAC='powershell -NoProfile -ExecutionPolicy Bypass -File C:\OAC_SERVER\deploy\oac.ps1'
cd "$(dirname "$0")/.."

if [ -n "$(git status --porcelain)" ]; then
  echo "Uncommitted changes - commit them first (the PC only gets what's pushed):"
  git status --short
  exit 1
fi
git push --quiet
echo "pushed $(git log -1 --oneline)"

# windows/oac.ps1 is the updater's source of truth: install it on the PC when it changed,
# but only if it parses, so a broken edit can't take the auto-updater down.
scp -q windows/oac.ps1 "$PC:C:/OAC_SERVER/deploy/oac.ps1.new"
ssh -n "$PC" '$d="C:\OAC_SERVER\deploy"; $t=$null; $e=$null
[void][System.Management.Automation.Language.Parser]::ParseFile("$d\oac.ps1.new",[ref]$t,[ref]$e)
if ($e.Count) { "oac.ps1 NOT installed: $($e.Count) parse errors"; Remove-Item "$d\oac.ps1.new"; exit 1 }
if ((Get-FileHash "$d\oac.ps1.new").Hash -eq (Get-FileHash "$d\oac.ps1").Hash) { Remove-Item "$d\oac.ps1.new" }
else { Copy-Item "$d\oac.ps1" "$d\oac.ps1.bak" -Force; Move-Item "$d\oac.ps1.new" "$d\oac.ps1" -Force; "installed new oac.ps1" }'

ssh -n "$PC" "$OAC update; $OAC status"

[ "$1" = "--logs" ] && exec ssh -t "$PC" 'Get-Content -Wait -Tail 40 C:\OAC_SERVER\repo\windows\logs_server.out'
exit 0
