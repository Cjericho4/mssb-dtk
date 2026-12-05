"""Tests for dh check verdicts (build errors, strikes, stale builds, unit check) and for the tool
downloader that fresh worktrees share. Run: python3 -m unittest discover -s tools/harness/tests
-t tools/harness
"""
import importlib.util
import io
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
import unittest
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))

from dh import check, common  # noqa: E402

TOOLS = os.path.dirname(os.path.dirname(HERE))

# Real ninja output (compile command lines shortened). A full rebuild after a header edit prints
# the sta_c4.c warning block before the block that holds the error.
LOG_C = r"""[1/4] MWCC build/GYQE01/src/game/sta_c4.o
### mwcceppc.exe Compiler:
#    File: src\game\sta_c4.c
# --------------------------
#      27: void fn_3_F8454(void) {
# Warning:                       ^
#   function has no prototype
[2/4] MWCC build/GYQE01/src/game/rep_3520.o
FAILED: [code=2] build/GYQE01/src/game/rep_3520.o 
build/tools/wibo build/tools/sjiswrap.exe build/compilers/GC/2.6/mwcceppc.exe -lang=c -MMD -c src/game/rep_3520.c -o build/GYQE01/src/game
### mwcceppc.exe Compiler:
#    File: src\game\rep_3520.c
# ----------------------------
#     138: lbl_undefined_thing = 1;
#   Error: ^^^^^^^^^^^^^^^^^^^
#   undefined identifier 'lbl_undefined_thing'
#   Too many errors printed, aborting program

User break, cancelled...
ninja: build stopped: subcommand failed.
"""

# An error inside an included header: `In:` names the header, `From:` the unit being compiled.
LOG_H = r"""[1/14] MWCC build/GYQE01/src/game/sta_c6.o
FAILED: [code=2] build/GYQE01/src/game/sta_c6.o 
build/tools/wibo build/tools/sjiswrap.exe build/compilers/GC/2.6/mwcceppc.exe -lang=c -MMD -c src/game/sta_c6.c -o build/GYQE01/src/game
### mwcceppc.exe Compiler:
#      In: include\game\sta_c2.h
#    From: src\game\sta_c6.c
# --------------------------
#     276: void bad_proto(struct NotYet a, UnknownTypeX b);
#   Error:                                 ^^^^^^^^^^^^
#   illegal function definition
#   Too many errors printed, aborting program

User break, cancelled...
"""

LOG_WRAPPED = r"""### mwcceppc.exe Compiler:
#    File: src\game\sta_c4.c
# --------------------------
#      27: void fn_3_F8454(void) {
# Warning:                       ^
#   function has no prototype
### mwcceppc.exe Compiler:
#    File: src\game\sta_c2.c
# --------------------------
#    1058:     fn_3_CBF80(&p->pos);
#   Error:                       ^
#   illegal implicit conversion from 'struct Vec *' to
#   'struct VecXZ *'
#   Too many errors printed, aborting program
"""

# .git/dh/check/fn_3_141C8C.txt of 2026-12-04: one address folded into another instruction and
# the addi moved; reported kind=instructions, so no strike was ever counted.
ROWS_141C8C = """\
addi r4, r31, 0x40                            | 
lbz r0, lbl_3_data_266A4@l(r3)                | lbz r30, 0x40(r31)
lbz r30, 0x0(r4)                              | lbz r0, lbl_3_data_266A4@l(r3)
                                              | addi r3, r31, 0x40
stb r30, 0x0(r4)                              | stb r30, 0x0(r3)
stb r30, 0x2(r4)                              | stb r30, 0x2(r3)
stb r30, 0x4(r4)                              | stb r30, 0x4(r3)
stb r30, 0x6(r4)                              | stb r30, 0x6(r3)
stb r30, 0x8(r4)                              | stb r30, 0x8(r3)
stb r30, 0xa(r4)                              | stb r30, 0xa(r3)
stb r30, 0xc(r4)                              | stb r30, 0xc(r3)
stb r30, 0xe(r4)                              | stb r30, 0xe(r3)
addi r4, r4, 0x10                             | addi r3, r3, 0x10
"""


def rows(text):
    return [(t.rstrip(), y.rstrip()) for t, _, y in (l.partition(" | ") for l in text.splitlines())]


class TestBuildError(unittest.TestCase):
    def test_error_block_not_first_warning(self):
        self.assertEqual(check.compiler_error(LOG_C),
                         "src/game/rep_3520.c:138 undefined identifier 'lbl_undefined_thing'")

    def test_header_error_names_header_and_message(self):
        self.assertEqual(check.compiler_error(LOG_H), "include/game/sta_c2.h:276 illegal function definition")

    def test_wrapped_message_is_joined(self):
        self.assertEqual(check.compiler_error(LOG_WRAPPED),
                         "src/game/sta_c2.c:1058 illegal implicit conversion from 'struct Vec *' to 'struct VecXZ *'")

    def test_never_the_caret_line(self):
        odd = "### mwcceppc.exe Compiler:\n#   Error:                              ^\nFAILED: [code=2] build/x.o\n"
        self.assertEqual(check.compiler_error(odd), "FAILED build/x.o")
        for log in (LOG_C, LOG_H, LOG_WRAPPED, odd):
            self.assertNotIn("^", check.compiler_error(log))

    def test_linker_and_plain_errors(self):
        link = "### mwldeppc.exe Linker Error:\n#   undefined: 'fn_3_108854'\n#   referenced from 'x' in a.o\n"
        self.assertIn("undefined: 'fn_3_108854'", check.compiler_error(link))
        self.assertEqual(check.compiler_error("OSError: [Errno 26] Text file busy: 'build/tools/dtk'\n"),
                         "OSError: [Errno 26] Text file busy: 'build/tools/dtk'")

    def test_detail_starts_with_error_block(self):
        d = tempfile.mkdtemp()
        try:
            cfg = {"build_cmd": [sys.executable, "-c", "import sys; sys.stdout.write(sys.argv[1]); sys.exit(1)",
                                 "[1/171] MWCC a.o\n" * 100 + LOG_C], "report_path": "build/report.json"}
            r = check.run(cfg, os.path.join(d, "state"), "fn_x", d)
            self.assertEqual(r["result"], "build-error")
            self.assertTrue(r["error"].startswith("src/game/rep_3520.c:138 "), r)
            with open(r["detail"]) as f:
                head = f.read().splitlines()[:4]
            self.assertEqual(head[0], "### mwcceppc.exe Compiler:")
            self.assertIn("rep_3520.c", head[1])
        finally:
            shutil.rmtree(d)


class TestStrikes(unittest.TestCase):
    def setUp(self):
        self.d = tempfile.mkdtemp()

    def tearDown(self):
        shutil.rmtree(self.d)

    def test_new_owner_starts_at_zero(self):
        for _ in range(3):
            last = check._strikes(self.d, "f", "registers", 10, True, owner="fable-2:w/fable-2/u:1")
        self.assertEqual(last, 2)
        # another agent takes the unit over: its first verdict is not a strike, nor is its --skip-build
        self.assertEqual(check._strikes(self.d, "f", "registers", 10, False, owner="fable-1:w/fable-1/u:2"), 0)
        self.assertEqual(check._strikes(self.d, "f", "registers", 10, True, owner="fable-1:w/fable-1/u:2"), 0)
        self.assertEqual(check._strikes(self.d, "f", "registers", 10, True, owner="fable-1:w/fable-1/u:2"), 1)
        # the same agent claiming the unit again later (new claim time) also starts over
        self.assertEqual(check._strikes(self.d, "f", "registers", 10, True, owner="fable-1:w/fable-1/u:3"), 0)

    def test_history_without_owner_is_not_inherited(self):
        common.write_json(os.path.join(self.d, "f.hist"), {"kind": "registers", "best": 10, "strikes": 1})
        self.assertEqual(check._strikes(self.d, "f", "registers", 10, True, owner="a:b:1"), 0)

    def test_uncounted_checks_leave_history_alone(self):
        own = "a:b:1"
        check._strikes(self.d, "f", "schedule", 10, True, owner=own)
        check._strikes(self.d, "f", "schedule", 10, True, owner=own)
        for _ in range(70):  # a scripted search with --no-strike
            self.assertEqual(check._strikes(self.d, "f", "schedule", 12, False, owner=own), 1)
        self.assertEqual(check._strikes(self.d, "f", "schedule", 10, True, owner=own), 2)

    def test_moved_instruction_with_folded_address_is_schedule(self):
        diff, kind = check.classify_rows(rows(ROWS_141C8C))
        self.assertEqual((len(diff), kind), (13, "schedule"))
        self.assertIn(kind, check.STRIKE_KINDS)

    def test_real_differences_stay_instructions(self):
        # a wrong constant, with or without something else moved
        self.assertEqual(check.classify_rows([("li r3, 0x1", "li r3, 0x2")])[1], "instructions")
        self.assertEqual(check.classify_rows([("li r3, 0x1", "li r3, 0x2"), ("li r4, 0x1", "li r4, 0x3"),
                                              ("", "mr r5, r3"), ("mr r5, r3", "")])[1], "instructions")
        # one wrong constant or call target beside a moved instruction is still a real difference
        self.assertEqual(check.classify_rows([("li r3, 0x1", "li r3, 0x2"), ("", "mr r5, r3"), ("mr r5, r3", "")])[1],
                         "instructions")
        self.assertEqual(check.classify_rows([("bl fn_3_A", "bl fn_3_B"), ("", "mr r5, r3"), ("mr r5, r3", "")])[1],
                         "instructions")
        # other opcodes
        self.assertEqual(check.classify_rows([("addi r4, r31, 0x40", ""), ("lbz r30, 0x0(r4)", "lbz r30, 0x40(r31)"),
                                              ("", "mr r3, r4")])[1], "instructions")
        # an instruction missing on one side
        self.assertEqual(check.classify_rows([("addi r4, r31, 0x40", ""), ("stb r30, 0x0(r4)", "stb r30, 0x0(r3)")])[1],
                         "instructions")


class TestStale(unittest.TestCase):
    def setUp(self):
        self.d = tempfile.mkdtemp()
        self.cfg = {"report_path": "build/GYQE01/report.json", "build_cmd": ["true"]}
        os.makedirs(os.path.join(self.d, "build/GYQE01"))
        os.makedirs(os.path.join(self.d, "src/game"))
        self.src = os.path.join(self.d, "src/game/a.c")
        self.report = os.path.join(self.d, "build/GYQE01/report.json")
        for p in (self.src, self.report):
            with open(p, "w") as f:
                f.write("{}")
        self.t = time.time()
        os.utime(self.src, (self.t - 100, self.t - 100))
        os.utime(self.report, (self.t - 50, self.t - 50))

    def tearDown(self):
        shutil.rmtree(self.d)

    def test_fresh_build_is_not_stale(self):
        self.assertIsNone(check.stale_reason(self.cfg, self.d))
        check.record_build(self.d, True)
        self.assertIsNone(check.stale_reason(self.cfg, self.d))

    def test_failed_build_is_stale_until_a_build_succeeds(self):
        check.record_build(self.d, False)
        self.assertIn("last build failed", check.stale_reason(self.cfg, self.d))
        r = check.run(self.cfg, os.path.join(self.d, "state"), "fn_3_145EB8", self.d, skip_build=True)
        self.assertEqual((r["result"], common.EXIT[r["result"]]), ("stale", 6))
        self.assertNotIn("strikes", r)
        os.utime(self.report, (self.t + 50, self.t + 50))  # ninja run by hand succeeded later
        self.assertIsNone(check.stale_reason(self.cfg, self.d))
        check.record_build(self.d, False)
        check.record_build(self.d, True)
        self.assertIsNone(check.stale_reason(self.cfg, self.d))

    def test_source_newer_than_build_is_stale(self):
        os.utime(self.src, (self.t + 5, self.t + 5))
        self.assertIn("src/game/a.c changed", check.stale_reason(self.cfg, self.d))
        r = check.run_unit(self.cfg, os.path.join(self.d, "state"), "game/game/a", self.d, None, skip_build=True)
        self.assertEqual(r["result"], "stale")

    def test_no_build_record_gives_no_opinion(self):
        os.remove(self.report)
        self.assertIsNone(check.stale_reason(self.cfg, self.d))


class TestUnitCheck(unittest.TestCase):
    def test_lost_and_gained(self):
        d = tempfile.mkdtemp()
        try:
            def rep(pcts):
                return {"units": [{"name": "game/game/a", "functions": [
                    {"name": n, "fuzzy_match_percent": p} for n, p in pcts.items()]}]}
            cfg = {"report_path": "build/report.json",
                   "build_cmd": [sys.executable, "-c", "import json,os,sys; os.makedirs('build', exist_ok=True); "
                                 "open('build/report.json','w').write(sys.argv[1])",
                                 json.dumps(rep({"f1": 100.0, "f2": 97.5, "f3": 100.0, "f4": 10.0}))]}
            base = rep({"f1": 100.0, "f2": 100.0, "f3": 80.0, "f4": 10.0})
            r = check.run_unit(cfg, os.path.join(d, "state"), "game/game/a", d, base)
            self.assertEqual((r["result"], r["matched"], r["total"], r["lost"], r["gained"]), ("lost", 2, 4, "f2", "f3"))
            self.assertEqual(common.EXIT[r["result"]], 5)
            with open(r["detail"]) as f:
                self.assertEqual(f.readline(), "lost f2 97.5\n")
            r = check.run_unit(cfg, os.path.join(d, "state"), "game/game/a", d, rep({"f1": 100.0}), skip_build=True)
            self.assertEqual((r["result"], r["lost"], r["gained"]), ("ok", None, "f3"))
            r = check.run_unit(cfg, os.path.join(d, "state"), "game/game/zz", d, base, skip_build=True)
            self.assertEqual(r["result"], "error")
        finally:
            shutil.rmtree(d)


def load_download_tool():
    path = os.path.join(TOOLS, "download_tool.py")
    if not os.path.exists(path):
        raise unittest.SkipTest("tools/download_tool.py not in this checkout")
    spec = importlib.util.spec_from_file_location("download_tool", path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


class TestSharedTools(unittest.TestCase):
    """Worktrees link build/tools and build/compilers from the main checkout. A fresh worktree's
    ninja always runs the TOOL edges once (empty .ninja_log): that run must leave installed tools
    alone, and a real download must never open a running binary for writing."""

    def setUp(self):
        self.dt = load_download_tool()
        self.tmp = tempfile.mkdtemp()
        self.shared = os.path.join(self.tmp, "main/build/tools")
        os.makedirs(self.shared)
        self.wt = os.path.join(self.tmp, "worker/build")
        os.makedirs(self.wt)
        os.symlink(self.shared, os.path.join(self.wt, "tools"))
        self.tool = self.dt.Path(self.wt) / "tools" / "sjiswrap.exe"

    def tearDown(self):
        shutil.rmtree(self.tmp)

    def install(self, path, text="old"):
        with open(path, "w") as f:
            f.write(text)
        os.utime(path, (1000, 1000))

    def test_linked_tool_without_stamp_is_adopted_untouched(self):
        self.install(self.tool)
        self.assertTrue(self.dt.up_to_date(self.tool, "v1.2.2"))
        self.assertEqual(os.path.getmtime(self.tool), 1000)
        # the stamp is in the shared directory, so the next worktree sees it too
        self.assertEqual(open(os.path.join(self.shared, ".sjiswrap.exe.tag")).read().strip(), "v1.2.2")
        self.assertTrue(self.dt.up_to_date(self.tool, "v1.2.2"))
        self.assertFalse(self.dt.up_to_date(self.tool, "v1.3.0"))  # a tag bump still downloads

    def test_main_skips_the_download(self):
        self.install(self.tool)
        argv, sys.argv = sys.argv, ["download_tool.py", "sjiswrap", str(self.tool), "--tag", "v1.2.2"]
        opened = []
        real, self.dt.urllib.request.urlopen = self.dt.urllib.request.urlopen, lambda *a, **k: opened.append(a) or 1 / 0
        try:
            with open(os.devnull, "w") as null:
                out, sys.stdout = sys.stdout, null
                try:
                    self.dt.main()
                finally:
                    sys.stdout = out
        finally:
            sys.argv, self.dt.urllib.request.urlopen = argv, real
        self.assertEqual(opened, [])
        self.assertEqual((open(self.tool).read(), os.path.getmtime(self.tool)), ("old", 1000))

    def test_missing_or_empty_tool_is_downloaded(self):
        self.assertFalse(self.dt.up_to_date(self.tool, "v1.2.2"))
        self.install(self.tool, "")
        self.assertFalse(self.dt.up_to_date(self.tool, "v1.2.2"))

    def test_tool_reporting_another_version_is_replaced(self):
        tool = self.dt.Path(self.wt) / "tools" / "dtk"
        self.install(tool, "#!/bin/sh\necho dtk 1.8.3 e4219e76\n")
        os.chmod(tool, 0o755)
        self.assertFalse(self.dt.up_to_date(tool, "v1.9.0"))
        self.assertFalse(os.path.exists(os.path.join(self.shared, ".dtk.tag")))
        self.assertTrue(self.dt.up_to_date(tool, "v1.8.3"))

    def test_read_only_shared_directory_is_tolerated(self):
        self.install(self.tool)
        os.chmod(self.shared, 0o555)
        try:
            self.assertTrue(self.dt.up_to_date(self.tool, "v1.2.2"))
        finally:
            os.chmod(self.shared, 0o755)

    def test_download_replaces_a_running_binary(self):
        tool = os.path.join(self.wt, "tools", "dtk")
        shutil.copy("/bin/sleep", tool)
        proc = subprocess.Popen([tool, "30"])
        try:
            with self.assertRaises(OSError):  # what the old downloader did: ETXTBSY
                open(tool, "wb")
            self.dt.download("https://example.invalid/dtk-linux-x86_64", io.BytesIO(b"#!/bin/sh\necho new\n"),
                             self.dt.Path(tool))
            self.assertIsNone(proc.poll())
        finally:
            proc.kill()
            proc.wait()
        self.assertEqual(subprocess.run([tool], stdout=subprocess.PIPE, text=True).stdout, "new\n")
        self.assertTrue(os.path.islink(os.path.join(self.wt, "tools")))
        self.assertEqual([n for n in os.listdir(self.shared) if "tmp" in n], [])

    def test_directory_tool_through_symlink(self):
        shared = os.path.join(self.tmp, "main/build/compilers")
        os.makedirs(os.path.join(shared, "GC/2.6"))
        self.install(os.path.join(shared, "GC/2.6/mwcceppc.exe"))
        os.utime(shared, (1000, 1000))
        link = self.dt.Path(self.wt) / "compilers"
        os.symlink(shared, link)
        self.assertTrue(self.dt.up_to_date(link, "20251118"))
        self.assertEqual(os.path.getmtime(shared), 1000)  # dependents compare against this mtime
        self.assertEqual(os.listdir(shared), ["GC"])
        self.assertTrue(os.path.exists(os.path.join(self.tmp, "main/build/.compilers.tag")))
        data = io.BytesIO()
        with zipfile.ZipFile(data, "w") as z:
            z.writestr("GC/2.6/mwcceppc.exe", "new")
            z.writestr("GC/3.0/mwcceppc.exe", "newer")
        data.seek(0)
        self.dt.download("https://example.invalid/compilers_20260101.zip", data, link)
        self.assertTrue(os.path.islink(link))
        self.assertEqual(open(os.path.join(shared, "GC/2.6/mwcceppc.exe")).read(), "new")
        self.assertEqual(open(os.path.join(shared, "GC/3.0/mwcceppc.exe")).read(), "newer")
        self.assertEqual(sorted(os.listdir(os.path.dirname(shared))), [".compilers.tag", "compilers", "tools"])

    def test_ninja_rule_rechecks_outputs(self):
        path = os.path.join(TOOLS, "project.py")
        if not os.path.exists(path):
            raise unittest.SkipTest("tools/project.py not in this checkout")
        text = open(path).read()
        rule = text[text.index('name="download_tool"'):]
        self.assertIn("restat=True", rule[:rule.index(")")])


if __name__ == "__main__":
    unittest.main()
