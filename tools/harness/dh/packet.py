"""Read the packet index as data and locate one frozen source-reading aid."""
import hashlib
import json
import os
from pathlib import Path
import re
import tempfile

from . import asmview, common, gate, worker


def _unique_keys(items):
    obj = {}
    for key, value in items:
        if key in obj:
            raise common.DhError("packet index contains duplicate keys")
        obj[key] = value
    return obj


def _safe_label(value):
    return isinstance(value, str) and bool(value) and all(ch.isprintable() for ch in value)


def _read_index(index):
    try:
        root = index.parent.resolve(strict=True)
        index = (root / index.name).resolve(strict=True)
        if index.parent != root or not index.is_file():
            raise common.DhError("packet index must be a regular file in its study directory")
        doc = json.loads(index.read_text(encoding="utf-8"), object_pairs_hook=_unique_keys)
    except (OSError, RuntimeError, UnicodeError, ValueError) as e:
        raise common.DhError("cannot read a valid packet JSON index") from e
    if (not isinstance(doc, dict) or type(doc.get("schema_version")) is not int
            or doc["schema_version"] != 1):
        raise common.DhError("unsupported packet index schema")
    commit = doc.get("commit")
    if not isinstance(commit, str) or not re.fullmatch("[0-9a-fA-F]{40}", commit):
        raise common.DhError("packet index needs a full 40-digit snapshot commit")
    functions = doc.get("functions")
    if not isinstance(functions, dict) or not all(
            _safe_label(k) and isinstance(v, dict) for k, v in functions.items()):
        raise common.DhError("malformed packet index units")
    return root, commit.lower(), functions


def _lookup(catalog, function, unit):
    root, commit, functions = catalog
    if unit is None:
        choices = [key for key, group in functions.items() if function in group]
        if len(choices) > 1:
            raise common.DhError("ambiguous function; select its unit with --unit")
        if not choices:
            raise common.DhError("function is missing from this packet index")
        unit = choices[0]
    entry = functions.get(unit, {}).get(function)
    if not isinstance(entry, dict):
        raise common.DhError("function is missing from the selected unit")
    rel = entry.get("packet")
    if (not _safe_label(rel) or "\\" in rel or rel.split("/")[0] != "packets"
            or {"", ".", ".."}.intersection(rel.split("/")) or not rel.endswith(".txt")):
        raise common.DhError("invalid packet path in index")
    try:
        path = (root / rel).resolve(strict=True)
        path.relative_to(root / "packets")
        if path.suffix != ".txt" or not path.is_file() or not _safe_label(str(path)):
            raise ValueError("invalid packet file")
    except (OSError, RuntimeError, ValueError) as e:
        raise common.DhError("packet is missing or outside the study packet directory") from e
    return unit, commit.lower(), path



def _index_path(cfg, state, explicit=None):
    selected = explicit or os.environ.get("DH_PACKET_INDEX")
    if selected:
        return Path(selected)
    setting = cfg.get("packet_index")
    if not isinstance(setting, str) or not setting:
        raise common.DhError("no packet index configured")
    return Path(state) / setting


def read_report(cfg, state, worker_root=None):
    """A built worker owns its report, otherwise use the checked integration snapshot."""
    local = Path(worker_root) / cfg["report_path"] if worker_root else None
    if local and local.is_file():
        return json.loads(local.read_text()), "worker-build"
    return gate.verified_report(cfg, state), "verified-integration"


def ordered_functions(unit):
    return sorted(unit.get("functions", []), key=lambda fn: int(fn.get("size", 0)))


def _store_fallback(state, content):
    data = content.encode()
    key = hashlib.sha256(data).hexdigest()
    folder = Path(state) / "pickup-packets" / key[:2]
    dest = folder / (key + ".txt")
    if dest.is_file():
        return dest
    folder.mkdir(parents=True, exist_ok=True)
    name = None
    try:
        with tempfile.NamedTemporaryFile(dir=folder, delete=False) as f:
            name = f.name
            f.write(data)
        os.replace(name, dest)
    finally:
        if name and os.path.exists(name):
            os.unlink(name)
    return dest


class Pickup:
    """Resolve packet pointers once for a unit and share a fallback across uncovered rows."""
    def __init__(self, cfg, state, head, report, origin, unit, catalog=None, root=None):
        self.cfg, self.state, self.head = cfg, state, head
        self.report, self.origin, self.unit = report, origin, unit
        self.fallback = None
        self.fallback_tried = False
        self.catalog = catalog
        self.root = root
        self._pooled = None

    def pooled(self):
        """Functions whose target asm offsets a .bss/.data base into a second pointer: MWCC data
        pooling of file statics (decomp_knowledge.md section 1), not an unfixable struct fold."""
        if self._pooled is None:
            try:
                self._pooled = asmview.pooled_functions(self.root, self.unit["name"]) if self.root else set()
            except (OSError, ValueError):
                self._pooled = set()
        return self._pooled

    def fields(self, function):
        out = self._packet_fields(function)
        if function in self.pooled():
            out["hint"] = "pooled-statics"
        return out

    @classmethod
    def open(cls, cfg, state, root, head, report, origin, unit):
        try:
            catalog = _read_index(_index_path(cfg, state))
        except (OSError, common.DhError, ValueError):
            catalog = None
        if head is None:
            head = common.git(["rev-parse", "--verify", "HEAD^{commit}"], cwd=root)
        return cls(cfg, state, head, report, origin, unit, catalog, root)

    def _packet_fields(self, function):
        if self.catalog is not None:
            try:
                _, commit, path = _lookup(self.catalog, function, self.unit["name"])
            except common.DhError:
                pass
            else:
                return dict(packet=path, packet_kind="research", packet_freshness=(
                    "same-commit" if self.head == commit else "different-commit"))
        if not self.fallback_tried:
            self.fallback_tried = True
            try:
                self.fallback = self._make_fallback()
            except (OSError, TypeError, ValueError):
                pass  # Optional metadata must never interrupt a claim or function listing.
        if self.fallback is None:
            return {}
        return dict(packet=self.fallback, packet_kind="unit-report", packet_freshness=self.origin)

    def _make_fallback(self):
        unit = self.unit["name"]
        metadata = self.unit.get("metadata", {})
        module, _, stem = unit.partition("/")
        build = Path(self.cfg["report_path"]).parent
        if module != "main":
            build /= module
        source = metadata.get("source_path")
        lines = [f"Unit {unit}", f"Checkout {self.head}", f"Report {self.origin}"]
        revision = self.report.get("dh_integration_head")
        if revision:
            lines.append(f"Verified report commit {revision}")
        if source:
            lines.append(f"Source {source}")
        lines += [f"Target assembly: {build / 'asm' / (stem + '.s')} (created by the first dh check or dh asm;",
                  "  `tools/harness/bin/dh asm FUNCTION` prints one function a basic block per line, cases marked)",
                  "A recorded attempt in .agent/attempts/ compiled at its own snapshot: `dh try FUNCTION <attempt.c>`",
                  "  says in a second whether it still builds and how many lines it is off.",
                  "Search for your symbol below. Verify a draft in the claimed checkout with",
                  "tools/harness/bin/dh check FUNCTION", "", "Function | Module address | Bytes | Match (%)"]
        for fn in ordered_functions(self.unit):
            addr = fn.get("metadata", {}).get("virtual_address") or fn.get("address")
            address = hex(int(addr)) if addr is not None else "-"
            hint = " | hint=pooled-statics" if fn["name"] in self.pooled() and fn.get("fuzzy_match_percent", 0) < 100 else ""
            lines.append(f"{fn['name']} | {address} | {fn.get('size', 0)} | {fn.get('fuzzy_match_percent', 0)}{hint}")
        return _store_fallback(self.state, "\n".join(lines) + "\n")


def command(args):
    if not _safe_label(args.function) or (args.unit is not None and not _safe_label(args.unit)):
        raise common.DhError("invalid function or unit name")
    root = common.repo_root()
    override = args.index or os.environ.get("DH_PACKET_INDEX")
    strict = bool(override)
    state = Path(os.environ.get("DH_STATE") or (Path(common.common_dir(root)) / "dh"))
    if not strict and not state.is_dir():
        raise common.DhError("no shared packet library or local harness state; pass --index")
    cfg = {} if strict else common.load_config(root)
    marker = common.read_json(os.path.join(root, worker.MARKER))
    unit = args.unit
    if unit is None and marker is not None:
        if not isinstance(marker, dict) or not _safe_label(marker.get("unit")):
            raise common.DhError("invalid worker marker; pass --unit explicitly")
        unit = marker["unit"]
    catalog = None
    try:
        catalog = _read_index(_index_path(cfg, state, args.index))
        selected, commit, path = _lookup(catalog, args.function, unit)
    except common.DhError:
        if strict:
            raise
    else:
        ref = "HEAD" if strict or marker else "refs/heads/" + cfg["integration_branch"]
        head = common.git(["rev-parse", "--verify", ref + "^{commit}"], cwd=root)
        common.emit("packet", unit=selected, fn=args.function, snapshot=commit, head=head,
                    freshness="same-commit" if head == commit else "different-commit", path=path)
        return
    report, origin = read_report(cfg, state, root if marker else None)
    choices = [u for u in report.get("units", []) if (unit is None or u["name"] == unit)
               and any(fn["name"] == args.function for fn in u.get("functions", []))]
    if len(choices) != 1:
        raise common.DhError("unknown or ambiguous function in the current report; select its unit with --unit")
    head = common.git(["rev-parse", "--verify", "HEAD^{commit}"], cwd=root) if marker else report["dh_integration_head"]
    fields = Pickup(cfg, state, head, report, origin, choices[0], catalog, root).fields(args.function)
    if not fields:
        raise common.DhError("could not write the unit packet")
    common.emit("packet", unit=choices[0]["name"], fn=args.function, head=head,
                freshness=fields["packet_freshness"], kind=fields["packet_kind"], path=fields["packet"])
