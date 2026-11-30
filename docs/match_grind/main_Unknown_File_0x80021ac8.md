# main/Unknown/File_0x80021ac8

Status: in progress (first pass done; every function drafted)

Unit: 20.84% -> 85.85%.  Sections: .text 84.6%, .bss 100% (lbl_8017E320 defined), .sdata 100% (lbl_803CB7E0 defined), .data 0% (30864 B of file-descriptor tables, not defined in C).

| Function | Size | Before | After | Status |
|---|---|---|---|---|
| fn_80021AC8 | 20 | 0 | 100 | matched |
| fn_80021ADC | 224 | 0 | 95.61 | pending |
| fn_80021BBC | 232 | 0 | 95.74 | pending |
| loadCharacterHandItem | 936 | 68.76 | 68.76 | pending (not touched) |
| fn_8002204C | 1024 | 0 | 80.75 | pending |
| fn_8002244C | 256 | 0 | 78.44 | pending |
| fn_8002254C | 212 | 0 | 100 | matched |
| fn_80022620 | 20 | 0 | 100 | matched |
| maybe_somethingAnimRelated | 364 | 100 | 100 | matched |
| fn_800227A0 | 68 | 0 | 98.82 | pending |
| fn_800227E4 | 488 | 0 | 84.54 | pending |
| fn_800229CC | 88 | 0 | 100 | matched |
| fn_80022A24 | 240 | 0 | 85.83 | pending |
| fn_80022B14 | 84 | 0 | 98.33 | pending |
| fn_80022B68 | 332 | 0 | 100 | matched |
| fn_80022CB4 | 164 | 0 | 94.88 | pending |
| fn_80022D58 | 84 | 0 | 100 | matched |

What the file is: the character / stadium / hand-item file loader on top of the ARAM transfer queue `lbl_803716B8`
(ring of 18 HandItemLoad requests at +0x18, head 0x1C8, tail 0x1C9, busy 0x1CA, four ARAM-offset tables at 0x1D8..0x1E4, flags at 0x1E8..0x1EA).
- fn_80022D58 clears the queue; fn_800227E4 allocates the 0x4D6600 byte ARAM staging area, builds the four per-file offset tables (counts lbl_803CB7E0 = 0x36, 0x17A, 0x36, 0x1D) and queues the table file; fn_800227A0 is its completion callback (sets flags 1..8).
- fn_8002204C / fn_80021BBC / fn_80021ADC / loadCharacterHandItem load a stadium file / character file / hand pose event set / hand item into `dest` (allocating when NULL), from ARAM when the matching flag is set, otherwise from disc.
- fn_8002244C / fn_8002254C are the "second half" callbacks that queue the follow-up file right after the first one; fn_80022620 clears the pending flag.
- fn_80022A24 / fn_80022B14 / fn_800229CC load or cancel a stadium's data into a spare ARAM buffer; fn_80022B68 steps the queue (also inlined in maybe_somethingAnimRelated); fn_80022CB4 is the generic enqueue.

## Log
- [S1] all 15 undrafted functions written from the asm. `queueHandItemLoad(src, dest, kind, param, callback, key)` is a static inline over the global queue (`next != tail && (dest || callback)` positive form, head re-read after the busy store); fn_80022CB4 needed its own early-return form (the inline gives 72%, the early returns 94.9%). Using the global directly instead of a `q` pointer re-materialises lis/addi like the target (fn_8002254C 76% -> 100%).
- [S1] HandItemQueue completed: spare 0x1CC, active 0x1D0, base 0x1D4, tables[4] 0x1D8 (tables[1] is the old paramTable), flags 0x1E8..0x1EA, unk55C.
- [S1] fn_80022B68 is `return advanceAramQueue();` (the existing inline under the AramQueue view macro) -> 100%.
- [S1] fn_80022A24 params as s32 (no clrlwi at entry) and `(u16)(priority + 1)` -> +5%. Local `aram = slot + 0x1E6` variants in fn_80021ADC/BC were worse (78%), reverted.
  next:
  * fn_8002204C: three near-identical enqueue blocks; target keeps one more live range (r10/r11 next index per branch).
  * fn_8002244C: target computes dest+size early and keeps the key halves in different registers.
  * fn_800227E4: the target advances two file pointers (r5 copy and r11) across the table loops; ours one.
  * loadCharacterHandItem still hand-expanded; could use queueHandItemLoad.

## Open questions
- Names are placeholders (all functions keep fn_ names; evidence for names: ADC = hand pose event sets via HandPoseEventSetFiles, BBC = CharacterFiles, 204C = StadiumFiles ids -> two ARAM files).
- .data (0x800EFBE8..0x800F7478, StadiumFiles / AramCharacterFiles / CharacterFiles / CharacterHandFiles / HandPoseEventSetFiles / handItemPatterns ...) is left to asm; unit .data is 0%.
- readability pass: constants like kind 0/2/3 (disc / ARAM-staging / ARAM) and the 0x36 / 0x1D slot counts have no enum yet; left as literals.
