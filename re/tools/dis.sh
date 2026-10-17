#!/bin/zsh
B="${ONHM_BIN:?set ONHM_BIN to the extracted ONHMClient}"
r2 -q -e bin.relocs.apply=true -e scr.color=0 -e asm.bytes=false -e asm.comments=true -e bin.demangle=true -e asm.lines=false -e asm.xrefs=false -e asm.sub.names=true -c "s $1; af; pdf" $B 2>/dev/null
