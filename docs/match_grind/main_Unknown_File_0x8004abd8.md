# main/Unknown/File_0x8004abd8

Status: complete (2026-11-30). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 25.29% -> 98.67% (first pass) -> 100% (second pass).  Sections: .text, .data, .sdata, .sbss, extab, extabindex 100%; .sdata2 93.33% (our pool is 0x1C, dtk's range 0x20: the last 4 bytes are section padding; the link is sha1-exact).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| Set_803cb848, fn_8004ABE0, marioHandOnFire_endFireAnimation, newPitcherEnteringGame | 8 / 8 / 24 / 196 | 100 | 100 | matched (not touched) |
| fn_8004ACC4 | 24 / 24 | 0 | 100 | matched |
| fn_8004ACDC | 24 / 24 | 0 | 100 | matched |
| fn_8004ACF4 | 96 / 96 | 0 | 100 | matched |
| stadiumCollisionRelated | 196 / 196 | 100 | 100 | matched (not touched) |
| fn_8004AE18 | 400 / 400 | 0 | 100 | matched |
| fn_8004AFA8 | 528 / 528 | 0 | 100 | matched |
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

- [O2] data first: every .data/.sdata/.sbss object is now defined in C (the 15 s16[54] frame-window tables lbl_800FB798..lbl_800FBD80 read by File_0x8004b284, lbl_800FBDEC u8[0x75], the 11-entry HandEffectFn table, lbl_800FBE90 u32[5], lbl_800FBEA4 as HandEffectParams with its words spelled out, changesToZeroOnBlackTransitionScreen = TRUE, lbl_803CB84C = &lbl_800FBEA4, lbl_803CB850 as a 4-word `__declspec(section ".sdata")` array {45, 0, 0, -1} (dtk size 0x10; only word 0 is read, as the upper frame bound in newPitcherEnteringGame), the six .sbss words in reverse order). lbl_803CC808 became the literal 0.5f. HandEffectFn stays unprototyped (fn_8004B1C0 / fn_8004B208 call it with three ints); the three prototyped entries are cast.
- [O2] fn_8004ACF4 switch question: with the unit's .data defined in C, the compiler's jump table for stadiumCollisionRelated lands at .data+0x75C like the target's and pairs with jumptable_800FBEF4, so the 4-case `switch (state) { case 0x30 .. 0x33: }` form is 100% and stadiumCollisionRelated stays 100%. The earlier regression came only from our jump table being the sole object in our .data (offset 0 vs 0x75C).
- [O2] fn_8004AE18 / fn_8004AFA8 colour: `color` accumulated over two statements (any `|` operand order, `|=`) all 98.20 / 97.92; one expression `[0] << 24 | [1] << 16 | [2] << 8` assigned to lbl_800FBEA4.color before the v.x/y/z stores -> 98.90 / 99.17 (order [0],[2],[1] 98.68 / 99.00; the other orders or the store after v 66-90).
- [O2] the `bne body; b end` tail: in the inline, `||` + return, empty-then/else, `!(a || b)`, nested ifs + goto all 98.90; switch forms (case 0xE/0x25 break + default, return in the cases, cases reversed) 97.88; a BOOL-returning inline predicate 92-96. Writing fn_8004AE18 as its own body (not the inline) with `if (state == 0xE || state == 0x25) return;` -> 100%; fn_8004AFA8's own outer guard written the same way (return, then the inline whose inner guard stays the nested `&&` if) -> 100%. So the target's fn_8004AE18 is a real function whose body was copied (or macro-expanded) into fn_8004AFA8, not an inline with the same guard form.
- readability pass: done (TRUE for changesToZeroOnBlackTransitionScreen; stale "no C yet" note dropped). Left as literals: animation states 0xE / 0x25 / 0x30..0x33, table indices, the effect parameter words.

## Open questions
- Names: HandEffectParams (0x50 bytes at lbl_800FBEA4: texture at 0, colour at 0x40) is inferred from the stores.
