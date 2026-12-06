"""dh try FUNCTION CANDIDATES: rank candidate definitions of one function without touching the build.

Each candidate replaces the function's definition at its own position in a copy of the unit source
(so neighbours, inlines and register allocation are exactly what `dh check` sees), is compiled with
the unit's own command line from build.ninja into the harness state directory (no ninja, no link,
about 0.3 s per candidate for a game REL unit) and is diffed against the target object with
objdiff, scored like `dh check` (differing lines and kind, then the relocation check of consts.py).

CANDIDATES is a file of one or more full definitions separated by lines starting with `====`
(text after `====` labels the candidate), a directory of `*.c` files, or a Python file defining
`gen(body)` that yields (label, definition) pairs from the current definition. `--perm` also tries
every order of the lines between `//PERM_BEGIN` and `//PERM_END` in each candidate (up to
`--limit`). Prints ONE line; the ranking goes to the detail file and the best candidate to `best=`.
"""
import importlib.util
import itertools
import json
import os
import re
import shlex
import subprocess
import sys
import time

from . import check, common, consts

SEP = re.compile(r"^====(.*)$", re.M)


def find_definition(src, fn):
    """(start, end) of the definition of fn: from the line that names it with an opening `(` at
    top level to the first `}` in column 0 after its body opens."""
    for m in re.finditer(r"^[A-Za-z_][\w \t\*]*?\b" + re.escape(fn) + r"\s*\(", src, re.M):
        brace = src.find("{", m.end())
        semi = src.find(";", m.end())
        if brace < 0 or (0 <= semi < brace):
            continue  # a prototype
        end = src.find("\n}", brace)
        if end < 0:
            break
        return m.start(), end + 2 + (1 if src[end + 2:end + 3] == "\n" else 0)
    raise common.DhError(f"no definition of {fn} in the unit source")


def load_candidates(path, body):
    """[(label, definition text)] from a ====-separated file, a directory of .c files or gen()."""
    if os.path.isdir(path):
        return [(n, open(os.path.join(path, n)).read()) for n in sorted(os.listdir(path)) if n.endswith(".c")]
    if path.endswith(".py"):
        spec = importlib.util.spec_from_file_location("dh_try_candidates", path)
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        return [(str(lab), txt) for lab, txt in mod.gen(body)]
    text = open(path).read()
    parts = SEP.split(text)
    out = []
    if parts[0].strip():
        out.append(("0", parts[0]))
    for i in range(1, len(parts), 2):
        if parts[i + 1].strip():
            out.append((parts[i].strip() or str(len(out)), parts[i + 1]))
    return out


def permutations(cands, limit):
    """Every order of the //PERM_BEGIN..//PERM_END lines of each candidate, at most `limit` in all."""
    out = []
    for lab, txt in cands:
        m = re.search(r"^[ \t]*//PERM_BEGIN[^\n]*\n(.*?)^[ \t]*//PERM_END[^\n]*\n", txt, re.M | re.S)
        if not m:
            out.append((lab, txt))
            continue
        lines = m.group(1).splitlines(keepends=True)
        for k, order in enumerate(itertools.permutations(range(len(lines)))):
            if len(out) >= limit:
                break
            new = txt[:m.start()] + "".join(lines[i] for i in order) + txt[m.end():]
            out.append((f"{lab}/p{','.join(map(str, order))}" if k else lab, new))
    return out[:limit]


def ninja_command(root, obj):
    """The compile command (list) build.ninja runs for `obj`, with -o left for the caller."""
    text = open(os.path.join(root, "build.ninja")).read().replace("$\n", "")
    rules, cur = {}, None
    for line in text.splitlines():
        m = re.match(r"^rule (\S+)", line)
        if m:
            cur = rules.setdefault(m.group(1), {})
            continue
        m = re.match(r"^\s+(\w+) = (.*)$", line)
        if m and cur is not None:
            cur[m.group(1)] = m.group(2).strip()
        elif line and not line.startswith(" "):
            cur = None
    m = re.search(r"^build " + re.escape(obj) + r": (\S+) (\S+)[^\n]*\n((?:[ \t]+\w+ = [^\n]*\n)*)", text, re.M)
    if not m:
        raise common.DhError(f"{obj} has no build edge in build.ninja: run dh check once")
    rule, src, block = m.group(1), m.group(2), m.group(3)
    var = dict(re.findall(r"^[ \t]+(\w+) = ([^\n]*)", block, re.M))
    cmd = rules.get(rule, {}).get("command", "")
    cmd = cmd.split(" && ")[0]  # the compile; dependency rewriting and extab cleanup are not needed
    if "mwcceppc" not in cmd:
        raise common.DhError(f"{obj}: rule {rule} is not an MWCC compile")
    for k in ("mw_version", "cflags"):
        cmd = cmd.replace("$" + k, var.get(k, ""))
    cmd = cmd.replace("-MMD ", "")
    args = shlex.split(cmd)
    i = args.index("-o")
    return args[:i], src  # ... -c $in, then -o is added per candidate


def _rows(data, fn):
    left, right = None, None
    for side in ("left", "right"):
        for s in data.get(side, {}).get("symbols", []):
            if s.get("name") == fn:
                if side == "left":
                    left = s
                else:
                    right = s
    if left is None or right is None:
        return None
    fmt = lambda e: ((e or {}).get("instruction") or {}).get("formatted") or ""
    L, R = left.get("instructions", []), right.get("instructions", [])
    return [(fmt(L[i]) if i < len(L) else "", fmt(R[i]) if i < len(R) else "") for i in range(max(len(L), len(R)))]


def score(root, target_obj, obj, fn, symbols):
    """(lines, kind) of one compiled candidate against the target; (0, None) is a match."""
    od = os.path.join(root, "build", "tools", "objdiff-cli")
    p = subprocess.run([od, "diff", "-1", target_obj, "-2", obj, "-o", "-", "--format", "json", fn],
                       capture_output=True, text=True)
    try:
        rows = _rows(json.loads(p.stdout), fn)
    except ValueError:
        rows = None
    if rows is None:
        return 9999, "missing"
    shown, kind = check.classify_rows(rows)
    if shown:
        return len(shown), kind
    wrong = consts.compare_function(consts.Elf(target_obj), consts.Elf(obj), fn, symbols, None)
    if wrong:
        return len(wrong), "constants" if all(k == "constant" for _, k, _, _ in wrong) else "symbols"
    return 0, None


def run(cfg, state, root, fn, cand_path, perm=False, limit=720, stop=True):
    report = common.read_json(os.path.join(root, cfg["report_path"])) or {}
    unit = next((u for u in report.get("units", []) if any(f.get("name") == fn for f in u.get("functions", []))), None)
    if unit is None:
        raise common.DhError(f"{fn} is not in {cfg['report_path']}: run dh check once")
    od = next((u for u in json.load(open(os.path.join(root, "objdiff.json")))["units"] if u["name"] == unit["name"]), {})
    if not od.get("base_path") or not od.get("target_path"):
        raise common.DhError(f"unit {unit['name']} has no source object in objdiff.json")
    target_obj = os.path.join(root, od["target_path"])
    compile_args, src_rel = ninja_command(root, od["base_path"])
    src = open(os.path.join(root, src_rel)).read()
    a, b = find_definition(src, fn)
    cands = load_candidates(cand_path, src[a:b])
    if perm:
        cands = permutations(cands, limit)
    if not cands:
        raise common.DhError(f"no candidates in {cand_path}")
    out_dir = os.path.join(state, "try", common.slug(unit["name"]) + "-" + re.sub(r"[^\w.-]", "_", fn))
    os.makedirs(out_dir, exist_ok=True)
    tmp_src = os.path.join(os.path.dirname(os.path.join(root, src_rel)), f".dh-try-{os.getpid()}.c")
    obj = os.path.join(out_dir, "candidate.o")
    symbols = consts.load_symbols(os.path.join(root, "config", "GYQE01"))
    results, first_error, t0 = [], None, time.time()
    best = None
    try:
        for i, (lab, txt) in enumerate(cands):
            body = txt.strip("\n") + "\n"
            with open(tmp_src, "w") as f:
                f.write(src[:a] + body + src[b:])
            if os.path.exists(obj):
                os.remove(obj)
            p = subprocess.run(compile_args[:-1] + [os.path.relpath(tmp_src, root), "-o", obj], cwd=root,
                               capture_output=True, text=True)
            if p.returncode != 0 or not os.path.exists(obj):
                first_error = first_error or check.compiler_error(p.stdout + p.stderr)
                results.append((10000, i, lab, "build-error"))
                continue
            n, kind = score(root, target_obj, obj, fn, symbols)
            results.append((n, i, lab, kind))
            if best is None or n < best[0]:
                best = (n, i, lab, kind)
                with open(os.path.join(out_dir, "best.c"), "w") as f:
                    f.write(body)
            if n == 0 and stop:
                break
    finally:
        if os.path.exists(tmp_src):
            os.remove(tmp_src)
    detail = os.path.join(out_dir, "ranking.txt")
    with open(detail, "w") as f:
        if first_error:
            f.write(f"# first build error: {first_error}\n")
        for n, i, lab, kind in sorted(results):
            f.write(f"{n}\t{kind or 'match'}\t#{i}\t{lab}\n")
    line = {"function": fn, "candidates": len(cands), "tried": len(results),
            "built": sum(1 for r in results if r[3] != "build-error"), "secs": round(time.time() - t0, 1)}
    if best is None:
        return dict(line, result="build-error", error=(first_error or "no candidate built")[:240], detail=detail)
    n, i, lab, kind = best
    return dict(line, result="match" if n == 0 else "diff", lines=n or None, kind=kind, best=f"#{i}",
                label=lab, file=os.path.join(out_dir, "best.c"), detail=detail)
