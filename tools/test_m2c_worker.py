"""Exercise ordinary checkout and worktree dependency resolution with local fixture repositories."""
from pathlib import Path
import subprocess
import tempfile
import unittest

from m2c_helper import m2c_entrypoint


class WorktreeToolTest(unittest.TestCase):
    def test_missing_shared_checkout_and_revision_guard(self):
        with tempfile.TemporaryDirectory() as td:
            base = Path(td) / "primary with space"
            task = Path(td) / "worker"
            tool = base / "tools/m2c_repo"
            tool.mkdir(parents=True)

            def git(cwd, *args):
                return subprocess.check_output(
                    ["git", "-C", str(cwd), "-c", "user.name=fixture",
                     "-c", "user.email=fixture@localhost", "-c", "commit.gpgsign=false",
                     "-c", "core.hooksPath=/dev/null", *args], stderr=subprocess.DEVNULL,
                ).strip().decode()

            git(tool, "init", "-q")
            file = tool / "m2c.py"
            file.write_text("# pinned\n")
            git(tool, "add", "m2c.py")
            git(tool, "commit", "-qm", "pin")
            pin = git(tool, "rev-parse", "HEAD")

            git(base, "init", "-q")
            git(base, "update-index", "--add", "--cacheinfo", "160000,"+pin+",tools/m2c_repo")
            git(base, "commit", "-qm", "fixture")
            git(base, "worktree", "add", "--detach", "-q", str(task), "HEAD")
            self.assertEqual(m2c_entrypoint(task), file)

            file.write_text("# a different revision\n")
            git(tool, "commit", "-qam", "advance")
            with self.assertRaisesRegex(RuntimeError, "pinned revision"):
                m2c_entrypoint(task)
            local = task / "tools/m2c_repo/m2c.py"
            local.write_text("# local\n")
            self.assertEqual(m2c_entrypoint(task), local)

    def test_missing_outside_git(self):
        with tempfile.TemporaryDirectory() as td:
            with self.assertRaisesRegex(RuntimeError, "pinned revision"):
                m2c_entrypoint(Path(td))


if __name__ == "__main__":
    unittest.main()
