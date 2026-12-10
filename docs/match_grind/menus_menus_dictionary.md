# menus/menus/dictionary  (.text 95.99%, 17/18 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_54BB0 | pending | 86.64 | Target stores the pointers through addi'd addresses (`stw 0(rX)`); ours folds `sym@l` into the stores. Port read order differs. Rest is register numbering and scheduling. |

## fn_2_54BB0
dead ends:
- `&inningSetting.rel` instead of `(u8 *)&inningSetting + 0x28`: no codegen change. MWCC 2.6 does not fold a nonzero member offset into an `@l` addend.
- `lhax` through an `s16 *` subscript (TBL494/TBL664): 82.97 -> 82.18. `lhax` never appears at the target's sites. Reverted.
- Port read through `lbl_2_bss_1A824C` (forwarded store), and a `(s32)` pad-byte compare: no change.
- Declaration-order sweep of the base-pointer locals: all tied.
- Base-pointer local sets without `w` (tbl+st, tbl only, st only) all scored below `w+tbl+st`.
- TU-level `const f32` definition for `lbl_2_rodata_AA8`: `.text` went down slightly, so the plain `0.0f` literal was kept.
- Splitting the tbl and st locals into single-local variants: both scored lower, and neither reduced the callee-saved save count.

worked:
- Plain `0.0f` literal instead of `extern const f32 lbl_2_rodata_AA8`: `.rodata` 97.56 -> 100.
- Local `u8 *w = lbl_2_bss_1A8250` with the WD accesses routed through it. Keeps the address in one register across the switch.
- Hoisted locals `tbl = lbl_2_data_1F8F0` and `st = &Static_Stats_Tables`, kept together with `w`.
- Dropped the `u8 *rec` local. Each use writes the full `(u8 *)&AtBat_ButtonInput1 + i*0x20 + off`.
- Prologue pointer-global stores in the target's emitted order.

next: write the six prologue pointer-global stores through addi'd addresses (`stw 0(rX)`), and read the port after them, as the target does.

## Open questions
- text_5597C.c (the 17 row-widget callbacks fn_2_5597C ... fn_2_5786C, all 100%) is merged into this file: fn_2_54BB0 installs them and calls fn_2_5597C, and as its own unit its .data (five jump tables, 0x2F8) got MWCC's 8-byte alignment where the target has them at 0x208F4, straight after this function's table. The merged .data is 844 bytes on both sides, so the flip now waits only on fn_2_54BB0. .data scores 0/None meanwhile: our jump tables are compiler-named (@657 ...) and do not pair with the target's jumptable_2_data_* names.
- rec->state values 0x25/0x26 and the 2/3/5/6 cases in the callbacks look like a shared text-widget state enum; no enum exists yet.
- Our build saves five callee-saved registers (r27-r31, one `stmw`). The target saves three (r29-r31). This was last measured before the Opus pass. Not checked since.
- Case 12: target uses `lwzu r6, lbl_2_bss_1A824C@l(r4)`, ours uses `addi` + `lwz`. Not tried.
- `AtBat_ButtonInput1` is typed in `static/UnknownHomes_Static.h`. A cast to a PadInput array loses the order that the `text_3C03C` lever needs.
- The jump-table symbol mismatch (`@332`/`@334` vs `jumptable_2_data_208A0`) comes from the menus module having no `.data` split ranges. Not fixable from source.
- `lbl_2_rodata_A58` (20 floats) has no reference anywhere in the menus REL.
- `fn_2_54BB0` has no name yet. The screen is the Dictionary screen (cut from the USA build), so the name should describe its main loop. No name is applied until the match is higher.
