"""In-place candidates: swap each candidate into the function's real position, compile only the unit's
object (no ninja, no link; about 0.25 s per candidate for a game REL unit) and rank against the target asm.
Run from the worktree root after one normal build (needs build/GYQE01/<module>/asm/...).
usage: SCRATCH=<dir> UNIT_SRC=src/game/x.c UNIT_ASM=build/GYQE01/game/asm/game/x.s inplace_candidates.py <fn> <variants.py>
variants.py defines gen(body) -> iterable of (label, full function text); body is the current definition of <fn>.
The compiler flags below are the game REL ones from build.ninja; change them for other libraries.
The best candidate is written to $SCRATCH/batch/best.c with its diff in best.diff. Confirm a 0 with dh check."""
import sys,re,subprocess,os,difflib,importlib.util,time
S=os.environ.get('SCRATCH','/tmp')
fn=sys.argv[1]
spec=importlib.util.spec_from_file_location('v',sys.argv[2]); V=importlib.util.module_from_spec(spec); spec.loader.exec_module(V)
SRC=os.environ.get('UNIT_SRC','src/game/rep_1FD8.c')  # unit source; target asm path is derived below
src=open(SRC).read()
os.makedirs(S+'/batch',exist_ok=True)
m=re.search(r'^[A-Za-z_0-9 \*]+\b'+fn+r'\(',src,re.M)
a=m.start(); b=src.index('\n}\n',a)+3
body=src[a:b]
cmd='build/tools/wibo build/tools/sjiswrap.exe build/compilers/GC/2.6/mwcceppc.exe -proc gekko -nodefaults -Cpp_exceptions off -RTTI off -fp hard -fp_contract on -O4,p -maxerrors 1 -enum int -inline auto -str reuse,readonly -nosyspath -use_lmw_stmw on -sdata 8 -sdata2 8 -DVERNUM=0 -i include -i include/stl -DNDEBUG=1 -sdata 0 -sdata2 0 -O4,p -sym on -inline noauto -pool off -requireprotos -lang=c -c src/game/_ip_tmp.c -o '+S+'/batch/ip.o'
def blocks(path):
    d={};cur=None
    for l in open(path):
        mm=re.match(r'\.fn ([A-Za-z_0-9]+),',l)
        if mm: cur=mm.group(1); d[cur]=[]; continue
        if l.startswith('.endfn'): cur=None; continue
        if cur is not None: d[cur].append(l)
    return d
def norm(lines):
    o=[];lab={}
    for l in lines:
        l=re.sub(r'/\*.*?\*/','',l).strip()
        if not l: continue
        if l.endswith(':'): lab[l[:-1]]='L%d'%len(lab); continue
        o.append(l)
    r=[]
    for l in o:
        l=re.sub(r'\.L_[0-9A-Fa-f]+',lambda m:lab.get(m.group(0),'L?'),l)
        l=re.sub(r'"?@\d+"?|lbl_3_rodata_[0-9A-F]+','K',l)
        r.append(l)
    return r
tgt=norm(blocks(os.environ.get('UNIT_ASM','build/GYQE01/game/asm/game/rep_1FD8.s'))[fn])
res=[];t0=time.time();best=None
for lab,txt in V.gen(body):
    open('src/game/_ip_tmp.c','w').write(src[:a]+txt+src[b:])
    r=subprocess.run(cmd,shell=True,capture_output=True,text=True)
    if r.returncode: res.append((9999,lab)); continue
    subprocess.run('build/tools/dtk elf disasm %s/batch/ip.o %s/batch/ip.s'%(S,S),shell=True,check=True,capture_output=True)
    c=norm(blocks(S+'/batch/ip.s')[fn])
    sm=difflib.SequenceMatcher(None,c,tgt,autojunk=False)
    d=sum(max(i2-i1,j2-j1) for t,i1,i2,j1,j2 in sm.get_opcodes() if t!='equal')
    res.append((d,lab))
    if best is None or d<best[0]:
        best=(d,lab); open(S+'/batch/best.c','w').write(txt)
        open(S+'/batch/best.diff','w').write('\n'.join(difflib.unified_diff(tgt,c,lineterm='',n=0)))
    if d==0: break
os.remove('src/game/_ip_tmp.c')
res.sort()
for d,lab in res[:int(os.environ.get('TOP','10'))]: print(d,lab)
print('variants',len(res),'secs %.0f'%(time.time()-t0))
