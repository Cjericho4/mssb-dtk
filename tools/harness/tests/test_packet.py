"""Exercise dh packet through the shipped entry point and a disposable checkout."""
import json
import os
from pathlib import Path
import shlex
import subprocess
import tempfile
import unittest

CLI = Path(__file__).resolve().parents[1] / "bin" / "dh"


class TestPacket(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.repo = self.root / "repo"
        self.repo.mkdir()
        def git(*args):
            return subprocess.check_output(["git", *args], cwd=self.repo, text=True).strip()
        git("init", "-q")
        git("-c", "user.name=Fixture", "-c", "user.email=test@example.invalid",
            "commit", "-q", "--allow-empty", "-m", "test fixture")
        self.head = git("rev-parse", "HEAD")
        self.study = self.root / "study with spaces"
        self.path = self.study / "packets/game/unit/00001000.txt"
        self.path.parent.mkdir(parents=True)
        self.path.write_text("Candidate donor: verify in your checkout.\n")
        self.index = self.study / "index.json"
        self.doc = {"schema_version": 1, "commit": self.head,
                    "functions": {"game/unit": {"example": {"packet": str(self.path.relative_to(self.study))}}}}

    def save(self):
        self.index.write_text(json.dumps(self.doc))

    def invoke(self, *args, env_index=True, ok=True):
        env = os.environ.copy()
        env.pop("DH_PACKET_INDEX", None)
        env["DH_STATE"] = str(self.root / "unused-state")
        if env_index:
            env["DH_PACKET_INDEX"] = str(self.index)
        p = subprocess.run([CLI, "packet", *args], cwd=self.repo, env=env, text=True, capture_output=True)
        self.assertEqual(p.returncode, 0 if ok else 1, p.stdout + p.stderr)
        self.assertEqual(len(p.stdout.splitlines()), 1, p.stdout)
        self.assertEqual(p.stderr, "")
        self.assertFalse((self.root / "unused-state").exists())
        parts = shlex.split(p.stdout)
        self.assertEqual(parts[0], "packet" if ok else "error")
        return dict(part.split("=", 1) for part in parts[1:])

    def test_unique_index_and_freshness(self):
        self.save()
        fields = self.invoke("example", "--index", str(self.index), env_index=False)
        self.assertEqual(fields, {"unit": "game/unit", "fn": "example", "snapshot": self.head,
                                 "head": self.head, "freshness": "same-commit", "path": str(self.path)})
        self.doc["commit"] = "a" * 40
        self.save()
        self.assertEqual(self.invoke("example")["freshness"], "different-commit")

    def test_unit_selection_and_ambiguity(self):
        self.doc["functions"]["menus/unit"] = self.doc["functions"]["game/unit"]
        self.save()
        self.assertIn("ambiguous", self.invoke("example", ok=False)["why"])
        (self.repo / ".dh-worker.json").write_text(json.dumps({"unit": "menus/unit"}))
        self.assertEqual(self.invoke("example")["unit"], "menus/unit")
        self.assertEqual(self.invoke("example", "--unit", "game/unit")["unit"], "game/unit")
        self.invoke("example", "--unit", "unlisted", ok=False)
        self.invoke("other", ok=False)

    def test_reject_malformed_index(self):
        self.invoke("example", env_index=False, ok=False)
        self.invoke("example", ok=False)
        for payload in ["{", "[]", '{"commit":"one","commit":"two"}']:
            self.index.write_text(payload)
            self.invoke("example", ok=False)
        for key, value in [("commit", "bad"), ("schema_version", True), ("functions", [])]:
            old = self.doc[key]
            self.doc[key] = value
            self.save()
            self.invoke("example", ok=False)
            self.doc[key] = old

    def test_reject_escaping_and_missing_packets(self):
        (self.study / "outside.txt").write_text("outside")
        (self.path.parent / "linked.txt").symlink_to(self.study / "outside.txt")
        (self.study / "packets" / "escape").symlink_to(self.study)
        entry = self.doc["functions"]["game/unit"]["example"]
        for bad in ["packets/../outside.txt", str(self.path), "packets/game/unit/linked.txt",
                    "packets/escape/outside.txt", "packets/missing.txt", "outside.txt",
                    "packets/test.py", "packets/game/unit/tab\tname.txt"]:
            entry["packet"] = bad
            self.save()
            self.invoke("example", ok=False)
