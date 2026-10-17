"""NOP the 5 bail branches in ONHMPrepareNativeRuntime's resource verifier so the
"missing complete resources" gate always passes (resources are provided in the bundle and
loaded from there at runtime). Usage: python3 -I re/tools/patch_resource_check.py <binary>
"""
import sys
d=bytearray(open(sys.argv[1],'rb').read()); NOP=b'\x1f\x20\x03\xd5'
for off in (0xbfa858,0xbfa86c,0xbfa8c0,0xbfa8c8,0xbfa8e4):
    d[off:off+4]=NOP
open(sys.argv[1],'wb').write(d); print("patched resource check in", sys.argv[1])
