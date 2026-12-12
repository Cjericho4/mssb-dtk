# menus/menus/dictionary  (.text 99.32%, 17/18 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_54BB0 | pending | 97.74 | Table reads: target does `addi rX, r30, 0x664` + `lhax`, ours folds 0x664/0x494 into `lha`; this shifts registers in cases 9 and 12. |

## fn_2_54BB0
The pointer stores now follow retail order. The call to `fn_2_6AB3C` uses the angle argument from `menus/rep_0B08.h`. This also puts the zero in f1.
dead ends:
- Typed page counts and category offsets in one anchored struct reached 97.18%. Recover the tables at 0x1FD84 (232 s16) and 0x1FF54 (12 s16) as local data. Check the shared .data boundary with text_53408 first.
- `&inningSetting.rel` instead of `(u8 *)&inningSetting + 0x28`: no codegen change. MWCC 2.6 does not fold a nonzero member offset into an `@l` addend.
- Port read through `lbl_2_bss_1A824C` (forwarded store), and a `(s32)` pad-byte compare: no change.
- TU-level `const f32` definition for `lbl_2_rodata_AA8`: `.text` went down slightly, so the plain `0.0f` literal was kept.
- Table index forms for TBL16 (0x664/0x494): `((const s16 *)&tbl[off])[i]`, `*((const s16 *)&tbl[off] + i)`, static inline `tableEntry(const s16 *, s32|s16)`, `tableEntry(base, off, i)`: all fold the offset back into `lha` and score 0.3-0.7 lower.
- Tables addressed directly (`lbl_2_data_1F8F0[...]` with no `tbl` local, or `lbl_2_data_1FD84[0xE8 + i]` / `lbl_2_data_205D4`): 93.15 / 93.02. The target's r30 anchor is MWCC's base for TU-local static data; it cannot be reproduced while the menus `.data` has no split for 0x1F8F0..0x208A0.
- Vec zero: `v.x = v.y = v.z`, separate stores, reversed order, an `f32 zero` local, inline `vecSet(&v, 0,0,0)` and `vecFill(&v, 0.0f)`: all identical (f0).
- Prologue order: every permutation of the `item`/`tbl`/`st` initialisers, and assigning them after the pointer-global stores (94.49-94.94); `lbl_2_bss_1A8230` stored first (94.43), or from `lbl_2_bss_1A8234 + 0x162998` (87.95); `lbl_2_bss_1A8234 = lbl_2_bss_1A824C`: no gain.
- Port reads in cases 5/12 through `w` vs `lbl_2_bss_1A824C` (with the old `w` local): no gain.
- `g_PadInput[port]._0C == 0xC` without the `(s32)` cast: 95.51 -> 95.38.
- match_sweep (35 variants, round 1): nothing improved.
- Measured, not kept: declaring `lbl_2_bss_1A8250` smaller than the 0x1976F4 offsets it is read at (any bound up to 0x197600) took the function from 85.73 to 89.57 under the old source, because MWCC then treats the reads as unknown memory and keeps them after the pointer-global stores, as the target does. The real object is 0x1978FC bytes (symbols.txt), so an undersized bound would be an invented shape. The pointer-global form below gets the same effect.

worked:
- Plain `0.0f` literal instead of `extern const f32 lbl_2_rodata_AA8`: `.rodata` 97.56 -> 100.
- Real call arguments from the target (`fn_2_94854(0)`, `menuCamera_setFollowSlot(-1)`, `menuCamera_setEyeFollowsSlot(0)`); the old prototypes took none.
- Dropped the `u8 *w` local: pointer globals are assigned straight from `lbl_2_bss_1A8250`, `memset(lbl_2_bss_1A8250, ...)`, all work-area reads through `lbl_2_bss_1A824C` (WB/WBH).
- `item`, `tbl`, `st` initialised at their declarations (tbl first).
- `g_PadInput` declared as `PadInput g_PadInput[4]` in `include/static/UnknownHomes_Static.h` and indexed directly (88.03 -> 95.33).
- Chained `WBH(0x1976FE) = WBH(0x197700) = TBL16(...)` in case 9.
- Prologue pointer-global stores in the target's emitted order.

next: the `lhax` table reads need `tbl + 0x664` kept as one operand; untried: a `const s16 *` local assigned inside each case right before the read, or giving the three tables their own TU-local definitions once the menus `.data` is split.

## Open questions
- text_5597C.c (the 17 row-widget callbacks fn_2_5597C ... fn_2_5786C, all 100%) is merged into this file: fn_2_54BB0 installs them and calls fn_2_5597C, and as its own unit its .data (five jump tables, 0x2F8) got MWCC's 8-byte alignment where the target has them at 0x208F4, straight after this function's table. The merged .data is 844 bytes on both sides, so the flip now waits only on fn_2_54BB0. .data scores 0/None meanwhile: our jump tables are compiler-named (@657 ...) and do not pair with the target's jumptable_2_data_* names.
- fn_2_54BB0's r30 anchor at lbl_2_data_1F8F0 (tables at +0x494, +0x664, rows at +0xCE4) is MWCC's base for TU-local statics, so 0x1F8F0..0x208A0 probably belongs to this TU's `.data`.
- rec->state values 0x25/0x26 and the 2/3/5/6 cases in the callbacks look like a shared text-widget state enum; no enum exists yet.
- `PadInput._0C` (compared with 0xC before the rep/hold merge) has no known meaning.
- Case 12: target uses `lwzu r6, lbl_2_bss_1A824C@l(r4)`; ours now uses `lwzu` too, register numbers differ.
- The jump-table symbol mismatch (`@332`/`@334` vs `jumptable_2_data_208A0`) comes from the menus module having no `.data` split ranges. Not fixable from source.
- `lbl_2_rodata_A58` (20 floats) has no reference anywhere in the menus REL.
- `fn_2_54BB0` has no name yet. The screen is the Dictionary screen (cut from the USA build), so the name should describe its main loop. No name is applied until the match is higher.
