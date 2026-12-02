"""Publication keeps old packet paths readable and does not activate incomplete exports."""
import json
from pathlib import Path
import shutil
import tempfile
import unittest

from publish_packets import publish


class PublishPacketsTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.study = self.root / "study"
        self.packet = self.study / "packets/u/f.txt"
        self.packet.parent.mkdir(parents=True)
        self.index = self.study / "packet-index.json"
        self.index.write_text(json.dumps({"schema_version": 1, "commit": "a" * 40,
                                          "functions": {"u": {"f": {"packet": "packets/u/f.txt"}}}}))
        self.lib = self.root / "library"

    def test_idempotent_publication_and_replacement(self):
        draft = self.study / "example.c"
        draft.write_text("first")
        self.packet.write_text(f"Speculative C (typed): {draft}\n")
        first, count = publish(self.index, self.lib)
        self.assertEqual(count, 1)
        self.assertEqual(publish(self.index, self.lib)[0], first)
        installed = (first / "packets/u/f.txt").read_text().split(": ", 1)[1].strip()
        self.assertEqual(Path(installed).read_text(), "first")
        draft.write_text("second")
        second, _ = publish(self.index, self.lib)
        self.assertNotEqual(first, second)
        self.assertEqual((self.lib / "current").resolve(), second)
        self.assertEqual(Path(installed).read_text(), "first")
        self.assertNotIn(str(self.study), (second / "packets/u/f.txt").read_text())

    def test_failed_refresh_preserves_active_library(self):
        self.packet.write_text("First packet")
        first, _ = publish(self.index, self.lib)
        outside = self.root / "outside.c"
        outside.write_text("outside")
        link = self.study / "link.c"
        link.symlink_to(outside)
        self.packet.write_text(f"Verified patch: {link}\n")
        with self.assertRaises(ValueError):
            publish(self.index, self.lib)
        self.assertEqual((self.lib / "current").resolve(), first)

    def test_shared_receipt_references(self):
        receipt = self.study / "switches/receipt.json"
        receipt.parent.mkdir()
        receipt.write_text("{}")
        self.packet.write_text("Original case targets in switches/receipt.json.\n")
        gen, _ = publish(self.index, self.lib)
        self.assertIn(str(gen / "switches/receipt.json"), (gen / "packets/u/f.txt").read_text())
        self.assertEqual((gen / "switches/receipt.json").read_text(), "{}")

    def test_receipt_drafts_survive_source_removal_and_keep_old_versions(self):
        rel = Path("switches/drafts/game/game/fielders/8.c")
        src = self.study / rel
        src.parent.mkdir(parents=True)
        src.write_text("first draft")
        receipt = self.study / "switches/receipt.json"
        receipt.write_text(json.dumps({"commit": "a" * 40, "results": [
            {"draft": str(rel), "tables": {"table": {"source": "game/asm/retail_data.s"}}},
            {"status": "skip"},
        ]}))
        historical = self.study / "attempts/index.json"
        historical.parent.mkdir()
        historical.write_text(json.dumps({"commit": "a" * 40, "functions": {
            "unit": {"fn": {"attempts": [{"path": ".agent/attempts/fn.c", "line": 7}]}}}}))
        self.packet.write_text("Case entries in switches/receipt.json.\nSee attempts/index.json.\n")
        first, _ = publish(self.index, self.lib)
        src.write_text("second draft")
        second, _ = publish(self.index, self.lib)
        self.assertNotEqual(first, second)
        self.assertEqual(publish(self.index, self.lib)[0], second)
        original_receipt = receipt.read_bytes()
        original_attempts = historical.read_bytes()
        shutil.rmtree(self.study)
        for generation, expected in [(first, "first draft"), (second, "second draft")]:
            saved = generation / "switches/receipt.json"
            self.assertEqual(saved.read_bytes(), original_receipt)
            copied = generation / json.loads(saved.read_text())["results"][0]["draft"]
            self.assertEqual(copied.read_text(), expected)
            self.assertEqual((generation / "attempts/index.json").read_bytes(), original_attempts)

    def test_invalid_receipt_drafts_do_not_activate_incomplete_generation(self):
        self.packet.write_text("original packet")
        first, _ = publish(self.index, self.lib)
        switch_dir = self.study / "switches"
        drafts = switch_dir / "drafts"
        drafts.mkdir(parents=True)
        binary = self.study / "game.iso"
        binary.write_bytes(b"game data")
        (drafts / "linked.c").symlink_to(binary)
        (drafts / "binary.c").write_bytes(b"\0")
        self.packet.write_text("See switches/receipt.json.\n")
        for ref in ("switches/drafts/gone.c", "switches/drafts/game.iso", "switches/drafts/binary.c",
                    "switches/drafts/../renamed.c", "switches/drafts/linked.c", str(binary)):
            with self.subTest(ref=ref):
                (switch_dir / "receipt.json").write_text(json.dumps({"results": [{"draft": ref}]}))
                with self.assertRaises((ValueError, FileNotFoundError)):
                    publish(self.index, self.lib)
                self.assertEqual((self.lib / "current").resolve(), first)
