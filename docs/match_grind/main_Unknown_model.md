# main/Unknown/model  (.text 95.61%, 62/102 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| fn_8001196C | pending | 99.98 | -1 flag store (li 0xff) |
| fn_80011A60 | pending | 98.98 | register swap r9/r10; flag store |
| fn_80011BE4 | pending | 99.98 | -1 flag store |
| fn_80011CA8 | pending | 66.51 | 472 bytes short |
| LoadModel | pending | 98.30 | obj/texPalette swap |
| fn_80012B90 | pending | 93.39 | register and store order |
| animateModelArmsGlovesBats | pending | 92.08 | parts lookup; record recompute |
| fn_80014204 | pending | 95.99 | buffer-loop registers |
| fn_800145F8 | pending | 99.70 | buffer-loop remainder registers |
| fn_80014990 | pending | 96.76 | extra b exit after object test |
| fn_80014A18 | pending | 99.98 | shared ready=FALSE target |
| fn_8001500C | pending | 96.83 | r30/r31 registers |
| fn_80015468 | pending | 99.98 | load path to shared ready=FALSE |
| practice_loadAllGraphics | pending | 97.25 | typeId clrlwi; base regs |
| fn_80016344 | pending | 97.49 | one saved register |
| fn_80016710 | pending | 93.55 | 24 bytes short; attach stores |
| fn_80017098 | pending | 98.15 | found-block registers |
| fn_80017340 | pending | 98.09 | search loop registers |
| fn_8001758C | pending | 92.06 | rec[0x252] reload |
| fn_800177B4 | pending | 99.00 | argument load order |
| fn_80017814 | pending | 95.48 | prologue order; bone-map counter |
| setupAnimationModelMemory | pending | 85.74 | zero-store order |
| animationInitializationRunnerRelated | pending | 85.10 | 32 bytes over; unroll shape |
| fn_80018B74 | pending | 97.50 | scan registers |
| fn_80018DEC | pending | 90.37 | first carve loop shape |
| fn_80019C00 | pending | 99.55 | record-init constants |
| fn_8001A3FC | exhausted | 98.71 | register numbering only |
| fn_8001AB10 | pending | 94.64 | entry/camera register swap |
| fn_8001B4D8 | pending | 98.12 | register numbering only |
| fn_8001B5EC | pending | 98.61 | branch register allocation |
| fn_8001BA44 | pending | 94.59 | object pointer register count |
| fn_8001BE50 | pending | 96.87 | same as fn_8001BA44 |
| loadAndAnimateCharacter | pending | 98.52 | charObj/offset swap |
| fn_8001D2D4 | pending | 97.79 | register numbering |
| fn_8001DB74 | pending | 99.30 | mode copy for shift multiply |
| fn_8001E784 | pending | 97.94 | light pointer into r26 |
| fn_8001F16C | pending | 99.15 | counter / object register swap |
| resetGameStadiumStateOnExit | pending | 94.14 | 28 bytes short; array clear |
| somethingFileHandlingLoadingRelated | pending | 95.51 | archive pointer reloads |
| fn_8001F8A4 | pending | 98.70 | geo/i register swap |

## fn_8001196C
next: -1 flag store (Open questions).

## fn_80011A60
worked: slot as &HA_SLOTS.objects[idx], s8 buffers: 98.98.
next: -1 flag store (Open questions).

## fn_80011BE4
worked: s8* part buffers, flags scan via HA_SLOTS.flags: 99.98.
next: -1 flag store (Open questions).

## fn_80011CA8
dead ends:
- First draft with a loop over snap pointers: 49.61%. Replaced by unrolled copies.
next: owner-form copy-in and write-back, with scalar reads via a recomputed record base.

## LoadModel
worked: attach link as do/while (j-- != 0); FALSE shared exit; decl order block, partSlot, geo, texPalette, layout, i: 98.30.
next: obj/texPalette swap; lbl_803CB7C4 setup order.

## fn_80012B90
dead ends:
- Loading the state first, or using `lbl_803CBC04` directly instead of a local: no change (76.47%).
next: share finishHandItemLoad with attachHandModel once hugeAnimStruct views match.

## animateModelArmsGlovesBats
dead ends: RECORD(i) everywhere: 89.7; u8 match and selSet: 91.4.
worked: target shape with for(;;) phases: 78.8; do/while actor loop: 86.3; parts walk *--p: 88.6; single-exit attachHandModel: 90.8; sel as s32: 91.96.
next: parts lookup as add then lwz 0x34; free-slot stores recompute base.

## fn_80014204
worked: per-slot HA(i*0xD4) + offset buffer form (from fn_800145F8): 95.99.
next: register set of the 8x buffer loop.

## fn_800145F8
dead ends: running cursor: 46.97; per-iteration rec = HA(i*0xD4): 52.29.
worked: per-slot pointers and final loop as HA(i*0xD4) + offset: 99.70.
next: buffer-loop remainder registers.

## fn_80014990
dead ends: else-return forms: 96.76 / 93.53; while/break: 8.4.
worked: body under if (index >= 0 && index < 13): 96.76.

## fn_80014A18
worked: fn_80015468 recipe: 99.98.
next: shared ready=FALSE target.

## fn_8001500C
dead ends: (u32) compare: 96.31.
worked: effect step with goto done: 94.67; HA(index*MODEL_RECORD_SIZE) form: 96.83.
next: zero-extend typeId before the search.

## fn_80015468
dead ends: one ready for both paths: 99.62.
worked: HA_SLOTS.objects[i]: 99.98.
next: load path jumps to shared ready=FALSE.

## practice_loadAllGraphics
dead ends:
- Shared tail block for the 0x2D7C==0 / !=0 branches instead of a duplicated tail: about 48%.
next: zero-extend typeId before match loop.

## fn_80016344
dead ends: goto-free no-part join 74.07 vs goto join 77.25 (earlier form).
worked: loadSlotAnimBank and loadExtraSlotAnimBank inlines: 95.06; final rec+0x2C via HA(MODEL_RECORD_BASE + slot*size): 96.54.
next: one more saved register for rec+8.

## fn_80016710
worked: typed HA_SLOTS addressing: 72.9 local; folded no-part test: 89.9; loadSlotAnimBank inline: 93.51.
next: attach-store scheduling.

## fn_80017098
dead ends: slot read via objects in compare: 98.06.
worked: no roster local: 97.79; objects[] clear and store: 98.15.

## fn_80017340
dead ends: objects[9 + i]: 92.7 / 94.4.
worked: j before i: 98.09.

## fn_8001758C
worked: int record index b: 76.1; one shared failure exit with goto finish: 92.06.
next: rec[0x252] reload before fn_8002204C.

## fn_800177B4
dead ends: item as u8*, fifth argument as local: 99.00 (no change); state-pointer fields: 88.88.

## fn_80017814
dead ends: u16 i: 93.65; count in loop condition: 92.88.
worked: initShortsHandleCompressedDiskReads moved below: 86.51; if (layout != 0) else return: 92.34; characterAndBallDisplayRelated prototype: 95.48.
next: rec+8 load before entry.

## setupAnimationModelMemory
dead ends:
- Unsigned loop variables (`u32 i` / `entry`): 63.01%, no gain (reverted).
- Byte-offset `off` with `(u8*)lbl + off + k`: 63.07% (superseded).
next: zero stores in source order.

## animationInitializationRunnerRelated
dead ends:
- Three 54-record max scans rewritten as pointer-walk helpers with the 9/6 fields unrolled per group: 44.41% (reverted; the draft was 68.82%).
next: unroll shape (nine-slot carve, 13-slot clear).

## fn_80018B74
worked: total sizeD + (sizeA + (sizeB + sizeC + sizeE)) * 4: 96.30; declaration orders: 97.50.

## fn_80018DEC
dead ends: first loop for (n = 15; n > 14; n--): 81.03 (folded).
worked: do/while (j-- != 0) first loop and for (; n > K; n--): 80.09; *(u32*)(HA(n*4) + 0x2CA8): 84.18.
next: first one-pass carve loop shape.

## fn_80019C00
worked: 80-word relocation loop: 99.31; enableStadiumShadows: 99.55.
next: record-init constants (li 1/2/3, shared zero).

## fn_8001A3FC
dead ends: HA_SLOTS.flags as s8: 98.61 to 95.07; i = 1 hoisted: 98.06.
worked: separate counter k with slot as induction variable: 94.86; maxListedFileSize inline: 98.49; (s8*) markers: 98.62.
next: record-reset loop under an s8 view, then flags type (Open questions).

## fn_8001AB10
worked: fn_8001DEA4 call (codegen identical); HA(slot*MODEL_RECORD_SIZE): 94.64.

## fn_8001B4D8
dead ends: 60 declaration orders: no gain.
worked: getRootBone s32: 98.12.

## fn_8001B5EC
dead ends: all 120 declaration orders: 98.59.
worked: setActorBoneRange inline: 98.61.

## fn_8001BA44
dead ends: fn_8001B5EC or fn_8001B308 call in place of inline: 90.68 / 90.87.
worked: bone and attach tails as inlines: 94.2.
next: object pointer in two registers.

## fn_8001BE50
dead ends: fn_8001B5EC call in place of inline: 92.80.
worked: int anim parameter: 96.87.
next: as fn_8001BA44.

## loadAndAnimateCharacter
dead ends: structured duplicated block: 88.88.
worked: goto attach: 98.52.
next: charObj/offset swap.

## fn_8001D2D4
worked: flag80 bitfield: 94.58; fn_80011468 call: 96.75.

## fn_8001DB74
dead ends: shift passed from caller: 99.30 / 98.47.
worked: updateActorVisibility inline: 95.74; updateBoneParam flag: 99.30.
next: shift multiply uses loop-condition copy of mode.

## fn_8001E784
dead ends: lbl_80367318[i]: 97.38.
worked: else-if dispatch and overlay addressing: 97.94.
next: light pointer straight into r26.

## fn_8001F16C
dead ends: early return: 96.81.
worked: declaration order table, i, obj, entry: 99.15.

## resetGameStadiumStateOnExit
dead ends:
- Nested 4x4 loop for the 0x2CAC / 0x2CEC word region: 71.61%.
- Fully written loops for every region (first draft): 72.58%, superseded.
next: 0x2CAC clear via pointer stepped by 0x10.

## somethingFileHandlingLoadingRelated
dead ends:
- Effect count as a variable in both the alloc and loop 2 bound: 20.21%. The count in the alloc only gave 27.15%.
- First draft with literal 30 and inline computed sources: 22.71%, superseded.
next: table offset copied from i.

## fn_8001F8A4
worked: zero assigned once before the loop: 94.33; decl order tex, geo, layout: 98.70.
next: first-loop i and geo register swap.

## Open questions
- HA_SLOTS.flags is u8; the target stores li -1. As s8: fn_8001196C and fn_80011BE4 reach 100, fn_8001A3FC drops to 95.07.
- .sdata2 77.88%, extab 78.20%: the target literal pool and jump tables follow address order; ours follow definition order. Reorder parked.
- lbl_800EEA58: symbols.txt size 0x54, but fn_8001F8A4 reads 25 entries. One table or two is not provable.
- identityMtx is a scale matrix (15/14, 14/15), not an identity; name kept.
- Literals left: 13 object slots, 54 characters, 19 files per character, lbl_80118220 sentinels.
- fn_8001E784 and fn_8001E488 share one body in the original; sharing drops fn_8001E488 to 94.47.
