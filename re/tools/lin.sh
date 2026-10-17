#!/bin/zsh
# usage: lin.sh <hexaddr>  -> linear disasm from addr to next symbol
S="${RE_DATA:-$(dirname "$0")/../data}"
a=$(printf "%016x" $1)
n=$(awk -v a=$a '$1>a{print $1; exit}' $S/symbols_text.txt)
len=$(( 0x$n - 0x$a ))
r2 -q -e bin.relocs.apply=true -e scr.color=0 -e asm.bytes=false -e bin.demangle=true -e asm.lines=false -e asm.xrefs=false -c "pD $len @ 0x$a" $ONHM_BIN 2>/dev/null | grep -vE "^\s*;-- (try|func)"
