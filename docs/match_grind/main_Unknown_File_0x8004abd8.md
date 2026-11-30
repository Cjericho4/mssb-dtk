# main/Unknown/File_0x8004abd8

Status: in progress (first pass done; every function drafted)

Unit: 25.29% -> 98.67%.  Sections: .text 98.7%; .data (lbl_800FBxxx tables, jump table), .sdata, .sbss left as extern/asm.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| Set_803cb848, fn_8004ABE0, marioHandOnFire_endFireAnimation, newPitcherEnteringGame | 8 / 8 / 24 / 196 | 100 | 100 | matched (not touched) |
| fn_8004ACC4 | 24 / 24 | 0 | 100 | matched |
| fn_8004ACDC | 24 / 24 | 0 | 100 | matched |
| fn_8004ACF4 | 96 / 92 | 0 | 95.42 | pending |
| stadiumCollisionRelated | 196 / 196 | 100 | 100 | matched (not touched) |
| fn_8004AE18 | 400 / 396 | 0 | 98.2 | pending |
| fn_8004AFA8 | 528 / 524 | 0 | 97.92 | pending |
| fn_8004B1B8 | 8 / 8 | 0 | 100 | matched |
| fn_8004B1C0 | 72 / 72 | 0 | 100 | matched |
| fn_8004B208 | 104 / 104 | 0 | 100 | matched |
| fn_8004B270 | 20 / 20 | 0 | 100 | matched |

What the file is: the hand-on-fire / stadium foot-effect glue. lbl_800FBE64 is an 11-entry table of effect callbacks (hand-fire effects by type); fn_8004B1C0 / fn_8004B208 dispatch through it
(fn_8004B208 maps an animation id 0..0x74 through lbl_800FBDEC to a type, only while changesToZeroOnBlackTransitionScreen); fn_8004ACC4 / ACDC read-and-clear two flags (lbl_803CBD04 / 08); fn_8004ACF4 sets the first flag for animation
states 0x30..0x33 before frame 0.5 and forwards to table entry 2; fn_8004AE18 / fn_8004AFA8 spawn the stadium-coloured foot effects (colour from lbl_800FC0FC[stadiumCollisionRelated(...)] x3 bytes, rotated about Y by the actor angle) for
the actor's animation nodes 0x1E / 0x22 when the foot flags (+0x276 bits 2 and 4) are set; fn_8004AFA8 also (re)sets the texture of the effect parameter blocks to lbl_803CBD0C and spawns the second effect (fn_8002F258) -- its first half is the same code as fn_8004AE18, inlined; fn_8004B1B8 sets the texture; fn_8004B270 clears the state.

## Log
- [S1] fn_8004AE18's body is a `static inline footEffect()` used by it and by fn_8004AFA8 (the target inlines it; MWCC will not auto-inline a function this big). The table colour bytes need explicit `(u8)` casts (clrlslwi in the target).
- [S1] fn_8004ACF4: the `state >= 0x30 && state < 0x34` test is a 4-case `switch` in the target (cmpwi 0x34 / bge, cmpwi 0x30 / bge, b): a `switch (state) { case 0x30: ... case 0x33: ... }` gives 100% and size 96, BUT it makes stadiumCollisionRelated fall to 99.69 (its jump table reloc stops pairing with jumptable_800FBEF4), a regression, so the if-form (95.4%, 92 bytes) is kept. Opus: find why the extra switch changes the local jump-table pairing (the table is identical; only the @N numbering / section order changes).
- [S1] data: left extern (lbl_800FBE64 etc. are .data objects with function pointers).
  next: fn_8004AE18 / fn_8004AFA8: register numbering of g_d_GameSettings (r28/r29), the ordering of `or`s in the colour build; the 4-byte gaps are the same switch-style branch (`bne; b`) in the final `if (state != 0xE && != 0x25)`.
- readability pass: done for the 100% functions (BOOL, NULL); the animation state numbers 0xE / 0x25 / 0x30.. and effect table indices are left as literals (no enums).

## Open questions
- Names: HandEffectParams (0x50 bytes at lbl_800FBEA4: texture at 0, colour at 0x40) is inferred from the stores.
