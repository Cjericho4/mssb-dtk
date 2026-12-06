"""dh: decomp harness for parallel agents (see .agent/harness/README.md).

Output contract: each command prints ONE `command key=value ...` line (list commands print one
line per item); detail goes to a file whose path is printed. Exit codes: 0 ok, 1 error,
2 rejected, 3 busy/nothing to do, 4 conflict (claimed / no open unit), 5 function differs
(or `check --unit` lost a match), 6 build error or stale build.
"""
import argparse
import json
import os
import re
import sys

from . import asmview, check, claims, common, gate, packet, trial, units, worker

E = common.emit


def _ctx():
    state = common.state_dir()
    return common.load_config(), state


def _ago(t):
    if t is None:
        return "never"
    d = t - common.now()
    s = f"{int(abs(d) // 3600)}h{int(abs(d) % 3600 // 60):02d}m"
    return ("in" + s) if d > 0 else (s + "ago")


# ---------- setup ----------
def cmd_init(a):
    cfg, state = _ctx()
    base, br = cfg["base_checkout"], cfg["integration_branch"]
    created = 0
    if not common.git(["rev-parse", "--verify", "--quiet", f"refs/heads/{br}"], cwd=base, check=False):
        common.git(["branch", br, a.base], cwd=base)
        created = 1
    common.save_config(cfg)
    E("init", integration=common.git(["rev-parse", "--short", br], cwd=base), created=created, state=state)


def cmd_config(a):
    cfg, state = _ctx()
    if a.key is None:
        for k in sorted(common.DEFAULT_CONFIG):
            E("config", key=k, value=json.dumps(cfg[k]))
        return
    if a.key not in common.DEFAULT_CONFIG:
        raise common.DhError(f"unknown key {a.key}")
    if a.value is not None:
        try:
            cfg[a.key] = json.loads(a.value)
        except ValueError:
            cfg[a.key] = a.value
        common.save_config(cfg)
    E("config", key=a.key, value=json.dumps(cfg[a.key]))


# ---------- units ----------
def cmd_units(a):
    cfg, state = _ctx()
    if a.action == "refresh":
        if a.report:
            rp = a.report
            m = units.refresh(state, rp, common.repo_root())
        else:
            m, rp = gate.refresh_units(cfg, state)
        E("units", units=len(m.units), report=rp)
        return
    if a.action == "funcs":
        return _unit_funcs(a, cfg, state)
    m = units.load(state)
    if a.action == "check":
        owned, shared, coll = units.check(m, common.repo_root())
        detail = os.path.join(state, "units-check.txt")
        with open(detail, "w") as f:
            f.write("".join(f"shared {p}\n" for p in shared))
            f.write("".join(f"stem {s} {' '.join(n)}\n" for s, n in sorted(coll.items())))
        E("units", owned=owned, shared=len(shared), stem_collisions=len(coll), detail=detail)
    elif a.action == "of":
        for p in a.paths:
            kind, unit = m.unit_of(p)
            E("unit", path=p, kind=kind, unit=unit)
    elif a.action == "list":
        live = {u for u, i in claims.all_claims(state).items() if not claims.expired(i)}
        for n in claims.rank(m, live, claims.blocked(state))[: a.top]:
            u = m.units[n]
            E("unit", unit=n, unmatched_bytes=u["unmatched_bytes"], unmatched=u["unmatched"],
              data_split=int(bool(u["data_sections"])))


def _unit_funcs(a, cfg, state):
    """One line per function of a unit, smallest unmatched first, from the freshest report."""
    try:
        w = worker.here()
    except common.DhError:
        w = None
    if not w and not a.paths:
        raise common.DhError("unit required outside a worker worktree: dh units funcs <unit>")
    root = w["root"] if w else cfg["base_checkout"]
    unit = a.paths[0] if a.paths else w["unit"]
    rep, origin = packet.read_report(cfg, state, w["root"] if w else None)
    u = next((x for x in rep.get("units", []) if x["name"] == unit), None)
    if u is None:
        raise common.DhError(f"unit {unit} missing from {origin} report")
    head = None if w else rep["dh_integration_head"]
    pickup = packet.Pickup.open(cfg, state, root, head, rep, origin, u)
    adir = os.path.join(root, ".agent", "attempts")
    attempts = os.listdir(adir) if os.path.isdir(adir) else []
    fns = packet.ordered_functions(u)
    shown = 0
    for f in fns:
        pct = f.get("fuzzy_match_percent", 0)
        if pct >= 100.0 and not a.all:
            continue
        name = f["name"]
        att = next((x for x in attempts if name in x), None)
        E("func", name=name, size=int(f.get("size", 0)), fuzzy=round(pct, 1),
          attempt=os.path.join(".agent/attempts", att) if att else None,
          **(pickup.fields(name) if pct < 100 else {}))
        shown += 1
    if not shown:
        E("func", unit=unit, unmatched=0)


# ---------- claims and workers ----------
def cmd_claim(a):
    cfg, state = _ctx()
    if a.action == "list":
        for u, i in sorted(claims.all_claims(state).items()):
            if a.agent and i["agent"] != a.agent:
                continue
            E("claim", unit=u, agent=i["agent"], status=i.get("status"), branch=i["branch"],
              expires=_ago(i.get("expires")), expired=int(claims.expired(i)))
        return
    if not a.unit:
        raise common.DhError("unit required")
    if not a.agent and a.action != "release":
        raise common.DhError("--agent (or DH_AGENT) required")
    if a.action == "take":
        i = claims.take(state, a.unit, a.agent, a.branch or worker.branch_name(a.agent, a.unit), cfg["claim_ttl_hours"])
        E("claim", unit=a.unit, agent=i["agent"], taken=1)
    elif a.action == "release":
        claims.release(state, a.unit, None if a.force else a.agent)
        E("claim", unit=a.unit, released=1)


def cmd_start(a):
    cfg, state = _ctx()
    live = [i for i in claims.all_claims(state).values()
            if not claims.expired(i) and i.get("agent") != "astra" and i.get("status") == "working"]
    agents = {i["agent"] for i in live}
    if a.agent not in agents and len(agents) >= cfg["max_agents"]:
        raise common.Conflict(f"max_agents={cfg['max_agents']} already working: {', '.join(sorted(agents))}")
    m = units.load(state)
    unit, branch, wt = worker.start(cfg, state, m, a.agent, a.unit, a.module)
    u = m.units.get(unit, {})
    notes = os.path.join(wt, ".agent", "units", common.slug(unit) + ".md")
    prior = worker.prior_work(cfg, state, unit)
    recommendation = {}
    if unit in m.units:
        # A failed optional lookup must not turn a successful claim into an error.
        try:
            rep, origin = packet.read_report(cfg, state, wt)
            target = next((x for x in rep.get("units", []) if x["name"] == unit), None)
            if target is not None:
                first = next((fn for fn in packet.ordered_functions(target)
                              if fn.get("fuzzy_match_percent", 0) < 100), None)
                if first:
                    pickup = packet.Pickup.open(cfg, state, wt, None, rep, origin, target)
                    recommendation = {"suggested": first["name"], **pickup.fields(first["name"])}
        except (common.DhError, OSError, TypeError, ValueError, KeyError):
            pass
    E("start", unit=unit, branch=branch, worktree=wt, source=u.get("source"), unmatched=u.get("unmatched"),
      unmatched_bytes=u.get("unmatched_bytes"), notes=notes if os.path.exists(notes) else "none",
      prior=";".join(f"{b}:{n}commits:{r or 'no-report'}" for b, n, r in prior if b != branch) or None,
      **recommendation)


def _result_line(r, cmd):
    if r["result"] == "accepted":
        E(cmd, branch=r["branch"], result="accepted", gained=len(r["gained"]), merged=r["merged"][:8],
          caught_up=r.get("caught_up"))
        return 0
    if r["result"] == "rejected":
        E(cmd, branch=r["branch"], result="rejected", step=r["step"], why=r.get("why"), report=r["report"])
        return common.EXIT["rejected"]
    E(cmd, result=r["result"], why=r.get("why"))
    return common.EXIT.get(r["result"], 1)


def cmd_handin(a):
    cfg, state = _ctx()
    if a.branch:
        if not a.agent:
            raise common.DhError("--branch needs --agent (the claim owner, e.g. astra)")
        item = worker.handin_external(cfg, state, a.branch, a.agent, a.message)
    else:
        _renew_here(cfg, state)
        item = worker.handin(cfg, state, message=a.message, tokens=a.tokens)
    if not a.wait:
        E("handin", branch=item["branch"], head=item["head"][:8], queued=1)
        return 0
    res = gate.run(cfg, state, wait=True, only=item["branch"])
    if not res:
        E("handin", branch=item["branch"], head=item["head"][:8], queued=1, result="processed-elsewhere")
        return 0
    r = res[0]
    if r["result"] == "accepted" and not a.branch:
        r["caught_up"] = int(worker.catch_up(cfg))  # keep working here; the next hand-in sends only new commits
    return _result_line(r, "handin")


def cmd_done(a):
    cfg, state = _ctx()
    released, kept = worker.done(cfg, state, force=a.force)
    E("done", released=",".join(released) or None, branch_kept=int(kept), cd=cfg["base_checkout"])


def _renew_here(cfg, state):
    """Keep this worktree's claims alive; called by check and handin, so agents never renew by hand."""
    try:
        w = worker.here()
    except common.DhError:
        return
    for u in claims.by_branch(state, w["branch"]):
        try:
            claims.renew(state, u, w["agent"], cfg["claim_ttl_hours"])
        except common.DhError:
            pass


def _check_owner(state, root):
    """Identifies the claim a strike history belongs to: a new owner of the unit, or the same
    agent starting it again, begins at 0."""
    try:
        w = worker.here(root)
    except common.DhError:
        return None, None
    since = (claims.get(state, w["unit"]) or {}).get("since")
    return w, f"{w['agent']}:{w['branch']}:{since}"


def cmd_check(a):
    cfg, state = _ctx()
    _renew_here(cfg, state)
    root = common.repo_root()
    w, owner = _check_owner(state, root)
    if a.unit is not None:
        unit = a.unit or (w or {}).get("unit")
        if not unit:
            raise common.DhError("outside a worker worktree name the unit: dh check --unit MODULE/UNIT")
        r = check.run_unit(cfg, state, unit, root, common.read_json(os.path.join(state, "integration-report.json")),
                           skip_build=a.skip_build)
    elif not a.function:
        raise common.DhError("function required: dh check FUNCTION (or dh check --unit)")
    else:
        r = check.run(cfg, state, a.function, root, skip_build=a.skip_build, owner=owner, count=not a.no_strike)
    E("check", **r)
    return {"match": 0, "ok": 0}.get(r["result"], common.EXIT.get(r["result"], 1))


def cmd_try(a):
    cfg, state = _ctx()
    _renew_here(cfg, state)
    r = trial.run(cfg, state, common.repo_root(), a.function, a.candidates, perm=a.perm, limit=a.limit,
                  stop=not a.all)
    E("try", **r)
    return {"match": 0, "diff": 5, "build-error": 6}.get(r["result"], 1)


def cmd_asm(a):
    cfg, state = _ctx()
    E("asm", **asmview.run(state, common.repo_root(), a.function))


# ---------- gate ----------
def cmd_gate(a):
    cfg, state = _ctx()
    res = gate.run(cfg, state, wait=a.wait)
    if not res:
        E("gate", queue=0)
        return 0
    codes = [_result_line(r, "gate") for r in res]
    # a processed queue is success for the gate itself, even when it rejected hand-ins
    return 0 if all(r["result"] in ("accepted", "rejected") for r in res) else max(codes)


# ---------- status ----------
def cmd_status(a):
    cfg, state = _ctx()
    integ = cfg["integration_branch"]
    head = common.git(["rev-parse", "--short", "--verify", "--quiet", "refs/heads/" + integ],
                      cwd=cfg["base_checkout"], check=False)
    base = common.read_json(os.path.join(state, "baseline.json")) or {}
    cl = claims.all_claims(state)
    me = a.agent
    mine = sorted(u for u, i in cl.items() if me and i["agent"] == me)
    rej = sorted(os.listdir(os.path.join(state, "rejected")))
    my_rej = [r for r in rej if me and r.startswith(f"w_{me}_")]
    E("status", integration=head or "missing", matched=len(base.get("matched", {})) or None,
      queue=len(os.listdir(os.path.join(state, "queue"))),
      rejected=len(rej), claims=len(cl), astra_claims=sum(1 for i in cl.values() if i["agent"] == "astra"),
      issues=len(_items(state, "issues", "open")),
      harness_issues=sum(1 for i in _items(state, "issues", "open") if i[3] == "harness"),
      mine=",".join(mine) if me else None,
      my_rejections=",".join(os.path.join(state, "rejected", r) for r in my_rej) if me else None)
    if a.all:
        for u, i in sorted(cl.items()):
            E("claim", unit=u, agent=i["agent"], status=i.get("status"), expires=_ago(i.get("expires")))
        for r in rej:
            E("rejected", report=os.path.join(state, "rejected", r))


# ---------- feedback: issues (harness problems, shared-file changes the integrator should make) ----------
ISSUE_KINDS = ("harness", "data", "types", "config", "pattern")


def _items(state, kind, status=None):
    """[(id, status, title, kind)] of one feedback folder; `kind` is the issue's label or None."""
    out = []
    d = os.path.join(state, kind)
    for f in sorted(os.listdir(d)):
        if not f.endswith(".md"):
            continue
        text = open(os.path.join(d, f)).read()
        m = re.search(r"^status: (\w+)", text, re.M)
        st = m.group(1) if m else "open"
        if status is None or st == status:
            title = re.search(r"^# (.*)", text, re.M)
            k = re.search(r"^kind: (\w+)", text, re.M)
            out.append((f[:-3], st, title.group(1) if title else f, k.group(1) if k else None))
    return out


def _set_kind(path, kind):
    text = open(path).read()
    if re.search(r"^kind: \w+", text, re.M):
        text = re.sub(r"^kind: \w+", f"kind: {kind}", text, count=1, flags=re.M)
    else:
        text = re.sub(r"^(status: \w+)$", rf"\1\nkind: {kind}", text, count=1, flags=re.M)
    with open(path, "w") as f:
        f.write(text)


def _feedback(a, kind):
    cfg, state = _ctx()
    d = os.path.join(state, kind)
    noun = kind[:-1]
    if a.action == "new":
        if not a.title:
            raise common.DhError("title required")
        if not a.kind:
            raise common.DhError(f"--kind required: {', '.join(ISSUE_KINDS)}")
        ident = f"{common.stamp().replace(':', '').replace('-', '')}-{re.sub(r'[^a-z0-9]+', '-', a.title.lower())[:40].strip('-')}"
        body = a.body or (sys.stdin.read() if not sys.stdin.isatty() else "")
        with open(os.path.join(d, ident + ".md"), "w") as f:
            f.write(f"# {a.title}\n\nstatus: open\nkind: {a.kind}\nauthor: {a.agent}\ntime: {common.stamp()}\n\n{body.strip()}\n")
        E(noun, id=ident, status="open", kind=a.kind)
    elif a.action == "list":
        for ident, st, title, k in _items(state, kind, None if a.all else "open"):
            if a.kind and k != a.kind:
                continue
            E(noun, id=ident, status=st, kind=k or "unlabelled", title=title)
    elif a.action == "show":
        E(noun, id=a.title, file=os.path.join(d, a.title + ".md"))
    elif a.action == "label":
        if not a.kind:
            raise common.DhError(f"--kind required: {', '.join(ISSUE_KINDS)}")
        p = os.path.join(d, a.title + ".md")
        if not os.path.exists(p):
            raise common.DhError(f"no {noun} {a.title}")
        _set_kind(p, a.kind)
        E(noun, id=a.title, kind=a.kind)
    elif a.action == "close":
        p = os.path.join(d, a.title + ".md")
        text = open(p).read().replace("status: open", "status: closed", 1)
        with open(p, "w") as f:
            f.write(text + f"\nclosed by {a.agent} {common.stamp()}: {a.body or ''}\n")
        E(noun, id=a.title, closed=1)
    elif a.action == "note":
        p = os.path.join(d, a.title + ".md")
        if not os.path.exists(p) or not a.body:
            raise common.DhError(f"note needs an existing {noun} and -b TEXT")
        with open(p, "a") as f:
            f.write(f"\nnote by {a.agent} {common.stamp()}: {a.body}\n")
        E(noun, id=a.title, noted=1)


def cmd_issue(a):
    _feedback(a, "issues")


# ---------- blocking and Astra ----------
def cmd_block(a):
    cfg, state = _ctx()
    path = os.path.join(state, "blocked.txt")
    lines = open(path).read().splitlines() if os.path.exists(path) else []
    lines = [l for l in lines if l.split("#")[0].strip() != a.unit]
    if not a.remove:
        lines.append(f"{a.unit}  # {a.reason or ''}")
    with open(path, "w") as f:
        f.write("\n".join(lines) + "\n")
    E("block", unit=a.unit, blocked=int(not a.remove))


def cmd_astra(a):
    cfg, state = _ctx()
    if a.action == "release":
        n = 0
        for u, i in claims.all_claims(state).items():
            if i.get("agent") == "astra":
                claims.release(state, u)
                n += 1
        E("astra", released=n)
        return
    m = units.load(state)
    seen, took, skipped = set(), 0, 0
    for line in open(a.queue):
        parts = line.split()
        if len(parts) < 4 or parts[3] in seen or parts[3] not in m.units:
            continue
        seen.add(parts[3])
        try:
            claims.take(state, parts[3], "astra", "astra", None, note="seeded from Astra's queue")
            took += 1
        except common.DhError:
            skipped += 1
    E("astra", seeded=took, already_claimed=skipped, queue=a.queue)


def main(argv=None):
    p = argparse.ArgumentParser(prog="dh", description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd")
    agent_default = os.environ.get("DH_AGENT", "")

    def add(name, fn, help_):
        s = sub.add_parser(name, help=help_)
        s.set_defaults(fn=fn)
        return s

    s = add("packet", packet.command, "locate a frozen function packet in a study index")
    s.add_argument("function")
    s.add_argument("--unit", help="unit to search (defaults to the current worker's unit)")
    s.add_argument("--index", help="packet index JSON path (defaults to the shared packet library)")
    s = add("init", cmd_init, "create the integration branch and config")
    s.add_argument("--base", default="main")
    s = add("config", cmd_config, "show or set config")
    s.add_argument("key", nargs="?")
    s.add_argument("value", nargs="?")
    s = add("units", cmd_units, "unit map: refresh | check | list | of PATH... | funcs [UNIT]")
    s.add_argument("action", choices=["refresh", "check", "list", "of", "funcs"])
    s.add_argument("paths", nargs="*")
    s.add_argument("--report")
    s.add_argument("--top", type=int, default=10)
    s.add_argument("--all", action="store_true", help="funcs: include matched functions")
    s = add("claim", cmd_claim, "take | release | list")
    s.add_argument("action", choices=["take", "release", "list"])
    s.add_argument("unit", nargs="?")
    s.add_argument("--agent", default=agent_default)
    s.add_argument("--branch")
    s.add_argument("--force", action="store_true", help="release someone else's claim (integrator)")
    s = add("start", cmd_start, "claim a unit (or the best open one) and create its worktree")
    s.add_argument("--agent", default=agent_default, required=not agent_default)
    s.add_argument("--unit")
    s.add_argument("--module", choices=["main", "game", "menus", "challenge"])
    s = add("check", cmd_check, "build and diff one function: one verdict line, detail in a file")
    s.add_argument("function", nargs="?")
    s.add_argument("--skip-build", action="store_true",
                   help="diff against the last build; result=stale if it failed or sources changed since")
    s.add_argument("--no-strike", action="store_true",
                   help="do not count this verdict as a strike (scripted candidate/permutation searches)")
    s.add_argument("--unit", nargs="?", const="", metavar="UNIT",
                   help="check every function of the unit against verified integration: lost= and gained=")
    s = add("asm", cmd_asm, "target asm of one function, one basic block per line, jump-table cases marked")
    s.add_argument("function")
    s = add("try", cmd_try, "rank candidate definitions of one function in place (no ninja, no strikes)")
    s.add_argument("function")
    s.add_argument("candidates", help="file of definitions separated by ==== lines, a directory of .c files, "
                                      "or a .py file with gen(body) yielding (label, definition)")
    s.add_argument("--perm", action="store_true", help="also try every order of the //PERM_BEGIN..//PERM_END lines")
    s.add_argument("--limit", type=int, default=720, help="--perm: at most this many candidates")
    s.add_argument("--all", action="store_true", help="keep going after a match (rank everything)")
    s = add("handin", cmd_handin, "rebase onto integration and queue this branch for the gate")
    s.add_argument("-m", "--message")
    s.add_argument("--tokens", type=int, help="optional: tokens used, for metrics, if you know them")
    s.add_argument("--wait", action="store_true", help="run the gate now and print its verdict")
    s.add_argument("--branch", help="queue a branch with no dh worktree as is (e.g. astra-batch2)")
    s.add_argument("--agent", default=agent_default, help="claim owner for --branch")
    s = add("done", cmd_done, "finish: release this worktree's claim, remove worktree and branch")
    s.add_argument("--force", action="store_true", help="also with unhanded-in commits (the branch is kept)")
    s = add("gate", cmd_gate, "process the hand-in queue")
    s.add_argument("--wait", action="store_true", help="wait for the lock instead of exiting busy")
    s = add("status", cmd_status, "one-line summary (--all lists claims and rejections)")
    s.add_argument("--agent", default=agent_default)
    s.add_argument("--all", action="store_true")
    s = add("issue", cmd_issue, "new | list | show | label | note | close: harness problems and shared-file "
                                "changes for the integrator")
    s.add_argument("action", choices=["new", "list", "show", "label", "note", "close"])
    s.add_argument("--kind", choices=ISSUE_KINDS,
                   help="new/label: what the issue needs (harness: dh or tools; data: splits, .data/.bss/rodata "
                        "layout; types: structs, prototypes, names; config: configure.py, flags, symbols; "
                        "pattern: a compiler idiom for decomp_knowledge.md); list: only this kind")
    s.add_argument("title", nargs="?", default="")
    s.add_argument("-b", "--body")
    s.add_argument("--agent", default=agent_default or "unknown")
    s.add_argument("--all", action="store_true")
    s = add("block", cmd_block, "mark a unit blocked (skipped by `start`)")
    s.add_argument("unit")
    s.add_argument("reason", nargs="?")
    s.add_argument("--remove", action="store_true")
    s = add("astra", cmd_astra, "seed | release claims for Astra's queue")
    s.add_argument("action", choices=["seed", "release"])
    s.add_argument("--queue", default="/home/plex/repos/mssb-dtk-astra/.scratch/queue.txt")

    a = p.parse_args(argv)
    if not getattr(a, "fn", None):
        p.print_help()
        return 0
    try:
        return a.fn(a) or 0
    except common.DhError as e:
        msg = str(e).strip().splitlines()
        E("error", cmd=a.cmd, why=msg[0][:300] if msg else "")
        if len(msg) > 1:
            print("\n".join(msg[1:8]), file=sys.stderr)
        return e.exit_code
