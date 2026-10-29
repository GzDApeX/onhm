"""Entry point: `python3 -m ocserver --config server/config.json` starts the world server, the
HTTP auth endpoint and the admin pages (scripts/run_server.sh, the PC's scheduled task)."""
import argparse
import asyncio
import logging
import sys

from .authserver import AuthServer
from .config import Config
from .db import Database
from .gameserver import WorldServer
from .handover import Handover, open_log


def main():
    ap = argparse.ArgumentParser(prog="ocserver", description="Local ONHM world server prototype")
    ap.add_argument("--config", help="path to a JSON config (see config.example.json)")
    ap.add_argument("--host", help="override bind_host (default 127.0.0.1)")
    ap.add_argument("--port", type=int, help="override game_port (default 7011)")
    ap.add_argument("--create-account", metavar="NAME", help="create an account and exit")
    ap.add_argument("--no-auth", action="store_true", help="do not start the HTTP auth endpoint")
    ap.add_argument("--auth-port", type=int, help="override auth_port (default 8080)")
    ap.add_argument("--log-file", help="append stdout/stderr and the log here (the Windows updater)")
    args = ap.parse_args()
    if args.log_file:
        sys.stdout = sys.stderr = open_log(args.log_file)

    cfg = Config.load(args.config)
    if args.host:
        cfg.bind_host = args.host
    if args.port:
        cfg.game_port = args.port
    if args.auth_port:
        cfg.auth_port = args.auth_port
    if args.no_auth:
        cfg.auth_enabled = False
    logging.basicConfig(level=cfg.log_level,
                        format="%(asctime)s %(levelname)-7s %(name)s: %(message)s")
    db = Database(cfg.db_path)

    if args.create_account:
        db.create_account(args.create_account, level=cfg.default_account_level)
        print(f"created account {args.create_account!r}")
        return

    async def run():
        server = WorldServer(cfg, db)
        await server.start()
        auth = None
        if cfg.auth_enabled:
            auth = AuthServer(cfg, db, world=server).start_background()
        if cfg.bind_host not in ("127.0.0.1", "::1", "localhost"):
            logging.getLogger("ocserver").warning(
                "bound to %s: reachable from your network (auto_register=%s, accept_any_token=%s)",
                cfg.bind_host, cfg.auto_register, cfg.accept_any_token)
        try:
            # Runs until a restart hands the ports to a new process and our players have left.
            await Handover(cfg.handover_file, server, auth).run()
        finally:
            if auth is not None:
                auth.stop()

    try:
        asyncio.run(run())
    except KeyboardInterrupt:
        pass
    finally:
        db.close()


if __name__ == "__main__":
    main()
