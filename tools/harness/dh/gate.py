"""The merge gate: the only thing that moves the integration branch.

For each queued hand-in, in its own worktree: scope check, merge, harness self-tests when the
harness changed, build (which includes the SHA-1 check), then require that every function
matched before is still matched. Pass -> integration advances and the claims are released.
Fail -> integration is reset, the owner gets a report, the claims stay with the owner.
"""
import fcntl
import os
import shutil
import sys

from . import claims, common, units, worker


def _branch_key(branch):
    return branch.replace("/", "_")


def ensure_worktree(cfg):
    wt = cfg["gate_worktree"]
    integ = cfg["integration_branch"]
    if not os.path.exists(wt):
        common.git(["worktree", "add", "-q", wt, integ], cwd=cfg["base_checkout"])
    worker.link_deps(cfg, wt)
    return wt


def build(cfg, wt, log_path):
    p = common.run(cfg["build_cmd"], cwd=wt, check=False)
    with open(log_path, "w") as f:
        f.write(p.stdout or "")
    return p.returncode == 0, (p.stdout or "")[-3000:]


def baseline(cfg, state, wt):
    """Matched set of the current integration head, building it if not cached."""
    head = common.git(["rev-parse", cfg["integration_branch"]], cwd=wt)
    cached = common.read_json(os.path.join(state, "baseline.json"))
    if cached and cached.get("head") == head:
        return cached
    common.git(["reset", "-q", "--hard", head], cwd=wt)
    ok, tail = build(cfg, wt, os.path.join(state, "baseline-build.log"))
    if not ok:
        raise common.DhError(f"integration head {head[:8]} does not build; fix integration first\n{tail}")
    data = {"head": head, "matched": units.matched_keys(os.path.join(wt, cfg["report_path"]))}
    common.write_json(os.path.join(state, "baseline.json"), data)
    return data


def scope_violations(cfg, state, umap, item, paths):
    agent, branch = item["agent"], item["branch"]
    held = {u for u, i in claims.all_claims(state).items()
            if i.get("branch") == branch or (item.get("external") and i.get("agent") == agent)}
    is_integrator = agent in cfg["integrators"]
    bad = []
    for p in paths:
        kind, unit = umap.unit_of(p)
        if kind == "free":
            continue
        if kind == "notes" and unit in held:
            continue
        if kind in ("unit", "harness") and unit in held:
            continue
        if kind in ("shared", "notes", "unit") and is_integrator and "integrator" in held:
            continue
        why = {"unit": f"unit {unit} is not claimed by {branch}",
               "notes": f"notes of unit {unit}, which {branch} does not hold",
               "harness": "harness code: claim the 'harness' unit first (`dh start --unit harness`)",
               "shared": "shared file: only an integrator may change it (file a `dh request`)"}[kind]
        bad.append(f"{p}: {why}")
    approved = os.path.exists(os.path.join(state, "approvals", item["head"]))
    for p in paths:
        if p in cfg["protected_paths"] and not approved:
            bad.append(f"{p}: protected harness file; needs the user's `dh approve {branch}`")
    for p in item.get("changed_tests", []):
        if not approved:
            bad.append(f"{p}: existing harness test modified or deleted; needs the user's `dh approve {branch}` "
                       "(adding new tests is fine)")
    return bad


def reject(cfg, state, wt, item, prev_head, step, detail):
    common.run(["git", "merge", "--abort"], cwd=wt, check=False)
    common.git(["reset", "-q", "--hard", prev_head], cwd=wt)
    path = os.path.join(state, "rejected", _branch_key(item["branch"]) + ".md")
    with open(path, "w") as f:
        f.write(f"# Rejected: {item['branch']}\n\n- head: {item['head']}\n- step: {step}\n- time: {common.stamp()}\n\n"
                f"Fix on your branch, commit, then `dh handin` again.\n\n```\n{detail.strip()[-4000:]}\n```\n")
    for u in item.get("units", []):
        try:
            claims.update(state, u, None, status="rejected")
        except common.DhError:
            pass
    return {"branch": item["branch"], "result": "rejected", "step": step, "report": path}


def accept(cfg, state, wt, item, new_matched, gained):
    head = common.git(["rev-parse", "HEAD"], cwd=wt)
    common.write_json(os.path.join(state, "baseline.json"), {"head": head, "matched": new_matched})
    # an external branch (Astra) keeps its seeded claims: it is still working through its queue
    for u in ([] if item.get("external") else item.get("units", [])):
        try:
            claims.release(state, u)
        except common.DhError:
            pass
    rec = dict(item, merged=head, gained=gained, accepted=common.now())
    common.write_json(os.path.join(state, "accepted", f"{int(common.now() * 1000)}-{_branch_key(item['branch'])}.json"), rec)
    metrics = os.path.join(state, "metrics.csv")
    new = not os.path.exists(metrics)
    with open(metrics, "a") as f:
        if new:
            f.write("time,agent,branch,units,gained_functions,tokens\n")
        f.write(f"{common.stamp()},{item['agent']},{item['branch']},{' '.join(item.get('units', []))},{len(gained)},{item.get('tokens', '')}\n")
    return rec


def after_accept(cfg, state, harness_changed):
    out = []
    if harness_changed:
        from . import deploy
        out.append("deployed harness " + deploy.deploy(cfg, state, cfg["integration_branch"]))
    target = cfg.get("update_branch")
    if target:
        base = cfg["base_checkout"]
        cur = common.git(["rev-parse", "--abbrev-ref", "HEAD"], cwd=base)
        clean = not common.git(["status", "--porcelain", "--untracked-files=no"], cwd=base)
        if cur == target and clean:
            p = common.run(["git", "merge", "--ff-only", "-q", cfg["integration_branch"]], cwd=base, check=False)
            out.append(f"{target} fast-forwarded" if p.returncode == 0 else f"{target} not fast-forwarded: {p.stdout.strip()}")
        elif cur != target:
            p = common.run(["git", "branch", "-f", target, cfg["integration_branch"]], cwd=base, check=False)
            out.append(f"{target} moved" if p.returncode == 0 else f"{target} not moved: {p.stdout.strip()}")
        else:
            out.append(f"{target} has uncommitted changes in {base}; not updated")
        if cfg.get("push_remote"):
            p = common.run(["git", "push", "-q", cfg["push_remote"], target], cwd=base, check=False)
            out.append(f"pushed {target} to {cfg['push_remote']}" if p.returncode == 0 else f"push failed: {p.stdout.strip()}")
    return out


def process(cfg, state, umap, wt, item):
    integ = cfg["integration_branch"]
    prev = common.git(["rev-parse", integ], cwd=wt)
    common.git(["reset", "-q", "--hard", prev], cwd=wt)
    branch = item["branch"]
    cur_head = common.git(["rev-parse", "--verify", "--quiet", f"refs/heads/{branch}"], cwd=wt, check=False)
    if cur_head != item["head"]:
        return reject(cfg, state, wt, item, prev, "stale", f"branch {branch} moved after hand-in "
                      f"(queued {item['head'][:8]}, now {cur_head[:8] if cur_head else 'deleted'}); hand in again")
    paths = [p for p in common.git(["diff", "--name-only", f"{prev}...{item['head']}"], cwd=wt).split("\n") if p]
    item["changed_tests"] = [p for p in common.git(["diff", "--name-only", "--diff-filter=DMR",
                                                    f"{prev}...{item['head']}", "--", "tools/harness/tests"],
                                                   cwd=wt).split("\n") if p]
    bad = scope_violations(cfg, state, umap, item, paths)
    if bad:
        return reject(cfg, state, wt, item, prev, "scope", "\n".join(bad))
    p = common.run(["git", "merge", "--no-ff", "-q", "-m", f"Merge {branch}", item["head"]], cwd=wt, check=False)
    if p.returncode != 0:
        return reject(cfg, state, wt, item, prev, "merge", p.stdout)
    harness_changed = any(x.startswith(units.HARNESS_PREFIX) for x in paths)
    if harness_changed:
        t = common.run([sys.executable, "-m", "unittest", "discover", "-s", "tools/harness/tests", "-t", "tools/harness"],
                       cwd=wt, check=False)
        if t.returncode != 0:
            return reject(cfg, state, wt, item, prev, "harness-tests", t.stdout)
    ok, tail = build(cfg, wt, os.path.join(state, "last-build.log"))
    if not ok:
        return reject(cfg, state, wt, item, prev, "build", tail)
    old = common.read_json(os.path.join(state, "baseline.json"))["matched"]
    new = units.matched_keys(os.path.join(wt, cfg["report_path"]))
    lost = sorted(set(old) - set(new))
    if lost:
        return reject(cfg, state, wt, item, prev, "lost-matches",
                      "these functions matched before and do not now:\n" + "\n".join(f"{old[k]} ({k})" for k in lost))
    gained = sorted(new[k] for k in set(new) - set(old))
    rec = accept(cfg, state, wt, item, new, gained)
    units.refresh(state, os.path.join(wt, cfg["report_path"]), wt)
    notes = after_accept(cfg, state, harness_changed)
    if not item.get("external"):
        notes += worker.remove(cfg, branch)
    return {"branch": branch, "result": "accepted", "gained": gained, "notes": notes, "merged": rec["merged"]}


def run(cfg, state, cwd=None):
    lock = open(os.path.join(state, "locks", "gate.lock"), "w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError:
        return [{"result": "busy", "detail": "another gate run holds the lock"}]
    results = []
    try:
        queue_dir = os.path.join(state, "queue")
        items = sorted(f for f in os.listdir(queue_dir) if f.endswith(".json"))
        if not items:
            return results
        wt = ensure_worktree(cfg)
        baseline(cfg, state, wt)
        try:
            umap = units.load(state)
        except common.DhError:
            umap = units.refresh(state, os.path.join(wt, cfg["report_path"]), wt)
        for name in items:
            path = os.path.join(queue_dir, name)
            item = common.read_json(path)
            if not item:
                continue
            res = process(cfg, state, umap, wt, item)
            os.remove(path)
            results.append(res)
            if res["result"] == "accepted":
                umap = units.load(state)
    finally:
        fcntl.flock(lock, fcntl.LOCK_UN)
        lock.close()
    return results
