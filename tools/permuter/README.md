# decomp-permuter for this repo

[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) makes random, behaviour-preserving edits to one function and keeps the ones that bring its compiled code closer to the target. It's the tool for a function where only register numbers or instruction order still differ. [docs/agents/match.md](../../docs/agents/match.md) ("Register-only differences") says when to use it.

## One-time setup

1. Clone the permuter next to the repo, not inside it:
   ```
   git clone https://github.com/simonlindholm/decomp-permuter
   pip install --user toml Levenshtein
   ```
2. The permuter runs `cpp` to read the function. Windows has no `cpp` on PATH, so point it at devkitPPC's preprocessor. Change the one line in `decomp-permuter/src/preprocess.py` that runs `["cpp"]` to:
   ```python
   [os.environ.get("PERMUTER_CPP", "cpp")]
   ```
   (add `import os` at the top), then set `PERMUTER_CPP=/c/devkitPro/devkitPPC/bin/powerpc-eabi-cpp.exe` in the shell that runs it. On Linux or macOS with a system `cpp`, skip this step.

It runs on native Windows Python (3.13 tested), and `-j` works. WSL isn't needed.

On Linux, `setup.py` runs the compiler through `build/tools/wibo` as the build does, and points `settings.toml` at the Python that ran it, so use `python3` in the commands below.

## Make a directory for a function

From the repo root, after `ninja`:

```
python tools/permuter/setup.py src/game/pitching/pitcher.c pitchSetPhysicsConstants findFrameWhenUnhittable
```

The arguments after the function name are same-file `static inline` helpers it calls, whose bodies must stay. The script reads the unit's compiler and flags from `build.ninja`, so it works for any unit, DOL or REL. It writes `build/.match_grind/permuter/<function>/`:

| File | What it is |
|---|---|
| `base.c` | The unit preprocessed by MWCC, with every other function body cut to a prototype. Bodies holding `static` data stay, because that data moves the literal pool. |
| `compile.sh` | The unit's own compiler and cflags. |
| `target.o` | The function from dtk's disassembly, assembled with binutils. |
| `settings.toml` | Points the permuter at `objdump_norm.py`, which renames literal-pool labels on both sides so they compare equal. |

Check the base score before a run. It should be non-zero for an unmatched function, and 0 for a matched one:

```
python ../decomp-permuter/permuter.py --debug build/.match_grind/permuter/<function>
```

(Run it from a scratch folder: debug mode leaves `debug_source.c` and `debug_compiled_object.o` in the current directory.)

Re-run `setup.py` after any edit to the source or a header it includes. The directory doesn't update itself.

## Run it

```
cd ../decomp-permuter
python permuter.py -j 4 --best-only --stop-on-zero ../mssb-dtk/build/.match_grind/permuter/<function>
```

- A 5-minute test with `-j 4` tries about 6,000 candidates. Permuter time is capped at 30 minutes per function ([match.md](../../docs/agents/match.md)); a run can use more cores (`-j 12` on a 16-core machine). Two functions can run at once with half the cores each, but several agents running permuters on one machine slow each other down. `--speed 50` leaves the PC usable.
- Check the base score against the real build before trusting a run. `setup.py` drops the bodies of non-static functions MWCC inlines on its own and of the header inlines `__fpclassifyf`/`__fpclassifyd`: make those `static inline` in `base.c`.
- `--stop-on-zero` ends the run at an exact match. Stop it any time with Ctrl+C.
- The status line shows iterations, compile errors (about 5% is normal: invalid random C) and the last score.

## Read the results

Each candidate that ties or beats the best so far goes into `<function dir>/output-<score>-<n>/`, with `source.c` (the whole candidate), `diff.txt` and `score.txt`. Lower is better. Look only at scores below the base score.

The permuter reformats the function, so copy the useful change into the real source by hand, then confirm it in the real build with `tools/match_progress.py` or `tools/match_variants.py`. Only the real build counts: the permuter ignores literal-pool label names, so its score can drop while objdiff's % stays the same.

Example: on `stadiumSelectControls`, a 5-minute test split a cursor wrap into `v = menuCursors[0x11]; v = v + 1;`. Applied to both wraps by hand, that took the function from 98.11% to 98.48%.
