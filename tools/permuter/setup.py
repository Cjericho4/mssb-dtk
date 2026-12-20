#!/usr/bin/env python3
"""Make a decomp-permuter directory for one function.

usage (from the repo root, after `ninja`):
    python tools/permuter/setup.py SRC_C FUNCTION [HELPER ...]

SRC_C     the unit's source, e.g. src/game/pitching/pitcher.c
FUNCTION  the function to permute
HELPER    other functions whose bodies must stay; rarely needed, because
          the callees MWCC inlined are found from target.s

Writes build/.match_grind/permuter/FUNCTION/ with:
    full.i         MWCC -E -P output of the whole unit
    base.c         full.i with every other function body cut to a prototype
                   (prep_base.py says which bodies stay)
    compile.sh     the unit's own compiler and cflags, read from build.ninja
    target.s/.o    the function from dtk's disassembly, and assembled with binutils
    settings.toml  for decomp-permuter (mwcc, normalised objdump)
Re-run it after any edit to the source or a header it includes.
"""
import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
TOOLS = Path(__file__).resolve().parent


def ninja_statement(src):
    """mw_version, cflags and whether sjiswrap is used, for the object built from src."""
    text = (REPO / "build.ninja").read_text(encoding="utf-8")
    text = re.sub(r"\$\n\s*", "", text)  # join $-continued lines
    want = src.replace("/", "\\")
    for block in text.split("\nbuild ")[1:]:
        head, _, rest = block.partition("\n")
        if ": mwcc" not in head:
            continue
        inputs = head.split(":", 1)[1].split()
        if len(inputs) < 2 or inputs[1].replace("/", "\\") != want:
            continue
        mw = re.search(r"^\s+mw_version = (.+)$", rest, re.M).group(1).strip()
        cflags = re.search(r"^\s+cflags = (.+)$", rest, re.M).group(1).strip()
        return mw.replace("\\", "/"), cflags, inputs[0] == "mwcc_sjis"
    raise SystemExit(f"{src}: no mwcc build statement in build.ninja (run python configure.py?)")


def find_asm(src):
    """dtk's disassembly of the unit: the .s whose path shares the longest tail with src."""
    parts = Path(src).with_suffix(".s").parts
    best, best_len = None, 0
    for s in (REPO / "build" / "GYQE01").glob(f"**/asm/**/{parts[-1]}"):
        n = 0
        for a, b in zip(reversed(s.parts), reversed(parts)):
            if a != b:
                break
            n += 1
        if n > best_len:
            best, best_len = s, n
    if not best:
        raise SystemExit(f"no dtk asm for {src} under build/GYQE01 (run ninja first)")
    return best


def assemble_target(asm, fn, out):
    lines = asm.read_text(encoding="utf-8").splitlines()
    start = next(i for i, l in enumerate(lines) if re.match(rf"\.fn {re.escape(fn)}\b", l))
    end = next(i for i in range(start, len(lines)) if re.match(rf"\.endfn {re.escape(fn)}\b", lines[i]))
    s_path = out.with_suffix(".s")
    s_path.write_text("\n".join(['.include "macros.inc"', ".text", ".balign 4"] + lines[start:end + 1] + [""]),
                      encoding="utf-8", newline="\n")
    asm_exe = REPO / "build" / "binutils" / "powerpc-eabi-as.exe"
    if not asm_exe.exists():
        asm_exe = asm_exe.with_suffix("")
    subprocess.check_call([str(asm_exe), "-mgekko", "-I", str(REPO / "build" / "GYQE01" / "include"),
                           "-o", str(out), str(s_path)])


def exe_prefix():
    """Windows runs the .exe tools directly; elsewhere they go through wibo, as in the build."""
    if sys.platform == "win32":
        return ""
    wibo = REPO / "build" / "tools" / "wibo"
    if not wibo.exists():
        raise SystemExit(f"{wibo.relative_to(REPO).as_posix()} not found (run python configure.py and ninja first)")
    return f'"{wibo.as_posix()}" '


def main():
    if len(sys.argv) < 3:
        raise SystemExit(__doc__)
    src, fn, helpers = sys.argv[1].replace("\\", "/"), sys.argv[2], sys.argv[3:]
    mw, cflags, sjis = ninja_statement(src)
    d = REPO / "build" / ".match_grind" / "permuter" / fn
    d.mkdir(parents=True, exist_ok=True)

    mwcc = REPO / "build" / "compilers" / mw / "mwcceppc.exe"
    run = exe_prefix()
    subprocess.check_call(f'{run}"{mwcc}" {cflags} -E -P {src} -o "{d / "full.i"}"', cwd=REPO, shell=True)
    assemble_target(find_asm(src), fn, d / "target.o")
    subprocess.check_call([sys.executable, str(TOOLS / "prep_base.py"), "--asm", str(d / "target.s"),
                           str(d / "full.i"), str(d / "base.c"), fn, *helpers])

    wrap = f'"{(REPO / "build" / "tools" / "sjiswrap.exe").as_posix()}" ' if sjis else ""
    wrap = run + wrap
    (d / "compile.sh").write_text(
        "#!/bin/bash\n"
        "# called by decomp-permuter as: compile.sh in.c -o out.o (input is already preprocessed)\n"
        f'exec {wrap}"{mwcc.as_posix()}" {cflags} -c "$1" -o "$3"\n',
        encoding="utf-8", newline="\n")
    python = "python" if sys.platform == "win32" else Path(sys.executable).as_posix()
    (d / "settings.toml").write_text(
        f'func_name = "{fn}"\ncompiler_type = "mwcc"\n'
        f'objdump_command = "{python} {(TOOLS / "objdump_norm.py").as_posix()}"\n',
        encoding="utf-8", newline="\n")
    print(f"made {d.relative_to(REPO).as_posix()} ({mw}{', sjiswrap' if sjis else ''})")


main()
