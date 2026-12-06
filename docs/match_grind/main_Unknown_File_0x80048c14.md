# main/Unknown/File_0x80048c14

Status: complete (2026-12-01). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 0% -> 95.64% (first pass) -> 100% (second pass).  .text/.data/.bss/.sdata 100%; .sbss 50% (lbl_803CBCE8 is one u32; dtk sized it 8 by the gap; link is sha1-exact).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80048C14 | 8 / 8 | 0 | 100.00 | matched |
| fn_80048C1C | 12 / 12 | 0 | 100 | matched |
| fn_80048C28 | 292 / 292 | 0 | 100 | matched |
| fn_80048D4C | 180 / 180 | 0 | 100.00 | matched |
| fn_80048E00 | 168 / 168 | 0 | 100.00 | matched |
| fn_80048EA8 | 16 / 16 | 0 | 100.00 | matched |

What it is: the GX performance-counter overlay (debug; rep_0138 calls fn_80048C28/1C/D4C/E00/EA8/C14). Uses Dolphin GX perf SDK calls (GXSetGPMetric, GXReadGPMetric, GXReadVCacheMetric, GXReadPixMetric, GXSetDrawSync) under SDK names.
- fn_80048C14(enable): lbl_803CBCE8 = enable.
- fn_80048C1C: reads the enable word (the compare result is not returned; callers treat it as void).
- fn_80048C28: when enabled, syncs on a draw token (0xABCD), reads the 11 GP/VCache/Pix metrics into lbl_802E4B28.cur, every 300 frames resets the min (0xFF fill) and max (0) arrays, then updates min/max.
- fn_80048D4C: selects GXPerf0/GXPerf1 counters from tables lbl_800FB4C8 (GX_PERF0_CLIP_VTX..NONE) and lbl_800FB554 (GX_PERF1_TEXELS..NONE) by the indices in lbl_803CB83C[0..1], clears the counters, reads the clocks counters when selected.
- fn_80048E00(which, value): wraps/clamps a counter selection (35 perf0, 23 perf1 entries), resets the stats when it changes, returns the new index. fn_80048EA8(which): returns the selection.

## Log
- [S1] enable flag is unsigned (cmplwi): `volatile u32 lbl_803CBCE8` -> fn_80048D4C 73.8 -> 100.
- [S1] lbl_803CB83C must live in .sdata even though 12 bytes: `__declspec(section ".sdata") s32 [3]` (sdata 85.7 -> 100).
- [S1] counters take `s32 which` (plain slwi) and `(which != 0) ? perf1 : perf0` ordering -> fn_80048E00 89.4 -> 100, fn_80048EA8 45 -> 100.
- [S1] min/max loop written as `while (i-- != 0) { p--; ... }` -> 84.6 -> 91.3.
  next fn_80048C28: target uses a compare-and-decrement loop (`cmpwi r5,0; subi r5; subi r3; bne`) while ours becomes a ctr loop (mtctr/bdnz, lwzu); also r7/r31 register split for the GXReadPixMetric args.
  next fn_80048C1C: target keeps `lwz r0; cmplwi r0,0; blr`; ours emits `lwz` only with volatile (cmplwi disappears). Possibly a returned condition/inline from a larger function.
- readability pass: done for the five matched functions (GXPerf0/GXPerf1/GX_VC_ALL enums and table initialisers named, METRIC_* constants).

- [O2] fn_80048C1C (66.67%: target `lwz; cmplwi; blr`): an empty `if (x != 0) {}` / `if (x) {}`, a discarded ternary, `while (x) break;` all 66.67; returning the comparison 11.67; a non-volatile read in the if 33.33; `if (lbl_803CBCE8[0] == 0) { return; }` with nothing after it -> 100% (kept; same behaviour: one volatile read, no effect -- the body after the guard was presumably compiled out).
  readability pass: done.
- [O2] fn_80048C28 (88.41% at the start of this pass, 280 bytes: our pointer loop became a ctr loop). `--p` 88.41; `while (i--)` / for-loop forms 88.41; the decrement in the condition `while (p--, i-- != 0)` 98.97; indexing by the counter (`while (i-- != 0)` with min[i] / max[i] / cur[i]) -> 100% (kept, written with the named fields; a `p = &cur[i]` pointer form is also 100%).
- [O2] lbl_803CBCE8 is now a plain `volatile u32` (was modelled as u32[2] to fill dtk's 8-byte size); every function stays 100% and the link is sha1-exact, so the second word is padding.
- readability pass: done (named min/max/cur fields).

## Open questions
- lbl_803CBCE8: symbols.txt says size 0x8 but it is one u32 (padding after it); a size fix to 0x4 would make .sbss 100%.
- GXReadGP1Metric prototype comes from Dolphin/gx.h (it compiled, so it exists).
