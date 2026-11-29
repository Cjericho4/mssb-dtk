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
import json, os, sys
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
        self.assertEqual(m.unit_of("tools/harness/dh/gate.py")[0], "harness")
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


class TestGate(Fixture):
    def test_accept(self):
        branch, wt = self.worker("ag1", "main/Unknown/a")
        self.commit(wt, "src/Unknown/a.c", "int a1;\n", append=True)
        self.commit(wt, ".agent/units/main__Unknown__a.md", "notes\n")
        self.handin(wt)
        res = self.run_gate()
        self.assertEqual(res[0]["result"], "accepted", res)
        self.assertEqual(claims.all_claims(self.state), {})
        self.assertIn("a.c", sh("git show --stat integration", self.repo))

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
        # a second agent that branched earlier from old integration on the same unit
        b2, w2 = self.worker("ag2", "main/Unknown/a")
        sh("git reset -q --hard main", w2)
        self.commit(w2, "src/Unknown/a.c", "int x2;\n")
        with self.assertRaises(common.DhError):
            self.handin(w2)

    def test_protected_needs_approval(self):
        branch, wt = self.worker("ag1", "harness")
        self.cfg["protected_paths"] = ["tools/harness/dh/gate.py"]
        self.commit(wt, "tools/harness/dh/gate.py", "# weakened\n")
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["step"], "scope")

    def test_harness_fix_accepted_and_worktree_removed(self):
        branch, wt = self.worker("ag1", "harness")
        self.commit(wt, "tools/harness/dh/helper.py", "X = 2\n")
        self.commit(wt, "tools/harness/tests/test_new.py", "import unittest\nclass N(unittest.TestCase):\n    def test(self):\n        pass\n")
        self.handin(wt)
        res = self.run_gate()[0]
        self.assertEqual(res["result"], "accepted", res)
        self.assertFalse(os.path.exists(wt))
        self.assertIn("deployed harness", " ".join(res["notes"]))
        self.assertTrue(os.path.islink(os.path.join(self.state, "deploy", "current")))

    def test_failing_harness_test_rejected(self):
        branch, wt = self.worker("ag1", "harness")
        self.commit(wt, "tools/harness/tests/test_bad.py", "import unittest\nclass B(unittest.TestCase):\n    def test(self):\n        self.fail()\n")
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["step"], "harness-tests")

    def test_changing_existing_test_needs_approval(self):
        branch, wt = self.worker("ag1", "harness")
        sh("git rm -q tools/harness/tests/test_ok.py && git commit -qm 'drop test'", wt)
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["step"], "scope")

    def test_integrator_shared_file(self):
        self.cfg["integrators"] = ["integ"]
        branch, wt = self.worker("integ", "integrator")
        self.commit(wt, "config/splits.txt", "y\n", append=True)
        self.handin(wt)
        self.assertEqual(self.run_gate()[0]["result"], "accepted")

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

    def test_external_handin_out_of_scope(self):
        sh("git branch astra-y integration", self.repo)
        sh("git checkout -q astra-y && echo 'int a5;' >> src/Unknown/a.c && git commit -qam astra && git checkout -q main", self.repo)
        worker.handin_external(self.cfg, self.state, "astra-y", "astra")
        self.assertEqual(self.run_gate()[0]["step"], "scope")

    def test_wrapper_runs_deployed_copy(self):
        from dh import deploy
        # deploy this real harness into the fixture state, then call the wrapper without DH_DEV
        real = os.path.dirname(HERE)
        os.makedirs(os.path.join(self.state, "deploy", "manual", "tools"), exist_ok=True)
        shutil.copytree(real, os.path.join(self.state, "deploy", "manual", "tools", "harness"))
        os.symlink("manual", os.path.join(self.state, "deploy", "current"))
        env = dict(os.environ, DH_STATE=self.state)
        env.pop("DH_DEV", None)
        out = subprocess.run([os.path.join(real, "bin", "dh"), "status"], cwd=self.repo, env=env, text=True,
                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT).stdout
        self.assertIn("integration integration @", out)
        self.assertEqual(deploy.current(self.state), "manual")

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


if __name__ == "__main__":
    unittest.main()
