"""Read DTK switch relocations without guessing their module or target function.

load_tables(build, module) indexes one generated assembly tree. Its result can be reused
for a whole packet sweep. prepare_switch_packet returns (assembly, proof) on success or
None when an unresolved branch, ambiguous object, or invalid target prevents validation.
"""
from pathlib import Path
import re

OBJECT = re.compile(r"^\.obj\s+([\w.$]+),[^\n]*\n(.*?)^\.endobj\s+\1\b", re.M | re.S)
POINTER = re.compile(r"\.4byte\s+([\w.$]+)(?:\s*\+\s*(0x[\da-fA-F]+|\d+))?$")
INSTRUCTION = re.compile(r"^/\*\s*([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(?:[0-9A-Fa-f]{2}\s+){4}\*/\s*([.\w+-]+)\s*(.*?)\s*$")


def load_tables(build, module):
    if module not in ("main", "challenge", "menus", "game"):
        raise ValueError("Unknown game module")
    folder = Path(build) / ("" if module == "main" else module) / "asm"
    tables = {}
    for path in sorted(folder.rglob("*.s")):
        for obj in OBJECT.finditer(path.read_text(errors="replace")):
            name, body = obj.groups()
            entries = [POINTER.fullmatch(line.strip()) for line in body.splitlines() if line.strip()]
            if name in tables or len(entries) < 2 or not all(entries):
                tables[name] = None
            else:
                tables[name] = (str(path.relative_to(build)), [m.groups() for m in entries])
    return tables


def _dispatch_sources(instructions, labels):
    """Resolve lis/addi/lwzx/mtctr/bctr within a basic block. Refuse ambiguous definitions."""
    regs = {}
    ctr = None
    dispatch = []
    for address, op, arg in instructions:
        if labels[address]:
            regs.clear()
            ctr = None
        args = [part.strip() for part in arg.split(",")]
        dst = args[0]
        if op == "bctr":
            if ctr is None:
                return None
            dispatch.append((address, ctr))
        if op.startswith("b"):
            regs.clear()
            ctr = None
            continue
        if op in ("lmw", "lswi", "lswx"):
            regs.clear()
            continue
        if op == "mtctr":
            value = regs.get(dst)
            ctr = value[1] if value and value[0] == "load" else None
            continue
        if op.startswith("mtspr"):
            ctr = None
        if op.startswith(("l", "st")) and op.endswith(("u", "ux")) and len(args) > 1:
            base = args[1] if op.endswith("ux") else args[1].split("(")[-1].rstrip(")")
            regs.pop(base, None)
        if op.startswith(("st", "cmp", "mt")) or not re.fullmatch(r"r\d+", dst):
            continue
        value = None
        if op == "lis" and len(args) == 2 and args[1].endswith("@ha"):
            value = ("upper", args[1][:-3])
        elif op == "addi" and len(args) == 3 and args[1] != "r0" and args[2].endswith("@l"):
            name = args[2][:-2]
            if regs.get(args[1]) == ("upper", name):
                value = ("base", name)
        elif op == "lwzx" and len(args) == 3:
            # rA=0 is a literal zero base in this addressing form.
            sources = ([args[1]] if args[1] != "r0" else []) + [args[2]]
            bases = [regs[r] for r in sources if r in regs and regs[r][0] == "base"]
            if len(bases) == 1:
                value = ("load", bases[0][1])
        elif op == "mr" and len(args) == 2:
            value = regs.get(args[1])
        if value:
            regs[dst] = value
        else:
            regs.pop(dst, None)
    return dispatch


def prepare_switch_packet(assembly, name, address, size, tables):
    """Add only labels and data to one function. Validate every indirect switch in the packet."""
    first = re.match(r"^\.fn\s+([^,\s]+),", assembly)
    if not first or first[1] != name or not re.search(r"^\.endfn\s+"+re.escape(name)+r"\s*$",assembly,re.M):
        return None
    lines = assembly.splitlines(keepends=True)
    locations, label_addr, labels = {}, {}, {}
    instructions, pending = [], []
    for number, line in enumerate(lines):
        label = re.fullmatch(r"\s*([.$\w]+):\s*", line)
        if label:
            pending.append(label[1])
            continue
        match = INSTRUCTION.match(line)
        if not match:
            continue
        pc = int(match[1], 16)
        if pc in locations or any(lab in label_addr for lab in pending):
            return None
        for lab in pending:
            label_addr[lab] = pc
        labels[pc], pending = pending, []
        locations[pc] = number
        instructions.append((pc, match[2], match[3]))
    if not instructions or list(locations) != list(range(address, address+size, 4)):
        return None
    dispatch = _dispatch_sources(instructions, labels)
    if not dispatch:
        return None
    definitions, added, proof = [], {}, {}
    for _, symbol in dispatch:
        if symbol in proof:
            continue
        obj = tables.get(symbol)
        if obj is None:
            return None
        path, refs = obj
        entries, targets = [], []
        for referent, addend in refs:
            if referent == name:
                destination = address + int(addend or "0", 0)
            elif referent in label_addr and addend is None:
                destination = label_addr[referent]
            else:
                return None
            if destination not in locations:
                return None
            if labels[destination]:
                lab = labels[destination][0]
            else:
                lab = f".L_mssb_switch_{destination:X}"
                if lab in label_addr:
                    return None
                added[destination] = lab
            targets.append(destination)
            entries.append("\t.4byte " + lab + "\n")
        definitions.append(symbol+":\n"+"".join(entries))
        proof[symbol] = dict(source=path, targets=targets)
    for pc, lab in added.items():
        i = locations[pc]
        lines[i] = lab + ":\n" + lines[i]
    text = "".join(lines).rstrip("\n") + "\n.data\n" + "".join(definitions)
    return text, dict(tables=proof, dispatch=dispatch)
