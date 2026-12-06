"""Map repo paths to ownership units.

A unit is a report.json unit name (module-qualified, e.g. "main/Unknown/gap_800A97D0",
"challenge/challenge/rep_0610"). Its files are its source plus headers / .inc files that share
its directory and stem. Paths no unit owns are either free (notes anyone may write) or shared
(only an integrator may change them).
"""
import fnmatch
import json
import os
import re

from . import common, consts

# writable by any claimed worker: per-unit notes are checked separately (own unit only)
FREE_GLOBS = [
    ".agent/lessons/*", ".agent/attempts/*",
    "queue.log", "working_progress.md",
]
UNIT_NOTES = re.compile(r"^\.agent/units/(.+)\.md$")
HARNESS_PREFIX = "tools/harness/"
SRC_EXT = (".c", ".cpp", ".cp", ".s")
SMALL = 0x400


class UnitMap:
    def __init__(self, units):
        # units: {unit_name: {"source": "src/...c", "module": "main", "unmatched_bytes": int, ...}}
        self.units = units
        self.by_source = {}
        self.extra = {}  # header/.inc included by exactly one unit source -> that unit
        self.by_stem = {}  # (dir under src/include, stem) -> unit
        for name, u in units.items():
            src = u.get("source")
            if not src:
                continue
            self.by_source[src] = name
            for x in u.get("extra_files", []):
                self.extra[x] = name
            rel = src[len("src/"):] if src.startswith("src/") else src
            d, f = os.path.split(rel)
            stem = os.path.splitext(f)[0]
            self.by_stem.setdefault((d, stem), name)

    def unit_of(self, path):
        """Return (kind, unit): kind is 'unit', 'notes', 'free' or 'shared'."""
        path = path.replace(os.sep, "/")
        m = UNIT_NOTES.match(path)
        if m:
            return "notes", common.unslug(m.group(1))
        if any(fnmatch.fnmatch(path, g) for g in FREE_GLOBS):
            return "free", None
        if path in self.by_source:
            return "unit", self.by_source[path]
        if path in self.extra:
            return "unit", self.extra[path]
        for root in ("src/", "include/"):
            if path.startswith(root):
                rel = path[len(root):]
                d, f = os.path.split(rel)
                stem, ext = os.path.splitext(f)
                if (d, stem) in self.by_stem:
                    return "unit", self.by_stem[(d, stem)]
                if ext == ".inc":
                    # rep_0610_assets.inc belongs to rep_0610: longest stem prefix in the same dir
                    best = None
                    for (dd, s), name in self.by_stem.items():
                        if dd == d and stem.startswith(s + "_") and (best is None or len(s) > len(best[0])):
                            best = (s, name)
                    if best:
                        return "unit", best[1]
        return "shared", None


def from_report(report_path):
    with open(report_path) as f:
        r = json.load(f)
    units = {}
    for u in r.get("units", []):
        md = u.get("metadata", {})
        if md.get("auto_generated"):
            continue
        fns = u.get("functions", [])
        unmatched = [f for f in fns if f.get("fuzzy_match_percent", 0) < 100.0]
        units[u["name"]] = {
            "source": md.get("source_path"),
            "module": md.get("module_name"),
            "functions": len(fns),
            "unmatched": len(unmatched),
            "unmatched_bytes": sum(int(f.get("size", 0)) for f in unmatched),
            # quick wins: unmatched functions up to SMALL bytes, which is what an agent matches in a session
            "small_unmatched": sum(1 for f in unmatched if int(f.get("size", 0)) <= SMALL),
            "data_sections": sorted({s.get("name") for s in u.get("sections", [])
                                     if s.get("name") not in (".text", ".init", "extab", "extabindex")}),
        }
    return units


def matched_keys(report_path, root=None):
    """Matched functions keyed by (module, virtual address) so renames and unit moves are not losses.
    With the checkout `root`, a function whose relocations point at another constant or symbol
    (dh/consts.py; objdiff's report does not compare them) is not matched."""
    with open(report_path) as f:
        r = json.load(f)
    bad = consts.false_matches(root, r) if root else set()
    out = {}
    for u in r.get("units", []):
        mod = u.get("metadata", {}).get("module_name")
        for f in u.get("functions", []):
            if f.get("fuzzy_match_percent", 0) == 100.0 and (u["name"], f.get("name")) not in bad:
                va = f.get("metadata", {}).get("virtual_address") or f.get("address")
                out[f"{mod}:{va}"] = f.get("name")
    return out


INCLUDE_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def add_sole_includes(units, root):
    """A header or .inc that exactly one unit source includes (and no unit owns by name) belongs to it."""
    m = UnitMap(units)
    includers = {}
    for name, u in units.items():
        src = u.get("source")
        if not src or not os.path.exists(os.path.join(root, src)):
            continue
        try:
            text = open(os.path.join(root, src), errors="ignore").read()
        except OSError:
            continue
        for inc in INCLUDE_RE.findall(text):
            for cand in (os.path.join("include", inc), os.path.join(os.path.dirname(src), inc)):
                cand = os.path.normpath(cand).replace(os.sep, "/")
                if os.path.exists(os.path.join(root, cand)):
                    includers.setdefault(cand, set()).add(name)
                    break
    for path, who in includers.items():
        if len(who) == 1 and m.unit_of(path)[0] == "shared":
            units[next(iter(who))].setdefault("extra_files", []).append(path)
    return units


def cache_path(state):
    return os.path.join(state, "units.json")


def load(state):
    data = common.read_json(cache_path(state))
    if data is None:
        raise common.DhError("no unit map yet: run `dh units refresh` (needs a built report.json)")
    return UnitMap(data)


def refresh(state, report_path, root=None):
    units = from_report(report_path)
    if root:
        add_sole_includes(units, root)
    common.write_json(cache_path(state), units)
    return UnitMap(units)


def check(umap, root):
    """Classify every file under src/ and include/; report what no unit owns."""
    shared, owned = [], 0
    for base in ("src", "include"):
        for dp, _, files in os.walk(os.path.join(root, base)):
            for f in files:
                rel = os.path.relpath(os.path.join(dp, f), root).replace(os.sep, "/")
                kind, _ = umap.unit_of(rel)
                if kind == "unit":
                    owned += 1
                else:
                    shared.append(rel)
    dup = {}
    for (d, s), name in umap.by_stem.items():
        dup.setdefault(s, []).append(name)
    collisions = {s: n for s, n in dup.items() if len(n) > 1}
    return owned, sorted(shared), collisions
