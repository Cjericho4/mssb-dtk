"""Make a permuter base.c from MWCC -E -P output.

usage: prep_base.py full.i out.c KEEP_FN [KEEP_FN ...]   (setup.py calls this)
Keeps the bodies of the named functions (the target and any same-file
static inline helpers it uses) and of functions that hold static data;
every other function body becomes a prototype. Drops __declspec(...) and `asm` function bodies, which
pycparser cannot parse.
"""
import re
import sys


def find_bracket_end(s, i):
    level = 0
    while i < len(s):
        if s[i] == "{":
            level += 1
        elif s[i] == "}":
            level -= 1
            if level == 0:
                return i
        i += 1
    raise SystemExit("unbalanced {}")


def main():
    src, out, keep = sys.argv[1], sys.argv[2], set(sys.argv[3:])
    s = open(src, encoding="utf-8", errors="replace").read()
    s = s.replace("\r\n", "\n")
    s = re.sub(r"__declspec\s*\([^)]*\)", "", s)
    fn_re = re.compile(r"^[^\n;{}#]*?\b(\w+)\s*\(([^;{}]*?)\)\s*\{", re.M | re.S)
    res = []
    pos = 0
    kept = set()
    while True:
        m = fn_re.search(s, pos)
        if not m:
            res.append(s[pos:])
            break
        name = m.group(1)
        brace = m.end() - 1
        if name in ("if", "for", "while", "switch", "return", "sizeof"):
            # should not happen at top level; skip past
            res.append(s[pos:m.end()])
            pos = m.end()
            continue
        end = find_bracket_end(s, brace)
        head = s[m.start():brace].rstrip()
        res.append(s[pos:m.start()])
        body = s[brace:end + 1]
        if name in keep or re.search(r"\bstatic\b", body):
            # Function-local static data goes into the unit's pool and
            # moves the target's literal addresses, so keep those bodies.
            res.append(s[m.start():end + 1])
            kept.add(name)
        else:
            head = re.sub(r"\basm\b", "", head)
            res.append(head + ";")
        pos = end + 1
    missing = keep - kept
    if missing:
        raise SystemExit(f"not found: {missing}")
    t = "".join(res)
    # struct/union/enum bodies at top level are matched by nothing above,
    # because their opening line has no (...) before the brace.
    t = re.sub(r"\n{3,}", "\n\n", t)
    open(out, "w", encoding="utf-8", newline="\n").write(t)


main()
