"""dh try (dh/trial.py): candidate parsing, in-place replacement and the compile command taken from
build.ninja. Compiling needs the real toolchain, so these tests cover everything around it."""
import os
import shutil
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))

from dh import common, trial  # noqa: E402

SRC = """#include "x.h"

void fn_b(void);

// summary
void fn_a(s32* count) {
    if (*count) {
        fn_b();
    }
}

static inline s32 fn_b_helper(s32 x) { return x; }

void fn_b(void) {
    return;
}
"""

NINJA = """rule mwcc_sjis
  command = build/tools/wibo build/tools/sjiswrap.exe $
      build/compilers/$mw_version/mwcceppc.exe $cflags -MMD -c $in -o $
      $basedir && $python tools/transform_dep.py $basefile.d $basefile.d
  description = MWCC $out

build build/GYQE01/src/game/x.o: mwcc_sjis src/game/x.c | $
    build/compilers build/tools/wibo || pre-compile
  mw_version = GC/2.6
  cflags = -proc gekko -O4,p -i include $
      -inline noauto -lang=c
  basedir = build/GYQE01/src/game
"""


class TestTrial(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp()

    def tearDown(self):
        shutil.rmtree(self.tmp, ignore_errors=True)

    def test_definition_not_prototype(self):
        a, b = trial.find_definition(SRC, "fn_b")
        self.assertEqual(SRC[a:b], "void fn_b(void) {\n    return;\n}\n")
        a, b = trial.find_definition(SRC, "fn_a")
        self.assertTrue(SRC[a:b].startswith("void fn_a(s32* count) {") and SRC[a:b].endswith("    }\n}\n"))
        with self.assertRaises(common.DhError):
            trial.find_definition(SRC, "fn_missing")

    def test_candidate_file_directory_and_generator(self):
        p = os.path.join(self.tmp, "c.c")
        open(p, "w").write("void fn_b(void) { }\n==== second\nvoid fn_b(void) { return; }\n====\nvoid fn_b(void) {}\n")
        self.assertEqual([lab for lab, _ in trial.load_candidates(p, "")], ["0", "second", "2"])
        d = os.path.join(self.tmp, "dir")
        os.mkdir(d)
        for n in ("b.c", "a.c", "notes.txt"):
            open(os.path.join(d, n), "w").write("void fn_b(void) {}\n")
        self.assertEqual([lab for lab, _ in trial.load_candidates(d, "")], ["a.c", "b.c"])
        g = os.path.join(self.tmp, "gen.py")
        open(g, "w").write("def gen(body):\n    yield 'same', body\n    yield 'empty', body.replace('return;', '')\n")
        got = trial.load_candidates(g, "void fn_b(void) {\n    return;\n}\n")
        self.assertEqual([lab for lab, _ in got], ["same", "empty"])

    def test_permutations_of_marked_lines(self):
        txt = "void f(void) {\n    //PERM_BEGIN\n    s32 a;\n    s32 b;\n    s32 c;\n    //PERM_END\n}\n"
        got = trial.permutations([("x", txt)], 720)
        self.assertEqual(len(got), 6)
        self.assertEqual(got[0], ("x", txt.replace("    //PERM_BEGIN\n", "").replace("    //PERM_END\n", "")))
        self.assertEqual(len({t for _, t in got}), 6)
        self.assertEqual(len(trial.permutations([("x", txt)], 4)), 4)
        self.assertEqual(trial.permutations([("y", "void g(void) {}\n")], 10), [("y", "void g(void) {}\n")])

    def test_compile_command_from_build_ninja(self):
        open(os.path.join(self.tmp, "build.ninja"), "w").write(NINJA)
        args, src = trial.ninja_command(self.tmp, "build/GYQE01/src/game/x.o")
        self.assertEqual(src, "src/game/x.c")
        self.assertEqual(args, ["build/tools/wibo", "build/tools/sjiswrap.exe", "build/compilers/GC/2.6/mwcceppc.exe",
                                "-proc", "gekko", "-O4,p", "-i", "include", "-inline", "noauto", "-lang=c", "-c", "$in"])
        with self.assertRaises(common.DhError):
            trial.ninja_command(self.tmp, "build/GYQE01/src/game/y.o")


class TestPutStub(unittest.TestCase):
    """tools/put_stub.py replaces typed stubs too (issue 20261204T235445)."""

    def test_typed_and_void_stubs(self):
        import importlib.util
        spec = importlib.util.spec_from_file_location(
            "put_stub", os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(HERE))), "tools", "put_stub.py"))
        ps = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(ps)
        src = "void fn_a(void) {\n    return;\n}\n\ns32 fn_b(Obj* obj, s32 i) {\n    return 0;\n}\n\nvoid fn_c(s32 x) {}\n"
        out = ps.replace_stub(src, "fn_b", "s32 fn_b(Obj* obj, s32 i) {\n    return obj->v[i];\n}\n")
        self.assertIn("return obj->v[i];", out)
        self.assertIn("void fn_a(void) {\n    return;\n}", out)
        out = ps.replace_stub(out, "fn_c", "void fn_c(s32 x) {\n    g = x;\n}")
        self.assertIn("g = x;", out)
        with self.assertRaises(SystemExit):
            ps.replace_stub(out, "fn_c", "x")  # no longer a stub
        self.assertEqual(ps.replace_proto("void fn_b(void);\n", "fn_b", "s32 fn_b(Obj* obj, s32 i);"),
                         "s32 fn_b(Obj* obj, s32 i);\n")


if __name__ == "__main__":
    unittest.main()
