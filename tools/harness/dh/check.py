"""dh check <fn>: build, diff one function, print ONE verdict line; full output goes to a file.

The matching loop is where agent tokens go (build + diff dozens of times a session). This prints
`result=match`, or the number of differing lines and what kind of difference it is:

  registers     same instructions in the same places, only register numbers differ
  schedule      the same instructions (registers aside) in a different order; also when one
                moved and the few left over are loads/stores that differ only in their
                offset(base) (an address folded into another instruction)
  instructions  anything else
  labels        only pool-label names differ (lbl_3_rodata_X vs @123): usually a data split is missing
  constants     the instructions match but a load reads another value (a wrong float literal)
  symbols       the instructions match but a call or global points at another address

and `strikes=N`: register/schedule verdicts in a row that did not reduce the line count. At 3 the
line says `advice=near-miss` (record it, move on, or hand it to the permuter). Strikes belong to
one claim: a new owner of the unit starts at 0. `--skip-build` and `--no-strike` never count.
The detail file starts with the differing lines side by side (target | yours), then the full
feedback_diff text; for a build error it starts with the compiler's error block.

`--skip-build` answers `result=stale` instead of a verdict when the last build failed or a source
file changed after it. `--unit` compares every function of the unit with verified integration.
"""
import ast
import json
import os
import re
import sys
import time

from . import common, consts

REG = re.compile(r"^[rf]\d+$")
REG_TOK = re.compile(r"\b[rf]\d+\b")
# our compiler names pool constants @123 (dtk quotes it "@123"), jump tables @123, string pools
# @stringBase0 and pooled file statics ...bss.0; the target names the same data lbl_3_rodata_B94,
# jumptable_2_data_X or lbl_3_bss_A018. The relocation check (consts.py) compares what they hold.
POOL_OURS = re.compile(r'"?@\d+"?|@stringBase\d+|\.\.\.\w+\.\d+')
POOL_ANY = r'(?:lbl_[\w.]*|jumptable_\w+|"?@\d+"?|@stringBase\d+|\.\.\.\w+\.\d+)'
# branch targets print as absolute addresses, which differ wherever the function was placed
BRANCH_TARGET = re.compile(r"^(b\w*\s+(?:cr\d,\s*)?)0x[0-9a-f]+$")
# a load or store through `offset(base)` with a plain numeric offset
MEM = re.compile(r"^\w+ [rf]\d+, -?0x[0-9a-f]+\(r\d+\)$")
STRIKE_KINDS = ("registers", "schedule")
STRIKE_LIMIT = 3


def classify(text):
    """Fallback classifier on feedback_diff text (used when the side-by-side is unavailable)."""
    if "MATCH!" in text:
        return "match", 0, None
    lines = re.findall(r"^Line \d+:", text, re.M)
    kinds = set()
    for target, yours in re.findall(r"Target args: (\[.*?\]), Your args: (\[.*?\])\s*$", text, re.M):
        try:
            t, y = ast.literal_eval(target), ast.literal_eval(yours)
        except (ValueError, SyntaxError):
            kinds.add("other")
            continue
        if len(t) == len(y) and all(a == b or (REG.match(str(a)) and REG.match(str(b))) for a, b in zip(t, y)):
            kinds.add("registers")
        else:
            kinds.add("operands")
    other = len(lines) - len(re.findall(r"-> Operand mismatch", text))
    if other > 0:
        kinds.add("instructions")
    kind = "registers" if kinds == {"registers"} else "+".join(sorted(kinds)) or "unknown"
    return "diff", len(lines), kind


def _branches(s):
    return BRANCH_TARGET.sub(r"\1T", s.strip())


def _same(t, y, regs=False):
    """Same instruction, allowing our @N pool label where the target has a lbl_ name (and, with
    regs=True, any register numbers). lbl_A vs lbl_B stays a difference."""
    t, y = _branches(t), _branches(y)
    if regs:
        t, y = REG_TOK.sub("R", t), REG_TOK.sub("R", y)
    if t == y:
        return True
    pat = POOL_OURS.sub(lambda m: "\0", y)
    pat = "".join(POOL_ANY if part == "\0" else re.escape(part) for part in re.split(r"(\0)", pat))
    return re.fullmatch(pat, t) is not None


def classify_rows(rows):
    """rows: [(target, yours)] from the side-by-side. Returns (differing rows, kind)."""
    diff = [(t, y) for t, y in rows if not _same(t, y)]
    if not diff:
        return [], None
    if all(t and y and _same(t, y, regs=True) for t, y in diff):
        return diff, "registers"
    # schedule: every differing target instruction pairs with one of ours (registers aside)
    left = [t for t, _ in diff if t.strip()]
    right = [y for _, y in diff if y.strip()]
    if len(left) == len(right):
        rest = list(right)
        odd = []
        for t in left:
            hit = next((i for i, y in enumerate(rest) if _same(t, y, regs=True)), None)
            if hit is None:
                odd.append(t)
            else:
                rest.pop(hit)
        if not odd:
            return diff, "schedule"
        # Something moved (a row with one empty side) and the few instructions left over are memory
        # accesses that differ only in where the offset was added: `addi r4, r31, 0x40; lbz r30,
        # 0x0(r4)` against `lbz r30, 0x40(r31)` ... `addi r3, r31, 0x40`. Any other operand
        # difference (li 1 vs li 2, another label or call) stays "instructions": those are real bugs.
        moved = any(not t.strip() or not y.strip() for t, y in diff)
        if moved and len(odd) <= max(1, len(left) // 4) and all(MEM.match(x) for x in odd + rest) \
                and sorted(map(_opcode, odd)) == sorted(map(_opcode, rest)):
            return diff, "schedule"
    return diff, "instructions"


def _opcode(s):
    return s.split()[0]


def side_by_side(root, fn, env):
    p = common.run([sys.executable, "tools/sbs.py", fn], cwd=root, check=False, env=env)
    if p.returncode != 0:
        return None
    rows = []
    for line in (p.stdout or "").splitlines():
        if "|" in line and line[:2] in ("* ", "  "):
            t, _, y = line[2:].partition(" | ")
            rows.append((t.rstrip(), y.rstrip()))
    return rows or None


BLOCK_END = re.compile(r"^#\s+Too many errors printed|^\s*$|^User break")
CARET_ONLY = re.compile(r"^#\s+(?:Error|Warning):[\s^]*$")


def error_block(log):
    """Lines of the first mwcc/mwld `### ...` block that reports an Error (warning blocks, which
    come first in a big rebuild, are skipped), or None."""
    lines = log.splitlines()
    i = 0
    while i < len(lines):
        if not lines[i].startswith("###"):
            i += 1
            continue
        j = i + 1
        while j < len(lines) and lines[j].startswith("#") and not lines[j].startswith("###"):
            j += 1
        block = lines[i:j]
        if any(re.match(r"#\s+Error:", l) for l in block) or re.search(r"\bError:", block[0]):
            return block
        i = j
    return None


def compiler_error(log):
    """`file:line message` from the mwcc block that holds the Error, else the first failing ninja
    target. `In:` (the header the error is in) wins over `File:`/`From:` (the unit being compiled)."""
    block = error_block(log)
    if block:
        text = "\n".join(block)
        f = re.search(r"^#\s+In:\s*(\S+)", text, re.M) or re.search(r"^#\s+File:\s*(\S+)", text, re.M)
        at = next((k for k, l in enumerate(block) if re.match(r"#\s+Error:", l)), 0)
        num = next((m.group(1) for l in reversed(block[:at]) for m in [re.match(r"#\s+(\d+):", l)] if m), None)
        msg = []
        for l in block[at + 1:]:
            if BLOCK_END.match(l) or re.match(r"#\s+(?:Error|Warning):|#\s+\d+:|# -{5,}", l):
                break
            msg.append(l.lstrip("#").strip())
        msg = " ".join(x for x in msg if x)
        if not msg and re.search(r"\bError:", block[0]):  # linker: `### mwldeppc.exe Linker Error:` followed by the message
            msg = " ".join(l.lstrip("#").strip() for l in block[1:4])
        where = (f.group(1).replace(chr(92), "/") if f else "") + (f":{num}" if f and num else "")
        if msg:
            return f"{where} {msg}".strip()
    m = next((l for l in log.splitlines() if re.search(r"error:|Error:", l) and not CARET_ONLY.match(l)), None)
    if m:
        return m.strip()
    m = re.search(r"FAILED: (?:\[code=\d+\] )?(\S+)", log)
    return f"FAILED {m.group(1)}" if m else common.first_error(log, 1).strip()


def _hist(out_dir, fn):
    return os.path.join(out_dir, re.sub(r"[^\w.-]", "_", fn) + ".hist")


def _strikes(out_dir, fn, kind, n, counted, owner=None):
    """A strike is a registers/schedule verdict that did not beat the best line count so far;
    beating it resets the count. History written under another claim (`owner`) is ignored, so
    the next owner of a unit starts at 0."""
    path = _hist(out_dir, fn)
    prev = common.read_json(path)
    if prev and prev.get("owner") != owner:
        prev = None
    if not counted:
        return prev["strikes"] if prev else 0
    if kind in STRIKE_KINDS and prev and prev["kind"] in STRIKE_KINDS:
        # progress (fewer lines than ever) starts the count over
        cur = {"kind": kind, "best": min(n, prev["best"]), "strikes": prev["strikes"] + 1 if n >= prev["best"] else 0}
    else:
        cur = {"kind": kind, "best": n, "strikes": 0}
    cur["owner"] = owner
    common.write_json(path, cur)
    return cur["strikes"]


SOURCE_DIRS = ("src", "include")
SOURCE_EXT = (".c", ".h", ".cpp", ".hpp", ".inc", ".s")


def _build_marker(root):
    return os.path.join(root, "build", ".dh-last-build.json")


def record_build(root, ok):
    """Remember, in this worktree only, how the last `dh check` build ended."""
    os.makedirs(os.path.join(root, "build"), exist_ok=True)
    common.write_json(_build_marker(root), {"ok": bool(ok), "time": time.time()})


def stale_reason(cfg, root):
    """Why the last build cannot answer for the current sources, or None. Used by --skip-build,
    which would otherwise diff the object of an older source and report a match that is not one."""
    info = common.read_json(_build_marker(root))
    try:
        built = os.path.getmtime(os.path.join(root, cfg["report_path"]))
    except OSError:
        built = 0
    if info and not info["ok"] and built <= info["time"]:  # a later successful ninja run clears it
        return "last build failed: fix it and run dh check without --skip-build"
    ref = max(built, info["time"] if info and info["ok"] else 0)
    if not ref:
        return None
    for top in SOURCE_DIRS:
        for d, _, files in os.walk(os.path.join(root, top)):
            for name in files:
                p = os.path.join(d, name)
                try:
                    if name.endswith(SOURCE_EXT) and os.path.getmtime(p) > ref:
                        return f"{os.path.relpath(p, root)} changed after the last build: run dh check without --skip-build"
                except OSError:
                    pass
    return None


def _env(root):
    env = dict(os.environ)
    env["PATH"] = os.pathsep.join([os.path.join(root, ".venv", "bin"), os.path.join(root, "build", "tools"),
                                   env.get("PATH", "")])
    return env


def _build(cfg, root, detail):
    """Run the build; on failure write the log (error block first) and return the verdict."""
    p = common.run(cfg["build_cmd"], cwd=root, check=False)
    log = p.stdout or ""
    record_build(root, p.returncode == 0)
    if p.returncode == 0:
        return None
    block = error_block(log)
    with open(detail, "w") as f:
        if block:
            f.write("\n".join(block) + "\n\n# full build log\n")
        f.write(log)
    return {"result": "build-error", "error": compiler_error(log)[:240], "detail": detail}


def run_unit(cfg, state, unit, root, baseline, skip_build=False):
    """Every function of `unit` in this worktree's build against `baseline` (the verified
    integration report): which matched functions were lost, which were gained."""
    out_dir = os.path.join(state, "check")
    os.makedirs(out_dir, exist_ok=True)
    detail = os.path.join(out_dir, "unit-" + common.slug(unit) + ".txt")
    if skip_build:
        why = stale_reason(cfg, root)
        if why:
            return {"unit": unit, "result": "stale", "why": why}
    else:
        bad = _build(cfg, root, detail)
        if bad:
            return dict({"unit": unit}, **bad)

    def pct(report):
        u = next((x for x in (report or {}).get("units", []) if x["name"] == unit), None)
        return None if u is None else {f["name"]: f.get("fuzzy_match_percent", 0) for f in u.get("functions", [])}

    report = common.read_json(os.path.join(root, cfg["report_path"]))
    mine = pct(report)
    if mine is None:
        return {"unit": unit, "result": "error", "error": f"unit missing from {cfg['report_path']}"}
    # objdiff's report ignores where relocations point: a wrong constant or callee is not a match
    wrong = consts.Project(root).unit_diffs(unit, [n for n, v in mine.items() if v >= 100]) \
        if os.path.exists(os.path.join(root, "objdiff.json")) else {}
    for n in wrong:
        mine[n] = 99.99
    base = pct(baseline) or {}
    matched = sorted(n for n, v in mine.items() if v >= 100)
    lost = sorted(n for n, v in base.items() if v >= 100 and mine.get(n, 0) < 100)
    gained = sorted(n for n in matched if base.get(n, 0) < 100)
    with open(detail, "w") as f:
        f.write("".join(f"lost {n} {mine.get(n, 0):.1f}\n" for n in lost))
        f.write("".join(f"relocation {n}\n{consts.format_diffs(d)}" for n, d in sorted(wrong.items())))
        f.write("".join(f"gained {n}\n" for n in gained))
        f.write("".join(f"{'matched' if v >= 100 else 'open'} {n} {v:.1f}\n" for n, v in sorted(mine.items())))

    def names(xs):
        return (",".join(xs[:12]) + (f",+{len(xs) - 12}" if len(xs) > 12 else "")) or None

    return {"unit": unit, "result": "lost" if lost else "ok", "matched": len(matched), "total": len(mine),
            "lost": names(lost), "gained": names(gained), "detail": detail}


def run(cfg, state, fn, root, skip_build=False, owner=None, count=True):
    out_dir = os.path.join(state, "check")
    os.makedirs(out_dir, exist_ok=True)
    detail = os.path.join(out_dir, re.sub(r"[^\w.-]", "_", fn) + ".txt")
    env = _env(root)
    if skip_build:
        why = stale_reason(cfg, root)
        if why:
            return {"function": fn, "result": "stale", "why": why}
    else:
        bad = _build(cfg, root, detail)
        if bad:
            return dict({"function": fn}, **bad)
    p = common.run([sys.executable, "tools/feedback_diff.py", fn, "--skip-build"], cwd=root, check=False, env=env)
    text = p.stdout or ""
    result, n, kind = classify(text)
    rows = side_by_side(root, fn, env) if result == "diff" else None
    shown = []
    if rows is not None:
        shown, k2 = classify_rows(rows)
        # k2 None: only pool-label names differ (lbl_3_rodata_X vs @123), usually a missing data split
        n, kind = (len(shown), k2) if k2 else (n, "labels")
    with open(detail, "w") as f:
        if shown:
            f.write(f"# {len(shown)} differing lines, target | yours\n")
            f.write("".join(f"{t:45} | {y}\n" for t, y in shown))
            f.write("\n")
        f.write(text)
    if result == "diff" and n == 0:
        return {"function": fn, "result": "error", "error": text.strip().splitlines()[-1][:200] if text.strip() else "no output",
                "detail": detail}
    if result == "match":
        # the instructions match; objdiff does not compare what their relocations point at
        report = common.read_json(os.path.join(root, cfg["report_path"])) or {}
        wrong = consts.check_one(root, report, fn) if os.path.exists(os.path.join(root, "objdiff.json")) else []
        if wrong:
            kind = "constants" if all(k == "constant" for _, k, _, _ in wrong) else "symbols"
            with open(detail, "w") as f:
                f.write(f"# {len(wrong)} relocations point at other data, target | yours\n")
                f.write(consts.format_diffs(wrong) + "\n" + text)
            strikes = _strikes(out_dir, fn, kind, len(wrong), counted=count and not skip_build, owner=owner)
            return {"function": fn, "result": "diff", "lines": len(wrong), "kind": kind, "strikes": strikes,
                    "detail": detail}
        hist = _hist(out_dir, fn)
        if os.path.exists(hist):
            os.remove(hist)
        return {"function": fn, "result": "match", "detail": detail}
    strikes = _strikes(out_dir, fn, kind, n, counted=count and not skip_build, owner=owner)
    return {"function": fn, "result": "diff", "lines": n, "kind": kind, "strikes": strikes,
            "advice": "near-miss" if strikes >= STRIKE_LIMIT else None, "detail": detail}
