"""python3 -m unittest discover -s tools -p test_m2c_switches.py"""
from pathlib import Path
import tempfile
import unittest
from m2c_switches import load_tables, prepare_switch_packet

def fixture():
    ops=("lis r3, jumptable_1_data_AB@ha","addi r3,r3,jumptable_1_data_AB@l",
         "slwi r4,r4,2","lwzx r5,r3,r4","mtctr r5","bctr","li r3,0","blr")
    return ".fn item, global\n"+"".join(
        f"/* {i*4:08X} {i*4:08X}  00 00 00 00 */\t{op}\n" for i,op in enumerate(ops))+".endfn item\n"

class Switches(unittest.TestCase):
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.build=Path(self.tmp.name)
        self.folder=self.build/"challenge/asm";self.folder.mkdir(parents=True)
        self.symbol="jumptable_1_data_AB"
        self.data=f".obj {self.symbol}, global\n .4byte item+0x18\n .4byte item+0x1C\n.endobj {self.symbol}\n"
        self.path=self.folder/"tables.s";self.path.write_text(self.data)

    def packet(self, body=None, module="challenge"):
        return prepare_switch_packet(body or fixture(),"item",0,32,load_tables(self.build,module))

    def test_real_addresses_and_order(self):
        code,proof=self.packet()
        self.assertEqual(proof["dispatch"],[(20,self.symbol)])
        self.assertEqual(proof["tables"][self.symbol]["targets"],[24,28])
        self.assertIn(".L_mssb_switch_18:\n/* 00000018",code)
        self.assertIn(".4byte .L_mssb_switch_18\n\t.4byte .L_mssb_switch_1C",code)

    def test_wrong_module_and_duplicate(self):
        self.assertIsNone(self.packet(module="game"))
        (self.folder/"another.s").write_text(self.data)
        self.assertIsNone(self.packet())

    def test_external_unknown_unaligned_or_nonpointer_target(self):
        for invalid in ("item+0x20","other+0x18","item+1","0x18"):
            self.path.write_text(self.data.replace("item+0x18",invalid))
            self.assertIsNone(self.packet())

    def test_dispatch_register_origin_and_range(self):
        self.assertIsNone(self.packet(fixture().replace("mtctr r5","mtctr r6")))
        self.assertIsNone(self.packet(fixture().replace("mtctr r5",".L_other:\nmtctr r5")))
        self.assertIsNone(self.packet(fixture().replace("lwzx r5,r3,r4","lwzx r5,r3,r3")))
        self.assertIsNone(self.packet(fixture().replace("0000001C","00000020")))

if __name__=="__main__":unittest.main()
