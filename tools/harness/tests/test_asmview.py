"""dh asm (dh/asmview.py): compact basic blocks, jump-table cases, and the pooled-statics hint that
`dh start` / `dh units funcs` print (issues 20261129T134222, 20261205T103156)."""
import os
import shutil
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))

from dh import asmview  # noqa: E402

UNIT = """.include "macros.inc"
.text
.fn fn_2_100, global
/* 00000100 00000200  28 00 00 02 */\tcmplwi r0, 0x2
/* 00000104 00000204  41 81 00 20 */\tbgt .L_00000124
/* 00000108 00000208  3C 60 00 00 */\tlis r3, jumptable_2_data_10@ha
/* 0000010C 0000020C  38 63 00 00 */\taddi r3, r3, jumptable_2_data_10@l
/* 00000110 00000210  4E 80 04 20 */\tbctr
/* 00000114 00000214  38 60 00 01 */\tli r3, 0x1
/* 00000118 00000218  48 00 00 10 */\tb .L_00000128
/* 0000011C 0000021C  38 60 00 02 */\tli r3, 0x2
/* 00000120 00000220  48 00 00 08 */\tb .L_00000128
.L_00000124:
/* 00000124 00000224  38 60 00 00 */\tli r3, 0x0
.L_00000128:
/* 00000128 00000228  4E 80 00 20 */\tblr
.endfn fn_2_100

.fn fn_2_12C, global
/* 0000012C 0000022C  3C 80 00 00 */\tlis r4, lbl_2_bss_40@ha
/* 00000130 00000230  3B E4 00 00 */\taddi r31, r4, lbl_2_bss_40@l
/* 00000134 00000234  38 9F 02 3C */\taddi r4, r31, 0x23c
/* 00000138 00000238  D0 3F 02 3C */\tstfs f1, 0x23c(r31)
/* 0000013C 0000023C  D0 04 00 04 */\tstfs f0, 0x4(r4)
/* 00000140 00000240  4E 80 00 20 */\tblr
.endfn fn_2_12C

.fn fn_2_144, global
/* 00000144 00000244  3C 80 00 00 */\tlis r4, g_Thing@ha
/* 00000148 00000248  3B E4 00 00 */\taddi r31, r4, g_Thing@l
/* 0000014C 0000024C  38 9F 02 3C */\taddi r4, r31, 0x23c
/* 00000150 00000250  D0 04 00 04 */\tstfs f0, 0x4(r4)
/* 00000154 00000254  4E 80 00 20 */\tblr
.endfn fn_2_144
"""

DATA = """.data
.obj jumptable_2_data_10, global
\t.4byte fn_2_100+0x14
\t.4byte fn_2_100+0x1C
\t.4byte fn_2_100+0x14
.endobj jumptable_2_data_10
"""


class TestAsmView(unittest.TestCase):
    def setUp(self):
        self.root = tempfile.mkdtemp()
        d = os.path.join(self.root, "build", "GYQE01", "menus", "asm")
        os.makedirs(os.path.join(d, "menus"))
        open(os.path.join(d, "menus", "x.s"), "w").write(UNIT)
        open(os.path.join(d, "auto_04_data.s"), "w").write(DATA)
        self.state = os.path.join(self.root, "state")

    def tearDown(self):
        shutil.rmtree(self.root, ignore_errors=True)

    def test_blocks_and_cases(self):
        r = asmview.run(self.state, self.root, "fn_2_100")
        self.assertEqual((r["blocks"], r["jumptables"], r["case_targets"]), (6, 1, 2))
        text = open(r["file"]).read().splitlines()[1:]
        self.assertEqual(text[0], "cmplwi r0, 0x2; bgt .L_00000124")
        self.assertEqual(text[2], "case 0,2 .L_00000114: li r3, 0x1; b .L_00000128")
        self.assertEqual(text[3], "case 1 .L_0000011C: li r3, 0x2; b .L_00000128")
        self.assertEqual(text[5], ".L_00000128: blr")

    def test_pooled_statics_hint_only_for_static_bases(self):
        r = asmview.run(self.state, self.root, "fn_2_12C")
        self.assertEqual(r["pooled"], 1)
        self.assertIn("addi r4, r31, 0x23c /* pooled: lbl_2_bss_40+0x23c */", open(r["file"]).read())
        self.assertEqual(asmview.pooled_functions(self.root, "menus/menus/x"), {"fn_2_12C"})
        self.assertIsNone(asmview.unit_asm(self.root, "menus/menus/missing"))


if __name__ == "__main__":
    unittest.main()
