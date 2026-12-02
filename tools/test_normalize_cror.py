"""Run with python3 -m unittest discover -s tools -p test_normalize_cror.py."""
import os
from pathlib import Path
import struct
import subprocess
import tempfile
import unittest

from normalize_cror import normalize_cror


class TestCror(unittest.TestCase):
    def test_preserves_instruction_text_and_newlines(self):
        for alias, bit in (("lt", "0"), ("gt", "1")):
            for newline in ("\n", "\r\n", ""):
                first = "/* 00000000 000000D4  FC 01 00 40 */\tfcmpo cr0, f1, f0  # comparison\n"
                last = f"/* 00000004 000000D8  4C 41 13 82 */\tcror\teq, {alias} , eq   # eq, gt, eq{newline}"
                expected = first + last.replace(f"eq, {alias} , eq", f"2, {bit} , 2", 1)
                self.assertEqual(normalize_cror(first + last), expected)
                self.assertEqual(normalize_cror(expected), expected)

    def test_only_supported_adjacent_cr0_pair(self):
        last = "cror eq, gt, eq\n"
        for first in ("fcmpo cr1, f1, f2\n", "fcmpu cr0,f1,f2\n", "# fcmpo cr0,f1,f2\n",
                      "fcmpo cr0,f1,f2\nlabel:\n", "fcmpo cr0,f1,f2\nnop\n", "fcmpo cr0,f32,f2\n"):
            self.assertEqual(normalize_cror(first + last), first + last)
        first = "fcmpo cr0,f1,f2\n"
        for last in ("# cror eq, gt, eq\n", "cror cr1eq, lt, eq\n", "cror eq,so,eq\n", "cror 2, 1, 2\n"):
            self.assertEqual(normalize_cror(first + last), first + last)

    def test_metrowerks_emits_identical_text(self):
        root = Path(os.environ.get("MSSB_DTK_ROOT", Path(__file__).resolve().parents[1]))
        wibo = root / "build/tools/wibo"
        assembler = root / "build/compilers/GC/1.3/mwasmeppc.exe"
        if not (wibo.is_file() and assembler.is_file()):
            self.skipTest("requires the local Metrowerks tools")
        with tempfile.TemporaryDirectory() as folder:
            source = Path(folder) / "compare.s"
            output = Path(folder) / "compare.o"
            for alias, expected in (("lt", "4c401382"), ("gt", "4c411382")):
                original = f"    fcmpo cr0,f1,f0\n    cror eq,{alias},eq\n"
                for pair in (original, normalize_cror(original)):
                    source.write_text("    .text\n" + pair)
                    subprocess.run([str(wibo), str(assembler), "-proc", "gekko", "-c",
                                    str(source), "-o", str(output)], check=True)
                    elf = output.read_bytes()
                    self.assertEqual(elf[:6], b"\x7fELF\x01\x02")
                    section_table = struct.unpack_from(">I", elf, 32)[0]
                    entry_size, entries = struct.unpack_from(">HH", elf, 46)
                    sections = [struct.unpack_from(">10I", elf, section_table + i * entry_size)
                                for i in range(entries)]
                    text = [elf[s[4]:s[4]+s[5]] for s in sections if s[1] == 1 and s[2] & 4]
                    self.assertEqual(text, [bytes.fromhex("fc010040" + expected)])


if __name__ == "__main__":
    unittest.main()
