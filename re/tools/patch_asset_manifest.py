"""Let the client accept a changed ONHMAssetManifest.json, and put its asset-preparation messages
into English.

  python3 -I re/tools/patch_asset_manifest.py <ONHMClient binary> <ONHMAssetManifest.json>

[C] The asset preparer FUN_100bfb470 (decompile in re/data/dec/100bfb470.c) hashes the bundle's
ONHMAssetManifest.json (FUN_100bfd110) and compares it with a lower-case hex SHA-256 CFString baked
into the binary (CFString @0x100f7b560 -> C string at file offset 0xd08762). A different manifest
fails as "manifest_invalid", which the loading screen (FUN_100bfbebc) shows as 资源准备失败 ...
("resource preparation failed"). This writes the given manifest's SHA-256 there.

The loading screen's messages are UTF-16 CFStrings in __ustring (records in __cfstring: u64 isa,
u64 flags, u64 pointer, u64 length). Each English text is written over its Chinese one, padded
with NULs, and the record's length set to the new length, so it must fit the old slot.
Idempotent: re-running with the same manifest changes nothing.
"""
import hashlib
import struct
import sys

HASH_AT = 0xd08762
CFSTRINGS = 16231040            # __cfstring file offset (vaddr 0x100f7aa80)
# CFString record vaddr -> English text (old length in UTF-16 units is the limit)
TEXTS = {
    0x100f7b500: 'Preparing files…',          # 正在准备并校验游戏资源，请稍候… (16)
    0x100f7b580: 'Starting game…',            # 资源校验完成，正在启动游戏… (14)
    0x100f7b5c0: 'Files missing; reinstall app',   # 缺少完整资源，请先安装完整基础包… (28)
    0x100f7b5e0: 'Setup failed; reinstall app',    # 资源准备失败，请检查可用存储空间… (27)
}


def main(binary, manifest):
    data = bytearray(open(binary, 'rb').read())
    digest = hashlib.sha256(open(manifest, 'rb').read()).hexdigest().encode()
    old = bytes(data[HASH_AT:HASH_AT + 64])
    if not all(c in b'0123456789abcdef' for c in old):
        sys.exit(f'no SHA-256 at {HASH_AT:#x}: {old!r}')
    data[HASH_AT:HASH_AT + 64] = digest
    print(f'manifest hash {old[:12].decode()}… -> {digest[:12].decode()}…')

    for vaddr, text in TEXTS.items():
        rec = CFSTRINGS + (vaddr - 0x100f7aa80)
        _isa, _flags, ptr, length = struct.unpack_from('<QQQQ', data, rec)
        target = ptr & 0xfffffffff
        target -= 0x100000000 if target >= 0x100000000 else 0
        units = text.encode('utf-16-le')
        current = bytes(data[target:target + 2 * length]).decode('utf-16-le')
        if current != text:
            if len(units) // 2 > length:
                sys.exit(f'{text!r} does not fit the {length}-character slot at {vaddr:#x}')
            data[target:target + 2 * length] = units.ljust(2 * length, b'\0')
            struct.pack_into('<Q', data, rec + 24, len(units) // 2)
        print(f'{vaddr:#x}: {current!r} -> {text!r}')
    open(binary, 'wb').write(data)


if __name__ == '__main__':
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
