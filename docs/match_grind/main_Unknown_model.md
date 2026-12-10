# main/Unknown/model  (.text 95.82%, 72/108 functions matched)
readability pass: done for the six functions matched on 2026-12-10 (fn_8001196C, fn_80011BE4, fn_80014A18,
fn_80015468, fn_800177B4, fn_8001F16C) and for fn_80011140, fn_800111B4, getAnimObjectActor, fn_80011358; older 100%
functions are not recorded per function.

| function | status | pct | what is left |
|---|---|---|---|
| fn_80011000 | pending | 96.66 | base address and loop counter swap r30/r31; third loop's offset induction form |
| fn_800111FC | pending | 98.15 | 4 bytes short: target computes the chosen record in r5, stores it, then `mr r31` |
| fn_80011A60 | exhausted | 99.00 | register swap r9/r10 between the slot pointer and the second part pointer |
| fn_80011CA8 | exhausted | 66.51 | 472 bytes short; copy-in recomputes the record base; write-back through 28 stacked addresses |
| LoadModel | pending | 98.57 | obj/texPalette swap; layout/geo setup could be shared with attachHandModel |
| fn_80012B90 | pending | 93.39 | register and store order |
| animateModelArmsGlovesBats | pending | 92.08 | parts lookup; record recompute |
| fn_80014204 | exhausted | 95.99 | buffer-loop registers |
| fn_800145F8 | pending | 99.70 | buffer-loop remainder registers |
| fn_80014990 | exhausted | 96.76 | extra `bne body; b exit` after the object test |
| fn_8001500C | exhausted | 96.83 | r30/r31 registers |
| practice_loadAllGraphics | exhausted | 97.25 | typeId re-zero-extended; base registers; release-loop address order |
| fn_80016344 | exhausted | 97.49 | register numbering only |
| fn_80016710 | pending | 93.55 | 24 bytes short; attach stores |
| fn_80017098 | exhausted | 98.50 | found-block registers |
| fn_80017340 | pending | 99.59 | two search-loop values in each other's registers |
| fn_8001758C | pending | 92.06 | rec[0x252] reload |
| fn_80017814 | pending | 99.91 | two register-allocation differences |
| setupAnimationModelMemory | exhausted | 85.74 | target sets the zero register once before the toy-field branch; source-order stores |
| animationInitializationRunnerRelated | pending | 85.32 | target unrolls the 13-slot clear and the 9-slot carve; ours keeps loops |
| fn_80018B74 | exhausted | 97.50 | scan registers |
| fn_80018DEC | exhausted | 90.37 | 108 bytes short: the one-pass first carve loop stays unfolded in the target |
| fn_80019C00 | pending | 99.86 | maxListedFileSize scan: ids pointer and dead counter swap registers |
| fn_8001A3FC | exhausted | 98.73 | same scan swap as fn_80019C00; `1` in r4 vs r5 |
| fn_8001AB10 | pending | 94.64 | entry/camera register swap |
| fn_8001B4D8 | pending | 99.42 | registers of the two bones and the entry offset |
| fn_8001B5EC | pending | 98.80 | callee-saved numbering differs per branch |
| fn_8001BA44 | pending | 94.71 | object pointer register count; attach tail could share fn_8001B308 now |
| fn_8001BE50 | pending | 96.99 | same as fn_8001BA44 |
| loadAndAnimateCharacter | exhausted | 98.52 | charObj/offset swap |
| fn_8001D2D4 | pending | 98.29 | register numbering |
| fn_8001DB74 | exhausted | 99.30 | mode*3 uses the loop condition's truncated copy of mode |
| setupStadiumLights | exhausted | 97.94 | 4 bytes over: light pointer copied through r3 |
| resetGameStadiumStateOnExit | pending | 94.14 | 28 bytes short; array clear |
| somethingFileHandlingLoadingRelated | exhausted | 95.51 | archive pointer reloads |
| fn_8001F8A4 | exhausted | 98.70 | geo/i register swap |

## fn_80011000
dead ends:
- Declaration orders, no `file` local, explicit four relocations, `i = 0; for (;...)`: 96.66 (same).
- Separate counter for loop 1, 2 or 3 (95.41 for 2 or 3); `int i` 94.26, `u32 i` 93.45.
- Pool pointer local (90.3-90.9); loops 1/2/3 as static inlines (95.4-96.66).
- Loop 3 offset as (i + 1) * 0x20 (89.65), off counter (52-90), u16 array view (85.56), desc local (same).
- Loop 2 without the tex local or with the call on the global (92.04).
- A 0x20-byte descriptor struct `((T*)tex)[i + 1].count`: 96.79, not kept (shape not provable).
next: what makes the screenTextArray base the first saved register; target's loop 3 keeps (i * 0x20 + 0x20) as one value and adds 0x20/0x40 for the unrolled copies.

## fn_800111FC
worked: `(flag != 0) * 4` (rlwinm form) 77.63 -> 85.17; records and object store through HA_SLOTS.pool/objects 98.15.
dead ends:
- Chained `objects[idx] = rec = ...` either way, record computed twice, `k` local, objects[] reload (85.9).
- Whole body under `if (toy field)` with obj reassigned (93.32 / 96.89), prev/obj rename (94.87).
- Static inline for the record select, the store, or the copy block: 98.15 (same).
next: source that leaves the record in a scratch register for the store and the slot compare and copies it to r31 afterwards.

## fn_80011A60
worked: slot as &HA_SLOTS.objects[idx], s8 buffers: 98.98.
next: -1 flag store (Open questions).

2026-12-10: per-slot inline (92.2/95.6), a second part local, slot first, s8** part read, u8 parts, folded part load:
no gain. Exhausted.
## fn_80011CA8
dead ends:
- First draft with a loop over snap pointers: 49.61%. Replaced by unrolled copies.
next: owner-form copy-in and write-back, with scalar reads via a recomputed record base.

2026-12-10: record address recomputed from obj[0x254] in the copy-ins (51.7-61.7), copy-ins as a 6-iteration loop
(45.5). Descriptor 0 alone addressed directly +0.36, worse at all six sites, not kept. Exhausted.
## LoadModel
worked: attach link as do/while (j-- != 0); FALSE shared exit; decl order block, partSlot, geo, texPalette, layout, i: 98.30.
next: obj/texPalette swap; lbl_803CB7C4 setup order.

2026-12-10: hand-item link block as `static inline linkHandItemNode()` (98.57). The layout/geo setup block as an inline
scores 98.39-98.63; attachHandModel carries the same setup differently, so unify those two first.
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

2026-12-10: initialiser orders, chained initialiser (93.60), the unsigned max helper (88.22), s8 -1 markers (94.29). Exhausted.
## fn_800145F8
dead ends: running cursor: 46.97; per-iteration rec = HA(i*0xD4): 52.29.
worked: per-slot pointers and final loop as HA(i*0xD4) + offset: 99.70.
next: buffer-loop remainder registers.

## fn_80014990
dead ends: else-return forms: 96.76 / 93.53; while/break: 8.4.
worked: body under if (index >= 0 && index < 13): 96.76.

2026-12-10: nine branch shapes all 96.76; an object-getter inline 90.59. The extra jump costs 4 bytes. Exhausted.
## fn_8001500C
dead ends: (u32) compare: 96.31.
worked: effect step with goto done: 94.67; HA(index*MODEL_RECORD_SIZE) form: 96.83.
next: zero-extend typeId before the search.

2026-12-10: unsigned typeId compare (96.29/95.95), HA_OBJ(slot) (95.32), `i` stepped before `p` (96.47). Exhausted.
## practice_loadAllGraphics
dead ends:
- Shared tail block for the 0x2D7C==0 / !=0 branches instead of a duplicated tail: about 48%.
next: zero-extend typeId before match loop.

2026-12-10: the effect search as `static inline findPracticeEffect` 94.86. Exhausted.
## fn_80016344
dead ends: goto-free no-part join 74.07 vs goto join 77.25 (earlier form).
worked: loadSlotAnimBank and loadExtraSlotAnimBank inlines: 95.06; final rec+0x2C via HA(MODEL_RECORD_BASE + slot*size): 96.54.
next: one more saved register for rec+8.

2026-12-10: state-4 attach block as an inline (97.04, same); one attach inline shared with fn_80016710 drops both.
Exhausted.
## fn_80016710
worked: typed HA_SLOTS addressing: 72.9 local; folded no-part test: 89.9; loadSlotAnimBank inline: 93.51.
next: attach-store scheduling.

## fn_80017098
dead ends: slot read via objects in compare: 98.06.
worked: no roster local: 97.79; objects[] clear and store: 98.15.

2026-12-10: flag writes through HA_SLOTS.flags, s8 store, (u8*) compare: 98.50; 0x2D79 stored first 95.53. Exhausted.
## fn_80017340
dead ends: objects[9 + i]: 92.7 / 94.4.
worked: j before i: 98.09.

2026-12-10: object slot as base + index*4 + 0x2C50 (the HA_OBJ macro now has that form; same address) and
`flags[0x2D89 - 0x2D6A + j] = -1` (98.09 -> 99.59). Other slot forms 92.5-94.3, flag local 99.20.
## fn_8001758C
worked: int record index b: 76.1; one shared failure exit with goto finish: 92.06.
next: rec[0x252] reload before fn_8002204C.

## fn_80017814
dead ends: u16 i: 93.65; count in loop condition: 92.88.
worked: initShortsHandleCompressedDiskReads moved below: 86.51; if (layout != 0) else return: 92.34; characterAndBallDisplayRelated prototype: 95.48.
next: rec+8 load before entry.

2026-12-10: behaviour fix: three character cases wrote `unk98 = 1`; the target stores to 0x99 (`stb r0,0x99`), now
`unk99`. The five-level relocation chain as a loop (95.48 -> 99.91).
## setupAnimationModelMemory
dead ends:
- Unsigned loop variables (`u32 i` / `entry`): 63.01%, no gain (reverted).
- Byte-offset `off` with `(u8*)lbl + off + k`: 63.07% (superseded).
next: zero stores in source order.

2026-12-10: the four record clears as one loop (84.93, same). Exhausted.
## animationInitializationRunnerRelated
dead ends:
- Three 54-record max scans rewritten as pointer-walk helpers with the 9/6 fields unrolled per group: 44.41% (reverted; the draft was 68.82%).
next: unroll shape (nine-slot carve, 13-slot clear).

2026-12-10: the 13-slot clear with a second counter `t` (85.10 -> 85.32). Second counter on the carve loop
77.50, on both 80.16, `u8 t` 84.77.
## fn_80018B74
worked: total sizeD + (sizeA + (sizeB + sizeC + sizeE)) * 4: 96.30; declaration orders: 97.50.

2026-12-10: chained or separate zeroing of the five maxima (97.50-97.56); the sweep's maxD-initialiser win (97.59)
treats one of five identical maxima differently, so its sweep_wins.json entry must not be applied. Exhausted.
## fn_80018DEC
dead ends: first loop for (n = 15; n > 14; n--): 81.03 (folded).
worked: do/while (j-- != 0) first loop and for (; n > K; n--): 80.09; *(u32*)(HA(n*4) + 0x2CA8): 84.18.
next: first one-pass carve loop shape.

2026-12-10: the one-pass loop as while / for / do-while, `n = 15` moved: the compiler folds every plain form
(87.11); do-while 89.99. Exhausted.
## fn_80019C00
worked: 80-word relocation loop: 99.31; enableStadiumShadows: 99.55.
next: record-init constants (li 1/2/3, shared zero).

2026-12-10: flag clear and -1 markers as `static inline clearBankFlags()` (also used by fn_8001A3FC); exact size,
99.86. The scan swap in maxListedFileSize is shared with fn_8001A3FC.
## fn_8001A3FC
dead ends: HA_SLOTS.flags as s8: 98.61 to 95.07; i = 1 hoisted: 98.06.
worked: separate counter k with slot as induction variable: 94.86; maxListedFileSize inline: 98.49; (s8*) markers: 98.62.
next: record-reset loop under an s8 view, then flags type (Open questions).

2026-12-10: HA_SLOTS.flags is now s8 (see Open questions); `flags[slot] = -1; ((s8*)pool[slot])[0x257] = -1;`
(98.73). Scan forms: ids/files from the global, `v > maxSize`, block-scope v, ternary max, while, s16 id: no gain.
Exhausted.
## fn_8001AB10
worked: fn_8001DEA4 call (codegen identical); HA(slot*MODEL_RECORD_SIZE): 94.64.

2026-12-10: after the address-order reorder fn_8001DEA4 is defined after this function, so its body is now
`static inline drawActorEntry()` called by both (otherwise 53.79).
## fn_8001B4D8
dead ends: 60 declaration orders: no gain.
worked: getRootBone s32: 98.12.

2026-12-10: setActorBoneRange takes a `Vec* offset` out parameter and is called as in fn_8001B5EC (98.12 -> 99.42).
Both lookups passed straight in 98.26; bone2 local 99.20.
## fn_8001B5EC
dead ends: all 120 declaration orders: 98.59.
worked: setActorBoneRange inline: 98.61.

2026-12-10: the second getRootBone passed straight to setActorBoneRange in both branches (98.80). Only in the mode-0
branch: 98.99, not kept (the branches have the same shape).
## fn_8001BA44
dead ends: fn_8001B5EC or fn_8001B308 call in place of inline: 90.68 / 90.87.
worked: bone and attach tails as inlines: 94.2.
next: object pointer in two registers.

2026-12-10: bone-range tail calls setActorBoneRange as fn_8001B5EC does (94.59 -> 94.71). fn_8001B308 is now defined
before this function, so the attach-tail lead can be tried.
## fn_8001BE50
dead ends: fn_8001B5EC call in place of inline: 92.80.
worked: int anim parameter: 96.87.
next: as fn_8001BA44.

2026-12-10: as fn_8001BA44 (96.87 -> 96.99). A call to fn_8001B5EC 92.79.
## loadAndAnimateCharacter
dead ends: structured duplicated block: 88.88.
worked: goto attach: 98.52.
next: charObj/offset swap.

2026-12-10: float reset reordered (95.9/96.2), declaration order (98.37), bone-track inline (96.78), threshold
read directly (93.67). Exhausted.
## fn_8001D2D4
worked: flag80 bitfield: 94.58; fn_80011468 call: 96.75.

2026-12-10: one counter `i` for all loops; unused `gs` removed; actor-table fields named (98.29). applyControl reset
as an inline 96.7-96.9.
## fn_8001DB74
dead ends: shift passed from caller: 99.30 / 98.47.
worked: updateActorVisibility inline: 95.74; updateBoneParam flag: 99.30.
next: shift multiply uses loop-condition copy of mode.

2026-12-10: inline parameter types u16/int 98.47, u32 99.30; shift assigned after the camera call 98.47; body written
out 98.68. Exhausted.
## setupStadiumLights
dead ends: lbl_80367318[i]: 97.38.
worked: else-if dispatch and overlay addressing: 97.94.
next: light pointer straight into r26.

2026-12-10: light loop as an inline (97.06/96.86); direct or `light[i]` indexing (97.38/97.53); `light++` before
`i++` 97.89. Exhausted.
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

2026-12-10: source setup as an inline, two shapes (94.37). Exhausted.
## fn_8001F8A4
worked: zero assigned once before the loop: 94.33; decl order tex, geo, layout: 98.70.
next: first-loop i and geo register swap.

2026-12-10: first loop body as an inline (98.46-98.63); scoped locals; no idx (98.29); s32 set (97.69). Exhausted.
## Address-order reorder (2026-12-10, user-approved)
model.c is built with `-inline auto`, so functions are emitted in source order; all 102 are now defined in ascending
address order after the file's types, data, macros and helpers, with a forward-declaration block. Function-scoped
macro views are re-applied around each function; single-definition macros are defined once. extab 78.20 -> 99.70,
extabindex 0 -> 95.02, .sdata2 77.88 -> 73.08 (about 6 of 120 bytes; pool layout), .data and every function
unchanged. The pre-reorder source is in build/.match_grind/model.c.prereorder (local only).

## Open questions
- `objdiff-cli diff -u` scores fn_800196D8, challengeMapRelated, fn_8001B35C, getAnimRelatedCoordinates and
  challengeMapMaybe at 99.74-99.98 (.sdata2 floats shown as @3230/@3780, not lbl_803CC4B8/lbl_803CC4D0); `report
  generate` scores all five 100. Use the report for these.
- fn_80011000, fn_80011140 and fn_800111B4 touch only screenTextArray / TextBank (font-page textures, block and channel
  clear, TextBank relocation called from menus text code); they read like text_init.c code (text_init.c ends at
  0x80011000), not model code. The split was moved on hugeAnimStruct evidence, which only the other three show.
- hugeAnimStruct+0x64 is now `ballActorTable` (25 entries, BALL_MODEL_COUNT); fn_80011358 uses entries 21 + hand
  (hand 0-3, 4 = clear): the 21 is enum-shaped, no enum exists.
- screenTextArray+0x780..0x797 is now unk780 (file of four offsets), unk784[4], unk794; TextBank+0 is `u16 count`.
- HA_SLOTS.flags is s8 now (every read was already cast to s8; stores write -1). fn_8001196C and fn_80011BE4 matched.
- .data 45.09% was not moved by the reorder, so the jump tables are not only an ordering problem. .sdata2 73.08%.
- The byte at `*HA(0x307A)` is compared with 0, 3 and 5 (a mode value); no enum exists.
- lbl_800EEA58: symbols.txt size 0x54, but fn_8001F8A4 reads 25 entries. One table or two is not provable.
- Literals left: 13 object slots, 54 characters, 19 files per character, lbl_80118220 sentinels.
- setupStadiumLights and fn_8001E488 share one body in the original; sharing drops fn_8001E488 to 94.47.
