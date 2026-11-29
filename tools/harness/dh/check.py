"""dh check <fn>: build, diff one function, print ONE verdict line; full output goes to a file.

The matching loop is where agent tokens go (build + feedback_diff dozens of times a session).
This prints `result=match`, or the differing-line count and whether the differences are
registers only (send it to the permuter after 3 tries) or something else.
"""
import ast
import os
import re
import sys

from . import common

REG = re.compile(r"^[rf]\d+$")


def classify(text):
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


def run(cfg, state, fn, root, skip_build=False):
    out_dir = os.path.join(state, "check")
    os.makedirs(out_dir, exist_ok=True)
    detail = os.path.join(out_dir, re.sub(r"[^\w.-]", "_", fn) + ".txt")
    log = ""
    if not skip_build:
        p = common.run(cfg["build_cmd"], cwd=root, check=False)
        log = p.stdout or ""
        if p.returncode != 0:
            with open(detail, "w") as f:
                f.write(log)
            return {"function": fn, "result": "build-error", "error": common.first_error(log, 1).strip()[:200], "detail": detail}
    env = dict(os.environ, PATH=os.path.join(root, ".venv", "bin") + os.pathsep + os.environ.get("PATH", ""))
    p = common.run([sys.executable, "tools/feedback_diff.py", fn, "--skip-build"], cwd=root, check=False, env=env)
    text = p.stdout or ""
    with open(detail, "w") as f:
        f.write(text)
    result, n, kind = classify(text)
    if result == "diff" and n == 0:
        return {"function": fn, "result": "error", "error": text.strip().splitlines()[-1][:200] if text.strip() else "no output",
                "detail": detail}
    return {"function": fn, "result": result, "lines": n if result == "diff" else None, "kind": kind, "detail": detail}
