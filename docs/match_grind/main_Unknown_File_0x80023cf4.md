Status: complete (2026-11-30)

# main/Unknown/File_0x80023cf4

Unit: 0% -> 100.00%.  Flipped to Object(Matching); sha1 check green (4 files OK).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80023CF4 | 72 / 72 | 0 | 100.00 | matched |
| fn_80023D3C | 8 / 8 | 0 | 100.00 | matched |
| fn_80023D44 | 8 / 8 | 0 | 100.00 | matched |

What it is: the progressive-scan setting. fn_80023CF4(enable) calls the SDK OSSetProgressiveMode(enable) (plus fn_800A7E00 when enabling) and stores the flag in lbl_803CBC60; fn_80023D3C returns it; fn_80023D44 sets it directly.

## Log
- [S1] all three matched on the first compile; the .sbss word needed no padding variable (section sizes agree).
- [S1] readability pass: done (BOOL parameter, TRUE/FALSE, graphic.h prototype for fn_800A7E00).
