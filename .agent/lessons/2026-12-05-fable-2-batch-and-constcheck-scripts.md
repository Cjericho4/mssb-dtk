# Two scripts used in the 2026-12-05 run (fable-2)

Both are scratch tools, kept here so the next run does not rewrite them. Copy them out of this file.

## bt.py: batch candidates in one compile

Run from the unit's worktree after one `dh check` (the target asm must exist):
`BT_UNIT=game/rep_AC8 BT_SCRATCH=<dir> python3 bt.py <target_fn> <cands.c> [top_n]`.
`cands.c` defines `v0..vN` (each with a prototype); it is appended to a copy of the unit source, compiled
once with the unit's flags, disassembled with dtk and every `vN` is diffed against the target function
(labels and rodata / `@NNN` names normalised). Prints the best candidates with their differing lines.
Counts are unified-diff lines, so about twice `dh check`'s number. 1,440 variants of a 0x350-byte function
took 6 seconds. Confirm the winner in place with `dh check`.

```python
#!/usr/bin/env python3
"""usage: bt.py <target_fn> <cands.c>   -- cands.c defines v0..vN (appended to unit source)."""
import sys, re, subprocess, os
W=os.getcwd()  # run from the unit's worktree
S=os.environ.get('BT_SCRATCH','/tmp')
fn, cand = sys.argv[1], sys.argv[2]
UNIT=os.environ.get('BT_UNIT','game/sta_c5')  # e.g. game/rep_AC8
src=open(W+'/src/'+UNIT+'.c').read()+'\n'+open(cand).read()
open(S+'/_bt.c','w').write(src)
cflags='-proc gekko -nodefaults -Cpp_exceptions off -RTTI off -fp hard -fp_contract on -O4,p -maxerrors 1 -enum int -inline auto -str reuse,readonly -nosyspath -use_lmw_stmw on -sdata 8 -sdata2 8 -DVERNUM=0 -i include -i include/stl -DNDEBUG=1 -sdata 0 -sdata2 0 -O4,p -sym on -inline noauto -pool off -requireprotos -lang=c'
try:
    r=subprocess.run(['build/tools/wibo','build/tools/sjiswrap.exe','build/compilers/GC/2.6/mwcceppc.exe']+cflags.split()+['-c',S+'/_bt.c','-o',S+'/t.o'],cwd=W,capture_output=True,text=True)
finally:
    pass
if r.returncode: print(r.stdout[-3000:],r.stderr[-2000:]); sys.exit(1)
subprocess.run([W+'/build/tools/dtk','elf','disasm',S+'/t.o',S+'/t.s'],check=True)
def funcs(path):
    out={};cur=None
    for l in open(path):
        m=re.match(r'\.fn (\S+),',l)
        if m: cur=m.group(1);out[cur]=[];continue
        if l.startswith('.endfn'): cur=None;continue
        if cur is not None:
            l=re.sub(r'/\*.*?\*/','',l).strip()
            if not l or l.endswith(':'): continue
            l=re.sub(r'\.L_[0-9A-Fa-f]+','L',l)
            l=l.replace('"','');l=re.sub(r'(lbl_3_rodata_[0-9A-F]+|@\d+|lbl_3_data_[0-9A-F]+|\.\.\.[a-z0-9.]+)','SYM',l)
            out[cur].append(l)
    return out
T=funcs(W+"/build/GYQE01/game/asm/"+UNIT+".s"); t=T[fn]
m=funcs(S+'/t.s')
import difflib
res=[]
for k,v in m.items():
    if not re.fullmatch(r"v\d+|fadeNear|findEntry",k): continue
    d=[x for x in difflib.unified_diff(t,v,lineterm='',n=0) if x[0] in '+-' and not x.startswith(('+++','---'))]
    res.append((len(d),k,d))
res.sort()
for n,k,d in res[:int(sys.argv[3]) if len(sys.argv)>3 else 6]:
    print(k,n)
    if n and n<=400: print('\n'.join('   '+x for x in d))
```

## constcheck.py: compare float / data constants of matched functions

`dh check` does not compare constant values. After a build:
`build/tools/dtk elf disasm build/GYQE01/src/game/<unit>.o mine.s` and
`python3 constcheck.py build/GYQE01/game/asm/game/<unit>.s mine.s fn_a fn_b ...`.
It prints the pairs whose data lines differ textually; the target prints `.float 0.5` where the object
prints `.4byte 0x3F000000`, so read the pairs (a wrong literal shows as a value that does not correspond).
A row that is not printed is byte-identical.

```python
import re,sys,struct
def parse(path):
    fns={};objs={};cur=None;curo=None
    for l in open(path):
        m=re.match(r'\.fn ("?[^,"]+"?),',l)
        if m: cur=m.group(1).strip('"');fns[cur]=[];continue
        if l.startswith('.endfn'): cur=None;continue
        m=re.match(r'\.obj ("?[^,"]+"?),',l)
        if m: curo=m.group(1).strip('"');objs[curo]=[];continue
        if l.startswith('.endobj'): curo=None;continue
        if cur is not None:
            for r in re.findall(r'("?(?:lbl_3_rodata_[0-9A-F]+|@\d+)"?)@(?:ha|l)',l):
                r=r.strip('"')
                if not fns[cur] or fns[cur][-1]!=r: fns[cur].append(r)
        if curo is not None:
            l2=re.sub(r'/\*.*?\*/','',l).strip()
            if l2: objs[curo].append(l2)
    return fns,objs
tf,to=parse(sys.argv[1]); sys.argv.pop(1)  # target .s first
mf,mo=parse(sys.argv[1])
bad=0
for fn in sys.argv[2:]:
    a=[tuple(to.get(x,['?'])) for x in tf[fn]]
    b=[tuple(mo.get(x,['?'])) for x in mf[fn]]
    # dedupe consecutive handled; compare
    if a!=b:
        bad+=1
        print('DIFF',fn)
        for i,(x,y) in enumerate(zip(a,b)):
            if x!=y: print('   ',tf[fn][i],x,'|',mf[fn][i],y)
        if len(a)!=len(b): print('    len',len(a),len(b))
    else: print('ok',fn,len(a))
```
