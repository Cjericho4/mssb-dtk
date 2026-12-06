# main/C3/skinning/SKNControl  (.text 92.78%, 5/7 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| processModelDataRelated | pending | 91.44 | Register assignment, with register-argument swaps in the SK1 and SK2 loops. Ours is 12 bytes longer (1536 vs 1524). The destination pointer is formed later in the target: `vertDst + vtx` is computed after the SKN1Vecs16Norms16 call. |
| SKNIt | pending | 91.44 | Same as processModelDataRelated: the same register-argument swaps and destination-pointer timing. |

## processModelDataRelated

next: Test a manual expansion of the body at each sk1 and sk2 call site. Not tried here yet. Also check whether the `u8 offset` parameter adds a clrlwi.

## SKNIt

dead ends:
- Manual expansion of SKNLC1Vecs16Norms16 at both sk1 call sites (SKN1Vecs16Norms16 with LCStoreData inline, destination after the call, u32 offset): 91.44 to 91.38, and unit .text 92.78 to 92.75. Reverted.

next: Expand the sk2 SKNLC2Vecs16Norms16 sites, and keep the `u8 offset` width in any expansion. The attempt above used u32.

## Open questions
- The SKAccBuffers symbol is 0x28 bytes: two elements of 0xC, plus a 0x10 gap before SKBuffers. The gap is a dtk gap size or an unreferenced object. The element size itself is 0xC: the target's init stores run 0x0..0x14, and it indexes with mulli 0xc.
- SKNIt has no prototype in `include/C3/skinning/SKNControl.h`. Only `skinning.h` declares it. Left as is.
