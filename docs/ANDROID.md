# Android client (2.5.1 APK pointed at our server)

`../ipas/onhm-android-v0.1.apk` (3.0 GB) is the Chinese 2.5.1 private-server repack
(`~/Downloads/混沌与秩序70级2.5.1.apk`, see `docs/APK_2.5.1.md`) re-pointed at our PC
(world 192.168.0.26:7011, web API 192.168.0.26:8080) and re-signed with a local debug key.
Build it with `sh scripts/build_android.sh [host] [out.apk]` (about a minute; nothing from the APK
is executed, only data is parsed). **Not yet run on a device** (see "Testing" below).

## Install
- adb (USB debugging on): `adb install -r ../ipas/onhm-android-v0.1.apk`. If an original copy of
  the game is installed, uninstall it first (`adb uninstall com.gameloft.android.GAND.GloftONHM`):
  same package name, different signature.
- Sideload: copy the APK to the phone and open it (allow "install unknown apps" for the file
  manager). 3 GB, so copy it over USB rather than a chat app.
- The phone must reach 192.168.0.26 (home Wi-Fi, or Tailscale with the subnet route, as for iOS).
- **The device needs 32-bit ARM support.** libgame.so is armeabi-v7a only. Phones whose SoC is
  64-bit-only (Pixel 7 and later, some 2024+ flagships) can't run it at all; most Samsung,
  Xiaomi and older Pixels can. Android 7.0 (API 24) or later.

## What was changed (and why)
1. **The "Jiagu" protection is really an "OnDev V2" shell.** The 360 Jiagu libraries in assets are
   5-byte `Stub!` files. `classes.dex` (13 KB) is only `on.dev.shell.ShellAppFactory`, an
   `AppComponentFactory` that decrypts `assets/ondev/p` into the real dex at startup. The key is
   HKDF-SHA256 over a pepper plus the SHA-256 of the APK's **signing certificate**, so any re-signed
   APK would fail to decrypt. `re/tools/android/ondev_unpack.py` decrypts it offline (with the
   original `META-INF/CERT.RSA`) into the real 419 KB dex (Gameloft `GloftCOMMON` Java layer),
   which ships as `classes.dex`. `patch_manifest.py` removes `android:appComponentFactory` from the
   binary manifest. The shell payload and Jiagu stubs are dropped.
2. **The UC SDK is already gone.** The repackers stripped the UC SDK classes (no `cn.uc.gamesdk`
   code in the dex; `Game.SDKInit`/`SDKLoginByHandler` are empty), so no UC servers are contacted
   and no bypass is needed. `UCGameConfig.ini`/`assets/ucgamesdk` are leftovers that nothing reads.
3. **Login is automatic and per install.** `DlgLogin::Update` (libgame 0x5d17bc) keeps an
   `install_id` (time+random, made on first run) in the local config and after ~30 frames calls
   `Game::SendUCGetLogin(install_id, install_id)`, which does
   `GET <UC_HOST>?action=getmiuilogin&ggi=<ggi>&code=<install_id>&sid=<install_id>`
   (action from a per-platform table: getlogin/getmiuilogin/get91login/getoppologin). The reply's
   `uid` becomes the world Logon account and `access_token` the token. There is no username or
   password screen, so each phone install is its own account (`android_<install_id>`);
   characters don't carry over from the iOS account.
4. **Server list:** `assets/ocdata/conf.bin` is a zip; libgame reads `game.conf` from it:
   `[network] server1 = host:port` (`DlgLogin::StartLoginConnect`; a "Lobby:" prefix would mean lobby
   mode) and `[Version] UC_HOST` (the web API URL). `retarget_conf.py` leaves one server (ours) and
   repoints UC_HOST, in `game.conf`, `game_w.conf` and the unused `conf.bin.prerelease`. It also
   drops the repackers' own `[Platform] code=/id=` logins from the prerelease file.
   The other 315 table entries are unchanged.
5. **Repack, not apktool build:** the APK's resources don't survive aapt2 (a malformed 9-patch),
   so `apk_repack.py` copies every entry unchanged (stored stays stored; libgame reads the big
   `.bin` assets straight from the APK) and replaces only classes.dex, AndroidManifest.xml and
   the two conf.bin files. It is plain 32-bit ZIP (no ZIP64) up to 4 GB. Then `zipalign -p 4` and
   `apksigner` (v2+v3; v1 is skipped since minSdk is 24), using the debug key
   `../android-work/onhm-debug.keystore` (password `onhmdebug`, local only; keep it, since updates
   must use the same key). `check_apk.py` checks the result statically.

## Protocol vs our 2.2.2 server
- S2C: all 299 handlers in 2.5.1's `CGameSession::InitPacketHandlerTable` have the same opcode
  and handler name as iOS 2.2.2 (`re/data/opcodes_s2c_android251.tsv`, from
  `re/tools/android/parse_pht_arm.py`). iOS adds 8 newer ones (0x0071, 0x0AF0-0x0AF2, 0x0B01,
  0x0B03, 0x0B11, 0x0B21), and our server sends none of them.
- Logon (C2S 0x0004, after an empty 0x0018): same field layout; proto version is **119** (iOS
  121), platform 6. The server doesn't check the version. LoginResp 0x4001 + level → same follow-ups.
- Character list record (`Player::LoadFromCharacterListPacket`): same 33 fields + 3 floats +
  optional VIP block as iOS.
- Web API: `getserverinfo` reads `status`/`list` (`list.server == "gold"`, optional `list.isp_api`
  would override the API URL, `list.hackapp`); our signed-policy reply passes (no isp_api, so the URL
  stays UC_HOST). `getconsumedinfo` sends `user=<uid>` and reads the same fields as iOS.
- **Server change:** `authserver.platform_login` answers the four platform-login actions
  (tests: `AndroidPlatformLoginTests`). Before this, the generic `status:0` stub had no
  access_token and the client went back to the login screen.
- Not compared: C2S packet layouts other than Logon, and S2C payload layouts other than
  LoginResp and the character list. Same code base, but watch the server log on first run.

## Testing
No Android device is attached to the Mac. The installed SDK's only emulator image
(android-34 google_apis arm64-v8a) is 64-bit only, and Apple Silicon can't run 32-bit ARM, so the
emulator can't run this game on this Mac. Test on a real phone: install, start it, and watch
`C:\OAC_SERVER\repo\windows\logs_server.out` for `android login ok action=getmiuilogin` then
`Logon account='android_…' proto=119`. `adb logcat -s OCNet` shows the client's own
`SendLogon user=[..] token=[..]` / `OnConnect` lines.

## Re-running the analysis
- Ghidra project for libgame.so: `../android-work/ghidra_proj` (image base 0x10000, so Ghidra
  address = nm address + 0x10000). Function addresses above are nm addresses.
- The REA MCP server is registered but its Ghidra provider points at
  `~/tools/ghidra_12.1.4_PUBLIC`, which doesn't exist (the install is
  `/Volumes/Krys SSD/GameDev/ONHM/tools/ghidra_12.1.4_PUBLIC`), so REA can't decompile until its
  GHIDRA_INSTALL_DIR is fixed. This work used the same Ghidra headless directly.
