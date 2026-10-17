@echo off
rem Stops the server started by start_server.bat or the scheduled task.
schtasks /End /TN "ONHM Server" >nul 2>&1
powershell -NoProfile -Command "Get-CimInstance Win32_Process | Where-Object { $_.CommandLine -like '*ocserver --config*' } | ForEach-Object { Stop-Process -Id $_.ProcessId -Force; Write-Host ('stopped ' + $_.ProcessId) }"
