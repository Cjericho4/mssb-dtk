#!/usr/bin/env python3
"""Find the case list of a small switch from its compare tree.

MWCC's compare tree does not show the case list: adjacent cases with one target merge, empty cases
that are not a pivot vanish and the tree compares against bounds, not case values (fable-3,
2026-11-29). This compiles candidate case sets stand-alone (about 0.2 s each) and prints those whose
`cmpwi`/`cmplwi` immediates, in order, equal the target's.

usage: tools/switch_cases.py IMM [IMM ...] --cases 0,1,2,3 [--optional 4,5,6,0x25] [--bodies 0x25]
                             [--type short] [--max-extra 3]
  IMM         the target's compare immediates in order (e.g. 4 1 0 3 0x25)
  --cases     cases known to exist (they get a body)
  --optional  values that may be empty cases (each combination is tried, up to --max-extra of them)
  --bodies    optional values that also get a body when present
  --type      type of the switched value (default short; int, s8, u8 ... work)
Run from the repository root after one build (it uses build/tools and build/compilers). Prints one
line per matching case set and a final `switch_cases tried=N matches=M` line.
"""
import argparse
import itertools
import os
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "harness"))
from dh import consts  # noqa: E402

CFLAGS = ("-proc gekko -nodefaults -Cpp_exceptions off -RTTI off -fp hard -fp_contract on -O4,p -enum int "
          "-str reuse,readonly -nosyspath -use_lmw_stmw on -sdata 0 -sdata2 0 -inline noauto -pool off -lang=c")
TYPES = {"s8": "signed char", "u8": "unsigned char", "s16": "short", "u16": "unsigned short", "s32": "int",
         "u32": "unsigned int"}


def num(s):
    return int(s, 0)


def source(cases, bodies, ctype):
    src = f"extern int g(int);\nvoid f({TYPES.get(ctype, ctype)}* p) {{\n    switch (p[2]) {{\n"
    for c in cases:
        body = f"g({c}); p[2] = {c + 50};" if c in bodies else ""
        src += f"    case {c}: {body} break;\n"
    return src + "    }\n}\n"


def compares(obj):
    """Immediates of cmpwi/cmplwi (cmpi/cmpli) in .text, in order."""
    e = consts.Elf(obj)
    out = []
    for i, s in enumerate(e.sections):
        if s["name"] == ".text":
            for off in range(0, s["size"], 4):
                w = e.word(i, off)
                if w >> 26 in (10, 11):
                    imm = w & 0xFFFF
                    out.append(imm - 0x10000 if w >> 26 == 11 and imm & 0x8000 else imm)
    return out


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("target", nargs="+", type=num)
    p.add_argument("--cases", required=True)
    p.add_argument("--optional", default="")
    p.add_argument("--bodies", default="")
    p.add_argument("--type", default="short")
    p.add_argument("--max-extra", type=int, default=3)
    a = p.parse_args(argv)
    split = lambda s: [num(x) for x in s.split(",") if x.strip()]
    known, optional, extra_bodies = split(a.cases), split(a.optional), set(split(a.bodies))
    wibo = os.path.join("build", "tools", "wibo")
    mwcc = os.path.join("build", "compilers", "GC", "2.6", "mwcceppc.exe")
    if not os.path.exists(mwcc):
        sys.exit("switch_cases: run from the repository root after one build")
    tmp = tempfile.mkdtemp(prefix=".switch_cases-", dir="build")
    tried = matches = 0
    try:
        src, obj = os.path.join(tmp, "t.c"), os.path.join(tmp, "t.o")
        for k in range(0, min(a.max_extra, len(optional)) + 1):
            for extra in itertools.combinations(optional, k):
                cases = sorted(set(known) | set(extra))
                with open(src, "w") as f:
                    f.write(source(cases, set(known) | extra_bodies, a.type))
                r = subprocess.run([wibo, mwcc] + CFLAGS.split() + ["-c", src, "-o", obj], capture_output=True, text=True)
                tried += 1
                if r.returncode != 0:
                    continue
                got = compares(obj)
                if got == a.target:
                    matches += 1
                    print("cases " + ",".join(hex(c) if c > 9 else str(c) for c in cases)
                          + " bodies " + ",".join(str(c) for c in cases if c in set(known) | extra_bodies))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    print(f"switch_cases tried={tried} matches={matches}")
    return 0 if matches else 5


if __name__ == "__main__":
    sys.exit(main())
