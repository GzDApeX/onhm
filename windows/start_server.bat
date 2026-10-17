@echo off
rem Starts the ONHM server and resumes the once-a-minute auto-update/watchdog.
rem World TCP 7011, auth 8080, admin tools http://192.168.0.26:8090/admin/items
rem The phone app is hard-wired to 192.168.0.26 - this PC must keep that IP.
powershell -NoProfile -ExecutionPolicy Bypass -File C:\OAC_SERVER\deploy\oac.ps1 start
powershell -NoProfile -ExecutionPolicy Bypass -File C:\OAC_SERVER\deploy\oac.ps1 status
