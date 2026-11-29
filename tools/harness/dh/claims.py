"""Unit claims stored as directories under <state>/claims/<unit slug>/.

Every change to claims (take, update, release) holds an exclusive flock on claims/.lock, so
checking a claim and replacing an expired one is a single step: two agents racing for the same
free or expired unit cannot both win. The fixture tests race 8 processes to check this.
"""
import contextlib
import fcntl
import functools
import os
import shutil
import uuid

from . import common

OWNER = "owner.json"


@contextlib.contextmanager
def _locked(state):
    with open(os.path.join(state, "claims", ".lock"), "a") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        try:
            yield
        finally:
            fcntl.flock(f, fcntl.LOCK_UN)


def _serial(fn):
    @functools.wraps(fn)
    def inner(state, *a, **k):
        with _locked(state):
            return fn(state, *a, **k)
    return inner


def _dir(state, unit):
    return os.path.join(state, "claims", common.slug(unit))


def get(state, unit):
    return common.read_json(os.path.join(_dir(state, unit), OWNER))


def expired(info, t=None):
    exp = (info or {}).get("expires")
    return exp is not None and exp < (t or common.now())


@_serial
def take(state, unit, agent, branch, ttl_hours, note=None):
    d = _dir(state, unit)
    info = {"unit": unit, "agent": agent, "branch": branch, "since": common.now(),
            "expires": None if ttl_hours is None else common.now() + ttl_hours * 3600,
            "status": "working", "note": note}
    for _ in range(2):
        try:
            os.mkdir(d)
        except FileExistsError:
            cur = get(state, unit)
            if cur is None:
                # directory exists but no owner file: another taker is mid-claim, or one crashed
                try:
                    age = common.now() - os.path.getmtime(d)
                except FileNotFoundError:
                    continue
                if age < 60:
                    raise common.Conflict(f"{unit} is being claimed right now")
                cur = {"expires": 0}
            elif cur.get("agent") == agent and cur.get("branch") == branch:
                return cur  # already ours
            if not expired(cur):
                raise common.Conflict(f"{unit} is claimed by {cur.get('agent')} ({cur.get('branch')})")
            tomb = os.path.join(state, "claims", f".expired-{common.slug(unit)}-{uuid.uuid4().hex}")
            try:
                os.rename(d, tomb)
            except (FileNotFoundError, OSError):
                raise common.Conflict(f"{unit}: lost the race for an expired claim")
            shutil.rmtree(tomb, ignore_errors=True)
            continue
        common.write_json(os.path.join(d, OWNER), info)
        return info
    raise common.DhError(f"{unit}: could not claim")


def _owned(state, unit, agent):
    cur = get(state, unit)
    if not cur:
        raise common.DhError(f"{unit} is not claimed")
    if agent is not None and cur.get("agent") != agent:
        raise common.Conflict(f"{unit} is claimed by {cur.get('agent')}, not {agent}")
    return cur


@_serial
def update(state, unit, agent=None, **fields):
    cur = _owned(state, unit, agent)
    cur.update(fields)
    common.write_json(os.path.join(_dir(state, unit), OWNER), cur)
    return cur


def renew(state, unit, agent, ttl_hours):
    return update(state, unit, agent, expires=common.now() + ttl_hours * 3600)


@_serial
def release(state, unit, agent=None):
    _owned(state, unit, agent)
    tomb = os.path.join(state, "claims", f".released-{common.slug(unit)}-{uuid.uuid4().hex}")
    os.rename(_dir(state, unit), tomb)
    shutil.rmtree(tomb, ignore_errors=True)


def all_claims(state):
    out = {}
    root = os.path.join(state, "claims")
    for name in os.listdir(root):
        if name.startswith("."):
            continue
        info = common.read_json(os.path.join(root, name, OWNER))
        if info:
            out[info["unit"]] = info
    return out


def by_branch(state, branch):
    return {u: i for u, i in all_claims(state).items() if i.get("branch") == branch}


def blocked(state):
    path = os.path.join(state, "blocked.txt")
    if not os.path.exists(path):
        return set()
    with open(path) as f:
        return {l.split("#")[0].strip() for l in f if l.split("#")[0].strip()}


def rank(umap, claimed, blocked_units):
    """Open units, best first: most small unmatched functions (quick wins), data already split
    counts 1.5x; unmatched bytes break ties and rank units with only large functions left."""
    rows = []
    for name, u in umap.units.items():
        if name in claimed or name in blocked_units or not u.get("source") or u.get("unmatched_bytes", 0) == 0:
            continue
        ready = 1.5 if u.get("data_sections") else 1.0
        rows.append((u.get("small_unmatched", 0) * ready, u["unmatched_bytes"] * ready, name))
    rows.sort(reverse=True)
    return [r[-1] for r in rows]


def next_unit(state, umap, agent, branch_for, ttl_hours, module=None):
    """Claim the best open unit; retries down the list if another agent wins a race."""
    live = {u for u, i in all_claims(state).items() if not expired(i)}
    for name in rank(umap, live, blocked(state)):
        if module and umap.units[name].get("module") != module:
            continue
        try:
            return take(state, name, agent, branch_for(name), ttl_hours)
        except common.DhError:
            continue
    raise common.Conflict("no open unit to claim")
