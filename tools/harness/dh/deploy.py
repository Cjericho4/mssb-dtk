"""Deployed copy of the harness, outside every worktree.

Agents and the gate run <state>/deploy/current, never the harness in their own checkout, so a
branch that changes the gate is judged by the gate it replaces. The gate redeploys from
integration only after a harness change has passed its tests and been merged.
"""
import os
import shutil
import tarfile
import io

from . import common


def deploy(cfg, state, ref):
    sha = common.git(["rev-parse", ref], cwd=cfg["base_checkout"])
    root = os.path.join(state, "deploy")
    dest = os.path.join(root, sha[:12])
    if not os.path.exists(dest):
        import subprocess
        raw = subprocess.run(["git", "archive", "--format=tar", sha, "tools/harness"],
                             cwd=cfg["base_checkout"], stdout=subprocess.PIPE, check=True).stdout
        tmp = dest + ".tmp"
        shutil.rmtree(tmp, ignore_errors=True)
        os.makedirs(tmp)
        with tarfile.open(fileobj=io.BytesIO(raw)) as t:
            try:
                t.extractall(tmp, filter="data")  # safe extraction where supported
            except TypeError:
                t.extractall(tmp)
        os.replace(tmp, dest)
    link = os.path.join(root, "current")
    tmp_link = link + f".tmp{os.getpid()}"
    if os.path.lexists(tmp_link):
        os.remove(tmp_link)
    os.symlink(sha[:12], tmp_link)
    os.replace(tmp_link, link)
    return sha[:12]


def current(state):
    link = os.path.join(state, "deploy", "current")
    return os.readlink(link) if os.path.islink(link) else None
