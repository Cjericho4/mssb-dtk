# Matching lessons

Cross-file lessons from matching this decomp with MWCC. Each topic file starts with an index of one-line `symptom → lever` headings; grep for the symptom you see before trying a new fix. Per-file history (what was tried on which function) lives in that file's checkpoint in `docs/match_grind/`, not here.

## Topics

| file | covers |
|---|---|
| [registers.md](registers.md) | register allocation: statement and declaration order, temporaries, pointer locals, call-argument sites |
| [inlining.md](inlining.md) | inline vs standalone helpers, `static inline`, auto-inlining, stub callees |
| [loops.md](loops.md) | unrolling, counters, do/while vs for, ctr loops, strength reduction |
| [control-flow.md](control-flow.md) | branches, block order, goto and exit threading, switch and jump tables, early returns |
| [types.md](types.md) | BOOL idioms, integer widths and signedness, casts, `clrlwi`/`extsb` tells, bitfields |
| [floats.md](floats.md) | float compares, literal operand order, `frsp`, sqrt, sums and association |
| [structs.md](structs.md) | Vec/Mtx locals, struct copies and views, stack frame size, field layout |
| [literal-pool.md](literal-pool.md) | `.rodata`/`.sdata2` pools, extern rodata labels, `SQRT2_LINKAGE`, function definition order |
| [data-sections.md](data-sections.md) | `.bss`/`.sbss`/`.data` layout and order, gap symbols, common BSS, `.data` jump tables |
| [flip-to-matching.md](flip-to-matching.md) | procedure and pitfalls for flipping a unit to `Object(Matching)` |
| [units-and-splits.md](units-and-splits.md) | TU boundaries, merging units, SDK code in `Unknown/` |
| [from-scratch.md](from-scratch.md) | drafting a new file: Ghidra output, prototype audits, duplicate bodies, order of work |
| [diagnostics.md](diagnostics.md) | measuring, report vs diff, re-checking old claims, diagnosis-only compiler experiments |
| [unsolved.md](unsolved.md) | patterns nobody has matched yet, with the best partial result |

## Adding a lesson

Add a lesson only when it would help on a different file. Put it in the one topic file it fits, add its heading to that file's index, and merge it into an existing entry when the symptom and lever are the same.

```
### <symptom> → <lever>        (one line, under 120 characters)
<1-5 lines: what the target shows, what source produces it, the numbers that prove it>
seen: <unit(s)>
```

A `#pragma`, `asm` block or per-file compiler flag is never the lever. Write such experiments as diagnosis: what the result reveals about the original source. Settings the original build provably used are facts, not tricks: `-cpp_exceptions on` for DOL units with extab, and `mw_version GC/1.2.5n` for Dolphin SDK code.

## Existing pragmas in game code (known debt)

These files already carry pragmas from earlier matching. Don't add new ones. When you work one of these files, try to find the source shape that matches without the pragma, and remove it if you can. Pragmas under `src/Dolphin/` and the SDK runtime are original SDK source and are not debt.

- `dont_inline`: C3/geoPalette/geoPalette.c, Musyx/synthmacros.c, Musyx/synthvoice.c, Unknown/File_0x800542c4.c, Unknown/File_0x800a1a70.c, Unknown/File_0x800dfdd4.c, Unknown/objinit.c, Unknown/particle_effects.c, debug/rep_0138.c, debug/rep_7730.c, game/baserunning/runner.c, game/batting/batter.c, game/batting/star_hit_sprites.c, game/camera/camera.c, game/camera/camera_script.c, game/challenge/star_missions.c, game/fielding/fielder.c, game/minigame/chain_chomp_sprint.c, game/minigame/minigame_effects.c, game/minigame/minigame_models.c, game/minigame/star_dash.c, game/minigame/toy_field.c, game/practice/free_fielding_practice.c, game/practice/guided_practice.c, game/practice/practice_menu.c, game/practice/practice_model_load.c, game/practice/practice_simulation.c, game/replay/replay_inputs.c, game/sound/m_sound.c, menus/rep_0788.c, menus/rep_0F60.c, menus/text_0323C.c, menus/text_4B1AC.c, menus/text_8082C.c
- `opt_lifetimes` (with push/pop): debug/rep_0138.c
- `opt_unroll_loops`: Unknown/File_0x8000ba3c.c
- `opt_unroll_factor_limit`: Unknown/File_0x800a64e0.c
- `inline_max_size`: game/fielding/fielder.c
- `inline_max_auto_size`: menus/rep_01A0.c

## Hazard

The MSSB Editor repo's pytest suite rewrites `orig/GYQE01/sys/main.dol` when run against this checkout. If the sha1 check suddenly fails on the DOL, restore `main.dol` from the disc image before chasing a code cause.
