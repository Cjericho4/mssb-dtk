"""dh asm FUNCTION: the target assembly of one function in a compact form, written to a file.

One line per basic block (`.L_1D4B0: lis r3, ...; addi r5, ...; bne .L_1D50C`), address comments
dropped, and `case 0,4:` in front of every block a jump table of the function branches to (the
table usually sits in another data file, so this saves mapping cases by hand). Blocks also get a
`pooled:` note when a register holding a .bss/.data symbol is offset into a second pointer that is
dereferenced (the shape MWCC's data pooling of file statics produces). Runs the split step first if
this worktree has no assembly yet (a fresh `dh start`).
"""
import glob
import os
import re

from . import common

INS = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8} (?: ?[0-9A-F]{2}){4} \*/\s+(.*)$")
LABEL = re.compile(r"^(\.L_[0-9A-F]+):")
JT_REF = re.compile(r"\b(jumptable_\w+)@l")
ENTRY = re.compile(r"^\s+\.4byte\s+(\w+)(?:\+0x([0-9A-Fa-f]+))?")
ENDS_BLOCK = re.compile(r"^(?:b|bctr|blr|b\w*\s|bdnz)")
SYM_BASE = re.compile(r"^addi (r\d+), r\d+, (lbl_\w*_(?:s?bss|s?data)_\w+)@l$")
ADDI_OFF = re.compile(r"^addi (r\d+), (r\d+), (-?0x[0-9a-f]+)$")
MEM = re.compile(r"^\w+ [rf]\d+, (-?0x[0-9a-f]+)\((r\d+)\)$")


def asm_dir(root, module):
    return os.path.join(root, "build", "GYQE01", "asm") if module == "main" else \
        os.path.join(root, "build", "GYQE01", module, "asm")


def ensure_split(root):
    """Create build/GYQE01/**/asm (the split step) when this worktree has never been built."""
    if glob.glob(os.path.join(root, "build", "GYQE01", "**", "asm"), recursive=True):
        return
    env = dict(os.environ, PATH=os.pathsep.join([os.path.join(root, ".venv", "bin"), os.environ.get("PATH", "")]))
    p = common.run(["sh", "-c", "python3 configure.py >/dev/null && ninja build/GYQE01/config.json"], cwd=root,
                   check=False, env=env)
    if p.returncode != 0:
        raise common.DhError("split step failed: " + common.first_error(p.stdout or "", 3))


def find_function(root, fn):
    """(module, path of the .s file, [lines of the .fn block])."""
    for module in ("game", "menus", "challenge", "main"):
        for path in glob.glob(os.path.join(asm_dir(root, module), "**", "*.s"), recursive=True):
            with open(path, errors="replace") as f:
                text = f.read()
            m = re.search(r"^\.fn " + re.escape(fn) + r",[^\n]*\n(.*?)^\.endfn " + re.escape(fn) + r"\b", text, re.M | re.S)
            if m:
                return module, path, m.group(1).splitlines()
    raise common.DhError(f"no target assembly for {fn} (is the name right?)")


def jump_tables(root, module, names):
    """{table: [(function, offset)]} for the named tables, from any .s file of the module."""
    out = {}
    if not names:
        return out
    for path in glob.glob(os.path.join(asm_dir(root, module), "**", "*.s"), recursive=True):
        with open(path, errors="replace") as f:
            text = f.read()
        for name in names - set(out):
            m = re.search(r"^\.obj " + re.escape(name) + r",[^\n]*\n(.*?)^\.endobj", text, re.M | re.S)
            if m:
                out[name] = [(e.group(1), int(e.group(2) or "0", 16))
                             for e in (ENTRY.match(l) for l in m.group(1).splitlines()) if e]
        if len(out) == len(names):
            break
    return out


def compact(fn, lines, tables):
    """Compact text and counts: one line per basic block, `case` labels from the jump tables."""
    ins = []  # (address, label or None, text)
    pending = None
    for l in lines:
        m = LABEL.match(l)
        if m:
            pending = m.group(1)
            continue
        m = INS.match(l)
        if m:
            ins.append((int(m.group(1), 16), pending, re.sub(r"\s+", " ", m.group(2).strip())))
            pending = None
    if not ins:
        return "", 0, 0
    start = ins[0][0]
    cases = {}
    for entries in tables.values():
        for k, (owner, off) in enumerate(entries):
            if owner == fn:
                cases.setdefault(start + off, []).append(k)
    bases, out, block, nblocks = {}, [], [], 0

    def flush():
        nonlocal block, nblocks
        if block:
            out.append(" ".join(block[:1]) + " " + "; ".join(block[1:]) if block[0].endswith(":") else "; ".join(block))
            nblocks += 1
            block = []

    for i, (addr, label, text) in enumerate(ins):
        if label or addr in cases:
            flush()
            head = []
            if addr in cases:
                head.append("case " + ",".join(map(str, cases[addr])))
            head.append(label or f".L_{addr:08X}")
            block.append(" ".join(head) + ":")
        note = ""
        m = SYM_BASE.match(text)
        if m:
            bases[m.group(1)] = m.group(2)
        else:
            m = ADDI_OFF.match(text)
            if m and m.group(2) in bases and any(
                    (mm := MEM.match(t)) and mm.group(2) == m.group(1) for _, _, t in ins[i + 1:i + 12]):
                note = f" /* pooled: {bases[m.group(2)]}+{m.group(3)} */"
            if text.startswith("bl "):
                for r in ["r0"] + [f"r{k}" for k in range(3, 13)]:
                    bases.pop(r, None)  # volatile registers do not survive a call
            dest = text.split()[1].rstrip(",") if text.split()[1:] else ""
            if dest in bases and not text.startswith(("st", "cmp")):
                bases.pop(dest, None)  # the register was overwritten
        block.append(text + note)
        if ENDS_BLOCK.match(text):
            flush()
    flush()
    return "\n".join(out) + "\n", nblocks, len(cases)


def run(state, root, fn):
    ensure_split(root)
    module, path, lines = find_function(root, fn)
    names = {m.group(1) for l in lines for m in [JT_REF.search(l)] if m}
    tables = jump_tables(root, module, names)
    text, blocks, ncases = compact(fn, lines, tables)
    out_dir = os.path.join(state, "asm")
    os.makedirs(out_dir, exist_ok=True)
    out = os.path.join(out_dir, re.sub(r"[^\w.-]", "_", fn) + ".txt")
    with open(out, "w") as f:
        f.write(f"# {fn} from {os.path.relpath(path, root)}; one basic block per line\n" + text)
    pooled = text.count("/* pooled:")
    return {"function": fn, "blocks": blocks, "instructions": sum(1 for l in lines if INS.match(l)),
            "jumptables": len(tables) or None, "case_targets": ncases or None, "pooled": pooled or None, "file": out}


def unit_asm(root, unit):
    """Path of a unit's target .s (module/stem from the unit name), or None if not split yet."""
    module, _, stem = unit.partition("/")
    path = os.path.join(asm_dir(root, module), stem + ".s")
    return path if os.path.exists(path) else None


def pooled_functions(root, unit):
    """Names of the unit's functions whose target asm shows a pooled-statics base (see compact)."""
    path = unit_asm(root, unit)
    if not path:
        return set()
    with open(path, errors="replace") as f:
        text = f.read()
    out = set()
    for m in re.finditer(r"^\.fn (\w+),[^\n]*\n(.*?)^\.endfn", text, re.M | re.S):
        if "/* pooled:" in compact(m.group(1), m.group(2).splitlines(), {})[0]:
            out.add(m.group(1))
    return out
