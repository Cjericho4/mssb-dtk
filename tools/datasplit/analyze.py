#!/usr/bin/env python3
"""Map DOL data references per split unit and check whether per-unit data ranges
follow the same order as the units' .text (the condition for a valid dtk split)."""
import os
OUT = os.environ.get("DATASPLIT_DIR", ".scratch/datasplit")
os.makedirs(OUT, exist_ok=True)
import re, glob, os, sys, json, collections

ROOT = sys.argv[1] if len(sys.argv) > 1 else "."
os.chdir(ROOT)
DATA_SECS = [".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2"]

# symbols: name -> (section, addr, size)
syms = {}
for line in open("config/GYQE01/symbols.txt"):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-Fa-f]+);", line)
    if m:
        z = re.search(r"size:0x([0-9A-Fa-f]+)", line)
        syms[m.group(1)] = (m.group(2), int(m.group(3), 16), int(z.group(1), 16) if z else 0)

# splits: unit -> {section: (start, end)}, preserving order
units = collections.OrderedDict()
cur = None
for line in open("config/GYQE01/splits.txt"):
    if line.startswith("Sections:"):
        cur = None; continue
    m = re.match(r"^(\S.*):\s*$", line)
    if m:
        cur = m.group(1); units[cur] = {}; continue
    m = re.match(r"\s+(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line, re.I)
    if m and cur:
        units[cur][m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))

text_owner = []  # (start, end, unit)
for u, s in units.items():
    if ".text" in s:
        text_owner.append((s[".text"][0], s[".text"][1], u))
text_owner.sort()

def owner_of_text(addr):
    for a, b, u in text_owner:
        if a <= addr < b:
            return u
    return None

def data_owner(addr, sec):
    for u, s in units.items():
        if sec in s and s[sec][0] <= addr < s[sec][1]:
            return u
    return None

# references: scan every DOL asm file for functions and their symbol refs
refs = collections.defaultdict(lambda: collections.defaultdict(set))  # unit -> sec -> {sym}
fn_refs = collections.defaultdict(set)
for f in glob.glob("build/GYQE01/asm/**/*.s", recursive=True):
    fn = None
    for line in open(f, errors="ignore"):
        m = re.match(r"\.fn (\S+),", line)
        if m:
            fn = m.group(1); continue
        if line.startswith(".endfn"):
            fn = None; continue
        if fn is None:
            continue
        for s in re.findall(r"\b([A-Za-z_@$.][\w@$.]*)@(?:ha|h|l|sda21)\b", line) + \
                 re.findall(r"\b(?:bl|b)\s+([A-Za-z_][\w@$.]*)", line):
            if s in syms and syms[s][0] in DATA_SECS:
                fn_refs[fn].add(s)
# attach functions to units by address
for fn, ss in fn_refs.items():
    if fn not in syms:
        continue
    u = owner_of_text(syms[fn][1])
    if not u:
        continue
    for s in ss:
        refs[u][syms[s][0]].add(s)

# users per data symbol (which units reference it)
users = collections.defaultdict(set)
for u, secs in refs.items():
    for sec, ss in secs.items():
        for s in ss:
            users[s].add(u)

order = [u for _, _, u in text_owner]
rows = []
for u in order:
    if not u.startswith("Unknown/gap_"):
        continue
    for sec in DATA_SECS:
        ss = refs[u].get(sec, set())
        if not ss:
            continue
        excl = sorted(syms[s][1] for s in ss if users[s] == {u} and data_owner(syms[s][1], sec) is None)
        shared = sorted(s for s in ss if len(users[s]) > 1)
        owned_elsewhere = sorted(s for s in ss if data_owner(syms[s][1], sec) not in (None,))
        rows.append(dict(unit=u, sec=sec, n=len(ss), excl=len(excl),
                         lo=min(excl) if excl else None,
                         hi=max(syms[s][1] + max(syms[s][2], 1) for s in ss if users[s] == {u} and data_owner(syms[s][1], sec) is None) if excl else None,
                         shared=len(shared), split_elsewhere=len(owned_elsewhere)))

json.dump(dict(rows=rows, order=order), open(os.path.join(OUT, "refs.json"), "w"), indent=1)

# ordering check per section: exclusive ranges of gap units in text order must be ascending & disjoint
print("unit                          sec      refs excl  range")
for sec in DATA_SECS:
    prev = None
    for r in [r for r in rows if r["sec"] == sec and r["excl"]]:
        flag = ""
        if prev and r["lo"] < prev["hi"]:
            flag = f"  <-- OUT OF ORDER / overlaps {prev['unit'].split('/')[-1]}"
        print(f"{r['unit'].split('/')[-1]:28} {sec:8} {r['n']:4} {r['excl']:4}  0x{r['lo']:08X}-0x{r['hi']:08X}{flag}")
        if not flag:
            prev = r
