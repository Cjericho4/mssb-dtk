"""Make a permuter base.c from MWCC -E -P output.

usage: prep_base.py [--asm TARGET.s] full.i out.c FUNCTION [HELPER ...]   (setup.py calls this)

Keeps the bodies of:
  - FUNCTION and any HELPER named on the command line;
  - every function FUNCTION calls (directly or through another kept body)
    that is defined in the unit but that TARGET.s never names: MWCC inlined
    it, so its body must stay. This covers same-file functions MWCC inlines
    on its own and header inlines such as __fpclassifyf. They are marked
    `inline`, because decomp-permuter drops every body that isn't;
  - functions that hold static data.
Every other function body becomes a prototype. Drops __declspec(...) and
`asm` function bodies, which pycparser cannot parse. Unnamed struct members
of a typedef'd type (`SomeStruct;` inside a struct or union) are written out
as an unnamed `struct { ... };`, because decomp-permuter crashes on them.
Each `sizeof(...)` is put in parentheses, because decomp-permuter misreads
`sizeof(T) + (x)` as a cast.
"""
import argparse
import re

KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof", "do", "else"}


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


def asm_symbols(path):
    """Every identifier the target's disassembly mentions outside comments."""
    names = set()
    for line in open(path, encoding="utf-8"):
        line = re.sub(r"/\*.*?\*/", "", line)
        names.update(re.findall(r"[A-Za-z_]\w*", line))
    return names


def find_functions(s):
    """(name, start, brace, end) for each top-level function definition."""
    fn_re = re.compile(r"^[^\n;{}#]*?\b(\w+)\s*\(([^;{}]*?)\)\s*\{", re.M | re.S)
    out = []
    pos = 0
    while True:
        m = fn_re.search(s, pos)
        if not m:
            return out
        brace = m.end() - 1
        if m.group(1) in KEYWORDS:
            # should not happen at top level; skip past
            pos = m.end()
            continue
        end = find_bracket_end(s, brace)
        out.append((m.group(1), m.start(), brace, end))
        pos = end + 1


def inlined_callees(s, fns, roots, in_asm):
    """Functions defined in the unit that the roots call, directly or through
    each other, and that the target's asm never names."""
    bodies = {}
    for name, _, brace, end in fns:
        bodies.setdefault(name, s[brace:end + 1])
    found = set()
    work = list(roots)
    while work:
        body = bodies.get(work.pop())
        if body is None:
            continue
        for callee in re.findall(r"\b(\w+)\s*\(", body):
            if callee in bodies and callee not in in_asm and callee not in found and callee not in roots:
                found.add(callee)
                work.append(callee)
    return found


def expand_unnamed_members(s):
    """Rewrite each `Name;` member, where Name is a typedef of a struct or
    union, as an unnamed `struct { ... };` with the same members. MWCC lays
    both out the same way and gives the same access to the members."""
    bodies = {}
    for m in re.finditer(r"\btypedef\s+(struct|union)\s*\w*\s*\{", s):
        brace = m.end() - 1
        end = find_bracket_end(s, brace)
        name = re.compile(r"\s*(\w+)\s*;").match(s, end + 1)
        if name:
            bodies[name.group(1)] = (m.group(1), s[brace:end + 1])

    def repl(m):
        if m.group(2) not in bodies or s[:m.start()].rstrip().endswith("}"):
            return m.group(0)  # not a member, or the end of the typedef itself
        kind, body = bodies[m.group(2)]
        # A nested tag would be defined twice: strip the tags in the copy.
        body = re.sub(r"\b(struct|union|enum)\s+\w+\s*\{", r"\1 {", body)
        return f"{m.group(1)}{kind} {body};"

    # A line holding only a typedef name and `;` can only be such a member
    # (or the name ending its own typedef, when `}` is on the line before).
    return re.sub(r"^([ \t]*)(\w+)[ \t]*;[ \t]*$", repl, s, flags=re.M)


def wrap_sizeof(s):
    """Put parentheses around each `sizeof(...)`. decomp-permuter's parser
    reads `sizeof(T) + (x)` as the size of the cast `(T)+(x)`; MWCC then
    rejects the printed candidate."""
    out = []
    pos = 0
    for m in re.finditer(r"\bsizeof\s*\(", s):
        if m.start() < pos:
            continue  # inside a sizeof already handled
        level = 0
        i = m.end() - 1
        while True:
            level += {"(": 1, ")": -1}.get(s[i], 0)
            if level == 0:
                break
            i += 1
        out.append(s[pos:m.start()])
        out.append(f"({m.group(0)}{wrap_sizeof(s[m.end():i])}))")
        pos = i + 1
    out.append(s[pos:])
    return "".join(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--asm", help="the target's disassembly, to find callees MWCC inlined")
    ap.add_argument("src")
    ap.add_argument("out")
    ap.add_argument("keep", nargs="+")
    args = ap.parse_args()
    keep = set(args.keep)

    s = open(args.src, encoding="utf-8", errors="replace").read()
    s = s.replace("\r\n", "\n")
    s = re.sub(r"__declspec\s*\([^)]*\)", "", s)
    s = expand_unnamed_members(s)
    s = wrap_sizeof(s)

    fns = find_functions(s)
    inlined = set()
    if args.asm:
        inlined = inlined_callees(s, fns, keep, asm_symbols(args.asm))
        if inlined:
            print("keeping inlined callees:", " ".join(sorted(inlined)))

    res = []
    pos = 0
    kept = set()
    for name, start, brace, end in fns:
        res.append(s[pos:start])
        head = s[start:brace].rstrip()
        body = s[brace:end + 1]
        if name in inlined:
            if not re.search(r"\binline\b", head):
                head = "inline " + head
            res.append(head + " " + body)
            kept.add(name)
        elif name in keep or re.search(r"\bstatic\b", body):
            # Function-local static data goes into the unit's pool and
            # moves the target's literal addresses, so keep those bodies.
            res.append(head + " " + body)
            kept.add(name)
        else:
            head = re.sub(r"\basm\b", "", head)
            res.append(head + ";")
        pos = end + 1
    res.append(s[pos:])
    missing = keep - kept
    if missing:
        raise SystemExit(f"not found: {missing}")
    t = "".join(res)
    t = re.sub(r"\n{3,}", "\n\n", t)
    open(args.out, "w", encoding="utf-8", newline="\n").write(t)


main()
