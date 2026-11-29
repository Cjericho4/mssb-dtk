#!/usr/bin/env python3
"""Collapse known inline expansions in target asm to one marker line each (stdin -> stdout).

Used by `tools/fn_asm.sh --fold`. Folded today:
  sqrtf  the dolsqrtf inline: `frsqrte` Newton steps, then the fpclassify NaN ladder that ends
         `cmpwi rX, 0x1 / bne / lis __float_nan@ha / lfs fR, __float_nan@l(...)`.
The marker keeps what matters for matching: input and result registers, every register used
inside (register allocation clues), labels inside (other code branches to them) and the line
count. Anything that does not fit the pattern exactly is printed unchanged.
"""
import re
import sys

REG = re.compile(r"\b[rf]\d+\b")
LABEL = re.compile(r"^(\.L_\w+):")


def _regs(block):
    found = set()
    for line in block:
        if LABEL.match(line.strip()):
            continue
        found.update(REG.findall(line))
    return ",".join(sorted(found, key=lambda r: (r[0], int(r[1:]))))


def _sqrt_end(lines, i):
    """Index of the closing `lfs fR, __float_nan@l` of the sqrtf inline starting at i, or None."""
    for j in range(i + 1, min(i + 90, len(lines))):
        if re.search(r"\blfs f\d+, __float_nan@l\(", lines[j]):
            window = " ".join(lines[max(i, j - 4):j])
            if re.search(r"\bcmpwi r\d+, 0x1\b", window) and re.search(r"\bbne\b", window):
                return j
    return None


def fold(lines):
    out = []
    i = 0
    while i < len(lines):
        m = re.search(r"\bfrsqrte (f\d+), (f\d+)", lines[i])
        j = _sqrt_end(lines, i) if m else None
        if j is None:
            out.append(lines[i])
            i += 1
            continue
        block = lines[i:j + 1]
        result = re.search(r"lfs (f\d+),", lines[j]).group(1)
        rest = " ".join(lines[:i] + lines[j + 1:])
        labels = [LABEL.match(l.strip()).group(1) for l in block if LABEL.match(l.strip())]
        entered = [l for l in labels if re.search(re.escape(l) + r"\b", rest)]  # branched to from outside
        slots = sorted(set(re.findall(r"(0x[0-9a-f]+)\(r1\)", " ".join(block))))
        out.append(f"\t# FOLDED sqrtf: {result} = sqrtf({m.group(2)}); {len(block)} lines; regs {_regs(block)}"
                   + (f"; stack {' '.join(slots)}(r1)" if slots else "")
                   + (f"; entered at {' '.join(entered)}" if entered else ""))
        i = j + 1
    return out


def main():
    lines = sys.stdin.read().splitlines()
    print("\n".join(fold(lines)))


if __name__ == "__main__":
    main()
