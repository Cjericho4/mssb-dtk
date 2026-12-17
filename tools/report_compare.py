#!/usr/bin/env python3
"""
Compare two objdiff report.json files function by function.

Functions are keyed by module and address, so a rename or a file move is
followed rather than reported as one function missing and another new.

Usage:
    python tools/report_compare.py BEFORE.json AFTER.json            # matching work
    python tools/report_compare.py BEFORE.json AFTER.json --same     # renames, moves

Default: prints improvements and regressions, exits 1 on any regression.
--same: any score change at all, or a function missing or added, is an error
        (a rename or file move changes no code); also lists every name change.

Make a report with:
    ninja all_source progress build/GYQE01/report.json
then copy build/GYQE01/report.json somewhere before you change anything.
"""
import argparse
import json
import sys

EPS = 1e-6
TOTALS = ("fuzzy_match_percent", "matched_code", "matched_data", "matched_functions",
          "complete_code", "complete_data")


def load(path):
    with open(path, encoding="utf-8") as f:
        report = json.load(f)
    funcs = {}
    for unit in report.get("units", []):
        module = unit.get("metadata", {}).get("module_name", unit["name"].split("/")[0])
        for fn in unit.get("functions", []):
            addr = fn.get("metadata", {}).get("virtual_address", fn.get("address"))
            key = (module, int(addr)) if addr is not None else (unit["name"], fn["name"])
            funcs[key] = (unit["name"], fn["name"], float(fn.get("fuzzy_match_percent", 0)))
    return report.get("measures", {}), funcs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("before")
    ap.add_argument("after")
    ap.add_argument("--same", action="store_true", help="expect zero score change (renames, moves)")
    args = ap.parse_args()

    mb, before = load(args.before)
    ma, after = load(args.after)
    errors = 0
    improved = regressed = renamed = 0

    for key, (unit_b, name_b, pct_b) in sorted(before.items(), key=lambda kv: str(kv[0])):
        if key not in after:
            print(f"MISSING  {unit_b} {name_b}")
            errors += 1
            continue
        unit_a, name_a, pct_a = after[key]
        if (unit_a, name_a) != (unit_b, name_b):
            renamed += 1
            if args.same:
                print(f"rename   {unit_b} {name_b} -> {unit_a} {name_a}")
        if pct_a < pct_b - EPS:
            print(f"REGRESS  {unit_a} {name_a} {pct_b:.4f} -> {pct_a:.4f}")
            regressed += 1
            errors += 1
        elif pct_a > pct_b + EPS:
            print(f"{'CHANGED ' if args.same else 'improve '} {unit_a} {name_a} {pct_b:.4f} -> {pct_a:.4f}")
            improved += 1
            if args.same:
                errors += 1

    added = [v for k, v in after.items() if k not in before]
    for unit_a, name_a, pct_a in added:
        print(f"NEW      {unit_a} {name_a} {pct_a:.4f}")
    if args.same:
        errors += len(added)

    for field in TOTALS:
        if field in mb or field in ma:
            vb, va = mb.get(field), ma.get(field)
            if str(vb) != str(va):
                print(f"total    {field}: {vb} -> {va}")
                if args.same:
                    errors += 1

    print(f"\n{len(before)} functions: {improved} improved, {regressed} regressed, "
          f"{renamed} renamed or moved, {len(added)} new")
    if errors:
        print("FAIL" + (" (expected no score change)" if args.same else ""))
        return 1
    print("OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
