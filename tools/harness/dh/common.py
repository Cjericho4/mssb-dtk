"""Shared paths, config and git helpers for the decomp harness (dh).

State lives in <git common dir>/dh/, which every worktree of the repo shares, so claims,
the hand-in queue and rejections are visible to all agents at once and never need merging.
"""
import json
import re
import os
import subprocess
import sys
import time

DEFAULT_CONFIG = {
    # branch only the gate moves; workers branch from it
    "integration_branch": "integration",
    # checkout whose untracked build dependencies (.venv, orig files, compilers) get linked into new worktrees
    "base_checkout": None,
    # where worker worktrees are created
    "worker_root": None,
    # where the gate keeps its own worktree
    "gate_worktree": None,
    # build command run in the gate/worker worktree; must exit 0 only if the build and SHA-1 check pass
    "build_cmd": ["sh", "-c", "export PATH=$PWD/.venv/bin:$PATH && python3 configure.py >/dev/null && ninja"],
    "report_path": "build/GYQE01/report.json",
    # untracked paths linked from base_checkout into each new worktree
    "link_deps": [".venv", "orig/GYQE01/files", "orig/GYQE01/sys", "build/compilers", "build/tools"],
    "claim_ttl_hours": 2.0,
    "max_agents": 4,
    # "seeded": Astra's units are claimed for it from its queue; "cooperative": Astra calls dh itself
    "astra_mode": "seeded",
    # after an accepted hand-in, fast-forward this branch in base_checkout if it is clean (null = off)
    "update_branch": None,
    # after an accepted hand-in, push update_branch to this remote (null = off)
    "push_remote": None,
    # agents allowed to change shared files (config, symbols, shared headers)
    "integrators": ["integrator"],
    # harness files whose changes need `dh approve` by the user before the gate accepts them
    "protected_paths": ["tools/harness/dh/gate.py", "tools/harness/dh/units.py", "tools/harness/dh/common.py",
                        "tools/harness/dh/claims.py", "tools/harness/dh/deploy.py", "tools/harness/bin/dh"],
}


class DhError(Exception):
    exit_code = 1


class Conflict(DhError):
    """Someone else holds what you asked for (a claim, the last open unit)."""
    exit_code = 4


def run(cmd, cwd=None, check=True, capture=True, env=None):
    p = subprocess.run(cmd, cwd=cwd, env=env, text=True,
                       stdout=subprocess.PIPE if capture else None,
                       stderr=subprocess.STDOUT if capture else None)
    if check and p.returncode != 0:
        raise DhError(f"command failed ({p.returncode}): {' '.join(cmd)}\n{p.stdout or ''}")
    return p


def git(args, cwd=None, check=True):
    return run(["git"] + args, cwd=cwd, check=check).stdout.strip()


def repo_root(cwd=None):
    return git(["rev-parse", "--show-toplevel"], cwd=cwd)


def common_dir(cwd=None):
    d = git(["rev-parse", "--git-common-dir"], cwd=cwd)
    # git prints it relative to the directory it ran in
    return os.path.realpath(os.path.join(cwd or os.getcwd(), d))


def state_dir(cwd=None):
    d = os.environ.get("DH_STATE") or os.path.join(common_dir(cwd), "dh")
    for sub in ("claims", "queue", "rejected", "accepted", "issues", "requests", "approvals", "locks"):
        os.makedirs(os.path.join(d, sub), exist_ok=True)
    return d


def load_config(cwd=None):
    cfg = dict(DEFAULT_CONFIG)
    path = os.path.join(state_dir(cwd), "config.json")
    if os.path.exists(path):
        with open(path) as f:
            cfg.update(json.load(f))
    main_wt = os.path.dirname(common_dir(cwd))  # the checkout that owns .git
    cfg["base_checkout"] = cfg["base_checkout"] or main_wt
    parent = os.path.dirname(main_wt)
    name = os.path.basename(main_wt)
    cfg["worker_root"] = cfg["worker_root"] or os.path.join(parent, name + "-workers")
    cfg["gate_worktree"] = cfg["gate_worktree"] or os.path.join(parent, name + "-gate")
    return cfg


def save_config(cfg, cwd=None):
    path = os.path.join(state_dir(cwd), "config.json")
    keep = {k: v for k, v in cfg.items() if k in DEFAULT_CONFIG}
    with open(path, "w") as f:
        json.dump(keep, f, indent=1, sort_keys=True)


def now():
    return time.time()


def stamp(t=None):
    return time.strftime("%Y-%m-%dT%H:%M:%S", time.localtime(t or now()))


def slug(unit):
    return unit.replace("/", "__")


def unslug(s):
    return s.replace("__", "/")


def write_json(path, obj):
    tmp = path + f".tmp{os.getpid()}"
    with open(tmp, "w") as f:
        json.dump(obj, f, indent=1)
    os.replace(tmp, path)


def read_json(path, default=None):
    try:
        with open(path) as f:
            return json.load(f)
    except (FileNotFoundError, json.JSONDecodeError):
        return default


def say(*a):
    print(*a)
    sys.stdout.flush()


# ---- output contract: one line per command, key=value, detail in files; exit code = outcome ----
EXIT = {"ok": 0, "error": 1, "rejected": 2, "empty": 3, "busy": 3, "conflict": 4, "diff": 5, "build-error": 6}


def _val(v):
    s = str(v)
    return s if s and not any(c in s for c in " \t\"=") else '"' + s.replace('"', "'") + '"'


def emit(_name, /, **kv):
    """Print the command's single result line: `cmd k=v k=v`. Values with spaces are quoted."""
    say(" ".join([_name] + [f"{k}={_val(v)}" for k, v in kv.items() if v is not None]))


def first_error(text, max_lines=6):
    """The first compiler/build error block, capped: what an agent needs to act, not the whole log."""
    lines = text.splitlines()
    for i, l in enumerate(lines):
        if re.search(r"\bError\b|\berror:|FAILED|Traceback", l):
            start = max(0, i - 3) if "Error" in l else i
            return "\n".join(lines[start:start + max_lines])
    return "\n".join(lines[-max_lines:])
