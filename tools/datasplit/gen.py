#!/usr/bin/env python3
"""Turn ownership runs into per-unit section ranges. Position wins over references: a run that
is shared between gap units, unreferenced, or referenced by an earlier/later unit inside
another unit's block is absorbed into the block it sits in. A run owned by a non-gap unit,
or an existing split, ends the block. Prints splits.txt lines per unit and writes plan.json."""
import os
OUT = os.environ.get("DATASPLIT_DIR", ".scratch/datasplit")
os.makedirs(OUT, exist_ok=True)
import json, re, sys, collections
S = OUT
# section -> list of (lo, hi) address windows to consider
WINDOWS = {
    ".sdata2": [(0, 1 << 32)],
    ".sbss": [(0, 1 << 32)],
    ".sdata": [(0x803CB838, 1 << 32)],
    ".rodata": [(0x800E6550, 0x800E6768), (0x800E68C4, 1 << 32)],
}
units = collections.OrderedDict(); cur = None
for line in open("config/GYQE01/splits.txt"):
    if line.startswith("Sections:"): cur = None; continue
    m = re.match(r"^(\S.*):\s*$", line)
    if m: cur = m.group(1); units[cur] = {}; continue
    m = re.match(r"\s+(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line, re.I)
    if m and cur: units[cur][m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
rank = {u: i for i, u in enumerate(sorted((s[".text"][0], u) for u, s in units.items() if ".text" in s))}
rank = {u: i for i, (_, u) in enumerate(sorted((s[".text"][0], u) for u, s in units.items() if ".text" in s))}
def isgap(t): return t.startswith("Unknown/gap_")
plan = collections.defaultdict(dict)
for sec, wins in WINDOWS.items():
    runs = json.load(open(f"{S}/runs{sec}.json"))
    existing = sorted(s[sec] for s in units.values() if sec in s)
    blocks = []  # [unit, lo, hi]
    def adjacent(a):
        if not blocks or not blocks[-1][0]: return False
        end = blocks[-1][2]
        return a - end <= 0x20 and not any(end <= ea < a + 1 for ea, eb in existing)
    for tag, a, b, ss in runs:
        if blocks and blocks[-1][0] and not adjacent(a):
            blocks.append([None, a, a])
        if not any(lo <= a < hi for lo, hi in wins):
            if blocks and blocks[-1][0]: blocks.append([None, a, b])
            continue
        if isgap(tag):
            if blocks and blocks[-1][0] and (blocks[-1][0] == tag or rank[tag] < rank[blocks[-1][0]]):
                blocks[-1][2] = b  # same unit, or out-of-order outlier absorbed by position
            elif blocks and blocks[-1][0] and rank[tag] > rank[blocks[-1][0]]:
                blocks.append([tag, a, b])
            else:
                blocks.append([tag, a, b])
        elif tag == "UNREF" or (tag.startswith("SHARED:") and all(x.startswith("gap_") for x in tag[7:].split(","))):
            if blocks and blocks[-1][0]: blocks[-1][2] = b
        else:
            blocks.append([None, a, b])  # owned by a named (non-gap) unit: stop
    # extend each block to the start of the next block (padding), but never across an existing split
    for i, (u, a, b) in enumerate(blocks):
        if not u: continue
        nxt = blocks[i + 1][1] if i + 1 < len(blocks) else b
        for ea, eb in existing:
            if b <= ea < nxt: nxt = ea
        if nxt - b <= 0x20: b = nxt  # absorb alignment padding only
        b = (b + 3) & ~3 if sec != ".sbss" else b
        if u in plan and sec in plan[u]:
            continue  # unit appears twice (non-contiguous): keep the first block only
        plan[u][sec] = (a, b)
    # sanity: ranges in text order and disjoint
    prev = None
    for u in sorted([u for u in plan if sec in plan[u]], key=lambda u: rank[u]):
        a, b = plan[u][sec]
        if prev and a < prev[1]:
            print("CONFLICT", sec, u, hex(a), "overlaps", prev[0], hex(prev[1]))
        prev = (u, b)
json.dump({u: {s: list(r) for s, r in d.items()} for u, d in plan.items()}, open(f"{S}/plan.json", "w"), indent=1)
for u in sorted(plan, key=lambda u: rank[u]):
    print(u)
    for sec in [".rodata", ".sdata", ".sbss", ".sdata2"]:
        if sec in plan[u]:
            a, b = plan[u][sec]; print(f"\t{sec:11} start:0x{a:08X} end:0x{b:08X}")
