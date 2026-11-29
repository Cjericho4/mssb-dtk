"""dh check <fn>: build, diff one function, print ONE verdict line; full output goes to a file.

The matching loop is where agent tokens go (build + diff dozens of times a session). This prints
`result=match`, or the number of differing lines and what kind of difference it is:

  registers     same instructions in the same places, only register numbers differ
  schedule      the same instructions (registers aside) in a different order
  instructions  anything else
  labels        only pool-label names differ (lbl_3_rodata_X vs @123): usually a data split is missing

and `strikes=N`: register/schedule verdicts in a row that did not reduce the line count. At 3 the
line says `advice=near-miss` (record it, move on, or hand it to the permuter). The detail file
starts with the differing lines side by side (target | yours), then the full feedback_diff text.
"""
import ast
import json
import os
import re
import sys

from . import common

REG = re.compile(r"^[rf]\d+$")
REG_TOK = re.compile(r"\b[rf]\d+\b")
# our compiler names pool constants @123; the target names the same data lbl_3_rodata_B94
POOL_OURS = re.compile(r"@\d+")
POOL_ANY = r"(?:lbl_[\w.]*|@\d+)"
# branch targets print as absolute addresses, which differ wherever the function was placed
BRANCH_TARGET = re.compile(r"^(b\w*\s+(?:cr\d,\s*)?)0x[0-9a-f]+$")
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
        for t in left:
            hit = next((i for i, y in enumerate(right) if _same(t, y, regs=True)), None)
            if hit is None:
                break
            right.pop(hit)
        else:
            return diff, "schedule"
    return diff, "instructions"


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


def compiler_error(log):
    """`file:line message` from an mwcc error block, else the first failing ninja target."""
    m = re.search(r"#\s+File:\s*(\S+).*?#\s+(\d+):.*?#\s+Error:[^\n]*\n#\s*(.+?)\s*$", log, re.S | re.M)
    if m:
        return f"{m.group(1).replace(chr(92), '/')}:{m.group(2)} {m.group(3).strip()}"
    m = re.search(r"^.*(?:error:|Error:).*$", log, re.M)
    if m:
        return m.group(0).strip()
    m = re.search(r"FAILED: (?:\[code=\d+\] )?(\S+)", log)
    return f"FAILED {m.group(1)}" if m else common.first_error(log, 1).strip()


def _strikes(out_dir, fn, kind, n, counted):
    """A strike is a registers/schedule verdict that did not beat the best line count so far;
    beating it resets the count."""
    path = os.path.join(out_dir, re.sub(r"[^\w.-]", "_", fn) + ".hist")
    prev = common.read_json(path)
    if not counted:
        return prev["strikes"] if prev else 0
    if kind in STRIKE_KINDS and prev and prev["kind"] in STRIKE_KINDS:
        # progress (fewer lines than ever) starts the count over
        cur = {"kind": kind, "best": min(n, prev["best"]), "strikes": prev["strikes"] + 1 if n >= prev["best"] else 0}
    else:
        cur = {"kind": kind, "best": n, "strikes": 0}
    common.write_json(path, cur)
    return cur["strikes"]


def run(cfg, state, fn, root, skip_build=False):
    out_dir = os.path.join(state, "check")
    os.makedirs(out_dir, exist_ok=True)
    detail = os.path.join(out_dir, re.sub(r"[^\w.-]", "_", fn) + ".txt")
    env = dict(os.environ)
    env["PATH"] = os.pathsep.join([os.path.join(root, ".venv", "bin"), os.path.join(root, "build", "tools"),
                                   env.get("PATH", "")])
    if not skip_build:
        p = common.run(cfg["build_cmd"], cwd=root, check=False)
        log = p.stdout or ""
        if p.returncode != 0:
            with open(detail, "w") as f:
                f.write(log)
            return {"function": fn, "result": "build-error", "error": compiler_error(log)[:240], "detail": detail}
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
        hist = os.path.join(out_dir, re.sub(r"[^\w.-]", "_", fn) + ".hist")
        if os.path.exists(hist):
            os.remove(hist)
        return {"function": fn, "result": "match", "detail": detail}
    strikes = _strikes(out_dir, fn, kind, n, counted=not skip_build)
    return {"function": fn, "result": "diff", "lines": n, "kind": kind, "strikes": strikes,
            "advice": "near-miss" if strikes >= STRIKE_LIMIT else None, "detail": detail}
