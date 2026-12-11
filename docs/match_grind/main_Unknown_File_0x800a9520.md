# main/Unknown/File_0x800a9520  (.text 88.79%, 3/4 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| readControllers | pending | 85.53 | only the stick-to-button block (StickButtons) differs: register allocation/scheduling, one `mr` short |

## readControllers
dead ends:
- `memcpy` for the two 4-byte stick/trigger copies: a real call; `*(u32*)&` casts give the same code as `__memcpy` (casts measured-not-kept)
- single `|` expression instead of `bits |=` statements (all pair orders and flips, 24x16)
- ternaries `(cond ? 0x80000 : 0)`: ~66-70
- per-axis helper `AxisButtons(value, min, max, bit)` and per-stick helper `StickToDpad(x, y, min, max) << 16`: 74-79
- s8 locals for min/max: worse; cfg->stickMin read directly without an inline: worse
- min/max/shift as outer locals passed to an inline `StickButtons(port, min, max)`: best 84.7
- 1536-variant search over pair order x flips x {inline with cfg, inline with locals} x {oreq, expr}: plateau 85.45; the kept order is the best of it
- result in the field (`port->stickButtons |= ...` then reload): 57
- sweep (decl order, types, inversion): nothing beyond noise (s32 bits in the helper +0.06, not kept)
worked:
- `bits |= cmp << n` statements instead of one expression (72 -> 77)
- reversed declaration order (loop registers in=r28 port=r29 chan=r30 match)
- `chan++, port++, in++` increment order
- `__memcpy` for the PADStatus -> PadInput stick and trigger words (lwz/stw)
- `static inline u32 StickButtons(PadInput*, PadSettings*)`
next: the target holds c2<<19 in r27 and copies it (`mr r5, r27`) before the rlwimi of c1; find the IR shape that makes max live in r0 and shift in r6 (thresholds read min, max, shift in that order)

## Open questions
- Placement: fn_800A94C4 builds a PADRecalibrate mask from PadInput.err, the byte readControllers copies from PADStatus.err; shared global only, weak-to-medium.
- .data: target split ends at 0x80110090 but the object is 0xC bytes; the last 4 bytes are linker padding before mcard.o's 8-aligned .data (mcard.o .data sh_addralign 8). symbols.txt size of lbl_80110080 shrunk 0x10 -> 0xC (.data 85.71 -> 100). The splits.txt .data end should become 0x8011008C before flipping (not done: splits.txt is off limits).
- Enum-shaped, no enum: PadInput.rumbleState 0 idle / 1 start requested / 2 running.
- fn_800A97D0 (sets stickShift, stickMin = -t, stickMax = t; callers pass (0x10, 0x1E) to map the stick onto the d-pad and (0x20, 0) to turn it off) and fn_800A97EC (start rumble on a port for N frames) are unnamed; lbl_80110080 is PadSettings.
- `__memcpy` is the MWCC builtin; whether the original used it or a cast is unknown.
