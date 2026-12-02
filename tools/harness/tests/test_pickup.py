"""The normal claim/list workflow exposes packets even when a study omits a symbol."""
import contextlib
import io
import json
import os
from pathlib import Path
import shlex
from unittest import mock

from dh import cli, common, packet
from tests.test_dh import Fixture


class TestAutomaticPickup(Fixture):
    def setUp(self):
        super().setUp()
        env = mock.patch.dict(os.environ)
        env.start()
        self.addCleanup(env.stop)
        os.environ.pop("DH_PACKET_INDEX", None)
        os.environ["DH_AGENT"] = "reader"
        self.u = "main/Unknown/a"
        self.library = Path(self.state) / "packet-library/current"
        self.path = self.library / "packets/a1.txt"
        self.path.parent.mkdir(parents=True)
        self.path.write_text("a1 archived evidence\n")
        self.head = common.git(["rev-parse", "integration"])
        self.doc = {"schema_version": 1, "commit": self.head, "functions": {
            self.u: {"a1": {"packet": "packets/a1.txt"}}}}
        self.index = self.library / "packet-index.json"
        self.index.write_text(json.dumps(self.doc))
        self.command("units", "refresh")

    def command(self, *args):
        stdout = io.StringIO()
        with contextlib.redirect_stdout(stdout):
            code = cli.main(list(args))
        self.assertEqual(code, 0, stdout.getvalue())
        return [dict(s.split("=", 1) for s in shlex.split(line)[1:])
                for line in stdout.getvalue().splitlines()]

    def test_start_and_listing_no_env_and_one_index_read(self):
        row, = self.command("start", "--unit", self.u)
        self.assertEqual((row["suggested"],row["packet_freshness"],row["packet"]),("a1","same-commit",str(self.path)))
        os.chdir(row["worktree"])
        with mock.patch.object(packet, "_read_index", wraps=packet._read_index) as read:
            a0,a1,a2 = self.command("units", "funcs", "--all")
            self.assertEqual(read.call_count, 1)
        self.assertNotIn("packet", a0)
        self.assertEqual(a1["packet"],str(self.path))
        self.assertEqual(a2["packet_kind"],"unit-report")
        self.assertIn("a2 | ",Path(a2["packet"]).read_text())
        explicit, = self.command("packet","a2")
        self.assertEqual(explicit["path"],a2["packet"])

    def test_stale_index_and_worker_only_function(self):
        self.doc["commit"]="0"*40
        self.index.write_text(json.dumps(self.doc))
        row, = self.command("start", "--unit", self.u)
        self.assertEqual(row["packet_freshness"], "different-commit")
        os.chdir(row["worktree"])
        local = Path(self.cfg["report_path"])
        local.parent.mkdir(parents=True, exist_ok=True)
        local.write_text(json.dumps({"units":[{"name":self.u,"metadata":{"source_path":"src/Unknown/a.c"},
                        "functions":[{"name":"new_symbol","size":8,"address":16,"fuzzy_match_percent":0}]}]}))
        candidate, = self.command("units","funcs")
        self.assertEqual((candidate["name"],candidate["packet_freshness"]),("new_symbol","worker-build"))
        contents = Path(candidate["packet"]).read_text()
        self.assertIn("new_symbol | 0x10 | 8 | 0",contents)
        self.assertIn("Source src/Unknown/a.c",contents)
        self.assertIn("build/GYQE01/asm/Unknown/a.s",contents)

    def test_missing_or_invalid_library_reuses_one_unit_file(self):
        self.index.unlink()
        row, = self.command("start","--unit",self.u)
        self.assertEqual((row["suggested"],row["packet_kind"]),("a1","unit-report"))
        os.chdir(row["worktree"])
        path = Path(row["packet"]); stamp = path.stat().st_mtime_ns
        self.index.write_text("{garbled")
        a1,a2 = self.command("units","funcs")
        self.assertEqual(a1["packet"],a2["packet"])
        self.assertEqual(path, Path(a2["packet"]))
        self.assertEqual(stamp,path.stat().st_mtime_ns)
        self.assertEqual(len(list((Path(self.state)/"pickup-packets").rglob("*.txt"))),1)
        with mock.patch.object(packet, "_store_fallback", side_effect=OSError("read-only")):
            rows = self.command("units","funcs")
        self.assertEqual([r["name"] for r in rows], ["a1","a2"])
        self.assertTrue(all("packet" not in r for r in rows))
