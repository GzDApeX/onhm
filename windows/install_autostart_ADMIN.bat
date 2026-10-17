@echo off
rem Run as Administrator. Starts the server at boot (no login needed) via Task Scheduler.
rem Requires Python installed "for all users" so the SYSTEM account can find it.
schtasks /Create /TN "ONHM Server" /TR "\"%~dp0start_server.bat\"" /SC ONSTART /RU SYSTEM /RL HIGHEST /F
echo Installed. Start now with:  schtasks /Run /TN "ONHM Server"
echo Remove with:                schtasks /Delete /TN "ONHM Server" /F
pause
