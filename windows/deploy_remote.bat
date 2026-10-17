@echo off
rem Non-interactive update, run over SSH by scripts/deploy.sh on the Mac.
rem Stops the server, fast-forwards to origin/main, and starts it again via the
rem "ONHM Server" scheduled task (install_autostart_ADMIN.bat), so the server keeps
rem running after the SSH session closes. If the pull fails the old code is restarted.
cd /d "%~dp0.."
call "%~dp0stop_server.bat"
set PULL_OK=1
git pull --ff-only || set PULL_OK=0
schtasks /Run /TN "ONHM Server" >nul || (echo ERROR: "ONHM Server" task missing - run install_autostart_ADMIN.bat once & exit /b 2)
git log -1 --oneline
if "%PULL_OK%"=="0" (echo ERROR: git pull failed - restarted the previous version & exit /b 1)
echo deployed and restarted
