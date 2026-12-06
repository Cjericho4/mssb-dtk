# game/game/ball/ball_fielder_collision  (.text 99.36%, 2/5 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_16C878 | pending | 99.16 | last logged gap is register numbering; its two inlined copies in fn_3_16CC2C carry the same gap |
| fn_3_16CC2C | pending | 99.17 | inherits the gap of its inlined fn_3_16C878 copies |
| processBallFielderCollision | pending | 99.21 | check whether the r29 source-holding register gap from the stub era still shows |

## fn_3_16C878
dead ends:
- `shade` local removed, writes straight into p->color[0..2] -> 98.71 -> 97.87 (fn_3_16CC2C 98.79 -> 98.07); reverted
worked:
- `p->rotDir = rand() % 2 * -2 + 1;` (was `1 - rand() % 2 * 2`) -> 98.71 (fn_3_16CC2C 98.79)
next: none recorded after the last logged change. The open item is register numbering.

## fn_3_16CC2C
dead ends:
- `u8 stadiumID` local removed, g_d_GameSettings.StadiumID used at each use -> 98.22 -> 97.50; reverted
- `shade` local removed (same as fn_3_16C878) -> 98.79 -> 98.07; reverted
worked:
- alloc-path else branch as positive `if (emitter != NULL) { ... } else { return; }` -> 98.22
- `rotDir` form from fn_3_16C878 (inlined copies) -> 98.79
next: none recorded. The gap is the two inlined fn_3_16C878 copies.

## processBallFielderCollision
dead ends:
- `fielder` local dropped too, g_Fielders[source - 1] at every use -> 95.07 -> 85.35; reverted
worked:
- `InMemFielder* fielder = &g_Fielders[fielderIndex];` before the checkFielderCollisionPotential call -> 76.94
- `u8 fielderIndex` local dropped, g_Fielders[source - 1] with the `fielder` local kept -> 89.84 -> 95.07
- ball branch (source == 0) as one nested positive block, not three guard clauses -> 83.34
- inlined checkFielderCollisionPotential return as explicit `if (...) return TRUE; return FALSE;` -> 97.16
- file-level: `#define SQRT2_LINKAGE static` -> 97.34
- file-level: function definitions in reverse address order (matches reverse_fn_order) -> 97.73
next: check whether the 3-GPR gap (r29 holds source across the function) noted while fn_3_16CC2C was a stub still shows, now that it has a body.

## Open questions
- checkFielderCollisionPotential: the copy inlined into processBallFielderCollision uses the target's or./beq/li idiom. The standalone function needs the full 0/1 normalize, and the log marks this as an inliner-context difference. No single source form matched both.
- The log's rodata-label rows (anonymous @N vs lbl_3_rodata_XXXX) predate the report, which now shows .rodata 100%. Recheck before acting on them.
