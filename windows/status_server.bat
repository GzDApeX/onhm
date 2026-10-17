@echo off
rem Shows whether the server is running, the deployed commit, and the last updater log lines.
powershell -NoProfile -ExecutionPolicy Bypass -File C:\OAC_SERVER\deploy\oac.ps1 status
powershell -NoProfile -Command "Get-Content C:\OAC_SERVER\deploy\update.log -Tail 10"
pause
