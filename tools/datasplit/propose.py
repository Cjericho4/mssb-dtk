#!/usr/bin/env python3
"""Propose per-unit data ranges for DOL gap_ units inside the auto (unsplit) data chunks.
Owner of a symbol = the single unit whose code references it (data-only refs inherit the
owner of the referencing data object). A unit's range runs from its first owned symbol to
the next symbol owned by a different unit. Ranges must come out in the same order as .text."""
import os
OUT = os.environ.get("DATASPLIT_DIR", ".scratch/datasplit")
os.makedirs(OUT, exist_ok=True)
import re, glob, collections, sys, json
SEC = sys.argv[1] if len(sys.argv) > 1 else ".rodata"
syms = {}
for line in open("config/GYQE01/symbols.txt"):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-Fa-f]+);", line)
    if m:
        z = re.search(r"size:0x([0-9A-Fa-f]+)", line)
        syms[m.group(1)] = (m.group(2), int(m.group(3), 16), int(z.group(1), 16) if z else 0)
units = collections.OrderedDict(); cur = None
for line in open("config/GYQE01/splits.txt"):
    if line.startswith("Sections:"): cur = None; continue
    m = re.match(r"^(\S.*):\s*$", line)
    if m: cur = m.group(1); units[cur] = {}; continue
    m = re.match(r"\s+(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line, re.I)
    if m and cur: units[cur][m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
text = sorted((s[".text"][0], s[".text"][1], u) for u, s in units.items() if ".text" in s)
rank = {u: i for i, (_, _, u) in enumerate(text)}
def unit_of(a):
    for x, y, u in text:
        if x <= a < y: return u
def split_owner(a):
    for u, s in units.items():
        if SEC in s and s[SEC][0] <= a < s[SEC][1]: return u
refs = collections.defaultdict(set); dref = collections.defaultdict(set)
for f in glob.glob("build/GYQE01/asm/**/*.s", recursive=True):
    fn = None; obj = None
    for line in open(f, errors="ignore"):
        m = re.match(r"\.fn (\S+),", line)
        if m: fn = m.group(1); obj = None; continue
        m = re.match(r"\.obj (\S+),", line)
        if m: obj = m.group(1); fn = None; continue
        if line.startswith((".endfn", ".endobj")): fn = obj = None; continue
        if fn and fn in syms:
            for s in re.findall(r"\b([A-Za-z_][\w]*)@(?:ha|l|sda21)\b", line):
                if s in syms: refs[s].add(unit_of(syms[fn][1]))
        if obj:
            for s in re.findall(r"\.4byte\s+([A-Za-z_][\w]*)", line):
                if s in syms: dref[s].add(obj)
# auto chunks of this section = gaps between existing splits of SEC
secsyms = sorted((a, sz, s) for s, (se, a, sz) in syms.items() if se == SEC)
def owners(s, depth=0):
    o = {u for u in refs.get(s, ()) if u}
    if depth < 3:
        for d in dref.get(s, ()):
            o |= owners(d, depth + 1)
    return o
seq = []
for a, sz, s in secsyms:
    if split_owner(a): continue
    o = owners(s)
    seq.append((a, sz, s, o))
# walk in address order, assign owner, mark ambiguity
out = []; runs = []
for a, sz, s, o in seq:
    gap = {u for u in o if "/gap_" in u or u.startswith("Unknown/")}
    own = next(iter(gap)) if len(gap) == 1 and len(o) == 1 else None
    tag = own if own else ("SHARED:" + ",".join(sorted(x.split("/")[-1] for x in o)) if o else "UNREF")
    if runs and runs[-1][0] == tag: runs[-1][2] = a + sz; runs[-1][3].append(s)
    else: runs.append([tag, a, a + sz, [s]])
# collapse UNREF runs into the preceding owner (padding / unreferenced strings of the same file)
merged = []
for r in runs:
    if r[0] == "UNREF" and merged and not merged[-1][0].startswith("SHARED"):
        merged[-1][2] = r[2]; merged[-1][3] += r[3]; continue
    if merged and merged[-1][0] == r[0]:
        merged[-1][2] = r[2]; merged[-1][3] += r[3]; continue
    merged.append(r)
last = -1; bad = 0
for tag, a, b, ss in merged:
    note = ""
    if tag in rank:
        if rank[tag] < last: note = "  <-- ORDER"; bad += 1
        last = max(last, rank[tag])
    print(f"0x{a:08X}-0x{b:08X} {len(ss):4} syms  {tag.split('/')[-1] if not tag.startswith('SHARED') else tag[:90]}{note}")
print("order violations:", bad)
json.dump(merged, open(f"{OUT}/runs{SEC}.json", "w"))
