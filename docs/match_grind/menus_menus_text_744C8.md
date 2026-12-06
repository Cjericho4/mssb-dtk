# menus/menus/text_744C8  (.text 85.97%, 8/18 functions matched)
readability pass pending: fn_2_7664C, fn_2_7609C, fn_2_76098, fn_2_74DB8, fn_2_74D8C, fn_2_74CD8

| function | status | pct | what is left |
|---|---|---|---|
| fn_2_76650 | pending | 97.52 | Not diffed in the log. |
| fn_2_7630C | pending | 76.0 | The gfx index adds. The target computes (firstHandle + team) + K before the shift. |
| fn_2_760CC | pending | 77.76 | The gfx index adds, as in fn_2_7630C. |
| teamSelectionSetChemStars | pending | 80.25 | Direct index form `firstHandle + i + base + 0x6E` is the best tried. Not closed. |
| fn_2_75B58 | exhausted | 84.4 | Argument order and declaration-order permutations (max 85.7, not kept). |
| gfx_cssCharStatBars_and_sthgElse | pending | 84.64 | Blocks that look like fn_2_74E14 are inlined here. |
| fn_2_74E14 | pending | 84.93 | Not diffed past the index forms in the log. |
| fn_2_747FC | pending | 87.58 | Not diffed in the log. 1244 bytes. |
| fn_2_7463C | exhausted | 99.29 | `add` operand order (firstHandle, i) and induction variable numbering. |
| fn_2_74564 | exhausted | 99.26 | Same as fn_2_7463C: `add` operand order (firstHandle, i) and induction variable numbering. |

## fn_2_7630C

worked:
- The star-ability byte (CharacterStats.stats.CaptainStarHitPitch, +0x34) kept in locals and indexed at each use: +10.
- The star icon store is now the value 4, as in the target. It was previously stored into gfx(team+0x8B)+0x68.
- Team chosen with if/else on g_d_GameSettings[0x10] (two loads), not `slot = arg`.

dead ends:
- CHAR_STATS 2D cast form: 73.
- teamGfxObject(scene, team, K): worse.

next: Compute (firstHandle + team) + K before the shift. The helper and macro forms tried so far either fold K into the base (0x410) or add team + K first.

## fn_2_760CC

worked:
- The star-ability byte kept in locals and indexed at each use: +10.

dead ends:
- CHAR_STATS 2D cast form: 73.

## teamSelectionSetChemStars

worked:
- Average computed outside the count guard, the star chain always evaluated, captainSelectedID as s32 (signed compare), gfx lookups not cached: 66.68 to 80.1.

dead ends:
- gfxObject(i + base + K): 64.7.
- gfxObject2(i, base + K): 70.2. gfxObject2(i + base, K): 59.2.

## fn_2_75B58

dead ends:
- `i + base + 0x6E` as the argument order: no change.
- Declaration-order permutations: max 85.7, not kept.

## gfx_cssCharStatBars_and_sthgElse

dead ends:
- `index + firstHandle` operand order in the gfxObject body: +1.5 on this function at first. No effect once the other changes were in, so reverted.

next: Try the fn_2_74E14 index forms on the inlined blocks that look like it.

## fn_2_74E14

worked:
- gfxObject2(scene, c, a*4 + K) for the c-relative objects, gfxObject(scene, a + K) for the others: 70.73 to 84.93.

## fn_2_7463C

worked:
- menuCursors[0] read into a function-scope local before the lock-state test, with cursorLockStateIs(k) for the test: 89.15 to 99.29.

dead ends:
- Local order permutations (best ready, hits, i), constant-first index, and i at function scope: no further gain.

next: The `add` operand order (firstHandle, i) and the induction variable numbering.

## fn_2_74564

worked:
- Same change as fn_2_7463C: 82.96 to 99.26.

dead ends:
- Local order permutations, constant-first index, and i at function scope: no further gain.

next: The `add` operand order (firstHandle, i) and the induction variable numbering.

## Open questions
- The `stepFlags[1][0]` values 0, 1 and 2 look enum-shaped. No enum exists.
