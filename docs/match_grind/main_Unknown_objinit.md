# main/Unknown/objinit  (.text 81.53%, 3/7 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| f_InitBone | pending | 81.97 | The geo-range check branch sense is inverted (`blt` to the normal path, error path out of line). The bump cursor sits in a stack slot (`stw r30, 0x8(r1)`) around the fn_80023078 call. |
| fn_80023078 | pending | 63.25 | Target keeps the bump cursor in 8(r1) across the copy blocks and reloads it per block. Ours keeps it in a register. |
| f_InitActorWithLayout | pending | 73.62 | Locals spilled to the stack (`stw r24, 0xc(r1)`; worldMtx and skinObj at 0x54(r1)). The skin-absent branch placement differs. Check whether `layout->hierarchy.Root` is loaded once or twice. |
| fn_800238E0 | pending | 67.36 | Target keeps table, index, slot and layout in callee-saved registers (stmw r26-r31). The rest is register allocation and store order. |

## f_InitBone

worked:
- Draft: in-place bump allocator (bone at bones[*index], 0x140 stride), DSInsertBranchBelow, dispObj through fn_80023078, ANIMPipe init at the cursor, mtx arrays by index, recursion on Children, return the cursor: 81.97.

next: Try the `>=` error-first form of the geo-range check, and a local cursor spill.

## fn_80023078

worked:
- Draft as a DODisplayObj builder. Copies PositionData (8), ColorData (8), texture list (16 per element), LightingData (12) and DisplayData (12) into cursor-allocated blocks, each rounded to 0x20. Then flags, identity, shader NULLs, pad8, and six 4-byte memcpy of DODisplayLayout floats: 63.25.

next: An explicit stack-resident local for the cursor (volatile style), before any register-level work.

## f_InitActorWithLayout

worked:
- Draft: sizes via OSRoundUp32B-style masks, optional skin block (fn_80023078 call, positionData and normalArray fix-up loop over descriptors with compCount 6), Actor bump at the cursor, bone table via f_InitBone (return ignored, as in the original), bone count OSPanic("objinit.c", 521, ...), BuildBoneSkinOrientationMatrix when skinObject is non-NULL, ACTSort: 73.62.

next: Check the stack-local set (skinObj, worldMtx), and whether `layout->hierarchy.Root` is loaded once or twice.

## fn_800238E0

worked:
- Draft: ActorObjectTable entry init without anim (memset of lbl_8017EB40[index] with lbl_803CBC58, layout->actorID = slot, entry->actor = f_InitActorWithLayout, defaults, applyControl, callback NULL): 67.36.

next: Register allocation and store order. The logic is clean. Hand to the Opus pass.

## Open questions
- `lbl_8017EB40` (.bss, 0x70 = 28 pointers) and `lbl_803CBC58` (.sbss, 4 bytes, the memset size for fn_800238E0) have no declarations in the repo. They are declared extern in objinit.c only.
- `.rodata` scores 97.72%. The three strings are identical in content. The mismatch is ordering or alignment of the strings.
- f_InitActorWithLayout ignores the cursor that f_InitBone returns, in the original. The draft does the same.
- The skin-absent path of f_InitActorWithLayout reads `skinObj->lightingData` after a failed skinFileID bound check. The asm reads 0xC of NULL too. Kept as in the asm. A reviewer should look at it.
- fn_80023AA4 (gap function placed by default) is a twin of initActorArray in File_0x80023b04.c, which starts right after it: same allocate-and-chain loop over the other .bss pool (lbl_8017EBB0, 0x86A0 each), then ActorObjectInitTable. Both pools sit in this unit's .bss split and are used by fn_800238E0 and characterAndBallDisplayRelated here, so the boundary between the two files is not settled.
- fn_80023AA4 does not set lbl_803CBC58 (the memset size in fn_800238E0), unlike initActorArray, which sets actorSize. OBJ_BUFFER_SIZE (0x1BC0) is a local name; lbl_803CBC58 presumably holds the same value, set elsewhere.
- rep_08E8.c declares `s32 fn_80023AA4(void)`; the definition returns `void*` (the ActorObjectInitTable result), as model.c, rep_0F60.c and captain_model_load.c declare it.
