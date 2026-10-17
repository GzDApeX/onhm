@echo off
rem Starts the ONHM local server (world TCP 7011 + auth/admin HTTP 8080).
rem The phone app is hard-wired to 192.168.0.26 - this PC must have 192.168.0.26.
rem Admin tools (character editor, items, vanities): http://192.168.0.26:8090/admin/items
rem First run seeds config.json and the DB from the committed templates; both are then
rem local to this PC (git ignores them), so a git pull never overwrites your character.
cd /d "%~dp0..\server"
if not exist config.json copy config.windows.json config.json >nul
python "%~dp0merge_config.py" >> "%~dp0logs_server.out" 2>&1
if not exist data\ocserver.sqlite3 copy data\ocserver.seed.sqlite3 data\ocserver.sqlite3 >nul
if not exist logs\captures mkdir logs\captures
echo [%date% %time%] starting ONHM server >> "%~dp0logs_server.out"
python -m ocserver --config config.json --host 0.0.0.0 >> "%~dp0logs_server.out" 2>&1
