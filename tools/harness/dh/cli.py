"""dh: decomp harness for parallel agents. Run `dh help` or see .agent/harness/README.md."""
import argparse
import os
import re
import sys

from . import claims, common, deploy, gate, units, worker


def _ctx():
    state = common.state_dir()
    return common.load_config(), state


def _ttl(cfg):
    return cfg["claim_ttl_hours"]


def _ago(t):
    if t is None:
        return "never"
    d = t - common.now()
    sign = "in " if d > 0 else ""
    d = abs(d)
    s = f"{int(d // 3600)}h{int(d % 3600 // 60):02d}m"
    return sign + s + ("" if sign else " ago")


# ---------- setup ----------
def cmd_init(a):
    cfg, state = _ctx()
    base = cfg["base_checkout"]
    br = cfg["integration_branch"]
    if not common.git(["rev-parse", "--verify", "--quiet", f"refs/heads/{br}"], cwd=base, check=False):
        common.git(["branch", br, a.base], cwd=base)
        common.say(f"created {br} at {a.base}")
    else:
        common.say(f"{br} exists at {common.git(['rev-parse', '--short', br], cwd=base)}")
    common.save_config(cfg)
    if a.harness_ref:
        common.say("deployed harness " + deploy.deploy(cfg, state, a.harness_ref))
    common.say(f"state: {state}")


def cmd_config(a):
    cfg, state = _ctx()
    if a.key is None:
        for k in sorted(common.DEFAULT_CONFIG):
            common.say(f"{k} = {cfg[k]!r}")
        return
    if a.value is None:
        common.say(repr(cfg[a.key]))
        return
    import json
    try:
        val = json.loads(a.value)
    except ValueError:
        val = a.value
    if a.key not in common.DEFAULT_CONFIG:
        raise common.DhError(f"unknown key {a.key}")
    cfg[a.key] = val
    common.save_config(cfg)
    common.say(f"{a.key} = {val!r}")


def cmd_deploy(a):
    cfg, state = _ctx()
    common.say("deployed harness " + deploy.deploy(cfg, state, a.ref or cfg["integration_branch"]))


# ---------- units ----------
def cmd_units(a):
    cfg, state = _ctx()
    if a.action == "refresh":
        rp = a.report or os.path.join(cfg["base_checkout"], cfg["report_path"])
        m = units.refresh(state, rp, common.repo_root())
        common.say(f"{len(m.units)} units from {rp}")
        return
    m = units.load(state)
    if a.action == "check":
        owned, shared, coll = units.check(m, common.repo_root())
        common.say(f"{owned} files belong to a unit; {len(shared)} are shared or unowned")
        for p in shared[: a.top]:
            common.say("  shared: " + p)
        for s, n in sorted(coll.items())[: a.top]:
            common.say(f"  same stem in several dirs: {s}: {', '.join(n)}")
    elif a.action == "of":
        for p in a.paths:
            common.say(f"{p}: {m.unit_of(p)}")
    elif a.action == "list":
        live = {u for u, i in claims.all_claims(state).items() if not claims.expired(i)}
        for n in claims.rank(m, live, claims.blocked(state))[: a.top]:
            u = m.units[n]
            common.say(f"{u['unmatched_bytes']:7d} B  {u['unmatched']:3d} fns  {'data ' if u['data_sections'] else '     '}{n}")


# ---------- claims and workers ----------
def cmd_claim(a):
    cfg, state = _ctx()
    if a.action == "list":
        cl = claims.all_claims(state)
        if not cl:
            common.say("no claims")
        for u, i in sorted(cl.items()):
            exp = "never" if i.get("expires") is None else _ago(i["expires"])
            flag = " EXPIRED" if claims.expired(i) else ""
            common.say(f"{i['agent']:12} {i.get('status', ''):10} expires {exp:12}{flag}  {u}  [{i['branch']}]")
        return
    if not a.unit:
        raise common.DhError("unit required")
    if a.action == "take":
        i = claims.take(state, a.unit, a.agent, a.branch or worker.branch_name(a.agent, a.unit), _ttl(cfg))
        common.say(f"claimed {a.unit} for {i['agent']}")
    elif a.action == "renew":
        claims.renew(state, a.unit, a.agent, _ttl(cfg))
        common.say(f"renewed {a.unit}")
    elif a.action == "release":
        claims.release(state, a.unit, None if a.force else a.agent)
        common.say(f"released {a.unit}")


def cmd_start(a):
    cfg, state = _ctx()
    live = [i for i in claims.all_claims(state).values()
            if not claims.expired(i) and i.get("agent") not in ("astra",) and i.get("status") == "working"]
    agents = {i["agent"] for i in live}
    if a.agent not in agents and len(agents) >= cfg["max_agents"]:
        raise common.DhError(f"max_agents={cfg['max_agents']} already working: {', '.join(sorted(agents))}")
    m = units.load(state)
    unit, branch, wt = worker.start(cfg, state, m, a.agent, a.unit, a.module)
    notes = os.path.join(wt, ".agent", "units", common.slug(unit) + ".md")
    u = m.units.get(unit, {})
    common.say(f"unit:     {unit}\nsource:   {u.get('source')}\nunmatched: {u.get('unmatched', '?')} functions, "
               f"{u.get('unmatched_bytes', '?')} bytes\nbranch:   {branch}\nworktree: {wt}\nnotes:    {notes}"
               f"{'' if os.path.exists(notes) else ' (none yet)'}\nnext:     cd {wt}; work; commit; `dh handin`")


def cmd_handin(a):
    cfg, state = _ctx()
    if a.branch:
        if not a.agent:
            raise common.DhError("--branch needs --agent (the claim owner, e.g. astra)")
        item = worker.handin_external(cfg, state, a.branch, a.agent, a.message)
    else:
        item = worker.handin(cfg, state, message=a.message, tokens=a.tokens)
    common.say(f"queued {item['branch']} at {item['head'][:8]} ({', '.join(item['units'])}); "
               f"the gate will accept or reject it; check with `dh status`")


def cmd_renew(a):
    cfg, state = _ctx()
    w = worker.here()
    for u in claims.by_branch(state, w["branch"]):
        claims.renew(state, u, w["agent"], _ttl(cfg))
    common.say("renewed")


# ---------- gate ----------
def cmd_gate(a):
    cfg, state = _ctx()
    res = gate.run(cfg, state)
    if not res:
        common.say("queue empty")
    for r in res:
        if r["result"] == "accepted":
            common.say(f"ACCEPTED {r['branch']} -> {r['merged'][:8]}, +{len(r['gained'])} matched"
                       + "".join("\n  " + n for n in r.get("notes", [])))
        elif r["result"] == "rejected":
            common.say(f"REJECTED {r['branch']} at {r['step']}: {r['report']}")
        else:
            common.say(f"{r['result'].upper()}: {r.get('detail', '')}")


def cmd_approve(a):
    """By convention only the user runs this; it is not access-controlled."""
    cfg, state = _ctx()
    head = common.git(["rev-parse", a.branch], cwd=cfg["base_checkout"])
    with open(os.path.join(state, "approvals", head), "w") as f:
        f.write(f"approved {a.branch} {common.stamp()}\n")
    common.say(f"approved protected changes on {a.branch} at {head[:8]}")


# ---------- status ----------
def cmd_status(a):
    cfg, state = _ctx()
    integ = cfg["integration_branch"]
    head = common.git(["rev-parse", "--short", integ], cwd=cfg["base_checkout"], check=False)
    base = common.read_json(os.path.join(state, "baseline.json")) or {}
    common.say(f"integration {integ} @ {head or '(missing)'}; matched at last gate build: {len(base.get('matched', {})) or '?'}"
               f"; harness deployed: {deploy.current(state) or 'none'}")
    q = sorted(os.listdir(os.path.join(state, "queue")))
    common.say(f"queue: {len(q)}" + "".join("\n  " + x for x in q))
    rej = sorted(os.listdir(os.path.join(state, "rejected")))
    common.say(f"rejected (waiting for owner): {len(rej)}" + "".join("\n  " + x for x in rej))
    cmd_claim(argparse.Namespace(action="list", unit=None))
    issues = _items(state, "issues", "open")
    reqs = _items(state, "requests", "open")
    common.say(f"open harness issues: {len(issues)}; open requests: {len(reqs)}")


# ---------- feedback: issues (harness problems) and requests (shared-file changes) ----------
def _items(state, kind, status=None):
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
            out.append((f[:-3], st, title.group(1) if title else f))
    return out


def _feedback(a, kind):
    cfg, state = _ctx()
    d = os.path.join(state, kind)
    if a.action == "new":
        ident = f"{common.stamp().replace(':', '').replace('-', '')}-{re.sub(r'[^a-z0-9]+', '-', a.title.lower())[:40].strip('-')}"
        body = a.body or (sys.stdin.read() if not sys.stdin.isatty() else "")
        with open(os.path.join(d, ident + ".md"), "w") as f:
            f.write(f"# {a.title}\n\nstatus: open\nauthor: {a.agent}\ntime: {common.stamp()}\n\n{body.strip()}\n")
        common.say(f"{kind[:-1]} {ident}")
    elif a.action == "list":
        for ident, st, title in _items(state, kind, None if a.all else "open"):
            common.say(f"{st:7} {ident}  {title}")
    elif a.action == "show":
        common.say(open(os.path.join(d, a.title + ".md")).read())
    elif a.action == "close":
        p = os.path.join(d, a.title + ".md")
        text = open(p).read().replace("status: open", "status: closed", 1)
        with open(p, "w") as f:
            f.write(text + f"\nclosed by {a.agent} {common.stamp()}: {a.body or ''}\n")
        common.say(f"closed {a.title}")


def cmd_issue(a):
    _feedback(a, "issues")


def cmd_request(a):
    _feedback(a, "requests")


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
    common.say(("unblocked " if a.remove else "blocked ") + a.unit)


def cmd_astra(a):
    cfg, state = _ctx()
    if a.action == "release":
        n = 0
        for u, i in claims.all_claims(state).items():
            if i.get("agent") == "astra":
                claims.release(state, u)
                n += 1
        common.say(f"released {n} astra claims")
        return
    m = units.load(state)
    seen, took, skipped = set(), 0, []
    for line in open(a.queue):
        parts = line.split()
        if len(parts) < 4:
            continue
        unit = parts[3]
        if unit in seen or unit not in m.units:
            continue
        seen.add(unit)
        try:
            claims.take(state, unit, "astra", "astra", None, note="seeded from Astra's queue")
            took += 1
        except common.DhError as e:
            skipped.append(str(e))
    common.say(f"seeded {took} astra claims from {a.queue}; {len(skipped)} already claimed")
    for s in skipped[:10]:
        common.say("  " + s)


def main(argv=None):
    p = argparse.ArgumentParser(prog="dh", description=__doc__)
    sub = p.add_subparsers(dest="cmd")
    agent_default = os.environ.get("DH_AGENT", "")

    s = sub.add_parser("init", help="create the integration branch and config")
    s.add_argument("--base", default="main")
    s.add_argument("--harness-ref", default=None, help="deploy the harness from this ref")
    s.set_defaults(fn=cmd_init)

    s = sub.add_parser("config", help="show or set config")
    s.add_argument("key", nargs="?")
    s.add_argument("value", nargs="?")
    s.set_defaults(fn=cmd_config)

    s = sub.add_parser("deploy", help="deploy the harness from a ref (default: integration)")
    s.add_argument("ref", nargs="?")
    s.set_defaults(fn=cmd_deploy)

    s = sub.add_parser("units", help="unit map: refresh | check | list | of PATH...")
    s.add_argument("action", choices=["refresh", "check", "list", "of"])
    s.add_argument("paths", nargs="*")
    s.add_argument("--report")
    s.add_argument("--top", type=int, default=30)
    s.set_defaults(fn=cmd_units)

    s = sub.add_parser("claim", help="take | renew | release | list")
    s.add_argument("action", choices=["take", "renew", "release", "list"])
    s.add_argument("unit", nargs="?")
    s.add_argument("--agent", default=agent_default)
    s.add_argument("--branch")
    s.add_argument("--force", action="store_true", help="release someone else's claim (integrator)")
    s.set_defaults(fn=cmd_claim)

    s = sub.add_parser("start", help="claim a unit (or the best open one) and create its worktree")
    s.add_argument("--agent", default=agent_default, required=not agent_default)
    s.add_argument("--unit")
    s.add_argument("--module", choices=["main", "game", "menus", "challenge"])
    s.set_defaults(fn=cmd_start)

    s = sub.add_parser("renew", help="renew this worktree's claims")
    s.set_defaults(fn=cmd_renew)

    s = sub.add_parser("handin", help="rebase onto integration and queue this branch for the gate")
    s.add_argument("-m", "--message")
    s.add_argument("--tokens", type=int, help="tokens this session used, for metrics")
    s.add_argument("--branch", help="queue a branch with no dh worktree as is (e.g. astra-batch2)")
    s.add_argument("--agent", default=agent_default, help="claim owner for --branch")
    s.set_defaults(fn=cmd_handin)

    s = sub.add_parser("gate", help="process the hand-in queue")
    s.set_defaults(fn=cmd_gate)

    s = sub.add_parser("approve", help="(user) approve protected harness changes on a branch")
    s.add_argument("branch")
    s.set_defaults(fn=cmd_approve)

    s = sub.add_parser("status", help="integration, queue, rejections, claims")
    s.set_defaults(fn=cmd_status)

    for name, fn, what in (("issue", cmd_issue, "a problem with the harness itself"),
                           ("request", cmd_request, "a change to a shared file, for the integrator")):
        s = sub.add_parser(name, help=f"new | list | show | close: {what}")
        s.add_argument("action", choices=["new", "list", "show", "close"])
        s.add_argument("title", nargs="?", default="")
        s.add_argument("-b", "--body")
        s.add_argument("--agent", default=agent_default or "unknown")
        s.add_argument("--all", action="store_true")
        s.set_defaults(fn=fn)

    s = sub.add_parser("block", help="mark a unit blocked (skipped by `next`)")
    s.add_argument("unit")
    s.add_argument("reason", nargs="?")
    s.add_argument("--remove", action="store_true")
    s.set_defaults(fn=cmd_block)

    s = sub.add_parser("astra", help="seed | release claims for Astra's queue")
    s.add_argument("action", choices=["seed", "release"])
    s.add_argument("--queue", default="/home/plex/repos/mssb-dtk-astra/.scratch/queue.txt")
    s.set_defaults(fn=cmd_astra)

    a = p.parse_args(argv)
    if not getattr(a, "fn", None):
        p.print_help()
        return 0
    if hasattr(a, "agent") and a.cmd in ("claim",) and a.action != "list" and not a.agent:
        p.error("--agent (or DH_AGENT) required")
    try:
        a.fn(a)
    except common.DhError as e:
        print(f"dh: {e}", file=sys.stderr)
        return 1
    return 0
