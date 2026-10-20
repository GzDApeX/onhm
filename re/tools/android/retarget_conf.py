"""Point the 2.5.1 Android client's server list at our server.

assets/ocdata/conf.bin is a plain zip (315 .tbl tables + game.conf + game_w.conf, INI text).
libgame.so reads game.conf: [network] serverN/serverNname, [Version] UC_HOST (the web API URL,
".../iphone_subscription_player.php"). game_w.conf is an older copy that the client does not
name, rewritten the same way so no third-party address is left in the build; the [Platform]
code=/id= lines (other people's platform session logins, in conf.bin.prerelease) are dropped.

Every other entry is copied unchanged (same order, names, timestamps, compression).

Usage: python3 -I retarget_conf.py <conf.bin in> <conf.bin out> <host> [world_port] [web_port] [name]
"""
import re
import sys
import zipfile

CONF_NAMES = ("game.conf", "game_w.conf")


def retarget(text: str, host: str, world_port: int, web_port: int, name: str) -> str:
    """Replace the [network] section with one server and repoint UC_HOST."""
    out, section, wrote_network = [], None, False
    for line in text.splitlines():
        m = re.match(r"\s*\[(\w+)\]", line)
        if m:
            section = m.group(1).lower()
            out.append(line)
            if section == "network":
                out += ["servercount = 1", f"server1name = {name}", f"server1 = {host}:{world_port}"]
                wrote_network = True
            continue
        if section == "network":
            continue  # old servers dropped
        if section == "platform" and re.match(r"\s*;?\s*(code|id)\s*=", line, re.I):
            continue  # the repackers' own platform session codes/ids (conf.bin.prerelease)
        if re.match(r"\s*UC_HOST\s*=", line, re.I):
            line = f"UC_HOST = http://{host}:{web_port}/iphone_subscription_player.php"
        out.append(line)
    if not wrote_network:
        out = ["[network]", "servercount = 1", f"server1name = {name}",
               f"server1 = {host}:{world_port}"] + out
    return "\n".join(out) + "\n"


def main(src, dst, host, world_port="7011", web_port="8080", name="ONHM"):
    with zipfile.ZipFile(src) as zin, zipfile.ZipFile(dst, "w") as zout:
        for info in zin.infolist():
            data = zin.read(info)
            if info.filename in CONF_NAMES:
                data = retarget(data.decode("utf-8"), host, int(world_port), int(web_port),
                                name).encode("utf-8")
                print(f"--- {info.filename}\n{data.decode()}", file=sys.stderr)
            zout.writestr(info, data, compress_type=info.compress_type)


if __name__ == "__main__":
    main(*sys.argv[1:])
