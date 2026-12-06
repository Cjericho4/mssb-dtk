"""Fixture tests for the decomp harness. They build a throwaway git repo with a fake build, so
they run in seconds and never touch the real project. Run: python3 -m unittest discover -s
tools/harness/tests -t tools/harness
"""
import json
import multiprocessing
import os
import shutil
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))

from dh import claims, common, gate, units, worker  # noqa: E402

FAKE_BUILD = r'''
import json, os, subprocess, sys
os.makedirs("build/GYQE01", exist_ok=True)
integ = subprocess.run(["git", "rev-parse", "integration"], stdout=subprocess.PIPE, text=True).stdout.strip()
open("build/integ_at_build.txt", "w").write(integ)
units = {"a": "src/Unknown/a.c", "b": "src/Unknown/b.c"}
for src in units.values():
    if "BROKEN" in open(src).read():
        print("error: BROKEN in " + src); sys.exit(1)
matched = set(l.strip() for l in open("matched.txt") if l.strip())
rep = {"units": []}
for name, src in units.items():
    fns = []
    for i in range(3):
        fn = f"{name}{i}"
        fns.append({"name": fn, "size": "100", "fuzzy_match_percent": 100.0 if fn in matched else 50.0,
                    "metadata": {"virtual_address": str(hash(fn) % 100000 if False else (ord(name) * 100 + i))}})
    rep["units"].append({"name": f"main/Unknown/{name}", "metadata": {"source_path": src, "module_name": "main"},
                         "functions": fns, "sections": []})
os.makedirs("build/GYQE01", exist_ok=True)
json.dump(rep, open("build/GYQE01/report.json", "w"))
print("ok")
'''


def sh(cmd, cwd):
    return subprocess.run(cmd, cwd=cwd, shell=True, check=True, text=True,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT).stdout


def _take(args):
    state, unit, agent = args
    try:
        claims.take(state, unit, agent, "b-" + agent, 1.0)
        return agent
    except common.DhError:
        return None


class Fixture(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="dh-test-")
        self.repo = os.path.join(self.tmp, "repo")
        os.makedirs(os.path.join(self.repo, "src/Unknown"))
        os.makedirs(os.path.join(self.repo, "include/Unknown"))
        os.makedirs(os.path.join(self.repo, "config"))
        w = lambda p, t: open(os.path.join(self.repo, p), "w").write(t)
        w("src/Unknown/a.c", "int a0;\n")
        w("src/Unknown/b.c", "int b0;\n")
        w("include/Unknown/a.h", "/* a */\n")
        w("config/splits.txt", "x\n")
        w("matched.txt", "a0\nb0\n")
        w("fakebuild.py", FAKE_BUILD)
        os.makedirs(os.path.join(self.repo, "tools/harness/tests"))
        os.makedirs(os.path.join(self.repo, "tools/harness/dh"))
        w("tools/harness/tests/__init__.py", "")
        w("tools/harness/tests/test_ok.py", "import unittest\nclass T(unittest.TestCase):\n    def test(self):\n        pass\n")
        w("tools/harness/dh/helper.py", "X = 1\n")
        sh("git init -q -b main && git config user.email t@t && git config user.name t && git add -A && git commit -qm init", self.repo)
        self.state = os.path.join(self.tmp, "state")
        os.environ["DH_STATE"] = self.state
        self.old_cwd = os.getcwd()
        os.chdir(self.repo)
        common.state_dir()
        cfg = common.load_config()
        cfg.update(build_cmd=[sys.executable, "fakebuild.py"], link_deps=[],
                   worker_root=os.path.join(self.tmp, "workers"), gate_worktree=os.path.join(self.tmp, "gate"))
        common.save_config(cfg)
        self.cfg = common.load_config()
        sh("git branch integration main", self.repo)
        sh(f"{sys.executable} fakebuild.py", self.repo)
        self.umap = units.refresh(self.state, os.path.join(self.repo, "build/GYQE01/report.json"), self.repo)

    def tearDown(self):
        os.chdir(self.old_cwd)
        os.environ.pop("DH_STATE", None)
        shutil.rmtree(self.tmp, ignore_errors=True)

    # helpers
    def worker(self, agent, unit):
        u, branch, wt = worker.start(self.cfg, self.state, self.umap, agent, unit)
        return branch, wt

    def commit(self, wt, path, text, msg="work", append=False):
        p = os.path.join(wt, path)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "a" if append else "w") as f:
            f.write(text)
        sh(f"git add -A -- {path} && git commit -qm '{msg}'", wt)

    def handin(self, wt):
        return worker.handin(self.cfg, self.state, cwd=wt)

    def run_gate(self):
        return gate.run(self.cfg, self.state)


class TestUnits(Fixture):
    def test_mapping(self):
        m = self.umap
        self.assertEqual(m.unit_of("src/Unknown/a.c"), ("unit", "main/Unknown/a"))
        self.assertEqual(m.unit_of("include/Unknown/a.h"), ("unit", "main/Unknown/a"))
        self.assertEqual(m.unit_of("config/splits.txt")[0], "shared")
        self.assertEqual(m.unit_of("tools/harness/dh/gate.py")[0], "shared")
        self.assertEqual(m.unit_of(".agent/units/main__Unknown__a.md"), ("notes", "main/Unknown/a"))
        self.assertEqual(m.unit_of("queue.log")[0], "free")

    def test_inc_prefix(self):
        m = units.UnitMap({"challenge/challenge/rep_0610": {"source": "src/challenge/rep_0610.c"}})
        self.assertEqual(m.unit_of("include/challenge/rep_0610_assets.inc"), ("unit", "challenge/challenge/rep_0610"))

    def test_matched_keys_survive_rename(self):
        keys = units.matched_keys(os.path.join(self.repo, "build/GYQE01/report.json"))
        self.assertEqual(set(keys.values()), {"a0", "b0"})


class TestClaims(Fixture):
    def test_race_free_unit(self):
        with multiprocessing.Pool(8) as p:
            got = p.map(_take, [(self.state, "main/Unknown/a", f"ag{i}") for i in range(8)])
        self.assertEqual(len([g for g in got if g]), 1)

    def test_race_expired_unit(self):
        claims.take(self.state, "main/Unknown/a", "old", "b-old", 1.0)
        claims.update(self.state, "main/Unknown/a", "old", expires=0)
        with multiprocessing.Pool(8) as p:
            got = p.map(_take, [(self.state, "main/Unknown/a", f"ag{i}") for i in range(8)])
        self.assertEqual(len([g for g in got if g]), 1)

    def test_live_claim_blocks(self):
        claims.take(self.state, "main/Unknown/a", "x", "bx", 1.0)
        with self.assertRaises(common.DhError):
            claims.take(self.state, "main/Unknown/a", "y", "by", 1.0)

    def test_next_skips_claimed_and_blocked(self):
        claims.take(self.state, "main/Unknown/a", "x", "bx", 1.0)
        info = claims.next_unit(self.state, self.umap, "y", lambda u: "by", 1.0)
        self.assertEqual(info["unit"], "main/Unknown/b")
        with self.assertRaises(common.DhError):
            claims.next_unit(self.state, self.umap, "z", lambda u: "bz", 1.0)

    def test_rank_prefers_quick_wins(self):
        m = units.UnitMap({
            "big": {"source": "src/big.c", "unmatched_bytes": 20000, "small_unmatched": 1, "data_sections": []},
            "easy": {"source": "src/easy.c", "unmatched_bytes": 3000, "small_unmatched": 6, "data_sections": []},
            "done": {"source": "src/done.c", "unmatched_bytes": 0, "small_unmatched": 0, "data_sections": []},
        })
        self.assertEqual(claims.rank(m, set(), set()), ["easy", "big"])


class TestGate(Fixture):
    def test_accept(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "src/Unknown/a.c", "int a1;\n", append=True)
        self.commit(wt, ".agent/units/main__Unknown__a.md", "notes\n")
        self.handin(wt)
        res = self.run_gate()
        self.assertEqual(res[0]["result"], "accepted", res)
        self.assertIn("a.c", sh("git show --stat integration", self.repo))
        # the worker keeps its claim and worktree, catches up and hands in only new work
        self.assertEqual(claims.get(self.state, "main/Unknown/a")["status"], "working")
        self.assertTrue(os.path.exists(wt))
        self.assertTrue(worker.catch_up(self.cfg, cwd=wt))
        self.assertEqual(sh("git rev-parse HEAD", wt), sh("git rev-parse integration", self.repo))
        self.commit(wt, "src/Unknown/a.c", "int a2;\n", append=True)
        item = self.handin(wt)
        self.assertEqual(sh(f"git rev-list --count integration..{item['head']}", wt).strip(), "1")
        self.assertEqual(self.run_gate()[0]["result"], "accepted")
        # done: refuses with unhanded-in work, then releases and removes
        self.commit(wt, "src/Unknown/a.c", "int a3;\n", append=True)
        with self.assertRaises(common.DhError):
            worker.done(self.cfg, self.state, cwd=wt)
        released, kept = worker.done(self.cfg, self.state, force=True, cwd=wt)
        self.assertEqual((released, kept), (["main/Unknown/a"], True))
        self.assertEqual(claims.all_claims(self.state), {})
        self.assertFalse(os.path.exists(wt))

    def test_done_after_accept(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "src/Unknown/a.c", "int a1;\n", append=True)
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")
        released, kept = worker.done(self.cfg, self.state, cwd=wt)
        self.assertEqual((released, kept), (["main/Unknown/a"], False))
        self.assertEqual(sh(f"git branch --list {branch}", self.repo).strip(), "")

    def test_reject_lost_match(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "src/Unknown/a.c", "int a0_changed;\n")
        # integrator lane drops a0 from matched.txt to simulate a regression in the same hand-in
        self.cfg["integrators"] = ["ag1"]
        claims.take(self.state, "integrator", "ag1", branch, 1.0)
        self.commit(wt, "matched.txt", "b0\n")
        self.handin(wt)
        res = self.run_gate()
        self.assertEqual((res[0]["result"], res[0]["step"]), ("rejected", "lost-matches"), res)
        self.assertIn("a0", open(res[0]["report"]).read())
        self.assertEqual(claims.get(self.state, "main/Unknown/a")["status"], "rejected")

    def test_reject_scope_unclaimed_unit(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "src/Unknown/b.c", "int b9;\n", append=True)
        self.handin(wt)
        res = self.run_gate()
        self.assertEqual(res[0]["step"], "scope")

    def test_reject_scope_shared_file(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "config/splits.txt", "y\n", append=True)
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["step"], "scope")

    def test_worker_may_change_shared_header(self):
        os.makedirs(os.path.join(self.repo, "include/game"))
        open(os.path.join(self.repo, "include/game/Shared.h"), "w").write("/* pad */\n")
        sh("git add -A && git commit -qm hdr && git branch -f integration main", self.repo)
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "include/game/Shared.h", "/* field */\n")
        self.handin(wt)
        res = self.run_gate()[0]
        self.assertEqual(res["result"], "accepted", res)

    def test_header_conflict_resolved_by_merge(self):
        os.makedirs(os.path.join(self.repo, "include/game"))
        open(os.path.join(self.repo, "include/game/Shared.h"), "w").write("/* pad */\n")
        sh("git add -A && git commit -qm hdr && git branch -f integration main", self.repo)
        b1, w1 = self.worker("ag1", "main/Unknown/a")
        b2, w2 = self.worker("ag2", "main/Unknown/b")
        self.commit(w1, "include/game/Shared.h", "/* field a */\n")
        self.commit(w2, "include/game/Shared.h", "/* field b */\n")
        self.commit(w2, "src/Unknown/b.c", "int b1;\n", append=True)
        self.handin(w1)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")
        with self.assertRaises(common.DhError):
            self.handin(w2)
        # what the README tells the agent to do: merge integration, keep both, commit, hand in
        subprocess.run("git merge -q integration", cwd=w2, shell=True)
        open(os.path.join(w2, "include/game/Shared.h"), "w").write("/* field a */\n/* field b */\n")
        sh("git add -A && git commit -qm 'merge integration'", w2)
        self.handin(w2)
        res = self.run_gate()[0]
        self.assertEqual(res["result"], "accepted", res)
        self.assertEqual(sh("git show integration:include/game/Shared.h", self.repo), "/* field a */\n/* field b */\n")

    def test_worker_may_change_other_units_header(self):
        branch, wt = self.worker("ag1", "main/Unknown/b")
        self.commit(wt, "include/Unknown/a.h", "/* unk_0xE */\n")  # owned by unit a
        self.handin(wt)
        res = self.run_gate()[0]
        self.assertEqual(res["result"], "accepted", res)

    def test_reject_build(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "src/Unknown/a.c", "BROKEN\n", append=True)
        self.handin(wt)
        res = self.run_gate()
        self.assertEqual(res[0]["step"], "build")
        self.assertEqual(sh("git rev-parse integration", self.repo), sh("git rev-parse main", self.repo))

    def test_reject_stale(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "src/Unknown/a.c", "int a1;\n", append=True)
        self.handin(wt)
        self.commit(wt, "src/Unknown/a.c", "int a2;\n", append=True)
        self.assertEqual(self.run_gate()[0]["step"], "stale")

    def test_handin_rebase_conflict(self):
        b1, w1 = self.worker("ag1", "main/Unknown/a")
        self.commit(w1, "src/Unknown/a.c", "int x1;\n")
        self.handin(w1)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")
        worker.done(self.cfg, self.state, cwd=w1)
        # a second agent that branched earlier from old integration on the same unit
        b2, w2 = self.worker("ag2", "main/Unknown/a")
        sh("git reset -q --hard main", w2)
        self.commit(w2, "src/Unknown/a.c", "int x2;\n")
        with self.assertRaises(common.DhError):
            self.handin(w2)

    def test_integrator_shared_file(self):
        self.cfg["integrators"] = ["integ"]
        branch, wt = self.worker("integ", "integrator")
        self.commit(wt, "config/splits.txt", "y\n", append=True)
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")

    def test_harness_change_by_worker_rejected(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "tools/harness/dh/helper.py", "X = 2\n")
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["step"], "scope")

    def test_integrator_harness_change_runs_tests(self):
        self.cfg["integrators"] = ["integ"]
        branch, wt = self.worker("integ", "integrator")
        self.commit(wt, "tools/harness/tests/test_bad.py", "import unittest\nclass B(unittest.TestCase):\n    def test(self):\n        self.fail()\n")
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["step"], "harness-tests")
        sh("git rm -q tools/harness/tests/test_bad.py && git commit -qm fix", wt)
        self.handin(wt)
        res = self.run_gate()[0]
        self.assertEqual(res["result"], "accepted", res)
        self.assertEqual(claims.get(self.state, "integrator")["status"], "working")

    def test_expired_claim_taken_over_wins(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "src/Unknown/a.c", "int a1;\n", append=True)
        self.handin(wt)
        claims.update(self.state, "main/Unknown/a", "ag1", expires=0)  # expired while queued
        claims.take(self.state, "main/Unknown/a", "ag2", "w/ag2/x", 1.0)
        self.assertEqual(self.run_gate()[0]["step"], "scope")  # ag1 lost the unit; its work is not merged
        self.assertEqual(claims.get(self.state, "main/Unknown/a")["agent"], "ag2")

    def test_non_integrator_cannot_start_integrator(self):
        with self.assertRaises(common.DhError):
            self.worker("ag1", "integrator")

    def test_external_handin(self):
        claims.take(self.state, "main/Unknown/b", "astra", "astra", None)
        sh("git branch astra-x integration", self.repo)
        sh("git checkout -q astra-x && echo 'int b5;' >> src/Unknown/b.c && git commit -qam astra && git checkout -q main", self.repo)
        worker.handin_external(self.cfg, self.state, "astra-x", "astra")
        res = self.run_gate()[0]
        self.assertEqual(res["result"], "accepted", res)
        self.assertEqual(claims.get(self.state, "main/Unknown/b")["agent"], "astra")

    def test_two_gate_runs(self):
        lock = open(os.path.join(self.state, "locks", "gate.lock"), "w")
        import fcntl
        fcntl.flock(lock, fcntl.LOCK_EX)
        try:
            open(os.path.join(self.state, "queue", "1-x.json"), "w").write(json.dumps({"branch": "x"}))
            self.assertEqual(self.run_gate()[0]["result"], "busy")
        finally:
            fcntl.flock(lock, fcntl.LOCK_UN)
            lock.close()
            os.remove(os.path.join(self.state, "queue", "1-x.json"))


class TestContract(Fixture):
    def cli(self, *argv):
        import contextlib
        import io
        from dh import cli
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            code = cli.main(list(argv))
        return code, buf.getvalue().strip().splitlines()

    def test_units_use_verified_integration_and_keep_worker_candidates(self):
        import json
        _, wt = self.worker("integrator", "integrator")
        self.commit(wt, "matched.txt", "a1\n", append=True)
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")

        # Main was built before a1 matched. The live gate may already contain another
        # candidate's report, even after a rejected candidate has been reset to integration.
        with open(os.path.join(self.cfg["gate_worktree"], self.cfg["report_path"]), "w") as f:
            json.dump({"units": []}, f)
        def remaining(*unit):
            code, rows = self.cli("units", "funcs", *unit)
            self.assertEqual(code, 0, rows)
            return [row.split("name=")[1].split()[0] for row in rows]

        self.assertEqual(remaining("main/Unknown/a"), ["a2"])
        code, rows = self.cli("units", "refresh")
        self.assertEqual(code, 0, rows)
        self.assertEqual(units.load(self.state).units["main/Unknown/a"]["unmatched"], 1)
        _, w = self.worker("agent", "main/Unknown/a")
        os.chdir(w)
        self.assertEqual(remaining(), ["a2"])  # unbuilt worker
        report = os.path.join(w, self.cfg["report_path"])
        os.makedirs(os.path.dirname(report), exist_ok=True)
        with open(report, "w") as f:
            json.dump({"units": [{"name": "main/Unknown/a", "functions": [
                {"name": "worker_only", "size": 20, "fuzzy_match_percent": 13}]}]}, f)
        self.assertEqual(remaining(), ["worker_only"])

    def test_default_refresh_bootstraps_old_state_from_integration(self):
        _, wt = self.worker("integrator", "integrator")
        self.commit(wt, "matched.txt", "a1\n", append=True)
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")
        os.unlink(os.path.join(self.state, "integration-report.json"))
        code, rows = self.cli("units", "funcs", "main/Unknown/a")
        self.assertNotEqual(code, 0, rows)
        self.assertIn("units refresh", str(rows))
        code, rows = self.cli("units", "refresh")
        self.assertEqual(code, 0, rows)
        self.assertEqual(units.load(self.state).units["main/Unknown/a"]["unmatched"], 1)
        code, rows = self.cli("units", "funcs", "main/Unknown/a")
        self.assertEqual(code, 0, rows)
        self.assertEqual(len(rows), 1)
        self.assertIn("name=a2 ", rows[0])

    def test_integration_unmoved_during_build(self):
        prev = sh("git rev-parse integration", self.repo).strip()
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "src/Unknown/a.c", "int a1;\n", append=True)
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")
        seen = open(os.path.join(self.cfg["gate_worktree"], "build/integ_at_build.txt")).read().strip()
        self.assertEqual(seen, prev)
        self.assertNotEqual(sh("git rev-parse integration", self.repo).strip(), prev)

    def test_external_touching_shared_files_accepted(self):
        sh("git branch astra-z integration", self.repo)
        sh("git checkout -q astra-z && echo z >> config/splits.txt && echo 'int b7;' >> src/Unknown/b.c && git commit -qam astra && git checkout -q main", self.repo)
        worker.handin_external(self.cfg, self.state, "astra-z", "astra")
        self.assertEqual(self.run_gate()[0]["result"], "accepted")

    def test_free_log_appends_do_not_conflict(self):
        with open(os.path.join(self.repo, ".gitattributes"), "w") as f:
            f.write("queue.log merge=union\n")
        open(os.path.join(self.repo, "queue.log"), "w").write("start\n")
        sh("git add -A && git commit -qm attrs && git branch -f integration main", self.repo)
        b1, w1 = self.worker("ag1", "main/Unknown/a")
        b2, w2 = self.worker("ag2", "main/Unknown/b")
        self.commit(w1, "queue.log", "COMPLETED a\n", append=True)
        self.commit(w2, "queue.log", "COMPLETED b\n", append=True)
        self.handin(w1)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")
        self.handin(w2)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")
        log = sh("git show integration:queue.log", self.repo)
        self.assertIn("COMPLETED a", log)
        self.assertIn("COMPLETED b", log)

    def test_issue_kinds(self):
        code, out = self.cli("issue", "new", "no kind given", "--agent", "ag1")
        self.assertEqual((code, len(out)), (1, 1), out)
        code, out = self.cli("issue", "new", "check is slow", "-b", "x", "--kind", "harness", "--agent", "ag1")
        self.assertEqual((code, len(out)), (0, 1), out)
        hid = dict(kv.split("=", 1) for kv in out[0].split()[1:])["id"]
        self.cli("issue", "new", "split lbl_3_data_X", "-b", "y", "--kind", "data", "--agent", "ag1")
        # an issue filed before kinds existed lists as unlabelled until the integrator labels it
        old = os.path.join(self.state, "issues", "20260101T000000-old.md")
        open(old, "w").write("# old one\n\nstatus: open\nauthor: x\ntime: t\n\nbody\n")
        code, out = self.cli("issue", "list")
        self.assertEqual(len(out), 3, out)
        self.assertIn("kind=unlabelled", out[0])
        code, out = self.cli("issue", "label", "20260101T000000-old", "--kind", "types")
        self.assertEqual((code, out), (0, ["issue id=20260101T000000-old kind=types"]))
        self.assertIn("status: open\nkind: types\n", open(old).read())
        code, out = self.cli("issue", "list", "--kind", "harness")
        self.assertEqual([l.split()[1] for l in out], [f"id={hid}"])
        code, out = self.cli("issue", "note", hid, "-b", "looked at it", "--agent", "integrator")
        self.assertEqual((code, len(out)), (0, 1), out)
        code, out = self.cli("status")
        self.assertIn("issues=3 harness_issues=1", out[0])

    def test_one_line_outputs_and_exit_codes(self):
        os.environ["DH_AGENT"] = "ag1"
        try:
            code, out = self.cli("start", "--agent", "ag1", "--unit", "main/Unknown/a")
            self.assertEqual((code, len(out)), (0, 1), out)
            wt = dict(kv.split("=", 1) for kv in out[0].split()[1:])["worktree"]
            claims.update(self.state, "main/Unknown/a", "ag1", expires=common.now() + 60)
            old = os.getcwd()
            os.chdir(wt)
            try:
                self.cli("check", "a0", "--skip-build")  # renews the claim as a side effect
            finally:
                os.chdir(old)
            self.assertGreater(claims.get(self.state, "main/Unknown/a")["expires"], common.now() + 3600)
            code, out = self.cli("start", "--agent", "ag2", "--unit", "main/Unknown/a")
            self.assertEqual((code, len(out)), (4, 1), out)
            self.commit(wt, "src/Unknown/a.c", "BROKEN\n", append=True)
            old = os.getcwd()
            os.chdir(wt)
            try:
                code, out = self.cli("handin", "--wait")
            finally:
                os.chdir(old)
            self.assertEqual((code, len(out)), (2, 1), out)
            self.assertIn("step=build", out[0])
            code, out = self.cli("status", "--agent", "ag1")
            self.assertEqual((code, len(out)), (0, 1), out)
            self.assertIn("my_rejections=", out[0])
            code, out = self.cli("gate")
            self.assertEqual(out, ["gate queue=0"])
            # no tools/feedback_diff.py in the fixture: still one line, not a traceback
            code, out = self.cli("check", "a0", "--skip-build")
            self.assertEqual(len(out), 1, out)
            self.assertTrue(out[0].startswith("check function=a0"), out)
        finally:
            os.environ.pop("DH_AGENT", None)


class TestCheck(unittest.TestCase):
    def test_classify(self):
        from dh import check
        regs = ("Line 26: Mismatch\n  Target: addi r7, r4, x@l\n  Current: addi r8, r4, x@l\n"
                "  -> Operand mismatch. Target args: ['r7', 'r4', \"{'reloc': True}\"], Your args: ['r8', 'r4', \"{'reloc': True}\"]\n")
        self.assertEqual(check.classify(regs), ("diff", 1, "registers"))
        other = regs + "Line 30: Mismatch\n  Target: li r3, 1\n  Current: <missing>\n"
        self.assertEqual(check.classify(other)[0:2], ("diff", 2))
        self.assertNotEqual(check.classify(other)[2], "registers")
        self.assertEqual(check.classify("MATCH! Standardized assembly is identical."), ("match", 0, None))

    def test_classify_rows(self):
        from dh import check
        regs = [("lha r9, 0xb0(r6)", "lha r8, 0xb0(r6)"), ("mr r9, r3", "mr r8, r3"), ("li r3, 0x1", "li r3, 0x1"),
                ("blt 0x2481c", "blt 0x16178"), ("bne cr1, 0x24a0c", "bne cr1, 0x16368")]
        self.assertEqual(check.classify_rows(regs)[1], "registers")
        self.assertEqual(len(check.classify_rows(regs)[0]), 2)
        sched = [("", "add r5, r3, r10"), ("lfs f5, x@l(r4)", "lfs f5, x@l(r4)"), ("add r4, r3, r10", ""),
                 ("slwi r5, r3, 4", "slwi r4, r3, 4")]
        self.assertEqual(check.classify_rows(sched)[1], "schedule")
        labels = [("lis r6, lbl_3_rodata_B94@ha", "lis r6, @1205@ha")]
        self.assertEqual(check.classify_rows(labels), ([], None))
        self.assertEqual(check.classify_rows([("lfs f1, lbl_3_rodata_B98@l(r5)", "lfs f2, @1207@l(r4)")])[1],
                         "registers")
        wrong = [("lfs f1, lbl_3_rodata_B94@l(r5)", "lfs f1, lbl_3_rodata_B98@l(r5)")]
        self.assertEqual(check.classify_rows(wrong)[1], "instructions")
        other = [("li r3, 0x1", "li r3, 0x2")]
        self.assertEqual(check.classify_rows(other)[1], "instructions")
        # issue 20261129T134222: jump-table lines (and pooled statics, string pools) are names only,
        # so a function with a jump table and swapped registers is still kind=registers
        jt = [("lis r3, jumptable_2_data_59C@ha", "lis r3, @1300@ha"),
              ("addi r3, r3, jumptable_2_data_59C@l", "addi r3, r3, @1300@l"),
              ("lis r4, lbl_3_bss_A018@ha", "lis r4, ...bss.0@ha"),
              ("addi r3, r3, lbl_800E7310@l", "addi r3, r3, @stringBase0@l"),
              ("mr r31, r3", "mr r30, r3")]
        self.assertEqual(check.classify_rows(jt), ([("mr r31, r3", "mr r30, r3")], "registers"))

    def test_strikes_count_only_without_progress(self):
        from dh import check
        d = tempfile.mkdtemp()
        try:
            seq = [(16, "registers"), (9, "registers"), (9, "registers"), (9, "schedule"), (8, "registers"),
                   (8, "registers"), (8, "registers"), (8, "registers")]
            got = [check._strikes(d, "f", k, n, True) for n, k in seq]
            self.assertEqual(got, [0, 0, 1, 2, 0, 1, 2, 3])
            self.assertEqual(check._strikes(d, "f", "instructions", 20, True), 0)
            self.assertEqual(check._strikes(d, "f", "registers", 20, False), 0)
        finally:
            shutil.rmtree(d)

    def test_compiler_error(self):
        from dh import check
        log = ("FAILED: [code=2] build/GYQE01/src/game/rep_AC8.o\n### mwcceppc.exe Compiler:\n"
               "#    File: src/game/rep_AC8.c\n# ---------------------------\n#    1990:     foo();\n"
               "#   Error:     ^^^\n#   function has no prototype\n")
        self.assertEqual(check.compiler_error(log), "src/game/rep_AC8.c:1990 function has no prototype")
        self.assertEqual(check.compiler_error("FAILED: [code=1] build/x.o\nboom\n"), "FAILED build/x.o")


if __name__ == "__main__":
    unittest.main()
