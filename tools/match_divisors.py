#!/usr/bin/env python3
"""Compare the integer divisions in unmatched functions with the target's.

MWCC turns `x / 7` into a multiply by a "magic number" and a shift, so the
divisor survives in the target's code even when nothing else matches yet. This
decodes it on both sides and lists the functions whose divisions differ, which
means the draft's arithmetic is wrong, whatever its registers look like.

    python tools/match_divisors.py [UNIT] [--function NAME] [--all]

    UNIT        objdiff unit name or part of one (default: every unit with source)
    --function  only this function
    --all       list every unmatched function that divides, not only the
                ones that differ

Reads the built objects and build/GYQE01/report.json; run ninja first.

Output: `/7 s` is a signed division by 7, `/7 u` an unsigned one, `/var` a real
divide instruction by a variable. MWCC folds a shift into the divisor, so a
divisor can be off by a power of two: OS_TIMER_CLOCK / 125000 shows as
`/125000 u` after a separate `srwi 2`. Divisions by a power of two are plain
shifts and are not listed. `magic 0x...` is a division whose final shift was
merged into another instruction (0x80808081 is usually /255). Counts that are a
multiple of the target's usually mean one side unrolled the loop.
"""

import argparse
import collections
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build/GYQE01/report.json"
# How far after the multiply the shift may be scheduled.
WINDOW = 60
# An undecoded constant below this is a 64-bit multiply (ticks * 1000000), not a division.
MIN_MAGIC = 0x10000000


def objdump_path():
    for name in ("powerpc-eabi-objdump", "powerpc-eabi-objdump.exe"):
        path = ROOT / "build/binutils" / name
        if path.exists():
            return path
    sys.exit("build/binutils/powerpc-eabi-objdump not found; run ninja first")


def disassemble(obj):
    """{function: [(opcode, [operands])]}"""
    out = subprocess.run(
        [objdump_path(), "-d", "-M", "gekko", obj],
        capture_output=True, text=True, check=True, cwd=ROOT,
    ).stdout
    functions = {}
    code = None
    for line in out.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.+)>:", line)
        if m:
            code = functions.setdefault(m[1], [])
            continue
        m = re.match(r"\s*[0-9a-f]+:\t[0-9a-f ]+\t(\S+)\s*([^\s<]*)", line)
        if m and code is not None:
            code.append((m[1].rstrip("."), m[2].split(",")))
    return functions


def right_shift(op, args):
    """(source register, amount) if the instruction is a plain right shift."""
    if op in ("srwi", "srawi"):
        return args[1], int(args[2], 0)
    if op == "rlwinm" and int(args[4]) == 31 and int(args[2]) == 32 - int(args[3]):
        return args[1], int(args[3])
    return None


def divisor(code, at, magic, signed):
    """Decode the divisor of the mulhw/mulhwu at index `at`, or None."""
    reg = code[at][1][0]
    scale = magic
    shift = 0
    for op, args in code[at + 1 : at + 1 + WINDOW]:
        if op == "b" or op == "blr":
            break
        shifted = right_shift(op, args)
        if shifted and shifted[0] == reg:
            # The sign-bit extract of a signed divide, not the quotient shift.
            if signed and shifted[1] == 31:
                break
            shift += shifted[1]
            if scale == magic or signed:
                break
            # 33-bit magic: this was the `>> 1`; the final shift follows.
            if shift > 1:
                break
            reg = args[0]
        elif op == "subf" and not signed and args[1] == reg:
            # 33-bit magic: ((x - q) >> 1) + q.
            scale = magic + (1 << 32)
            reg = args[0]
        elif op == "add" and reg in args[1:] and (signed or scale != magic):
            reg = args[0]
        elif args and args[0] == reg and not op.startswith(("st", "cmp")):
            break
    # A magic number is 2^(32 + shift) / divisor, rounded up.
    power = 1 << (32 + shift)
    nearest = round(power / scale)
    if nearest < 3 or not 0 < scale * nearest - power <= nearest:
        return None
    return nearest


def divisions(code):
    """Counter of the divisions in one function, as display strings."""
    found = collections.Counter()
    constants = {}
    for i, (op, args) in enumerate(code):
        if op in ("divw", "divwu"):
            found["/var " + ("u" if op == "divwu" else "s")] += 1
        elif op in ("mulhw", "mulhwu"):
            signed = op == "mulhw"
            magic = next((constants[r] for r in args[1:] if constants.get(r, 0) & 0xFFFF), None)
            # Without a constant this is the high half of a 64-bit multiply.
            if magic is not None:
                value = divisor(code, i, magic, signed)
                if value:
                    found[f"/{value} {'s' if signed else 'u'}"] += 1
                elif magic >= MIN_MAGIC:
                    found[f"magic 0x{magic:08X} {'s' if signed else 'u'}"] += 1
        if op == "lis":
            try:
                constants[args[0]] = (int(args[1], 0) & 0xFFFF) << 16
            except ValueError:
                constants.pop(args[0], None)
        elif op in ("addi", "subi") and args[1] in constants:
            low = int(args[2], 0)
            constants[args[0]] = (constants[args[1]] + (low if op == "addi" else -low)) & 0xFFFFFFFF
        elif args and not op.startswith(("st", "cmp", "b")):
            constants.pop(args[0], None)
    return found


def show(counter):
    return ", ".join(f"{k} x{n}" if n > 1 else k for k, n in sorted(counter.items())) or "-"


def main():
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("unit", nargs="?", default="")
    parser.add_argument("--function")
    parser.add_argument("--all", action="store_true")
    args = parser.parse_args()

    paths = {u["name"]: u for u in json.loads((ROOT / "objdiff.json").read_text())["units"]}
    checked = 0
    rows = []
    for unit in json.loads(REPORT.read_text())["units"]:
        name = unit["name"]
        if args.unit not in name or not unit.get("metadata", {}).get("source_path"):
            continue
        todo = [
            f for f in unit.get("functions", [])
            if (f["name"] == args.function if args.function else f.get("fuzzy_match_percent", 0) < 100)
        ]
        target = paths.get(name, {}).get("target_path")
        ours = paths.get(name, {}).get("base_path")
        if not todo or not target or not ours:
            continue
        if not (ROOT / target).exists() or not (ROOT / ours).exists():
            continue
        target_code, our_code = disassemble(target), disassemble(ours)
        for f in todo:
            checked += 1
            want = divisions(target_code.get(f["name"], []))
            have = divisions(our_code.get(f["name"], []))
            if want != have or (want and (args.all or args.function)):
                rows.append((f.get("fuzzy_match_percent", 0), name, f["name"], want, have))

    for pct, unit, function, want, have in sorted(rows, key=lambda r: -r[0]):
        print(f"{pct:6.2f}  {unit}  {function}{'  DIFFERS' if want != have else ''}")
        print(f"        target: {show(want)}")
        print(f"        ours:   {show(have)}")
    differ = sum(want != have for *_, want, have in rows)
    print(f"{checked} function(s) checked, {differ} with different divisions")


if __name__ == "__main__":
    main()
