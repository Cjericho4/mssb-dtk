#!/bin/sh
# usage: tools/fn_asm.sh [--fold] <function>
# Prints the target assembly of one function (address/byte columns stripped) from the dtk-split
# asm of the last build, then every place the name appears in src/ and include/ (stub, callers,
# prototypes). Faster to read than initialize_function.py when you only need the asm.
# --fold collapses inline expansions (sqrtf) to one marker line each; see tools/fold_asm.py.
fold=cat
if [ "$1" = "--fold" ]; then fold="python3 $(dirname "$0")/fold_asm.py"; shift; fi
# every dtk-split asm directory: the DOL's (Unknown, Musyx, Dolphin SDK, ...) and each REL's
f=$(grep -rl --include='*.s' "^\.fn $1," build/GYQE01/asm build/GYQE01/*/asm 2>/dev/null | head -1)
[ -z "$f" ] && { echo "no asm for $1 (run ninja or dh check first)" >&2; exit 1; }
awk -v fn="$1" '$0 ~ "^\\.fn "fn","{p=1} p{print} $0 ~ "^\\.endfn "fn{p=0}' "$f" |
    sed 's#/\* [0-9A-F]* [0-9A-F]*  .. .. .. .. \*/##' | cut -c1-100 | $fold
grep -rn "\b$1\b" src include 2>/dev/null | cut -c1-160 | head -12
