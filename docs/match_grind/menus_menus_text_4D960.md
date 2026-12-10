# menus/menus/text_4D960  (.text 95.21%, 21/22 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_4EB9C | pending | 92.20 | text-buffer accesses fold the member offset into the index (target computes the base first); case 28 window test folded |

## fn_2_4EB9C
dead ends:
- dropping the `work` local for direct `lbl_2_bss_55E8.` access (typed members): 84.9, bases folded into displacements
- declaring `owner` before `work`, `const` work, late assignment of work: no gain
- typed member variants for text counts (`(arr + 0)[i]`, `*(arr + i)`, `(&arr[0])[i]`, `((u16 *)arr)[i]`, `(u16 *)(u8 *)arr`): offset still folds
- raw sum forms `*(u16 *)((u8 *)work + K + window * 2)` and `work + (K + window * 0x200)`: reassociate to work + index, worse
- `u16 *counts = work->textCounts` / row pointer locals: folded to lhzu
- index casts `(u32)`/`(s16)`/`(u8)` on the typed member index: no change in shape
- case 28 with literal 0, `s32`/`s16` local 0, `(u8)0`, store-then-read of 0x6FC0, `markScriptWindow`/`openScriptWindow` param s16/u8/s8/u16, non-inline static helpers: compare always folds (target keeps `li r3,0; cmpwi r3,0`)
- SCRIPT_ARRAY form for 0x6FCA and 0x6F38 (cases 3, 6, 33): target uses raw-offset form there, kept SCRIPT_FIELD
- 0x6FCA as `lbl[0x196FCA + w*2]` / parenthesised offset sums: same as SCRIPT_FIELD
- match_sweep 2 rounds: only if/else inversions of cases 30/39 (+0.02, not kept)
worked:
- SCRIPT_ARRAY(type, off)[window] for 0x6FB8 / 0x7298 (cases 11, 12, 37): target's `add base, idx; st off(r)` shape
- `openScriptWindow` inline shared by cases 11, 37, 28
- `bank->strings` read before the `stringID == -1` test in appendScriptString
- pad read as `&g_PadInput + offset + port * 0x20`
measured, not kept:
- Text buffers through hand-written offsetof views (`(u16 *)((u8 *)work + offsetof-by-cast(field))`, as SCRIPT_TEXT_COUNTS/SCRIPT_TEXT macros) in cases 3, 32, 33 and appendScriptString: 92.20 to 93.00 (objdiff 91.67 to 92.58), base-first `addi; lhzx/sthx` and no `mr` for work in the prologue. Not kept: same behaviour but less readable than `work->text[window]`, the jump table `[.data-0]` drops 55.17 to 50.00, and it over-hoists bases the target rebuilds per case, so it is probably not the original spelling. Agent copy: build/.match_grind/text_4D960.agent.c.
next: target computes each text-buffer base first (`addi rX, work, off; lhzx/sthx`), hoists only work+0x401C (r27, used once in case 32 `[1]`), and rebuilds the other bases per case from r28 without reloading lbl_2_bss_1A824C after the store (object-identity alias info). Typed `work->member[i]` folds the offset; the offsetof views above get base-first but over-hoist +0x4018/+0x4020/+0x4420 and force the reload. Find a readable spelling that is base-first yet keeps the `&lbl_2_bss_55E8` identity.

## Open questions
- case 28: target does not fold `window == 0` in the inlined window marker although the 0x6FB8/0x7298 offsets fold; source shape unknown
- `[.data-0]` is the 58-entry jump table for fn_2_4EB9C; its score tracks case-block placement
- SCRIPT_FIELD(s8, 0x7843) = -1 in fn_2_4D960/4DC24/4DEE8/4E1C0: enum-shaped sentinel, no enum found
- script opcodes (0..57) and work-area offsets 0x6F1C..0x7842 have no names yet
