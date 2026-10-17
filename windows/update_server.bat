@echo off
rem Pulls the latest server code from GitHub, then restarts the server if it was running.
cd /d "%~dp0.."
call "%~dp0stop_server.bat"
git pull --ff-only || (echo git pull failed - see above & pause & exit /b 1)
echo Updated. Start again with start_server.bat (or: schtasks /Run /TN "ONHM Server")
