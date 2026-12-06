"""The merge gate: the only thing that moves the integration branch.

Each queued hand-in is verified on a DETACHED HEAD in the gate's own worktree: scope check,
merge, harness self-tests when the harness changed (integrator only), build (which includes the SHA-1 check), and
no function that matched before may stop matching. Only on a pass does `git update-ref` move
integration, so nobody ever branches from, rebases onto, or baselines against an unverified
merge, even if the gate is killed mid-build.
"""
import fcntl
import json
import fnmatch
import os
import sys

from . import claims, common, units, worker


def _branch_key(branch):
    return branch.replace("/", "_")


def _integ_ref(cfg):
    return "refs/heads/" + cfg["integration_branch"]


def ensure_worktree(cfg):
    wt = cfg["gate_worktree"]
    if not os.path.exists(wt):
        common.git(["worktree", "add", "-q", "--detach", wt, cfg["integration_branch"]], cwd=cfg["base_checkout"])
    else:
        common.git(["checkout", "-q", "--detach"], cwd=wt)  # never hold integration checked out
    worker.link_deps(cfg, wt)
    return wt


def build(cfg, wt, log_path):
    p = common.run(cfg["build_cmd"], cwd=wt, check=False)
    with open(log_path, "w") as f:
        f.write(p.stdout or "")
    return p.returncode == 0, p.stdout or ""


def _report_snapshot(state):
    return os.path.join(state, "integration-report.json")


def _publish_report(cfg, state, wt, head):
    with open(os.path.join(wt, cfg["report_path"])) as f:
        report = json.load(f)
    report["dh_integration_head"] = head
    common.write_json(_report_snapshot(state), report)


def verified_report(cfg, state):
    """Read an atomic snapshot of a build approved for the current integration head."""
    def read_current():
        head = common.git(["rev-parse", _integ_ref(cfg)], cwd=cfg["base_checkout"])
        report = common.read_json(_report_snapshot(state))
        if report and report.get("dh_integration_head") == head:
            return report

    report = read_current()
    if report is None:
        # The gate moves the ref immediately before publishing its snapshot.
        with open(os.path.join(state, "locks", "gate.lock"), "a") as lock:
            fcntl.flock(lock, fcntl.LOCK_SH)
            report = read_current()
    if report is None:
        raise common.DhError("no verified report for current integration; run dh units refresh")
    return report


def refresh_units(cfg, state):
    """Bootstrap older installations and serialize refresh with in-flight gate builds."""
    with open(os.path.join(state, "locks", "gate.lock"), "a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        wt = ensure_worktree(cfg)
        baseline(cfg, state, wt)
        # Sole-include ownership also needs a source checkout of the verified revision.
        head = common.git(["rev-parse", _integ_ref(cfg)], cwd=wt)
        common.git(["checkout", "-q", "--detach", head], cwd=wt)
        path = _report_snapshot(state)
        return units.refresh(state, path, wt), path


def baseline(cfg, state, wt):
    """Matched set of the current integration head, building it if not cached."""
    head = common.git(["rev-parse", _integ_ref(cfg)], cwd=wt)
    cached = common.read_json(os.path.join(state, "baseline.json"))
    same_head = cached and cached.get("head") == head
    if same_head:
        report = common.read_json(_report_snapshot(state))
        if report and report.get("dh_integration_head") == head:
            return cached
    common.git(["reset", "-q", "--hard", head], cwd=wt)
    ok, out = build(cfg, wt, os.path.join(state, "baseline-build.log"))
    if not ok:
        raise common.DhError(f"integration head {head[:8]} does not build; fix integration first\n{common.first_error(out)}")
    data = {"head": head, "matched": units.matched_keys(os.path.join(wt, cfg["report_path"]), root=wt)}
    if same_head and set(cached["matched"]) != set(data["matched"]):
        raise common.DhError(f"rebuilt {head[:8]} differs from the recorded baseline")
    _publish_report(cfg, state, wt, head)
    common.write_json(os.path.join(state, "baseline.json"), data)
    return data


def scope_violations(cfg, state, umap, item, paths):
    agent, branch = item["agent"], item["branch"]
    bad = []
    if item.get("external"):
        # an external runner (Astra) is trusted on scope; build and no-lost-match still apply
        return bad
    held = {u for u, i in claims.all_claims(state).items() if i.get("branch") == branch}
    is_integrator = agent in cfg["integrators"] and "integrator" in held
    for p in paths:
        kind, unit = umap.unit_of(p)
        if kind == "free":
            continue
        if kind in ("shared", "unit") and any(fnmatch.fnmatch(p, g) for g in cfg["worker_shared_globs"]):
            continue  # headers: the build and no-lost-match check verify every unit that includes them
        if kind in ("notes", "unit") and unit in held:
            continue
        if kind in ("shared", "notes", "unit") and is_integrator:
            continue
        why = {"unit": f"unit {unit} is not claimed by {branch}",
               "notes": f"notes of unit {unit}, which {branch} does not hold",
               "shared": "shared file (config, symbols, configure.py, harness): only the integrator changes it; "
                         "file `dh issue new`"}[kind]
        bad.append(f"{p}: {why}")
    return bad


def reject(cfg, state, wt, item, prev_head, step, detail):
    common.run(["git", "merge", "--abort"], cwd=wt, check=False)
    common.git(["reset", "-q", "--hard", prev_head], cwd=wt)
    path = os.path.join(state, "rejected", _branch_key(item["branch"]) + ".md")
    with open(path, "w") as f:
        f.write(f"# Rejected: {item['branch']}\n\n- head: {item['head']}\n- step: {step}\n- time: {common.stamp()}\n\n"
                f"Fix on your branch, commit, then `dh handin` again.\n\n```\n{detail.strip()[-4000:]}\n```\n")
    if not item.get("external"):
        for u in item.get("units", []):
            try:
                claims.update(state, u, None, status="rejected")
            except common.DhError:
                pass
    summary = detail.strip().splitlines()[0][:160] if detail.strip() else ""
    return {"branch": item["branch"], "result": "rejected", "step": step, "report": path, "why": summary}


def accept(cfg, state, wt, item, prev, new_matched, gained, shared_touched):
    head = common.git(["rev-parse", "HEAD"], cwd=wt)
    # the only place integration moves; fails if anything else moved it meanwhile
    common.git(["update-ref", _integ_ref(cfg), head, prev], cwd=wt)
    _publish_report(cfg, state, wt, head)
    common.write_json(os.path.join(state, "baseline.json"), {"head": head, "matched": new_matched})
    # the worker keeps its claim and worktree and carries on (`dh done` ends it); an external
    # branch (Astra) keeps its seeded claims as they were
    for u in ([] if item.get("external") else item.get("units", [])):
        try:  # agent guard: never touch a claim someone took over after expiry
            claims.update(state, u, item["agent"], status="working",
                          expires=common.now() + cfg["claim_ttl_hours"] * 3600)
        except common.DhError:
            pass
    rec = dict(item, merged=head, gained=gained, accepted=common.now(), shared_touched=shared_touched)
    common.write_json(os.path.join(state, "accepted", f"{int(common.now() * 1000)}-{_branch_key(item['branch'])}.json"), rec)
    metrics = os.path.join(state, "metrics.csv")
    new = not os.path.exists(metrics)
    with open(metrics, "a") as f:
        if new:
            f.write("time,agent,branch,units,gained_functions,tokens\n")
        f.write(f"{common.stamp()},{item['agent']},{item['branch']},{' '.join(item.get('units', []))},"
                f"{len(gained)},{item.get('tokens') or ''}\n")
    return rec


def process(cfg, state, umap, wt, item):
    prev = common.git(["rev-parse", _integ_ref(cfg)], cwd=wt)
    common.git(["checkout", "-q", "--detach", prev], cwd=wt)
    common.git(["reset", "-q", "--hard", prev], cwd=wt)
    branch = item["branch"]
    cur_head = common.git(["rev-parse", "--verify", "--quiet", f"refs/heads/{branch}"], cwd=wt, check=False)
    if cur_head != item["head"]:
        return reject(cfg, state, wt, item, prev, "stale", f"branch {branch} moved after hand-in "
                      f"(queued {item['head'][:8]}, now {cur_head[:8] if cur_head else 'deleted'}); hand in again")
    paths = [p for p in common.git(["diff", "--name-only", f"{prev}...{item['head']}"], cwd=wt).split("\n") if p]
    bad = scope_violations(cfg, state, umap, item, paths)
    if bad:
        return reject(cfg, state, wt, item, prev, "scope", "\n".join(bad))
    p = common.run(["git", "merge", "--no-ff", "-q", "-m", f"Merge {branch}", item["head"]], cwd=wt, check=False)
    if p.returncode != 0:
        files = common.git(["diff", "--name-only", "--diff-filter=U"], cwd=wt, check=False)
        return reject(cfg, state, wt, item, prev, "merge", f"conflicts with integration in: {files.replace(chr(10), ' ')}\n{p.stdout}")
    harness_changed = any(x.startswith(units.HARNESS_PREFIX) for x in paths)
    if harness_changed:
        t = common.run([sys.executable, "-m", "unittest", "discover", "-s", "tools/harness/tests", "-t", "tools/harness"],
                       cwd=wt, check=False)
        if t.returncode != 0:
            return reject(cfg, state, wt, item, prev, "harness-tests", common.first_error(t.stdout, 12) + "\n\n" + t.stdout[-2500:])
    ok, out = build(cfg, wt, os.path.join(state, "last-build.log"))
    if not ok:
        return reject(cfg, state, wt, item, prev, "build", common.first_error(out) + "\n\n" + out[-2500:])
    old = common.read_json(os.path.join(state, "baseline.json"))["matched"]
    new = units.matched_keys(os.path.join(wt, cfg["report_path"]), root=wt)
    lost = sorted(set(old) - set(new))
    if lost:
        names = ", ".join(old[k] for k in lost[:8]) + (f" (+{len(lost) - 8} more)" if len(lost) > 8 else "")
        return reject(cfg, state, wt, item, prev, "lost-matches", f"{len(lost)} lost: {names}\n"
                      + "\n".join(f"{old[k]} ({k})" for k in lost))
    gained = sorted(new[k] for k in set(new) - set(old))
    shared = [x for x in paths if umap.unit_of(x)[0] == "shared"]
    rec = accept(cfg, state, wt, item, prev, new, gained, shared)
    units.refresh(state, os.path.join(wt, cfg["report_path"]), wt)
    return {"branch": branch, "result": "accepted", "gained": gained, "merged": rec["merged"],
            "external": bool(item.get("external"))}


def run(cfg, state, wait=False, only=None):
    """Process the queue (or report just the item for branch `only`). wait=True blocks for the lock."""
    lock = open(os.path.join(state, "locks", "gate.lock"), "w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | (0 if wait else fcntl.LOCK_NB))
    except BlockingIOError:
        return [{"result": "busy", "why": "another gate run holds the lock"}]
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
    return results if only is None else [r for r in results if r.get("branch") == only]
