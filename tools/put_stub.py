#!/usr/bin/env python3
# usage: tools/put_stub.py <src.c> <function> <header.h or -> "<new prototype>" < body.c
# Replaces the empty stub of <function> in <src.c> with the body read from stdin and, unless the
# header is "-", its prototype in <header.h> with the new one. A stub is a definition whose body is
# empty or a lone `return ...;`, with any signature ("void fn(void) { return; }" or an already
# typed "s32 fn(Obj* obj, s32 i) {\n    return 0;\n}"). Fails loudly if the stub or prototype is
# not found, so nothing is half-edited.
import re
import sys


def replace_stub(s, fn, body):
    m = re.search(r"^[\w \t\*]+\b%s\([^)]*\)\s*\{\s*(?:return[^;]*;)?\s*\}" % re.escape(fn), s, re.M)
    if not m:
        raise SystemExit(f"put_stub: stub of {fn} not found (only empty or return-only bodies are replaced)")
    return s[:m.start()] + body.rstrip() + s[m.end():]


def replace_proto(h, fn, newproto):
    m = re.search(r"^[\w \t\*]+\b%s\([^)]*\);" % re.escape(fn), h, re.M)
    if not m:
        raise SystemExit(f"put_stub: prototype of {fn} not found")
    return h[:m.start()] + newproto + h[m.end():]


def main(argv):
    src, fn, hdr, newproto = argv[1:5]
    body = sys.stdin.read()
    s = replace_stub(open(src).read(), fn, body)
    h = replace_proto(open(hdr).read(), fn, newproto) if hdr != "-" else None
    with open(src, "w") as f:
        f.write(s)
    if h is not None:
        with open(hdr, "w") as f:
            f.write(h)


if __name__ == "__main__":
    main(sys.argv)
