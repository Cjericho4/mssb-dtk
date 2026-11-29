"""Worker lifecycle: claim a unit, get a ready-to-build worktree, hand the branch in."""
import os

from . import claims, common

MARKER = ".dh-worker.json"


PSEUDO_UNITS = ("integrator",)


def branch_name(agent, unit):
    # full module-qualified slug: same-stem units in different modules never share a branch
    return f"w/{agent}/{common.slug(unit)}"


def worktree_for(cfg, branch):
    return os.path.join(cfg["worker_root"], branch.replace("/", "-"))


def remove(cfg, branch):
    """Remove a finished worker's worktree and branch (only worktrees dh created)."""
    wt = worktree_for(cfg, branch)
    out = []
    if os.path.exists(wt):
        p = common.run(["git", "worktree", "remove", "--force", wt], cwd=cfg["base_checkout"], check=False)
        out.append(f"removed worktree {wt}" if p.returncode == 0 else f"could not remove {wt}: {p.stdout.strip()}")
    p = common.run(["git", "branch", "-D", branch], cwd=cfg["base_checkout"], check=False)
    if p.returncode == 0:
        out.append(f"deleted branch {branch}")
    return out


def link_deps(cfg, wt):
    base = cfg["base_checkout"]
    for rel in cfg["link_deps"]:
        src, dst = os.path.join(base, rel), os.path.join(wt, rel)
        if not os.path.exists(src) or os.path.lexists(dst):
            continue
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        os.symlink(src, dst)


def ensure_integration(cfg):
    br = cfg["integration_branch"]
    if not common.git(["rev-parse", "--verify", "--quiet", f"refs/heads/{br}"], cwd=cfg["base_checkout"], check=False):
        raise common.DhError(f"integration branch '{br}' does not exist: run `dh init` first")
    return br


def start(cfg, state, umap, agent, unit=None, module=None):
    ensure_integration(cfg)
    ttl = cfg["claim_ttl_hours"]
    if unit:
        if unit not in umap.units and unit not in PSEUDO_UNITS:
            raise common.DhError(f"unknown unit {unit} (see `dh units list`; pseudo-units: {', '.join(PSEUDO_UNITS)})")
        if unit == "integrator" and agent not in cfg["integrators"]:
            raise common.DhError(f"{agent} is not an integrator (dh config integrators)")
        info = claims.take(state, unit, agent, branch_name(agent, unit), ttl)
    else:
        info = claims.next_unit(state, umap, agent, lambda u: branch_name(agent, u), ttl, module)
    unit, branch = info["unit"], info["branch"]
    wt = worktree_for(cfg, branch)
    try:
        if not os.path.exists(wt):
            os.makedirs(cfg["worker_root"], exist_ok=True)
            exists = common.git(["rev-parse", "--verify", "--quiet", f"refs/heads/{branch}"],
                                cwd=cfg["base_checkout"], check=False)
            args = ["worktree", "add", "-q", wt, branch] if exists else \
                   ["worktree", "add", "-q", "-b", branch, wt, cfg["integration_branch"]]
            common.git(args, cwd=cfg["base_checkout"])
        link_deps(cfg, wt)
        os.makedirs(os.path.join(wt, ".agent", "units"), exist_ok=True)
        common.write_json(os.path.join(wt, MARKER), {"agent": agent, "unit": unit, "branch": branch})
        exclude = os.path.join(common.common_dir(wt), "info", "exclude")
        os.makedirs(os.path.dirname(exclude), exist_ok=True)
        lines = open(exclude).read().split("\n") if os.path.exists(exclude) else []
        # the marker and the linked deps (a .venv symlink is not matched by a `.venv/` ignore rule)
        missing = [x for x in [MARKER] + ["/" + d for d in cfg["link_deps"]] if x not in lines]
        if missing:
            with open(exclude, "a") as f:
                f.write("\n" + "\n".join(missing) + "\n")
    except Exception:
        claims.release(state, unit, agent)
        raise
    return unit, branch, wt


def done(cfg, state, force=False, cwd=None):
    """End work on this worktree: release its claims, remove the worktree and branch."""
    w = here(cwd)
    root, branch, agent = w["root"], w["branch"], w["agent"]
    integ = cfg["integration_branch"]
    if not force:
        if common.git(["status", "--porcelain", "--untracked-files=no"], cwd=root):
            raise common.DhError("uncommitted changes: commit and hand in, or `dh done --force` to drop them")
        n = common.git(["rev-list", "--count", f"{integ}..{branch}"], cwd=root)
        if n != "0":
            raise common.DhError(f"{n} commits not on {integ}: `dh handin --wait` first, or `dh done --force` "
                                 "to leave the branch for the next owner")
    released = []
    for u in claims.by_branch(state, branch):
        try:
            claims.release(state, u, agent)
            released.append(u)
        except common.DhError:
            pass
    os.chdir(cfg["base_checkout"])
    keep_branch = force and common.git(["rev-list", "--count", f"{integ}..{branch}"], cwd=root) != "0"
    wt = worktree_for(cfg, branch)
    if os.path.exists(wt):
        common.run(["git", "worktree", "remove", "--force", wt], cwd=cfg["base_checkout"], check=False)
    if not keep_branch:
        common.run(["git", "branch", "-D", branch], cwd=cfg["base_checkout"], check=False)
    return released, keep_branch


def catch_up(cfg, cwd=None):
    """After an accepted hand-in the branch is behind integration: fast-forward it (keeps the build)."""
    w = here(cwd)
    return common.run(["git", "merge", "--ff-only", "-q", cfg["integration_branch"]], cwd=w["root"], check=False).returncode == 0


def prior_work(cfg, state, unit):
    """Rejected or unfinished branches other agents left on this unit."""
    out = []
    tail = "/" + common.slug(unit)
    for ref in common.git(["for-each-ref", "--format=%(refname:short)", "refs/heads/w/"], cwd=cfg["base_checkout"]).split():
        if ref.endswith(tail):
            n = common.git(["rev-list", "--count", f"{cfg['integration_branch']}..{ref}"], cwd=cfg["base_checkout"])
            if n != "0":
                rej = os.path.join(state, "rejected", ref.replace("/", "_") + ".md")
                out.append((ref, int(n), rej if os.path.exists(rej) else None))
    return out


def here(cwd=None):
    root = common.repo_root(cwd)
    info = common.read_json(os.path.join(root, MARKER))
    if not info:
        raise common.DhError("not inside a dh worker worktree (no .dh-worker.json); run `dh start` first")
    info["root"] = root
    return info


def handin_external(cfg, state, branch, agent, message=None):
    """Queue a branch that has no dh worktree (e.g. Astra's), as is; the gate merges it if it can."""
    head = common.git(["rev-parse", "--verify", f"refs/heads/{branch}"], cwd=cfg["base_checkout"])
    item = {"branch": branch, "agent": agent, "head": head, "time": common.now(), "message": message,
            "tokens": None, "external": True,
            "units": sorted(u for u, i in claims.all_claims(state).items() if i.get("agent") == agent)}
    path = os.path.join(state, "queue", f"{int(common.now() * 1000)}-{branch.replace('/', '_')}.json")
    common.write_json(path, item)
    return item


def handin(cfg, state, cwd=None, message=None, tokens=None):
    w = here(cwd)
    root, branch, agent = w["root"], w["branch"], w["agent"]
    if common.git(["status", "--porcelain", "--untracked-files=no"], cwd=root):
        raise common.DhError("uncommitted changes: commit or discard them before hand-in")
    integ = cfg["integration_branch"]
    if common.git(["rev-list", "--count", f"{integ}..{branch}"], cwd=root) == "0":
        raise common.DhError("nothing to hand in: branch has no commits beyond integration")
    # a branch that already contains integration (the agent merged it to resolve a conflict) goes
    # in as is: rebasing would flatten that merge and replay the same conflict
    merged_in = common.run(["git", "merge-base", "--is-ancestor", integ, "HEAD"], cwd=root, check=False).returncode == 0
    p = common.run(["true"]) if merged_in else common.run(["git", "rebase", "-q", integ], cwd=root, check=False)
    if p.returncode != 0:
        common.run(["git", "rebase", "--abort"], cwd=root, check=False)
        raise common.DhError(f"rebase onto {integ} conflicts; `git merge {integ}`, keep both sides, commit, hand in again\n{p.stdout}")
    head = common.git(["rev-parse", "HEAD"], cwd=root)
    item = {"branch": branch, "agent": agent, "head": head, "time": common.now(), "message": message, "tokens": tokens,
            "units": sorted(claims.by_branch(state, branch))}
    path = os.path.join(state, "queue", f"{int(common.now() * 1000)}-{branch.replace('/', '_')}.json")
    common.write_json(path, item)
    for u in item["units"]:
        claims.update(state, u, agent, status="handed-in", head=head)
    rej = os.path.join(state, "rejected", branch.replace("/", "_") + ".md")
    if os.path.exists(rej):
        os.remove(rej)
    return item
