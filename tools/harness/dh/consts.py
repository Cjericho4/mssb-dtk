"""Relocation check: what objdiff's report does not compare.

The project's `objdiff-cli report generate` runs with functionRelocDiffs=none, so a function whose
instructions match is 100% even when a relocation points somewhere else: `lfs f1, @460@l` loading
0.0f where the target loads -5.0f from lbl_3_rodata_21E0, or a call/global at another address.
For a linked unit the SHA-1 check catches that; for every other unit nothing did. This module reads
the target and the compiled ELF objects (stdlib only) and compares, for each relocation of a
function at the same instruction offset:

  symbol    both sides name symbols listed in config/GYQE01/**/symbols.txt and their addresses
            (plus addend) differ: another global, function or table
  constant  the bytes the instruction reads (lfs 4, lfd 8, lwz 4, lhz 2, lbz 1; for an address
            taken with addi, the referenced object up to the smaller of the two sizes) differ.
            Words covered by data relocations are masked, .bss has no bytes and is skipped.

`check_function` answers for one function, `scan` for many units (the gate and `dh check --unit`
drop any function it flags from the matched set).
"""
import json
import os
import re
import struct

# primary opcode -> bytes read (loads); stores and others are compared by address only
LOAD_SIZE = {32: 4, 33: 4, 34: 1, 35: 1, 40: 2, 41: 2, 42: 2, 43: 2, 48: 4, 49: 4, 50: 8, 51: 8, 56: 8, 57: 8}
ADDR_OPS = {14}  # addi rD, rA, sym@l: the address of an object is taken
R_LO = {4, 109}  # R_PPC_ADDR16_LO, R_PPC_EMB_SDA21
R_HI = {5, 6}  # @hi/@ha halves: the paired @l relocation carries the comparison
R_BRANCH = {10, 11}  # REL24 / REL14: calls and branches, compared by address only
ADDR_COMPARE_MAX = 256
GENERATED = re.compile(r"^(?:@|\.\.\.)")  # MWCC-made names: @123, @stringBase0, ...bss.0
SYMBOL_LINE = re.compile(r"^(\S+)\s*=\s*(\.\w+):0x([0-9A-Fa-f]+);")
NOBITS = 8
SHF_EXECINSTR = 4
SHN_UNDEF = 0


class Elf:
    """Just enough of a big-endian ELF32 relocatable object: sections, symbols, relocations."""

    def __init__(self, path):
        self.path = path
        with open(path, "rb") as f:
            self.raw = raw = f.read()
        if raw[:4] != b"\x7fELF" or raw[4] != 1 or raw[5] != 2:
            raise ValueError(f"{path}: not a big-endian ELF32 object")
        shoff, = struct.unpack_from(">I", raw, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from(">HHH", raw, 0x2E)
        secs = [struct.unpack_from(">IIIIIIIIII", raw, shoff + i * shentsize) for i in range(shnum)]
        names = secs[shstrndx][4] if shnum else 0
        self.sections = []
        for s in secs:
            self.sections.append({"name": self._str(names, s[0]), "type": s[1], "flags": s[2], "offset": s[4],
                                  "size": s[5], "link": s[6], "info": s[7], "entsize": s[9]})
        self.symbols = []
        for s in self.sections:
            if s["type"] == 2:  # SHT_SYMTAB
                strtab = self.sections[s["link"]]["offset"]
                for i in range(s["size"] // 16):
                    name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", raw, s["offset"] + i * 16)
                    self.symbols.append({"name": self._str(strtab, name), "value": value, "size": size,
                                         "bind": info >> 4, "type": info & 0xF, "shndx": shndx})
                break
        self.relocs = {}  # target section index -> {offset: (type, symbol index, addend)}
        for s in self.sections:
            if s["type"] == 4:  # SHT_RELA
                rel = self.relocs.setdefault(s["info"], {})
                for i in range(s["size"] // 12):
                    off, info, addend = struct.unpack_from(">IIi", raw, s["offset"] + i * 12)
                    rel[off] = (info & 0xFF, info >> 8, addend)
        self.by_name = {}
        for i, sym in enumerate(self.symbols):
            if sym["name"] and sym["shndx"] != SHN_UNDEF:
                self.by_name.setdefault(sym["name"], i)

    def _str(self, base, off):
        end = self.raw.index(b"\0", base + off)
        return self.raw[base + off:end].decode("latin-1")

    def function(self, name):
        i = self.by_name.get(name)
        if i is None:
            return None
        s = self.symbols[i]
        return s if s["type"] == 2 else None  # STT_FUNC

    def bytes_at(self, shndx, off, n):
        """n bytes of section shndx at off with words under data relocations zeroed; None for
        .bss or anything out of range."""
        if shndx == SHN_UNDEF or shndx >= len(self.sections):
            return None
        sec = self.sections[shndx]
        if sec["type"] == NOBITS or sec["flags"] & SHF_EXECINSTR or off < 0 or off + n > sec["size"]:
            return None
        b = bytearray(self.raw[sec["offset"] + off:sec["offset"] + off + n])
        for r, (rtype, _, _) in self.relocs.get(shndx, {}).items():
            for k in range(4 if rtype in (1, 26) else 2):
                if off <= r + k < off + n:
                    b[r + k - off] = 0
        return bytes(b)

    def word(self, shndx, off):
        sec = self.sections[shndx]
        return struct.unpack_from(">I", self.raw, sec["offset"] + off)[0]


def load_symbols(config_dir):
    """name -> (module, section, address) from every symbols.txt; names listed twice map to None."""
    out = {}
    for mod in ("", "game", "menus", "challenge"):
        path = os.path.join(config_dir, mod, "symbols.txt")
        if not os.path.exists(path):
            continue
        for line in open(path):
            m = SYMBOL_LINE.match(line)
            if m:
                key = m.group(1)
                val = (mod or "main", m.group(2), int(m.group(3), 16))
                out[key] = None if key in out and out[key] != val else val
    return out


class TargetIndex:
    """Where each named symbol is defined among the target objects (for externs on either side)."""

    def __init__(self, paths, cache):
        self.paths, self.cache, self.names = paths, cache, None

    def find(self, name):
        if self.names is None:
            self.names = {}
            for p in self.paths:
                e = self.cache.get(p)
                if e is None:
                    continue
                for n, i in e.by_name.items():
                    s = e.symbols[i]
                    if s["bind"] != 0 and s["type"] != 2:  # global data
                        self.names.setdefault(n, (e, i))
        return self.names.get(name)


class ElfCache(dict):
    def get(self, path):
        if path not in self:
            try:
                self[path] = Elf(path)
            except (OSError, ValueError, struct.error, IndexError):
                self[path] = None
        return self[path]


def _resolve(elf, symi, index):
    """(elf, symbol) holding the bytes for symbol index symi of elf (an extern via the index)."""
    s = elf.symbols[symi]
    if s["shndx"] != SHN_UNDEF:
        return elf, s
    hit = index.find(s["name"]) if index else None
    if hit:
        return hit[0], hit[0].symbols[hit[1]]
    return None, None


def compare_function(target, ours, name, symbols, index):
    """Differences between the relocations of function `name` in two objects:
    [(offset, kind, target text, our text)]. Empty when they agree or the function is missing."""
    tf, of = target.function(name), ours.function(name)
    if tf is None or of is None or tf["size"] != of["size"]:
        return []
    out = []
    trel = target.relocs.get(tf["shndx"], {})
    orel = ours.relocs.get(of["shndx"], {})
    for off in range(0, tf["size"], 4):
        # a 16-bit field (@ha, @l, @sda21) is relocated at the instruction's second halfword
        t = trel.get(tf["value"] + off) or trel.get(tf["value"] + off + 2)
        o = orel.get(of["value"] + off) or orel.get(of["value"] + off + 2)
        if t is None or o is None:
            continue
        (ttype, tsi, tadd), (otype, osi, oadd) = t, o
        if ttype in R_HI and otype in R_HI:
            continue
        ts, os_ = target.symbols[tsi], ours.symbols[osi]
        tdesc = f"{ts['name']}+0x{tadd:X}" if tadd else ts["name"]
        odesc = f"{os_['name']}+0x{oadd:X}" if oadd else os_["name"]
        # a file-local symbol of ours (a static) may share its name with another unit's local in
        # symbols.txt: only globals and externs are looked up by name
        ours_named = os_["bind"] != 0 or os_["shndx"] == SHN_UNDEF
        ta, oa = symbols.get(ts["name"]), symbols.get(os_["name"]) if ours_named else None
        if ta and oa and not GENERATED.match(os_["name"]) and (ta[0], ta[1], ta[2] + tadd) != (oa[0], oa[1], oa[2] + oadd):
            out.append((off, "symbol", tdesc, odesc))
            continue
        if ttype in R_BRANCH or otype not in R_LO:
            continue
        op = ours.word(of["shndx"], of["value"] + off) >> 26
        te, tsym = _resolve(target, tsi, index)
        oe, osym = _resolve(ours, osi, index)
        if te is None or oe is None or tsym["type"] == 2 or osym["type"] == 2:
            continue  # the address of a function: code is compared by objdiff, not here
        if op in LOAD_SIZE:
            n = LOAD_SIZE[op]
        elif op in ADDR_OPS:
            n = min(max(tsym["size"] - tadd, 0), max(osym["size"] - oadd, 0), ADDR_COMPARE_MAX)
        else:
            continue
        if n <= 0:
            continue
        tb = te.bytes_at(tsym["shndx"], tsym["value"] + tadd, n)
        ob = oe.bytes_at(osym["shndx"], osym["value"] + oadd, n)
        if tb is not None and ob is not None and tb != ob:
            out.append((off, "constant", f"{tdesc}={tb.hex()}", f"{odesc}={ob.hex()}"))
    return out


class Project:
    """objdiff.json units and symbols of one checkout, with a shared object cache."""

    def __init__(self, root):
        self.root = root
        cfg = json.load(open(os.path.join(root, "objdiff.json")))
        self.units = {u["name"]: u for u in cfg.get("units", [])}
        self.symbols = load_symbols(os.path.join(root, "config", "GYQE01"))
        self.cache = ElfCache()
        self.index = TargetIndex([os.path.join(root, u["target_path"]) for u in self.units.values()
                                  if u.get("target_path")], self.cache)

    def unit_diffs(self, unit, functions):
        """{function: [differences]} for the named functions of one unit (only those that differ)."""
        u = self.units.get(unit)
        if not u or not u.get("target_path") or not u.get("base_path"):
            return {}
        t = self.cache.get(os.path.join(self.root, u["target_path"]))
        o = self.cache.get(os.path.join(self.root, u["base_path"]))
        if t is None or o is None:
            return {}
        out = {}
        for fn in functions:
            d = compare_function(t, o, fn, self.symbols, self.index)
            if d:
                out[fn] = d
        return out

    def unit_of(self, fn):
        for name, u in self.units.items():
            for key in ("target_path", "base_path"):
                p = u.get(key)
                if p:
                    e = self.cache.get(os.path.join(self.root, p))
                    if e is not None and e.function(fn) is not None:
                        return name
        return None


def scan(root, report):
    """{(unit, function): [differences]} for every function the report counts as 100%."""
    proj = Project(root)
    out = {}
    for u in report.get("units", []):
        fns = [f["name"] for f in u.get("functions", []) if f.get("fuzzy_match_percent", 0) >= 100.0]
        if fns:
            for fn, d in proj.unit_diffs(u["name"], fns).items():
                out[(u["name"], fn)] = d
    return out


def format_diffs(diffs):
    return "".join(f"0x{off:X} {kind}: target {t} | yours {y}\n" for off, kind, t, y in diffs)


def false_matches(root, report):
    """(unit, function) pairs the report counts as 100% that differ here; empty for a checkout
    without objdiff.json (the harness test fixtures)."""
    if not root or not os.path.exists(os.path.join(root, "objdiff.json")):
        return set()
    return set(scan(root, report))


def check_one(root, report, fn):
    """Differences for one function, located through the report: [] when none or not found."""
    for u in report.get("units", []):
        if any(f.get("name") == fn for f in u.get("functions", [])):
            return Project(root).unit_diffs(u["name"], [fn]).get(fn, [])
    return []
