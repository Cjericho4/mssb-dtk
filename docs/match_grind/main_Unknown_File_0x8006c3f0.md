Status: complete (2026-11-30)

# main/Unknown/File_0x8006c3f0

Unit: 0% -> 100.00%.  Flipped to Object(Matching); sha1 check green (4 files OK).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8006C3F0 | 8 / 8 | 0 | 100.00 | matched |
| fn_8006C3F8 | 68 / 68 | 0 | 100.00 | matched |
| fn_8006C43C | 8 / 8 | 0 | 100.00 | matched |
| fn_8006C444 | 68 / 68 | 0 | 100.00 | matched |

What it is: two hook slots. fn_8006C3F0(hook) / fn_8006C43C(hook) store a callback into lbl_803CBD38 / lbl_803CBD3C (set by scene_effects.c); fn_8006C3F8(obj, a, b, frame) / fn_8006C444(...) forward their arguments to the hook unless lbl_80366158[0x28] == 1 or the hook is NULL. fn_8006C3F8 is called by fn_80062C60 (File_0x80062be4).

## Log
- [S1] all four functions matched on the first compile.
- [S1] the first Matching flip failed the sha1 check: lbl_803CBD38/3C came out swapped in .sbss. Declaring lbl_803CBD3C before lbl_803CBD38 fixed it (note added to docs/matching_notes.md).
- [S1] readability pass: done (EffectHook typedef, NULL check); nothing else to name.
