# game/game/sta_c2 (src/game/sta_c2.c) unit notes

## Shape of the unit (fable-2, 2026-12-04)
* Built like an `-inline auto` unit: plain functions are emitted out of line *and* inlined into later ones.
  `#pragma auto_inline on` ... `reset` regions (each with a FAKEMATCH note) reproduce that under the project's
  `-inline noauto`: fn_3_CB8A8..fn_3_CBC18, fn_3_CC1D4..fn_3_CC81C, fn_3_CDB48..fn_3_CDFA4, fn_3_CED40..fn_3_CEFA8, fn_3_D2220..fn_3_D30D0,
  fn_3_D62F0..fn_3_D6514.
  A function defined inside a region is an inline candidate for every later function in the file: before
  writing a function, compare the target's `bl fn_3_*` list with CB8A8, CBA9C, CBAFC, CC1D4, CC354, CC438,
  CC5C4, CED40, CEE5C, D62F0.
* File statics are addressed two ways. Functions touching one or two use the symbol directly (extern
  `lbl_3_bss_*`). Functions touching three or more go through one base register, `&lbl_3_bss_A018`: the overlay
  struct `StaC2Bss_A018` (include/game/sta_c2.h) + `StaC2Bss_A018* bss = &lbl_3_bss_A018;` matched fn_3_CE954.
  Still unmatched with that base: fn_3_D511C, fn_3_CCC24, fn_3_D2A0C, fn_3_D67CC (see the dh issue on bss base).
* The chain objects have two views: `StaC2ChainObj` (this unit) and `StadiumObjectElem` (UnknownHeaders.h).
  `StaC2RangeObj` is a partial view of `StaC2D00D0Src`; `StaC2CDB48Src` and `StaC2Emitter` are the two task
  objects (0xC particles, 0x10 texture word) and differ from 0x18 on.

## Near-misses (code is in the file with a `Non-matching:` note unless stated)
| function | diff | what is left |
|---|---|---|
| fn_3_CD968 | 19 lines, schedule | corner setup floats: target computes w/2 before h/2 with z in f4; attempts in .agent/attempts/fn_3_CD968.c; tried division, copy+compound, inline setter, 70 random statement/declaration orders |
| fn_3_D60C0 | 9 lines, registers | r3/r4 and r7/r8 swapped in the idx/flag block (siblings fn_3_D5C8C / fn_3_D5E80 match with the same source shape) |
| fn_3_D511C | 57 lines | stub in the file; body in .agent/attempts/fn_3_D511C.c; blocked on the bss base |
| fn_3_D1B24 | 47 lines, registers | saved-register assignment of entries/count/force and the three loops' temporaries; indexing all loops gives 28 |
| fn_3_D30D0 | 9 lines, schedule/registers | f1/f2 swap after `bl acos` (angle vs dir.z) and r5/r6 in the inlined fn_3_D24E8; auto_inline region fn_3_D2220..fn_3_D30D0 |
| fn_3_CBC18 | 27 lines, registers | one r30/r31 swap (&g_Minigame vs the inlined fn_3_CBAFC `entries`) |

## Not attempted
fn_3_D55EC (three inlined search-or-OSPanic loops), fn_3_D0918,
fn_3_D3F54, and the bss-base giants fn_3_D2A0C, fn_3_CCC24, fn_3_D67CC.
