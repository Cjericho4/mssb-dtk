"""Relocation check (dh/consts.py): objdiff's report counts a function as matched when only the data
its relocations point at differs. These tests write tiny ELF objects by hand (no compiler needed)."""
import os
import struct
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))

from dh import consts  # noqa: E402

LIS, LFS, LFD, ADDI, BL = 15 << 26, 48 << 26, 50 << 26, 14 << 26, 18 << 26
HA, LO, SDA21, REL24, ADDR32 = 6, 4, 109, 10, 1


def elf(sections, symbols, relocs):
    """sections: [(name, type, flags, bytes or size for NOBITS)]; symbols: [(name, section index or 0,
    value, size, bind, type)]; relocs: {section index: [(offset, type, symbol index (1-based), addend)]}."""
    names = [""] + [s[0] for s in sections]
    rel_secs = [(i, r) for i, r in relocs.items()]
    names += [".rela" + sections[i - 1][0] for i, _ in rel_secs] + [".symtab", ".strtab", ".shstrtab"]
    shstr = b"\0".join(n.encode() for n in names) + b"\0"
    name_off, pos = {}, 0
    for n in names:
        name_off.setdefault(n, pos)
        pos += len(n) + 1
    strtab = b"\0" + b"".join(s[0].encode() + b"\0" for s in symbols)
    sym_name_off, pos = [], 1
    for s in symbols:
        sym_name_off.append(pos)
        pos += len(s[0]) + 1
    symtab = b"\0" * 16 + b"".join(struct.pack(">IIIBBH", sym_name_off[k], s[2], s[3], (s[4] << 4) | s[5], 0, s[1])
                                   for k, s in enumerate(symbols))
    nsec = len(sections)
    symtab_idx = 1 + nsec + len(rel_secs)
    body, headers = b"", [b"\0" * 40]
    base = 0x34

    def add(name, typ, flags, data, link=0, info=0, entsize=0, size=None):
        nonlocal body
        off = base + len(body)
        if data is not None:
            body += data + b"\0" * (-len(data) % 4)
        headers.append(struct.pack(">IIIIIIIIII", name_off[name], typ, flags, 0, off,
                                   size if size is not None else len(data), link, info, 4, entsize))

    for name, typ, flags, data in sections:
        if typ == consts.NOBITS:
            add(name, typ, flags, None, size=data)
        else:
            add(name, typ, flags, data)
    for i, r in rel_secs:
        add(".rela" + sections[i - 1][0], 4, 0, b"".join(struct.pack(">IIi", o, (s << 8) | t, a) for o, t, s, a in r),
            link=symtab_idx, info=i, entsize=12)
    add(".symtab", 2, 0, symtab, link=symtab_idx + 1, entsize=16)
    add(".strtab", 3, 0, strtab)
    add(".shstrtab", 3, 0, shstr)
    shoff = base + len(body)
    ident = b"\x7fELF\x01\x02\x01" + b"\0" * 9
    hdr = ident + struct.pack(">HHIIIIIHHHHHH", 1, 20, 1, 0, 0, shoff, 0, 0x34, 0, 0, 40, len(headers), len(headers) - 1)
    return hdr + body + b"".join(headers)


def code(*words):
    return b"".join(struct.pack(">I", w) for w in words)


TEXT = code(LIS | (3 << 21), LFS | (1 << 21) | (3 << 16), LFS | (2 << 21) | (2 << 16), LFD | (3 << 21) | (3 << 16),
            ADDI | (4 << 21) | (4 << 16), ADDI | (5 << 21) | (5 << 16), ADDI | (6 << 21) | (6 << 16), BL)
SYMBOLS = {"lbl_3_rodata_0": ("game", ".rodata", 0), "fn_callee": ("game", ".text", 0x100),
           "fn_other": ("game", ".text", 0x200), "sStatic": ("game", ".bss", 0x40)}


def obj(path, names, values, string=b"abc\0", callee="fn_callee", bss_name="lbl_3_bss_0", local_static=False,
        table=b"\x11\x22\x33\x44" * 2):
    """One function `fn` reading a float (@ha/@l), an sda21 float and a double, taking the address of a
    jump table, a .bss object and a string, and calling `callee`. `names` are the four data symbols."""
    f1, f2, d = values
    rodata = struct.pack(">f", f1) + b"\0" * 4 + struct.pack(">d", d) + table + string
    sdata2 = struct.pack(">f", f2)
    sections = [(".text", 1, 6, TEXT), (".rodata", 1, 2, rodata), (".sdata2", 1, 2, sdata2), (".bss", consts.NOBITS, 3, 0x80)]
    rf, rd, rj, rs = names
    symbols = [("fn", 1, 0, len(TEXT), 1, 2), (rf, 2, 0, 4, 0, 1), (rd, 2, 8, 8, 0, 1), (rj, 2, 16, 8, 0, 1),
               (rs, 2, 24, len(string), 0, 1), ("lbl_sdata2", 3, 0, 4, 0, 1),
               (bss_name, 4, 0, 0x80, 0 if local_static else 1, 1), (callee, 0, 0, 0, 1, 2)]
    relocs = {1: [(2, HA, 2, 0), (6, LO, 2, 0), (10, SDA21, 6, 0), (14, LO, 3, 0), (18, LO, 4, 0),
                  (22, LO, 7, 0), (26, LO, 5, 0), (28, REL24, 8, 0)],
              2: [(16, ADDR32, 1, 0), (20, ADDR32, 1, 4)]}  # the jump table's two words point into fn
    with open(path, "wb") as fh:
        fh.write(elf(sections, symbols, relocs))
    return consts.Elf(path)


class TestRelocationCheck(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.n = 0
        self.target = self.make(("lbl_3_rodata_0", "lbl_3_rodata_8", "jumptable_3_rodata_10", "lbl_3_rodata_18"),
                                (-5.0, 2.0, 1.4000000000000001))

    def tearDown(self):
        self.tmp.cleanup()

    def make(self, names, values, **kw):
        self.n += 1
        return obj(os.path.join(self.tmp.name, f"o{self.n}.o"), names, values, **kw)

    def diffs(self, ours):
        return consts.compare_function(self.target, ours, "fn", SYMBOLS, None)

    def ours(self, values=(-5.0, 2.0, 1.4000000000000001), **kw):
        return self.make(("@460", "@461", "@462", "@stringBase0"), values, **kw)

    def test_same_values_under_compiler_names_agree(self):
        # jump table words under relocations, ...bss.0 against a named .bss symbol, a string pool
        self.assertEqual(self.diffs(self.ours(bss_name="...bss.0", local_static=True, table=b"\0" * 8)), [])

    def test_wrong_float_through_lis_and_l(self):
        d = self.diffs(self.ours((0.0, 2.0, 1.4000000000000001)))
        self.assertEqual([(off, kind) for off, kind, _, _ in d], [(4, "constant")])
        self.assertIn("c0a00000", d[0][2])

    def test_wrong_sda21_float(self):
        self.assertEqual([k for _, k, _, _ in self.diffs(self.ours((-5.0, 1.0, 1.4000000000000001)))], ["constant"])

    def test_double_differing_in_the_last_bit(self):
        d = self.diffs(self.ours((-5.0, 2.0, 1.4)))
        self.assertEqual([(off, kind) for off, kind, _, _ in d], [(12, "constant")])

    def test_wrong_string(self):
        self.assertEqual([k for _, k, _, _ in self.diffs(self.ours(string=b"abd\0"))], ["constant"])

    def test_call_to_another_function(self):
        d = self.diffs(self.ours(callee="fn_other"))
        self.assertEqual([(off, kind) for off, kind, _, _ in d], [(28, "symbol")])

    def test_local_static_sharing_a_listed_name(self):
        # a static named like another unit's local in symbols.txt is not looked up by name
        self.assertEqual(self.diffs(self.ours(bss_name="sStatic", local_static=True)), [])

    def test_report_without_objdiff_json_filters_nothing(self):
        self.assertEqual(consts.false_matches(self.tmp.name, {"units": []}), set())


if __name__ == "__main__":
    unittest.main()
