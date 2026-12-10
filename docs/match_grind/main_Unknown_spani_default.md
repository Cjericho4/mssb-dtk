# main/Unknown/spani_default  (.text 99.57%, 22/27 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| maybeProcessUIUpdates | exhausted | 98.56 | table address lands in r29 here, r31 in the target (computed before the stmw) |
| setIndicatorSlotState | exhausted | 99.04 | volatile register numbering (offset in r4 and table in r6 in the target) |
| fn_8003656C | exhausted | 98.84 | handle*4+8 lands in handle's saved register here, in r4 (the argument) in the target |
| fn_80035F20 | exhausted | 98.31 | callee-saved numbering (target: handle r28, slot r29) and volatile registers of the element lookup |
| fn_8003664C | exhausted | 98.69 | volatile register numbering; target reads menuGraphicsStructures[handle] before the container slot |

## maybeProcessUIUpdates
dead ends:
- direct `&lbl[n]` for the base matrices hoists all four addresses
- `lbl + n` for the base matrices -> 94.45
- MtxPtr and u8* spellings of the table -> no change
worked:
- projection test and lbl_803CBBE4 read byte +0x70 (unk69[7]), not playMode (+0x68)
- the two hidden-record exits as separate ifs, each with its own TEXT callback
- frame advance as switch(unk69[0]): case 0 `+= rate`, case 1 `= 0`, cases 2/3 none, default `+= rate`
- no slot or trans locals; textureContainerSlots[rec->textureSlot] re-indexed at each use; texture override uses the setIndicatorSlotState idiom
- trans through a real Vec field, not a (Vec*) cast of unkC
- `(f32)(s32)((u32)w >> 1)` gives the target's srwi (plain `w >> 1` gives srawi)
- mtxB[2][3], [1][3], [0][3] stored in that order
- `rec = &menuGraphicsStructures[uiDrawLoopStart]` before `i = ...`; `rec++, i++` -> 98.56
- base matrix table through a local `Mtx* mtxTable = lbl_800F78E0`
next: none untried in the log. The open item is the table address in r29 here, r31 in the target.

## setIndicatorSlotState
dead ends:
- inline `handle*4+8` expression -> 96.63
- array indexing -> 86.25
- temp local -> 84.13
- separate `lay` local -> 96.63
- reusing part, sub or slotIndex as the temp -> 74.69 to 99.04 (no gain over 99.04)
- three static-inline helper shapes -> 84.13 to 96.63
- both offsets as temporaries -> 90.77
- all-left nesting -> 86.25 and 90.45
- `((u8**)(row + 8))[handle]` -> 84.13 and 91.16
- sweep, including --perm -> no gain
- Pointer-difference size argument with `void** layout = &slots[i].layout`: 74.1% (frame 0x80, size folded to li 6).
- TextureContainerSlot*, void**, or byte-offset spellings of &layout: 84.1% (no lwzu).
- Declaration-order sweeps (120 and 720 permutations) on the slot-index shape: no gain.
- Reversed operands, [x+2] indexing, typed Layout/Element structs, inline getters, split statements: 96.6% at most.
- Fresh int local for the handle offset: 84.1%. `handle += 2`: 90.3%.
- getPart(layout, element, handle*4+8): 84.1%. Block-local off/elem temps: 84.1%.
- `u32 handle` parameter without the reassignment: 96.63%.
- mw_version 1.2.5n, 1.3.2, 2.0, 2.5, 2.7, 3.0a3 on the older shape: 84% at most. Not re-run on the current shape.

## fn_8003656C
dead ends:
- mirroring setIndicatorSlotState (element, handle*4+8, sub) -> 81.2
- `handle*4+8` inlined -> 95.45
- SpaniElementTable and SpaniPartList struct indexing -> 90.45 and 91.16
- `handle*4+8` in a temporary -> same score
- sweep --perm -> no gain
worked:
- `layout` local captured in the first call's argument, `fn_8000CEF0(layout = ...)`
- element table re-read through textureContainerSlots[slotIndex]; layout passed to fn_8000CC4C -> 98.57
- sweep with all declarations reversed -> 98.84
next: none untried. The offset lands in handle's saved register here, and in r4 (the argument) in the target.

## fn_80035F20
dead ends:
- plain nested offset expression -> 91.83
- separate offset or element local -> 87.73 and 90.66
- UIRecord* local at the top -> 86.91
- sweep, including --perm -> no gain
worked:
- element offset computed first: `elem = (u8*)(elementIndex * 4 + 8)`, lookup through it -> 98.31
- `n` as u32 (target cmplw)
- not-found exit falls into the found tail, with no `return rec;` before `found:`; 532 bytes
next: callee-saved numbering (target: handle in r28, slot in r29) and the volatile registers of the element lookup.

## fn_8003664C
dead ends:
- swapped addition order -> 89.05
- array indexing -> 89.05
- UIRecord* temp -> 90.03
- index temp -> no change
- slot pointer temp -> 89.90
worked:
- `partSel` parameter s16 -> s32 (the target never sign-extends it) -> 90.28
- sweep --perm order, `u32 n`
- element offset computed first, as in fn_80035F20 -> 98.69
next: the target evaluates menuGraphicsStructures[handle] before the container slot. Not tried yet.

## Open questions
- fn_80035DD4 is the out-of-line findTextureContainerSlot (a 0x360-entry scan). The report still names it fn_80035DD4.
- fn_80036A3C's render-pass table values 9 to 0xD and the fn_8000CEF0 frame numbers have no enum.
- fn_80036C88 (rebalances 0x17 pass sizes to 0x22800 total) was placed here by the default split rule (splits 2026-12-10). Supporting evidence for this unit: 0x17 is fn_80036A3C's render-pass count and 0x22800 is half its 0x45000 lbl_801F86C0 buffer. Its only caller is game_rel_entry.c, whose header declares it `void fn_80036C88(void*, void*)`; the definition here returns BOOL and takes s32*. The 0x17, 0x22800 and 0x1800 values have no names.
- extabindex 99.62%: one byte differs, the size field of the 4th entry (target 0x..50, ours 0x..54); predates fn_80036C88.
