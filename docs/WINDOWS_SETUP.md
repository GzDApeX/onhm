# Windows PC: the server host

The Mac is the main machine: all code, reverse engineering and app builds happen there. The
Windows PC only runs the server, and it updates itself from GitHub.

```
Mac (edit, test, git push) --> GitHub GzDApeX/onhm --> Windows PC (auto-update every minute) <-- phone
```

## The setup
| What | Value |
|---|---|
| Server host | Windows PC **DESKTOP-QATP1EB**, **`192.168.0.26`** (Wi-Fi MAC `5C:B4:7E:37:C9:1D`, reserved on the Virgin Media Hub 5 at `192.168.0.1`) |
| Ports | TCP **7011** world, **8080** auth + web API, **8090** admin tools (8081 is qBittorrent's) |
| Admin tools | http://192.168.0.26:8090/admin/items (items, vanities, bag), `/admin/character`, `/admin/guide`, from any device on the home network. No password; the firewall rules allow the Private profile only |
| Phone | iPhone `192.168.0.153`, app `testing-192.168.0.26.ipa` (Sideloadly). 13 strings in the app have `192.168.0.26` baked in |
| Clone | `C:\OAC_SERVER\repo` (don't edit by hand; it's fast-forwarded automatically) |
| Updater | `C:\OAC_SERVER\deploy\oac.ps1`, run every minute by the **"OAC Server AutoUpdate"** task as SYSTEM. Source: `windows/oac.ps1` in this repo |
| SSH from the Mac | `ssh onhm-pc` (user `krys`, key `~/.ssh/onhm_pc_ed25519`; public half in `windows/mac_onhm_pc.pub`) |

## How a change reaches the server
1. On the Mac: commit and `git push`, or `scripts/deploy.sh`, which pushes, starts the
   "OAC Server AutoUpdate" task right away and waits for its result. Only the task (SYSTEM)
   updates the clone; never run `oac.ps1 update` by hand as another user (it refuses without
   the lock, because a parallel run once broke the task's staging checkout).
2. The updater fetches `main`. If only files outside `server/` changed, it fast-forwards without
   a restart. Otherwise it runs every `server/tests/test_*.py` in a throwaway checkout; if they
   pass it stops the server, fast-forwards, and starts it again. A commit whose tests fail is
   recorded in `deploy\bad_commit.txt` and skipped until you push a fix. If the new code doesn't
   open port 7011 within 30 s it rolls back.
3. The updater is also the watchdog: a stopped server is restarted within a minute (also after a
   reboot).

`scripts/deploy.sh` also installs `windows/oac.ps1` onto the PC when it changed (only if it parses;
the previous copy is kept as `oac.ps1.bak`).

## Per-PC state (git-ignored, never touched by a pull)
- `server\config.json`: created from `server\config.windows.json` on first start. Keys added to
  `config.windows.json` later are merged in on every start (`windows\merge_config.py`); keys
  already in `config.json` are never changed.
- `server\data\ocserver.sqlite3`: the live accounts/characters/items (SoReZ, level 70). Seeded
  once from `ocserver.seed.sqlite3`. **This is the only copy that matters.** Back it up while the
  server is stopped.
- `server\logs\captures\*.jsonl`: every frame of every connection, both directions, hex.
- `windows\logs_server.out`: server log. `deploy\update.log`: updater log.

## On the PC
- `windows\status_server.bat`: running?, deployed commit, last updater lines.
- `windows\stop_server.bat`: stops the server and pauses auto-update (`deploy\paused`), so it
  stays off. Without admin rights the stop happens on the updater's next run (≤ 1 min).
- `windows\start_server.bat`: resumes auto-update and starts the server.
- `windows\check_setup.bat`: Python, OpenSSL, the IP, and the tests.
- `windows\setup_firewall_ADMIN.bat`: the three firewall rules (run once, as administrator).

## From the Mac
```sh
scripts/deploy.sh                 # push + update the PC now + status
scripts/deploy.sh --logs          # ... then follow the PC's server log
ssh onhm-pc 'powershell -File C:\OAC_SERVER\deploy\oac.ps1 status'
ssh onhm-pc 'Get-Content -Tail 30 C:\OAC_SERVER\deploy\update.log'
```

## Rules that keep the phone working
- The PC must keep `192.168.0.26`; `advertise_host` and `auth_bind_host` stay `192.168.0.26`.
  For a new IP, rebuild the app on the Mac: `python3 -I re/tools/rebuild_for_ip.py <ip>`, then
  `python3 -I scripts/repackage_utf8.py ~/Downloads/testing-<ip>.ipa`, then Sideloadly. It
  retargets the known-working build; never rebuild from the original binary plus
  `patch_spec.json` alone (that misses extra endpoint rows and the resource patch).
- Never regenerate `server/local_keys/`: the app trusts only that key's public half.
- Windows time sync must stay on: the signed startup policy is valid ±60 s.
- Sleep = Never, and don't let Windows turn off the network adapter to save power.
- OpenSSL is found automatically (PATH, Git for Windows, `C:\Program Files\OpenSSL-Win64`) or via
  `ONHM_OPENSSL`.

## If the phone can't connect
1. `ipconfig` on the PC shows `192.168.0.26`.
2. `windows\status_server.bat` says `running: True`, and not paused.
3. `netstat -ano | findstr ":7011 :8080"` shows LISTENING.
4. The firewall rules exist and the network profile is **Private**.
5. `windows\logs_server.out` has a `TCP connect from 192.168.0.153`. If not, it's the network;
   if yes, read the lines after it.
6. The phone runs the `.26` build, not the old `testing.ipa` (that one points at the Mac,
   `192.168.0.215`).
