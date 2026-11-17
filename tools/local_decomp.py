#!/usr/bin/env python3
"""Let a local Ollama model try to match functions, one at a time, on a review branch.

The script drives everything; the model only writes C. For each function it builds a prompt
(target asm, the empty stub, the relevant part of the unit header, a matched neighbour as a style
example, and a log of earlier attempts), calls the local model in a fresh request, applies the
answer in a script-owned worktree, builds, and diffs. Only an exact match that passes the gate is
committed (`matched <fn>`); everything else is restored and kept as an artifact for review.

    python3 tools/local_decomp.py                      # dry run: show what it would attempt
    python3 tools/local_decomp.py --execute --limit 5  # really run 5 functions
    python3 tools/local_decomp.py --execute --functions fn_A,fn_B --attempts 5
    python3 tools/local_decomp.py --self-test          # parser / gate checks, no model, no build

It never touches the main checkout's files, never pushes, never edits queue.log or
working_progress.md. Artifacts: .scratch/local_model/<run>/ (gitignored): state.json (resume),
<fn>/attempt_N.{prompt.txt,reply.txt,result.txt}, report.md.
"""
import argparse
import datetime
import json
import os
import re
import subprocess
import sys
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SKIP_UNITS = ("gap_800DFDD4", "gap_800A1A70")  # THP decoder, GD library: SDK look-alikes

RULES = """You are matching decompiled C against PowerPC assembly from Metrowerks CodeWarrior (GameCube).
Goal: C that compiles to exactly the target assembly. Rules:
- Access object fields through structs, never through manual byte offsets or pointer casts.
- Unknown struct fields are named unk<hex offset>; padding is `u8 _padNN[...]`.
- Types: u8 s8 u16 s16 u32 s32 f32 BOOL. lbz=u8 (lbz+extsb=s8), lhz=u16, lha=s16, lwz=u32/s32/pointer.
- r3..r10 are integer arguments in order, f1.. float arguments; r3/f1 is the return value.
- `cmpwi` on a u8 field: write `(s32)field == N`. `cmplwi` is an unsigned compare.
- A block repeated N times with a counter is an unrolled `for` loop; write the loop.
- Local declaration order and statement order change register and stack use; if only registers
  differ, try reordering declarations or reading a field into a local first.
- This is C89: declare every local at the top of its block (never `for (s32 i = 0; ...)`).
- Do not put reasoning in comments. Keep the answer short.
- The header declarations shown to you already exist: use them, never repeat or redefine them.
  The header block normally holds only the new prototype, plus declarations that are truly new.
Answer with exactly two fenced blocks and nothing else:
```header
<declarations this function needs that the header lacks (structs, externs), then its prototype>
```
```source
<a one-line // comment saying what the function does, then the complete function definition>
```
The header block replaces the function's current `(void)` prototype line in the unit header."""


def run(cmd, cwd, **kw):
    return subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, **kw)


def parse_reply(text):
    """Return (header_block, source_block) from a model reply, or (None, None)."""
    blocks = dict((m.group(1).lower(), m.group(2).strip("\n"))
                  for m in re.finditer(r"```(header|source)[^\n]*\n(.*?)```", text, re.S))
    if "source" not in blocks:
        plain = re.findall(r"```(?:c|C)?[^\n]*\n(.*?)```", text, re.S)
        if len(plain) == 1:
            blocks["source"] = plain[0].strip("\n")
        elif len(plain) >= 2:
            blocks.setdefault("header", plain[0].strip("\n"))
            blocks["source"] = plain[-1].strip("\n")
    return blocks.get("header"), blocks.get("source")


def stub_re(fn):
    return re.compile(r"^[\w \*]+\b%s\(void\) \{\n    return[^;\n]*;\n\}" % re.escape(fn), re.M)


def proto_re(fn):
    return re.compile(r"^[\w \*]+\b%s\(void\);[^\n]*$" % re.escape(fn), re.M)


def locate(tree, fn):
    """Find the stub's source file and its unit header; None if the function is not an untouched stub."""
    for path in sorted((tree / "src").rglob("*.c")):
        text = path.read_text(errors="replace")
        if stub_re(fn).search(text):
            header = tree / "include" / path.relative_to(tree / "src").with_suffix(".h")
            if header.exists() and proto_re(fn).search(header.read_text(errors="replace")):
                return path, header
            return None
    return None


def header_excerpt(header_text, asm, limit=220):
    """Header lines that mention a symbol the asm uses, plus the struct blocks those lines name."""
    symbols = set(re.findall(r"\b(?:lbl_|fn_|g_)\w+|\b[A-Za-z_]\w*(?=@)", asm))
    lines = header_text.splitlines()
    keep = set()
    for i, line in enumerate(lines):
        if any(re.search(r"\b%s\b" % re.escape(s), line) for s in symbols):
            keep.add(i)
    wanted = set()
    for i in keep:
        wanted.update(re.findall(r"\b[A-Z]\w*\b", lines[i]))
    start = None
    for i, line in enumerate(lines):
        if re.match(r"typedef (struct|union)", line):
            start = i
            if ";" in line and "{" in line and "}" in line:   # one-line typedef
                if set(re.findall(r"\w+", line)) & wanted:
                    keep.add(i)
                start = None
        elif start is not None and re.match(r"\}\s*(\w+);", line):
            if re.match(r"\}\s*(\w+);", line).group(1) in wanted:
                keep.update(range(start, i + 1))
            start = None
    return "\n".join(lines[i] for i in sorted(keep)[:limit])


def neighbour_example(source_text, fn, max_lines=30):
    """A short implemented function from the same file, nearest above the stub, as a style example."""
    blocks = re.split(r"(?m)^(?=// \.text:)", source_text)
    best = None
    for block in blocks:
        if re.search(r"\b%s\(" % re.escape(fn), block):
            break
        body = block.strip("\n")
        n = body.count("\n")
        if 4 <= n <= max_lines and "return;\n}" not in body and "Non-matching" not in body and "{" in body:
            best = body
    return best


def dedupe_header_block(block, header_text):
    """Drop typedefs and externs from the model's header block that the unit header already has."""
    def known_type(m):
        return "" if re.search(r"\}\s*%s\s*;" % re.escape(m.group(2)), header_text) else m.group(0)
    block = re.sub(r"typedef\s+(struct|union)[^;{]*\{[^{}]*\}\s*(\w+)\s*;[^\n]*\n?", known_type, block)
    kept = []
    for line in block.splitlines():
        m = re.match(r"\s*extern\b.*?(\w+)\s*(\[[^;]*)?;", line)
        if m and re.search(r"\bextern\b[^;\n]*\b%s\b" % re.escape(m.group(1)), header_text):
            continue
        kept.append(line)
    return "\n".join(kept).strip("\n")


def compiler_errors(build_output, limit=700):
    """The source lines and messages of the compiler errors, without the command line noise."""
    lines = [l[1:].strip() for l in build_output.splitlines() if l.startswith("#")]
    useful = [l for l in lines if l and not l.startswith(("-", "File:", "In:", "From:", "##")) and "mwcceppc" not in l]
    return " | ".join(useful)[:limit]


def jump_tables(tree, asm):
    """Contents of the jump tables the function uses (case index -> label), read from the split asm."""
    out = []
    for name in sorted(set(re.findall(r"\bjumptable_\w+", asm))):
        hit = subprocess.run(["grep", "-rl", "^.obj %s," % name, str(tree / "build" / "GYQE01")],
                             capture_output=True, text=True).stdout.split()
        if not hit:
            continue
        text = Path(hit[0]).read_text(errors="replace")
        body = text.split(".obj %s," % name, 1)[1].split(".endobj", 1)[0]
        labels = re.findall(r"\.4byte\s+(\S+)", body)
        out.append("%s (case index: label):\n%s" % (name, "\n".join("  %d: %s" % p for p in enumerate(labels))))
    return "\n".join(out)


def changed_files(tree):
    out = run(["git", "status", "--porcelain"], tree).stdout
    # the .venv symlink the script adds is untracked (the ignore rule only covers a directory)
    return {line[3:].strip() for line in out.splitlines() if line.strip()} - {".venv"}


def gate_ok(changed, source_rel, header_rel, matches_before, matches_after):
    """Commit gate: only this function's two files changed and the global match count did not drop."""
    return changed <= {source_rel, header_rel} and source_rel in changed and matches_after >= matches_before


def self_test():
    h, s = parse_reply("blah\n```header\nint f(int a);\n```\ntext\n```source\n// x\nint f(int a) {\n    return a;\n}\n```")
    assert h == "int f(int a);" and s.startswith("// x")
    h, s = parse_reply("```c\nint f(void) { return 1; }\n```")
    assert h is None and "return 1" in s
    assert parse_reply("no code") == (None, None)
    assert stub_re("fn_1").search("// c\nvoid fn_1(void) {\n    return;\n}\n")
    assert stub_re("fn_1").search("s32 fn_1(void) {\n    return 0;\n}\n")
    assert not stub_re("fn_1").search("void fn_1(void) {\n    x = 1;\n}\n")
    assert proto_re("fn_1").search("void fn_0(void);\nvoid fn_1(void);\n")
    hdr = "typedef struct A {\n    u8 x;\n} A;\nextern A lbl_1;\ntypedef struct B {\n    u8 y;\n} B;\nextern B lbl_2;\n"
    ex = header_excerpt(hdr, "lis r3, lbl_1@ha")
    assert "typedef struct A" in ex and "lbl_1" in ex and "lbl_2" not in ex and "struct B" not in ex
    blk = dedupe_header_block("typedef struct A {\n    u8 x;\n} A;\nextern A lbl_1;\nextern s32 lbl_9;\ns32 f(A* a);", hdr)
    assert "typedef" not in blk and "lbl_1" not in blk and "lbl_9" in blk and "s32 f(A* a);" in blk
    errs = compiler_errors("### mwcceppc.exe Compiler:\n#    File: a.c\n# ------\n#      12: x = y;\n#   Error:   ^\n#   undefined identifier 'y'\n")
    assert "12: x = y;" in errs and "undefined identifier" in errs and "File:" not in errs
    assert gate_ok({"src/a.c", "include/a.h"}, "src/a.c", "include/a.h", 10, 11)
    assert not gate_ok({"src/a.c", "include/b.h"}, "src/a.c", "include/a.h", 10, 11)
    assert not gate_ok({"src/a.c"}, "src/a.c", "include/a.h", 10, 9)
    assert not gate_ok({"include/a.h"}, "src/a.c", "include/a.h", 10, 10)
    print("self-test ok")


class Runner:
    def __init__(self, args):
        self.a = args
        self.tree = Path(args.worktree).resolve()
        self.run_dir = ROOT / ".scratch" / "local_model" / args.run
        self.env = dict(os.environ, PATH=str(self.tree / ".venv" / "bin") + os.pathsep + os.environ["PATH"])
        self.state_path = self.run_dir / "state.json"
        self.state = json.loads(self.state_path.read_text()) if self.state_path.exists() else {"functions": {}}

    def sh(self, cmd, **kw):
        return subprocess.run(cmd, cwd=self.tree, capture_output=True, text=True, env=self.env, **kw)

    def save(self):
        self.state_path.write_text(json.dumps(self.state, indent=1))

    # --- environment -------------------------------------------------------------------------
    def check_model(self):
        try:
            tags = json.load(urllib.request.urlopen(self.a.ollama + "/api/tags", timeout=10))
        except Exception as e:  # noqa: BLE001
            sys.exit("Ollama is not reachable at %s (%s); refusing to run." % (self.a.ollama, e))
        if not self.a.ollama.startswith(("http://127.0.0.1", "http://localhost")):
            sys.exit("Only a local Ollama endpoint is allowed.")
        if self.a.model not in [m["name"] for m in tags.get("models", [])]:
            sys.exit("Model %s is not installed locally; refusing to run." % self.a.model)

    def setup_worktree(self):
        if not self.tree.exists():
            if run(["git", "status", "--porcelain"], ROOT).stdout.strip():
                sys.exit("Main checkout is not clean; commit or stash first.")
            r = run(["git", "worktree", "add", str(self.tree), "-b", self.a.branch, self.a.base_ref], ROOT)
            if r.returncode:
                sys.exit(r.stderr)
            for rel in ("build/compilers", "build/tools", "build/binutils", "orig/GYQE01/files",
                        "orig/GYQE01/sys", ".venv"):
                dst = self.tree / rel
                dst.parent.mkdir(parents=True, exist_ok=True)
                if (ROOT / rel).exists() and not dst.exists():
                    dst.symlink_to(ROOT / rel)
            print("building the worktree (first build)...", flush=True)
            self.sh(["python3", "configure.py"])
        branch = run(["git", "rev-parse", "--abbrev-ref", "HEAD"], self.tree).stdout.strip()
        if branch != self.a.branch or branch in ("main", "master"):
            sys.exit("Worktree is on %r, expected review branch %r." % (branch, self.a.branch))
        if changed_files(self.tree):
            sys.exit("Worktree %s has uncommitted changes; inspect it before resuming." % self.tree)
        r = self.sh(["ninja"])
        if r.returncode:
            sys.exit("Baseline build failed in the worktree:\n" + r.stdout[-1500:])

    def match_count(self):
        r = self.sh(["python3", "tools/find_matches.py", "build/GYQE01/report.json"])
        return len(r.stdout.splitlines())

    # --- candidates --------------------------------------------------------------------------
    def candidates(self, tree):
        if self.a.functions:
            names = [f for f in self.a.functions.split(",") if f]
        else:
            out = subprocess.run(["sh", str(ROOT / "tools" / "untried.sh"), self.a.module, str(self.a.max_size)], cwd=tree,
                                 capture_output=True, text=True, env=self.env).stdout
            names = [l.split()[1] for l in out.splitlines()
                     if len(l.split()) == 3 and not any(u in l for u in SKIP_UNITS)]
        picked = []
        for fn in names:
            done = self.state["functions"].get(fn, {}).get("status")
            if done in ("matched", "nonmatching", "ineligible"):
                continue
            picked.append(fn)
            if len(picked) >= self.a.limit:
                break
        return picked

    # --- model -------------------------------------------------------------------------------
    def ask(self, prompt, attempt):
        body = json.dumps({
            "model": self.a.model, "stream": False, "think": self.a.think,
            "options": {"num_ctx": self.a.num_ctx, "temperature": min(0.2 + 0.1 * attempt, 0.7),
                        "num_predict": self.a.num_predict},
            "messages": [{"role": "system", "content": RULES}, {"role": "user", "content": prompt}],
        }).encode()
        req = urllib.request.Request(self.a.ollama + "/api/chat", body, {"Content-Type": "application/json"})
        reply = json.load(urllib.request.urlopen(req, timeout=self.a.timeout))
        used = reply.get("prompt_eval_count", 0)
        if used >= self.a.num_ctx - 64:
            raise RuntimeError("prompt filled the context window (%d tokens); refusing to trust the reply" % used)
        return reply.get("message", {}).get("content", ""), used, reply.get("eval_count", 0)

    def build_prompt(self, fn, src_path, hdr_path, history):
        asm = self.sh(["sh", str(ROOT / "tools" / "fn_asm.sh"), fn]).stdout.split(".endfn")[0]
        src = src_path.read_text(errors="replace")
        hdr = hdr_path.read_text(errors="replace")
        parts = ["Function: %s  (source file %s)\n\nTarget assembly:\n%s" % (fn, src_path.name, asm.strip()),
                 "Current stub in the source file:\n%s" % stub_re(fn).search(src).group(0),
                 "Current prototype line in the header:\n%s" % proto_re(fn).search(hdr).group(0),
                 "Declarations already in the unit header that this function may need:\n%s"
                 % (header_excerpt(hdr, asm) or "(none found)")]
        tables = jump_tables(self.tree, asm)
        if tables:
            parts.append("Jump tables used by the switch:\n" + tables)
        example = neighbour_example(src, fn)
        if example:
            parts.append("An already matched function from the same file, for naming and style:\n" + example)
        if history:
            parts.append("Earlier attempts on this function (do not repeat them):\n" + "\n".join(history))
        return "\n\n".join(parts)

    # --- one function ------------------------------------------------------------------------
    def attempt_function(self, fn):
        rec = self.state["functions"].setdefault(fn, {"attempts": []})
        found = locate(self.tree, fn)
        if not found:
            rec["status"] = "ineligible"
            rec["note"] = "no untouched (void) stub + prototype pair found"
            return
        src_path, hdr_path = found
        src_rel, hdr_rel = str(src_path.relative_to(self.tree)), str(hdr_path.relative_to(self.tree))
        out_dir = self.run_dir / fn
        out_dir.mkdir(parents=True, exist_ok=True)
        before = self.match_count()
        history = ["attempt %d: %s" % (i + 1, a["summary"]) for i, a in enumerate(rec["attempts"])]
        best = min([a.get("diff", 10 ** 6) for a in rec["attempts"]] or [10 ** 6])
        stale = 0
        for n in range(len(rec["attempts"]) + 1, self.a.attempts + 1):
            prompt = self.build_prompt(fn, src_path, hdr_path, history)
            (out_dir / ("attempt_%d.prompt.txt" % n)).write_text(prompt)
            try:
                reply, p_tok, o_tok = self.ask(prompt, n)
            except Exception as e:  # noqa: BLE001
                rec["attempts"].append({"summary": "model call failed: %s" % e})
                self.save()
                break
            (out_dir / ("attempt_%d.reply.txt" % n)).write_text(reply)
            header_block, source_block = parse_reply(reply)
            info = {"prompt_tokens": p_tok, "output_tokens": o_tok}
            if not source_block or fn not in source_block:
                info["summary"] = "reply had no usable source block"
            else:
                src_text, hdr_text = src_path.read_text(), hdr_path.read_text()
                src_path.write_text(stub_re(fn).sub(lambda m: source_block, src_text, count=1))
                if header_block:
                    header_block = dedupe_header_block(header_block, proto_re(fn).sub("", hdr_text))
                if header_block:
                    hdr_path.write_text(proto_re(fn).sub(lambda m: header_block, hdr_text, count=1))
                build = self.sh(["ninja"])
                if build.returncode:
                    info["summary"] = "did not compile: " + compiler_errors(build.stdout)
                else:
                    diff = self.sh(["python3", "tools/feedback_diff.py", fn]).stdout
                    (out_dir / ("attempt_%d.result.txt" % n)).write_text(diff)
                    if "Symbol not found" in diff:
                        info["summary"] = "the function was renamed or made static: %s is missing from the object" % fn
                    elif "MATCH!" in diff:
                        after = self.match_count()
                        if gate_ok(changed_files(self.tree), src_rel, hdr_rel, before, after):
                            self.sh(["git", "add", src_rel, hdr_rel])
                            self.sh(["git", "commit", "-q", "-m", "matched %s" % fn])
                            rec["status"] = "matched"
                            rec["commit"] = self.sh(["git", "rev-parse", "--short", "HEAD"]).stdout.strip()
                            info["summary"] = "MATCH (committed %s)" % rec["commit"]
                            rec["attempts"].append(info)
                            self.save()
                            return
                        info["summary"] = "matched but failed the gate (match count %d -> %d or stray files)" % (
                            before, after)
                    else:
                        lines = [l for l in diff.splitlines() if l.startswith("Line ")]
                        info["diff"] = len(lines)
                        shown = [l.strip() for l in diff.splitlines() if l.strip() and not l.startswith(
                            ("Building", "Build succ", "Feedback", "---"))][:18]
                        regs_only = bool(lines) and "mnemonic" not in diff and "Missing" not in diff and \
                            "Extra" not in diff
                        info["summary"] = "%d differing lines%s. First differences: %s" % (
                            len(lines), " (register names only)" if regs_only else "", " / ".join(shown)[:900])
                        info["registers_only"] = regs_only
                (out_dir / ("attempt_%d.candidate.c" % n)).write_text(
                    "/* header */\n%s\n\n/* source */\n%s\n" % (header_block or "", source_block))
            # anything short of a committed match: put the worktree back exactly as it was
            self.sh(["git", "checkout", "--", src_rel, hdr_rel])
            rec["attempts"].append(info)
            history.append("attempt %d: %s" % (n, info["summary"]))
            self.save()
            d = info.get("diff")
            stale = stale + 1 if d is None or d >= best else 0
            best = min(best, d if d is not None else best)
            reg_runs = sum(1 for a in rec["attempts"] if a.get("registers_only"))
            if reg_runs >= 3 or stale >= self.a.stale:
                break
        rec.setdefault("status", "nonmatching")
        rec["best_diff"] = None if best == 10 ** 6 else best
        self.sh(["ninja"])   # leave the worktree built at the committed state

    # --- main --------------------------------------------------------------------------------
    def main(self):
        self.check_model()
        if not self.a.execute:
            tree = self.tree if self.tree.exists() else ROOT
            names = self.candidates(tree)
            print("DRY RUN (add --execute to run). model=%s branch=%s worktree=%s" % (
                self.a.model, self.a.branch, self.tree))
            for fn in names:
                found = locate(tree, fn)
                print("  %-34s %s" % (fn, found[0].relative_to(tree) if found else "INELIGIBLE (no untouched stub)"))
            return
        self.run_dir.mkdir(parents=True, exist_ok=True)
        lock = self.run_dir.parent / "LOCK"
        try:
            fd = os.open(lock, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            os.write(fd, str(os.getpid()).encode())
            os.close(fd)
        except FileExistsError:
            sys.exit("Another run holds %s (delete it if that run is dead)." % lock)
        try:
            self.setup_worktree()
            self.state.update(branch=self.a.branch, base_ref=self.a.base_ref, model=self.a.model)
            for fn in self.candidates(self.tree):
                print("== %s" % fn, flush=True)
                self.attempt_function(fn)
                self.save()
                rec = self.state["functions"][fn]
                print("   %s (%d attempts)" % (rec["status"], len(rec["attempts"])), flush=True)
            self.report()
        finally:
            lock.unlink()

    def report(self):
        rows = ["# Local model run %s" % self.a.run, "",
                "Model `%s`, branch `%s` (base `%s`), worktree `%s`. Written %s." % (
                    self.a.model, self.a.branch, self.a.base_ref, self.tree,
                    datetime.datetime.now().strftime("%Y-%m-%d %H:%M")), "",
                "| Function | Status | Attempts | Best diff | Commit | Last note |", "|---|---|---|---|---|---|"]
        for fn, rec in self.state["functions"].items():
            last = (rec["attempts"][-1]["summary"] if rec.get("attempts") else rec.get("note", ""))[:110]
            rows.append("| %s | %s | %d | %s | %s | %s |" % (
                fn, rec.get("status"), len(rec.get("attempts", [])), rec.get("best_diff", ""),
                rec.get("commit", ""), last.replace("|", "/")))
        (self.run_dir / "report.md").write_text("\n".join(rows) + "\n")
        print("\n".join(rows))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    today = datetime.date.today().strftime("%Y%m%d")
    ap.add_argument("--execute", action="store_true", help="really run (default is a dry run)")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--limit", type=int, default=3, help="functions per run (default 3)")
    ap.add_argument("--attempts", type=int, default=5)
    ap.add_argument("--stale", type=int, default=3, help="stop after this many attempts without improvement")
    ap.add_argument("--functions", default="", help="comma-separated names instead of tools/untried.sh")
    ap.add_argument("--module", default="dol")
    ap.add_argument("--max-size", type=int, default=160)
    ap.add_argument("--model", default="qwen3.5:9b")
    ap.add_argument("--ollama", default="http://127.0.0.1:11434")
    ap.add_argument("--num-ctx", type=int, default=12288)
    ap.add_argument("--num-predict", type=int, default=1800)
    ap.add_argument("--timeout", type=int, default=900)
    ap.add_argument("--think", action="store_true", help="let the model think before answering (slower)")
    ap.add_argument("--base-ref", default="HEAD")
    ap.add_argument("--branch", default="local-model/%s" % today)
    ap.add_argument("--worktree", default=str(ROOT.parent / "mssb-dtk-local"))
    ap.add_argument("--run", default=today, help="run id (artifact folder); reuse it to resume")
    args = ap.parse_args()
    if args.self_test:
        self_test()
        return
    Runner(args).main()


if __name__ == "__main__":
    main()
