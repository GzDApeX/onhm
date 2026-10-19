"""Hide the login screen's QQ / Discord / KOOK buttons and the server-node ("节点") button.

[C] DlgLogin::Init @0x100253534 hides several login elements by name: RenderFX::Find(name),
then `strb wzr, [x0, #0x103]` (visible = 0) when found. Three of those blocks target elements
that ui/lgm.swf does not contain (LGM.dlgLanguage_no_kr, LGM.dlgLanguage_kr,
LGM.login_panel.bkgRemember), so they do nothing on this client. They are repointed at the
existing name strings LGM.login_panel.btnQQ / btnDiscord / btnKook, which nothing else hides
(the buttons are visible by default; DlgLogin::onClicked @0x1002579c0 only opens their links).

[C] DlgLogin::ShowServerButton @0x100257214 and DlgLogin::Show @0x10025725c both set the node
button (this+0x380) visible from WebSession::IsUnifiedCTotalTarget() @0x10007c614, which always
returns 1. Both calls are replaced with `mov w0, #0`. (Patching only ShowServerButton left the
button showing: checked in PlayCover, 2026-10-20.)

File offset = vaddr - 0x100000000. Each patch checks the original instruction bytes first.
Usage: python3 -I re/tools/patch_login_buttons.py <binary>   (patches in place; use a copy)
"""
import struct
import sys

BASE = 0x100000000


def adrp(pc, target, rd=1):
    imm = ((target & ~0xfff) - (pc & ~0xfff)) >> 12
    return 0x90000000 | ((imm & 3) << 29) | (((imm >> 2) & 0x7ffff) << 5) | rd


def add_imm(imm12, rd=1, rn=1):
    return 0x91000000 | ((imm12 & 0xfff) << 10) | (rn << 5) | rd


# (adrp address, original name, new name string address)
REPOINT = [
    (0x100253620, b'LGM.dlgLanguage_no_kr', 0x100c9b85d),   # -> LGM.login_panel.btnQQ
    (0x10025363c, b'LGM.dlgLanguage_kr', 0x100c9b892),      # -> LGM.login_panel.btnDiscord
    (0x100253ab8, b'LGM.login_panel.bkgRemember', 0x100c9b8cb),  # -> LGM.login_panel.btnKook
]
# bl WebSession::IsUnifiedCTotalTarget -> mov w0, #0
NODE_CALLS = [(0x100257244, 0x97f894f4),   # in ShowServerButton
              (0x100257678, 0x97f893e7)]   # in Show
MOV_W0_0 = 0x52800000


def u32(d, va):
    return struct.unpack_from('<I', d, va - BASE)[0]


def put(d, va, word):
    struct.pack_into('<I', d, va - BASE, word)


def cstr(d, va):
    off = va - BASE
    return bytes(d[off:d.index(0, off)])


def decode_target(d, va):
    """Address an adrp x1 / add x1, x1, #imm pair at va loads."""
    op, add = u32(d, va), u32(d, va + 4)
    imm = ((op >> 29) & 3) | (((op >> 5) & 0x7ffff) << 2)
    if imm & (1 << 20):
        imm -= 1 << 21
    return (va & ~0xfff) + (imm << 12) + ((add >> 10) & 0xfff)


def main(path):
    d = bytearray(open(path, 'rb').read())
    for va, old, new in REPOINT:
        cur = decode_target(d, va)
        if cstr(d, cur) == cstr(d, new):
            continue                                   # already patched
        if cstr(d, cur) != old:
            sys.exit(f'{va:#x}: expected {old!r}, found {cstr(d, cur)!r}')
        put(d, va, adrp(va, new))
        put(d, va + 4, add_imm(new & 0xfff))
        assert decode_target(d, va) == new
        print(f'{va:#x}: {old.decode()} -> {cstr(d, new).decode()}')
    for va, orig in NODE_CALLS:
        word = u32(d, va)
        if word == orig:
            put(d, va, MOV_W0_0)
            print(f'{va:#x}: node button hidden')
        elif word != MOV_W0_0:
            sys.exit(f'{va:#x}: unexpected instruction {word:#010x}')
    open(path, 'wb').write(d)


if __name__ == '__main__':
    main(sys.argv[1])
