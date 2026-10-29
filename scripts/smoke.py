#!/usr/bin/env python3
"""End-to-end smoke test: a throwaway local server and many headless play.py clients at once.

  python3 scripts/smoke.py              # every scenario, 8 at a time
  python3 scripts/smoke.py bots quests  # scenarios whose name contains one of these words
  python3 scripts/smoke.py --load 40    # also 40 clients logging in, moving and fighting together
  python3 scripts/smoke.py --keep       # keep the server log and every client's output

Each scenario logs in its own account and character (play.py --create), runs real client
packets and GM commands, and passes when play.py exits cleanly and every `expect` pattern is in
its output. After all scenarios the server log must hold no Traceback, and the server must
still answer a fresh login. Unit tests (scripts/test.sh) check the pieces; this checks that
they work together through the wire, the way the PC runs them.
"""
import argparse
import concurrent.futures as cf
import json
import os
import re
import shutil
import socket
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PLAY = ROOT / 'scripts' / 'play.py'
PORT = 7121                       # not local_server.sh's 7111, so both can run

# name, class (1 warrior, 2 mage, 3 ranger, 4 monk), actions, patterns the output must contain
KILL5 = ['say:.mob 756', 'approach:@756', 'attack:@756', 'wait:10', 'loot:@756', 'say:.mob 756', 'approach:@756', 'attack:@756', 'wait:10', 'loot:@756', 'say:.mob 756', 'approach:@756', 'attack:@756', 'wait:10', 'loot:@756', 'say:.mob 756', 'approach:@756', 'attack:@756', 'wait:10', 'loot:@756', 'say:.mob 756', 'approach:@756', 'attack:@756', 'wait:10', 'loot:@756', 'say:.mob 756', 'approach:@756', 'attack:@756', 'wait:10', 'loot:@756', 'say:.mob 756', 'approach:@756', 'attack:@756', 'wait:10', 'loot:@756']   # 7 Prairie Wolves for the 5 kills (a wolf can outlive its 10 s)
SCENARIOS = [
    ('login-warrior', 1, ['say:.gps'], [r'in world as', r'GM: .*map 1']),
    ('login-mage', 2, ['say:.stats'], [r'level 1; HP \d+/\d+, MP \d+/\d+']),
    ('login-ranger', 3, ['say:.stats'], [r'level 1; HP \d+/\d+']),
    ('login-monk', 4, ['say:.stats'], [r'level 1; HP \d+/\d+, MP']),
    ('level-up-curve', 1, ['say:.level 30', 'say:.stats', 'say:.levelup 5', 'say:.stats'],
     [r'level 30;', r'level 35;', r'0x0257 SpellLearn']),
    # the first quests a human plays: talk quest 19 (771 -> 772), kill quest 6 (745: 5 Prairie Wolves)
    ('quest-chain', 1, ['say:.level 10', 'talk:@771', 'qaccept:@771:19', 'talk:@772:19', 'qfinish:@772:19',
                        'say:.tele 27 3 -30', 'wait:2', 'talk:@745', 'qaccept:@745:6', *KILL5,
                        'say:.tele 27 3 -30', 'wait:1', 'talk:@745:6', 'qfinish:@745:6', 'equip:3087', 'say:.gear'],
     [r'0x0456 QuestAccept', r'0x044C', r'0x044F', r'0x0458 QuestComplete(.|\n)*0x0458 QuestComplete',
      r'0x00A1 GetExp', r'0x031A']),
    ('autoattack-kill', 1, ['say:.level 10', 'say:.mob 975', 'approach:@975', 'attack:@975', 'wait:20', 'loot:@975'],
     [r'0x013B', r'0x013E', r'0x0507 UnitDead']),
    ('spell-kill', 2, ['say:.level 10', 'say:.mob 975', 'target:@975', *['cast:10012:@975', 'wait:3'] * 6],
     [r'0x024A SpellStart.*spell 10012', r'0x0507 UnitDead']),
    ('vendor-buy-sell-use', 1, ['say:.money 100000', 'say:.tele 24 4 -34', 'wait:1', 'vendor:@747',
                                'buy:@747:0:1:1168', 'sell:@747:3000', 'say:.hp 500', 'use:1168', 'wait:2', 'say:.bag'],
     [r'0x0329', r'0x0326', r'0x0328', r'Minor Healing Potion x']),
    ('stat-buffs', 1, ['say:.stats', 'say:.spawn 3759 1', 'say:.spawn 7268 1', 'use:3759', 'wait:2', 'use:7268',
                       'wait:3', 'say:.stats'], [r'0x02B6', r'0x0099', r'HP (\d+)/\1(.|\n)*HP (?!\1/)\d+/']),
    # gems: a legendary in the Axe of Phoenix-Killing (socket 3 takes Malachite), a second one is
    # refused (0x11), removal is free; the old weapons land in bag slots 23/24, the gems in 25/26
    ('gems', 1, ['say:.level 70', 'say:.spawn 9932', 'equip:9932', 'say:.spawn 9939', 'equip:9939', 'say:.spawn 10046',
                 'raw:0x0A7A:0d0000000300000019000000', 'say:.stats', 'say:.spawn 10047', 'raw:0x0A7A:0e0000000200000019000000',
                 'raw:0x0A7B:0d00000003000000'],
     [r'0x0A7E EmbedItemGem +16B', r'0x0A7E EmbedItemGem +4B', r'0x0A7F RemoveItemGem +12B', r'crit 7\.4%']),
    ('loot-box', 1, ['say:.spawn 10722', 'use:10722', 'say:.bag'], [r'You open Mysterious Heart Box']),
    ('death-release', 1, ['say:.mob 975', 'say:.mob 975', 'say:.mob 975', 'approach:@975', 'attack:@975', 'wait:40', 'release',
                          'wait:3', 'say:.gps'], [r'0x0507 UnitDead', r'0x050[2-4]']),
    # a world boss (Gelinu) loots through the client's personal-loot window (personal_loot.py)
    ('personal-loot', 1, ['say:.level 70', 'say:.hp 2000000', 'say:.mob 3832 1', 'attack:@3832', 'wait:6',
                          'ploot:@3832', 'say:.bag'],
     [r'0x0507 UnitDead', r'0x0B11 .*type 0 status 0', r'type 3 status 0 eligible 1 state 1',
      r'type 4 status 0 eligible 1 state 1 .* view 2', r'type 5 status 0 eligible 1 state 2']),
    ('mount', 1, ['say:.level 30', 'say:.mount all', 'say:.mount list'], [r'0x0257 SpellLearn', r'GM: ']),
    ('talents', 2, ['say:.level 40', 'say:.talents', 'say:.talentreset'], [r'Unspent talent points: \d+']),
    ('bot-party-dungeon', 1, ['say:.level 20', 'say:.bot party', 'wait:2', 'say:.dungeon 14', 'wait:60'],
     [r'0x0094.*player', r'0x004D CharacterLoadMap.*map 14', r'0x024A', r'0x0507 UnitDead']),
    ('bot-orders', 4, ['say:.level 20', 'say:.bot add warrior', 'say:.bot add mage', 'say:.bot stay',
                       'say:.bot follow', 'say:.bot list', 'say:.bot talents', 'say:.bot remove all'],
     [r'0x0410 TeamCreate', r'joined your group']),
    # gear to a bot through the trade window (bot_gear.py): plate refused, the hood worn and kept
    ('bot-gear', 2, ['say:.level 20', 'say:.bot add mage', 'say:.spawn 3567 1', 'say:.spawn 3543 1', 'wait:1',
                     'give:3567', 'give:3543', 'say:.bot gear', 'say:.bot remove all', 'say:.bot add mage',
                     'say:.bot gear', 'say:.bot gear reset', 'give:', 'wait:1'],
     [r"made for my class|armour", r"wearing Neutral Wisdom Hood", r"GM: '\w+: Neutral Wisdom Hood'",
      r'gave back 1 item', r'0x0517']),
    ('legend-70', 2, ['say:.level 70', 'say:.bot party', 'raw:0x0690:01', 'say:.dungeon 25', 'wait:20',
                      'say:.dungeon leave'], [r'0x0691', r'map 25']),
    ('dungeon-queue', 1, ['say:.level 20', 'raw:0x0A07:0000000000000000', 'wait:4', 'raw:0x0A0C:01', 'wait:6'],
     [r'0x0A0A', r'0x0A0B', r'0x004D CharacterLoadMap']),
    ('guild', 1, ['say:.guild create Smokers', 'gmembers', 'gnotice:hello', 'say:.guild'],
     [r'AddGuild +4B result 1', r"notice 'hello'"]),
    ('titles-achievements', 1, ['say:.level 20', 'wait:4', 'titles', 'say:.title'], [r'0x0897 Achievement', r'0x089B']),
    ('mailbox', 1, ['mails'], [r'0x050F Mail']),
    ('auction', 1, ['say:.money 100000', 'say:.spawn 5590 5', 'ah', 'ahsell:5590:100:200:12:1', 'ahbrowse',
                    'ahmine'], [r'0x080C GetAuction +\d+B [1-9]\d* auctions']),
    ('arena-2v2', 1, ['say:.level 70', 'arena:0', 'wait:25', 'arenadata'], [r'0x0824', r'0x0823 ArenaCountDown']),
    ('duel-bot', 1, ['say:.level 20', 'say:.bot add mage', 'wait:1', 'duel:bot', 'wait:10'], [r'0x019']),
    ('gather-node', 1, ['say:.profskill 100', 'say:.node ore', 'wait:2'], [r'Placed Bronze Metal']),
    ('festival-dummies', 1, ['say:.dummies', 'say:.enemies'], [r'0x0094']),
    ('local-chat', 1, ['local:1', 'chat:5:hello zone', 'chat:6:hello world'],
     [r"type 5 .*'hello zone'", r"type 6 .*'hello world'"]),
    ('dungeon-boss-scripts', 1, ['say:.level 25', 'say:.bot party', 'say:.dungeon 14', 'wait:45'],
     [r'0x0507 UnitDead']),
    # festival_games.py: Franky's timed race (Braund, Debrinia, Flying Jack: hellos 0x0516) and the turn-in
    ('festival-race', 1, ['say:.level 20', 'say:.festival start race', 'say:.travel 35', 'wait:3',
                          'qaccept:0x40a0007f9bd:500002', 'say:.tele Braund', 'wait:4', 'raw:0x0516:895400000a040000',
                          'say:.tele Debrinia', 'wait:4', 'raw:0x0516:ba4600000a040000', 'say:.tele Flying Jack',
                          'wait:4', 'raw:0x0516:6c4c00000a040000', 'say:.tele Franky', 'wait:4',
                          'qfinish:0x40a0007f9bd:500002:1'],
     [r'System: .Go! You have 120 seconds', r'0x044E(.|\n)*0x044E(.|\n)*0x044E', r'0x044F', r'0x0458 QuestComplete']),
]


# Two players at once: name, (name A, class, actions, expect), (name B, class, actions, expect).
# Both log in at the same start point together; waits order who acts first.
PAIRS = [
    ('pair-see-each-other', ('SmkSeeA', 1, ['wait:3', 'walk:12:7:60', 'wait:3'], []),
     ('SmkSeeB', 2, ['wait:8'], [r'0x022[34] PlayerMovement +\d+B player 0x20a0+[0-9a-f]+ moves to \(12\.0'])),
    ('pair-party', ('SmkPartyA', 1, ['wait:3', 'invite:SmkPartyB', 'wait:5'], [r'0x0410 TeamCreate.*SmkPartyB']),
     ('SmkPartyB', 4, ['wait:5', 'accept', 'wait:3'], [r'0x0410 TeamCreate.*SmkPartyA'])),
    ('pair-whisper', ('SmkWhispA', 1, ['wait:3', 'whisper:SmkWhispB:psst'], []),
     ('SmkWhispB', 3, ['wait:6'], [r"type 2 SmkWhispA.*'psst'"])),
    ('pair-mail', ('SmkMailA', 1, ['say:.money 100000', 'wait:2', 'mail:SmkMailB:Hello:Have some coin:500'], [r'0x050']),
     ('SmkMailB', 2, ['wait:6', 'mails', 'take:last', 'mails'], [r'0x050F Mail +\d+B 1 letters'])),
]


def free(port):
    with socket.socket() as s:
        return s.connect_ex(('127.0.0.1', port)) != 0


def start_server(tmp, port):
    cfg = dict(bind_host='127.0.0.1', game_port=port, db_path=str(tmp / 'db.sqlite3'),
               capture_dir=str(tmp / 'captures'), auto_register=True, accept_any_token=True,
               auth_enabled=False, admin_enabled=False, gameplay_enabled=True)
    (tmp / 'config.json').write_text(json.dumps(cfg))
    log = open(tmp / 'server.log', 'w')
    proc = subprocess.Popen([sys.executable, '-m', 'ocserver', '--config', str(tmp / 'config.json')],
                            cwd=ROOT / 'server', stdout=log, stderr=subprocess.STDOUT)
    for _ in range(60):
        if not free(port):
            return proc
        if proc.poll() is not None:
            break
        time.sleep(1)
    proc.kill()
    sys.exit('server did not start: ' + (tmp / 'server.log').read_text()[-2000:])


def play(port, account, name, klass, actions, timeout=240):
    cmd = [sys.executable, str(PLAY), '--host', '127.0.0.1', '--port', str(port), '--account', account,
           '--create', str(klass), name, *actions]
    t = time.time()
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout)
        out, code = r.stdout + r.stderr, r.returncode
    except subprocess.TimeoutExpired as e:
        out, code = (e.stdout or b'').decode(errors='replace') if isinstance(e.stdout, bytes) else (e.stdout or ''), -9
    return out, code, time.time() - t


def run_scenario(port, i, scenario, outdir):
    name, klass, actions, expect = scenario
    hero = 'Smk' + re.sub(r'[^a-z]', '', name.title().replace('-', ''))[:9] + chr(97 + i % 26)
    out, code, took = play(port, f'smoke{i}', hero, klass, actions)
    (outdir / f'{name}.txt').write_text(out)
    missing = [p for p in expect if not re.search(p, out)]
    ok = code == 0 and not missing
    why = '' if ok else (f'exit {code}: {out.strip().splitlines()[-1][:120]}' if code else f'missing {missing}')
    return name, ok, took, why


def run_pair(port, i, pair, outdir):
    name, a, b = pair
    with cf.ThreadPoolExecutor(2) as pool:
        futs = [pool.submit(play, port, f'pair{i}{k}', who, klass, actions)
                for k, (who, klass, actions, _expect) in enumerate((a, b))]
        results = [f.result() for f in futs]
    why, took = [], max(t for _, _, t in results)
    for (who, _klass, _actions, expect), (out, code, _t) in zip((a, b), results):
        (outdir / f'{name}-{who}.txt').write_text(out)
        missing = [p for p in expect if not re.search(p, out)]
        if code or missing:
            why.append(f'{who}: ' + (f'exit {code}' if code else f'missing {missing}'))
    return name, not why, took, '; '.join(why)


def load_test(port, n, outdir):
    """n clients at once: log in, walk, fight a goblin, chat; all must finish."""
    acts = ['say:.level 10', 'walk:5:7:60', 'say:.mob 975', 'target:last', 'raw:0x0137:', 'wait:15',
            'chat:5:load', 'walk:0:7:56']
    with cf.ThreadPoolExecutor(n) as pool:
        futs = [pool.submit(play, port, f'load{i}', f'Load{chr(97 + i // 26)}{chr(97 + i % 26)}', 1 + i % 4, acts)
                for i in range(n)]
        results = [f.result() for f in futs]
    bad = [(i, code, out.strip().splitlines()[-1][:120] if out.strip() else '') for i, (out, code, _) in
           enumerate(results) if code != 0]
    (outdir / 'load.txt').write_text('\n\n'.join(o for o, _, _ in results))
    return n - len(bad), bad, max(t for _, _, t in results)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('only', nargs='*')
    p.add_argument('--jobs', type=int, default=8)
    p.add_argument('--load', type=int, default=0, metavar='N')
    p.add_argument('--port', type=int, default=PORT)
    p.add_argument('--keep', action='store_true')
    a = p.parse_args()
    if not free(a.port):
        sys.exit(f'port {a.port} is in use')
    tmp = Path(tempfile.mkdtemp(prefix='onhm_smoke_'))
    outdir = tmp / 'clients'
    outdir.mkdir()
    chosen = [s for s in SCENARIOS if not a.only or any(w in s[0] for w in a.only)]
    pairs = [s for s in PAIRS if not a.only or any(w in s[0] for w in a.only)]
    proc = start_server(tmp, a.port)
    failed = 0
    try:
        with cf.ThreadPoolExecutor(a.jobs) as pool:
            futs = [pool.submit(run_scenario, a.port, i, s, outdir) for i, s in enumerate(chosen)]
            futs += [pool.submit(run_pair, a.port, i, s, outdir) for i, s in enumerate(pairs)]
            for f in cf.as_completed(futs):
                name, ok, took, why = f.result()
                failed += not ok
                print(f'{"ok  " if ok else "FAIL"} {name:24} {took:5.1f}s {why}', flush=True)
        if a.load:
            done, bad, slowest = load_test(a.port, a.load, outdir)
            failed += bool(bad)
            print(f'{"ok  " if not bad else "FAIL"} load x{a.load:<18} {slowest:5.1f}s '
                  f'{done}/{a.load} finished' + (f'; {bad[:3]}' if bad else ''), flush=True)
        out, code, _ = play(a.port, 'smokeafter', 'SmkAfter', 1, ['say:.gps'], timeout=60)
        alive = code == 0
        failed += not alive
        print(f'{"ok  " if alive else "FAIL"} {"server still answers":24}', flush=True)
    finally:
        proc.terminate()
        try:
            proc.wait(10)
        except subprocess.TimeoutExpired:
            proc.kill()
    log = (tmp / 'server.log').read_text(errors='replace')
    tracebacks = [m.start() for m in re.finditer(r'Traceback', log)]
    for at in tracebacks[:5]:
        start = log.rfind('\n', 0, max(0, at - 300)) + 1
        print('--- server traceback ---\n' + log[start:at + 1500].split('\n\n')[0][:1800])
    failed += bool(tracebacks)
    print(f'\n{len(chosen) + len(pairs) - (failed - bool(tracebacks))}/{len(chosen) + len(pairs)} scenarios ok, '
          f'{len(tracebacks)} server tracebacks; output in {tmp}' if a.keep or failed else
          f'\nall {len(chosen) + len(pairs)} scenarios ok, no server tracebacks')
    if not (a.keep or failed):
        shutil.rmtree(tmp, ignore_errors=True)
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()
