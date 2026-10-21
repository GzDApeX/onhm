# First-launch progress bar (ONHMProgress.dylib)

`ONHMProgress.m` is loaded by the client through an added `LC_LOAD_DYLIB`
(`@executable_path/Frameworks/ONHMProgress.dylib`). While `ONHMNativeGameView._assetPreparing` is
set it draws a UIProgressView and "NN %  ·  x.xx / 3.15 GB" under the "Preparing files…" label,
and removes them when preparation ends ("Starting game…") or the game view goes away.

How it measures: fishhook rebinds `open` and `CC_SHA256_Update` in the main executable's GOT
only. FUN_100bfb470 checks the manifest's files in order with FUN_100bfd5f4 (open, then 64 KB
hash chunks), so the opened path says which manifest file is current and the hashed bytes say
how far into it: a file already in `ONHMAssetSets/<manifest sha>/` takes 1 pass, a missing one
3 (bundle copy, `.partial-<uuid>`, final). Progress is in manifest bytes (`bytes`), monotonic.

Files: `build.sh <outdir>` (clang, iPhoneOS SDK, arm64, iOS 15), `build_ipa.sh` (whole IPA),
`fishhook/` (facebook/fishhook, BSD licence in `fishhook/LICENSE`, unmodified, commit in
`fishhook/SOURCE`), `../insert_load_dylib.py` (adds the load command in the header padding).

Rebuild (from the repo root):

    sh re/tools/progress_tweak/build_ipa.sh build/v0.4 build/v0.5 ../ipas/testing_v0.5.ipa testing_v0.5

The log line `[ONHMProgress] watching 269 files, ...` (Console / PlayCover log) shows it loaded.
