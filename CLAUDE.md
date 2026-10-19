# Notes for Claude

- Read `HANDOVER.md` first: current state, in-flight branches, environment and how to test.
  The owner switches between Claude accounts, so memory doesn't carry over; the repo does.
- **Every merge into main must update `HANDOVER.md`** (in the merge commit or right after it,
  before deploying). Update the "Last update" line, what's now working or merged, what's still
  unchecked, and the in-flight branches.
- Run `sh scripts/test.sh` before deploying with `sh scripts/deploy.sh`.
