#!/usr/bin/env python3
"""Find unmatched DOL functions whose target asm addresses several data objects from one
base register (lis/addi of symbol S, then loads at offsets past S's size): the signature
of a file-local data pool, which C can only reproduce if the data is in the same unit."""
import os
OUT = os.environ.get("DATASPLIT_DIR", ".scratch/datasplit")
os.makedirs(OUT, exist_ok=True)
import re, glob, json, collections, sys
S = OUT
matched = {f['name'] for u in json.load(open('build/GYQE01/report.json'))['units'] for f in u.get('functions', []) if f.get('fuzzy_match_percent') == 100.0}
syms = {}
for line in open('config/GYQE01/symbols.txt'):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-Fa-f]+);", line)
    if m:
        z = re.search(r"size:0x([0-9A-Fa-f]+)", line)
        syms[m.group(1)] = (m.group(2), int(m.group(3), 16), int(z.group(1), 16) if z else 0)
units = []
cur = None
for line in open('config/GYQE01/splits.txt'):
    m = re.match(r'^(\S.*):\s*$', line)
    if m: cur = m.group(1); continue
    m = re.match(r'\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', line, re.I)
    if m and cur: units.append((int(m.group(1), 16), int(m.group(2), 16), cur))
def unit_of(a):
    for s, e, u in units:
        if s <= a < e: return u
out = []
for f in glob.glob('build/GYQE01/asm/**/*.s', recursive=True):
    fn = None
    for line in open(f, errors='ignore'):
        m = re.match(r'\.fn (\S+),', line)
        if m: fn = m.group(1); base = {}; hits = collections.defaultdict(set); continue
        if line.startswith('.endfn'):
            if fn and fn not in matched and hits:
                secs = {syms[s][0] for s in hits}
                out.append(dict(fn=fn, unit=unit_of(syms[fn][1]) if fn in syms else None,
                                size=syms.get(fn, (0, 0, 0))[2], pools={s: sorted(v) for s, v in hits.items()}, secs=sorted(secs)))
            fn = None; continue
        if not fn: continue
        m = re.search(r'\*/\t(addi|ori)\s+(r\d+),\s*r\d+,\s*(\S+)@l\b', line)
        if m and m.group(3) in syms and syms[m.group(3)][0] in ('.rodata', '.data', '.bss'):
            base[m.group(2)] = m.group(3); continue
        m = re.search(r'\*/\t(l\w+|st\w+|addi)\s+(r\d+|f\d+),\s*(-?0x[0-9A-Fa-f]+|-?\d+)\((r\d+)\)', line)
        if m and m.group(4) in base:
            s = base[m.group(4)]; off = int(m.group(3), 0)
            if syms[s][2] and off >= syms[s][2]:
                hits[s].add(off)
        m = re.search(r'\*/\taddi\s+(r\d+),\s*(r\d+),\s*(-?0x[0-9A-Fa-f]+|-?\d+)$', line.strip())
        if m and m.group(2) in base:
            s = base[m.group(2)]; off = int(m.group(3), 0)
            if syms[s][2] and off >= syms[s][2]:
                hits[s].add(off)
        # a register redefined by anything else stops being a base
        m = re.search(r'\*/\t\w+\s+(r\d+),', line)
        if m and m.group(1) in base and not re.search(r'@l\b', line) and not re.search(r'\*/\t(st\w+|cmp\w*)', line):
            base.pop(m.group(1), None)
json.dump(out, open(S + '/pooled.json', 'w'), indent=1)
by = collections.Counter(o['unit'] for o in out)
print(len(out), 'unmatched DOL functions with pooled data access;', sum(o['size'] for o in out), 'bytes')
for u, n in by.most_common(40):
    fs = [o for o in out if o['unit'] == u]
    print(f"{n:3} {sum(o['size'] for o in fs):7}B {u}  secs={sorted({s for o in fs for s in o['secs']})}")
