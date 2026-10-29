# Notes for Claude

- Read `HANDOVER.md` first: current state, in-flight branches, environment and how to test.
  The owner switches between Claude accounts, so memory doesn't carry over; the repo does.
- **Every merge into main must update `HANDOVER.md`** (in the merge commit or right after it,
  before deploying): replace the "Last update" line with this merge, add the same entry at the top
  of `docs/CHANGELOG.md`, tick or add items in `docs/TODO.md`, and update the in-flight branches.
- Run `sh scripts/test.sh` before deploying with `sh scripts/deploy.sh`.

## Fast paths (use these before Ghidra runs, ad-hoc scripts or the GUI)
- `docs/GAMEPLAY.md` is long: grep it for the section you need, don't read it whole.
- Client functions: `python3 scripts/decompile.py 'Class::Method' 0x1001e22b4 ...` (`--find text`
  lists symbols). Cached in `re/data/dec/<addr>.c`: check there first and commit new entries.
- Client tables: `python3 scripts/table.py items 5590` / `--where 43=5590` / `--where 3~boot`.
- Server behaviour: `python3 scripts/play.py XPTest 'say:.spawn 5192 4' use:5590 cast:1231 wait:4`
  logs in headless and prints decoded replies (against `sh scripts/local_server.sh &`:
  `--host 127.0.0.1 --port 7111 --create 1 Name`). Use the PlayCover client only for a final check that the UI accepts the packets,
  with small screenshots, and read the server log over ssh instead of screenshots where possible.
- Whole-game check: `python3 scripts/smoke.py` (own local server on 7121, ~36 scenarios through
  the wire: quests, loot, vendors, buffs, bots, dungeons, legend, arena, guild, auction...; fails on
  any server Traceback). `--load 40` adds 40 players at once; a name filter runs a few
  (`smoke.py quest bots`). Run it before deploying anything gameplay-wide.
