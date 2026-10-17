"""Add settings that are new in config.windows.json to the PC's live config.json.

Existing keys in config.json are never changed, so local edits on the PC survive a pull.
"""
import json
import sys
from pathlib import Path

server = Path(__file__).resolve().parent.parent / 'server'
template = json.loads((server / 'config.windows.json').read_text())
live_path = server / 'config.json'
live = json.loads(live_path.read_text())
added = {k: v for k, v in template.items() if k not in live}
if added:
    live.update(added)
    live_path.write_text(json.dumps(live, indent=2) + '\n')
    print('config.json: added ' + ', '.join(sorted(added)))
sys.exit(0)
