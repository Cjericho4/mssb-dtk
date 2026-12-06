# main/Unknown/spani_default  [S1]

Baseline (rep_c20): 39.71% .text; 3/26 at 100% (removeGraphicsElementFromScene, unregisterObjectByID, load_Icon);
18 functions unowned (0%). After [S1]: 92.05% .text, .rodata 100%, 11/26 at 100%, all 26 functions drafted.
Pre-existing drafts (addGraphicsElementToScene 94.6, allocateGraphicsSlot 85.4, maybeProcessUIUpdates 84.2,
diskReadRelated 92.9, setIndicatorSlotState 99.0) were not touched.

| function | status | pct |
|---|---|---|
| fn_80034BCC, fn_800356B8, fn_80035B50, fn_80035DD4, fn_80035ED0, fn_80035EEC, fn_80036214, fn_800369DC | matched | 100 |
| removeGraphicsElementFromScene, unregisterObjectByID, load_Icon | matched | 100 |
| fn_80036134, fn_80036270, fn_800362F0, fn_80036824, fn_80036A3C | matched | 100 |
| setIndicatorSlotState | exhausted | 99.04 |
| fn_8003656C | exhausted | 98.84 |
| maybeProcessUIUpdates | exhausted | 98.56 |
| diskReadRelated | matched | 100 |
| fn_80035750 | matched | 100 |
| addGraphicsElementToScene | matched | 100 |
| fn_80035A00 | matched | 100 |
| fn_80035F20 | exhausted | 98.31 |
| fn_8003664C | exhausted | 98.69 |
| allocateGraphicsSlot | matched | 100 |

Sections after [O2] session 1: .text 96.74% (unit), .rodata 100%, .sdata2 100% (was 77.59%).

readability pass: done for the five new 100% functions (fn_80036A3C's render-pass table values 9..0xD and the
fn_8000CEF0 frame numbers stay literal: no enum exists for them).

## Findings
- fn_80034BCC: callback registered via fn_8000A094; copies the parent's matrix into the first-child record whose parent element/anchorSub
  match the query ({elementIndex, anchorSub} at +0x6C) and blends the query rgba (+0x68) with the child's, returning 0.
- fn_80035DD4 is the out-of-line `findTextureContainerSlot` (0x360-entry scan); the inline copy is used by 35A00 (unregister ids 2..24),
  35B50 (unregister + fn_800ACFB0 free), 35F20, 3664C, 36824 (these panic with line 0x31C/0x15E/0x12A when the id is not registered).
- fn_80035750: registers a container: first free slot, buffer/textures/layout(=buffer) + tag, convertTextureHeader, fn_8000B9C8.
- fn_80036214 returns the colour word (+0x1C) of a layout frame; 36270 returns its (x,y) s16 pair; 36134 positions record handle2 from it;
  8003656C writes a colour into a part (offset 0x1C) like setIndicatorSlotState writes a texture (offset 6).
- fn_80035F20 / 3664C / 36824 walk the parts of an element from the last to the first: records are 0x50 bytes; the part-number
  comparison happens INSIDE the record loop (loop-invariant; kept as in the target).
- fn_80036A3C: UI renderer setup: frustum, 23-entry render-pass table, fn_800B2854/27A4/0D38, tag table reset, zero pool.
- Constants for the new functions are literals (the older functions use extern lbl_803CC6xx); .sdata2 pool order is unchecked.

## Hypothesis log
[S1] fn_80035750: slot search as `while(1)` with i>=N tail -> 82.8 -> 88.0; target merges slot=-1 into the common extsb.
[S1] fn_8003656C: mirroring setIndicatorSlotState (element/handle*4+8/sub) -> 81.2; inlining handle*4+8 -> 79.9 (reverted).
  next: register order around the layout pointer reload (r31 slot pointer).
[S1] fn_80035A00: loop with inline find; store order (buffer, textures, tag, layout) copied from the asm; 91.3%.

## [O2] session 1 (Opus second pass)
File-level:
- .sdata2 77.59 -> 100: `#define SQRT2_LINKAGE static` (drops the weak dolsqrtf2 _half/_three statics) and the extern
  lbl_803CC6E8..F8 floats replaced by literals 0.0f/256.5f/511.0f/2.0f/1.0f, whose first-use order reproduces the pool.
- LayoutFrameInfo (include/Unknown/File_0x800363d8.h) gained x/y at +0x14/+0x16 and color at +0x1C (text.c's
  TextLayoutFrame already had them). fn_80036270/36134 were reading +0x1C/+0x1E for x/y: wrong field.
- UIRecord (include/Unknown/File_0x80034e20.h): unkC[0x3C] split into unkC[0x30] (the local matrix) + Vec trans at +0x3C.
  Only spani_default touches UIRecord.unkC; every other unit's report entry is unchanged.
fn_80036270 99.94 -> 100: x/y are LayoutFrameInfo +0x14/+0x16 (not +0x1C/+0x1E).
fn_80036134 86.38 -> 100: same field fix, plus both values loaded into s16 locals before the two float stores.
fn_800362F0 94.83 -> 100 (sweep): loop counter `int i` -> `s32 i`. With `s32` MWCC keeps the vestigial
  `li r0,0; cmpwi r0,10; bgelr` guard in front of the fully unrolled loop; with `int` it drops it.
fn_80036824 98.55 -> 99.45 -> 100: `n = *(u32*)elem; n--;` (split decrement), then sweep --perm declaration order
  slot,n,partPtr,rec,elem,part,cnt.
fn_80036A3C 88.29 -> 100: the render-pass table is a switch, cases in the target's block order
  (12, 11, 10/13/14, 0, default); ascending case order 99.16, all-cases 95.08, if-chain 88.29. The two trailing stores
  are u32 (stw) at lbl_80366188+0x84/+0x88.
maybeProcessUIUpdates 84.17 -> 98.56:
  [1] the 3D/2D projection test and lbl_803CBBE4 read byte +0x70 (unk69[7]), not playMode (+0x68) -> fixed
  [2] the two hidden-record exits are separate ifs, each with its own TEXT callback (target duplicates the block)
  [3] frame advance is switch(unk69[0]) {case 0: += rate; case 1: = 0; case 2/3: none; default: += rate}
  [4] no slot/trans locals: textureContainerSlots[rec->textureSlot] re-indexed at each use; texture override uses the
      setIndicatorSlotState idiom (sub = part + 4; size arg (sub+6)-sub)
  [5] trans through a (Vec*) cast of unkC hoisted rec+0x40/+0x44 into saved regs; a real Vec field fixes it (size =)
  [6] `(f32)(s32)((u32)w >> 1)` gives the target's srwi (plain `w >> 1` gives srawi)
  [7] mtxB[2][3], [1][3], [0][3] stored in that order
  [8] baseMtx via a local `Mtx* mtxTable = lbl_800F78E0` (gives r-base + addi per branch); direct &lbl[n] hoists all
      four addresses; `lbl + n` 94.45; MtxPtr/u8* spellings no change
  [9] rec = &menuGraphicsStructures[uiDrawLoopStart] before i = ..., and `rec++, i++` -> 98.56
  remaining: mtxTable lands in r29 not r31 (target computes it before the stmw); j-loop part lookup registers
  (same idiom problem as setIndicatorSlotState).
fn_8003656C 81.16 -> 98.84: `layout` local captured in the first call's argument (fn_8000CEF0(layout = ...)), the element
  table re-read through textureContainerSlots[slotIndex] and passed layout to fn_8000CC4C (98.57), then sweep "reverse
  all declarations" 98.84. Tried: handle*4+8 inlined (95.45), SpaniElementTable/SpaniPartList struct indexing (90.45/91.16),
  sweep --perm (no gain). Remaining: target computes handle*4+8 into r4 (the argument), we put it in handle's saved reg.
setIndicatorSlotState 99.04 (no change): same handle*4+8 register problem. Tried: inline expression (96.63),
  array indexing (86.25), temp local (84.13), separate `lay` local (96.63), reusing part/sub/slotIndex as the temp
  (99.04/99.04/74.69), three static-inline helper shapes (84.13/96.63/96.63), sweep incl. --perm (no gain).
fn_8003664C 88.08 -> 90.28: partSel param s16 -> s32 (target never sign-extends it; rep_0250 declares it s32), sweep
  --perm order + `u32 n`. Tried: swapped addition order (89.05), array indexing (89.05), UIRecord* temp (90.03), index
  temp (same), slot pointer temp (89.90). Remaining: target evaluates menuGraphicsStructures[handle] before the
  container slot and keeps handle in r28 / slot in r29.
fn_80035750 88.02 -> 95.43 (sweep): `s8 slot` -> `int slot`.
diskReadRelated 92.91 -> 95.54 (sweep): for -> do/while over TEXTURE_SLOT_COUNT, `+= 1`.
allocateGraphicsSlot 85.43: target stores each descriptor field right after loading it (no load hoisting); ours
  batches the loads. Tried: menuGraphicsStructures[i].field instead of rec (73.80), sweep incl. --perm (no gain).
  next: something makes the target assume desc may alias rec (an inline helper taking rec, or the tag search as an
  inline function).
fn_80035A00, addGraphicsElementToScene, fn_80035F20: sweep incl. --perm, no gain.

## [O2] session 2
- fn_80035750 95.34 -> 100: the free-slot scan is a `static inline s8 findEmptyTextureContainerSlot(void)` (while(1) with the
  i >= count exit returning -1; the s8 return gives the single extsb at the merge) -> 98.88; the tag store moved before the
  three slot stores -> 99.91 (the remaining row in objdiff is the panic string reloc lbl_800E68A8+0x2c, bytes identical; the
  report scores the function 100).
- diskReadRelated 95.07 -> 100: same inline for the slot search (97.01); case 1 through `cur` with `buf = cur->buffer` read
  once (98.37) and a `void **layout = &cur->layout` pointer kept for the fn_8000B9C8 argument (99.69); `cur` formed as
  `cur = textureContainerSlots; cur += lbl_803CBC91;` (99.96 objdiff / 100 report). Losers: array-indexed stores with a
  buf local 95.09, `((u32 *)buf)[i]` 94.38, `+` / index local / u8 cast spellings of cur 99.69, (s8) index 98.82.
- fn_80035A00 91.24 -> 100: the tag store first (tag, buffer, textures, layout; all 24 orders measured, 99.29), and the
  id-range test is unsigned, `(u32)id > 1` with a signed loop counter (u32 id makes the loop compare unsigned too).
  A switch with case 0/1 96.85.
- fn_80035F20 90.66 -> 98.31: the element offset computed first (`elem = (u8*)(elementIndex * 4 + 8)` then the lookup
  through it; the plain nested expression 91.83, a separate offset/element local 87.73/90.66, a UIRecord* at the top 86.91);
  n is u32 (target cmplw); the not-found exit falls into the found tail (no `return rec;` before `found:`, cnt is 0 there,
  so the tail loop does nothing: same behaviour) -> 532 bytes. Remaining: callee-saved numbering (target handle r28 / slot
  r29) and the volatile registers of the element lookup. sweep --perm: no gain.
- allocateGraphicsSlot 85.43 -> 100 and addGraphicsElementToScene 94.61 -> 100: the descriptor pointer must NOT be
  `const`. With `const UIRecordDescriptor*` MWCC assumes the descriptor cannot alias the record it writes and batches /
  hoists the descriptor loads above the stores; the target reloads after each store, which is what a plain
  `UIRecordDescriptor*` gives. Prototypes in File_0x80034f50.h / File_0x80034e20.h and the four callers' casts
  (text_82CF0, text_71EC4, text_8782C, File_0x8004c9fc) dropped the const; those units' reports are unchanged.
- fn_8003664C 90.07 -> 98.69: the same element-offset-first form as fn_80035F20. Remaining: volatile register numbering.
- data: every .data/.bss/.sdata/.sbss object is now defined in C (sections all 100%): lbl_800F78E0 = 4 Mtx (identity, then
  diag n/1280 with z offset -n for n = 511, 2, 256.5, written as `n / 1280.0f` constant expressions, byte-exact), the two
  Mtx44 frustums lbl_801F8640/8680, the 0x45000 pool lbl_801F86C0, textureContainerTags as s16[0x360] (TEXTURE_TAG_COUNT in
  File_0x80034e20.h; the 0x360 scan bound and uiDrawLoopEnd = 0x360 agree with symbols.txt's 0x6C0 size),
  lbl_803CB810 = -1, uiDrawLoopEnd = 0x360 and the five .sbss objects (reverse order).
  .bss ORDER: MWCC's .bss order depended on where the definitions sit relative to the functions that use them (measured
  for every position: tags came first unless the definitions are placed after the last user of textureContainerTags and
  before fn_800369DC). They are defined just before fn_800369DC, with externs at the top for the earlier users; that
  gives the target order 8640, 8680, 86C0, tags.
- setIndicatorSlotState / fn_8003656C (99.04 / 98.84): the `handle = handle * 4 + 8` reassignment is what puts the offset in
  handle's saved register; computing it into a temporary (`part = (u8*)(handle * 4 + 8)` or sub) leaves only volatile
  register numbering (offset r4 / table r6 in the target) but scores the same. Also tried this pass: both offsets as
  temporaries (90.77), offset added on the left (99.04), all-left nesting (86.25 / 90.45), `((u8**)(row + 8))[handle]`
  (84.13 / 91.16). Status: exhausted.
- maybeProcessUIUpdates (98.56): sweep --perm over mtxTable, rec, i, j, k, baseMtx (120 orders) -> no gain. The target
  forms the table address straight into r31 in the prologue; ours copies it (`mr r29, r4`). Status: exhausted for now.
- fn_80035F20 / fn_8003664C (98.31 / 98.69): only register numbering left (see above). Status: exhausted for now.
