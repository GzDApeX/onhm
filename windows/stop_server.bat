@echo off
rem Stops the ONHM server and pauses auto-update (otherwise its watchdog restarts the server
rem within a minute). start_server.bat turns both back on. Without admin rights the server
rem may take up to a minute to stop: the updater task (SYSTEM) sees the pause and stops it.
powershell -NoProfile -ExecutionPolicy Bypass -File C:\OAC_SERVER\deploy\oac.ps1 stop
echo Auto-update paused until start_server.bat; the server stops now or within a minute.
