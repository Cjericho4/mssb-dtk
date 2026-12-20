# menus/menus/captain_select/captain_model_load  (.text 99.93%, 24/25 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_16A98 | pending | 98.63 | Two instructions swap places before the second actorRelated call. |

## fn_2_16A98
dead ends:
- A local effect pointer, a local entry, a nested null guard and inline effect helpers with either argument order leave the same pair swapped.
- Changing the sequence temporary between u8, int, s32 and u32 does not change the order.
- Spelling the second argument as `(u8 *)entry + 0x68`, `&bufs[1]._04` or `(u8 *)&bufs[1] + 4`, casting seq to u32, or nesting the `_CC` test leaves the pair swapped.
- Passing boneKind instead of 5, reusing the anim parameter for seq, or declaring seq first leaves it swapped. Reading lbl_2_data_2794 in each call drops to 91.87.
- Inline helpers over all three calls, over the entry block taking the slot, or one per buffer change nothing. One taking the CapEntry drops to 96.88.
- match_sweep (plain) found nothing.
- Pairs of the dead ends (nested guard, raw offsets, boneKind for 5, bare-pointer conditions, seq as u8/int/u32 over all three calls): 60 combinations, all 98.63.
- Eleven more spellings of the second call's address (`bufs + 1`, `((CapBuffer *)entry)[1]`, `_04[0]`, `+ 0`, casts through void* and u32, with or without the same change on the third call), call-3-only changes, and boneKind in the second call only: all 98.63.
- CapBuffer is now typed as `void *buffer; ActRelatedEffect effect; s8 index;` (the layout matches model.c's ModelSlotBlock and actorRelated's effect), passing `&bufs[i].effect`. Kept for readability; the code is the same, so it is not the fix.
- A two-iteration loop over the buffers: 94.1-94.4. The actorRelated prototype as u32/u8/u16/s8 parameters (tested in the header, then restored): 97.9-98.63.
- Pragma probes (opt_propagation, opt_lifetimes, opt_dead_assignments, opt_dead_code, opt_strength_reduction, opt_loop_invariants, peephole, register_coloring, optimization_level 3) all leave the pair swapped. With scheduling off, the call is emitted as addi, li, mr, so the swap comes from the scheduler.
- match_sweep --perm (120 declaration orders): nothing; decomp-permuter 5 minutes at -j 4: nothing below the base score.
- `_2C` retyped as `CapBuffer *` with `&obj->_2C->effect` in the first call: same code, not kept (no other evidence for the type).
- Counting-down two-pass loops over the buffers (`i = 1; i >= 0`, `while (i-- > 0)`, `i != -1`, `bufs[1 - i]`): 92.3 to 94.4.
- A block local for `obj->_2C` in the first call, alone or with an entry local for the second call: 98.63; with the entry local in both buffer calls: 96.99.
- decomp-permuter 20 more minutes at -j 2 (about 10,600 candidates, 25 minutes in total with the earlier run): nothing below the base score.
- Second-call address through a comma expression, a pointer local set first, `int i = 1` / `u8 i = 1` / `i + 1` indexes, `&(bufs + 1)->effect`, a `CapBuffer *` local: all fold to the same code, 98.63.
- Third argument as `seq & 0xFF`, `(u8)seq`, `seq + 0`, a block-local int or u8 copy, `anim = seq` for the buffer calls, `k = 5` for the second argument, a call through a function pointer, an inverted empty-then guard: 98.63. `(int)_CC` 98.22; reading the slot again through `hugeAnimStruct.objectPtrs[idx]` 97.40.
- Static inline helpers taking `u8 seq` (all three calls, calls 2-3, call 1 only), with seq declared u8 or int, or with the table read passed straight in: 98.63.
- decomp-permuter 5 more minutes at -j 2 on a base with the u8-parameter helpers (30 minutes in total, cap reached): nothing below the base score.
- No matched twin: model.c calls actorRelated on `&obj->owner->blocks[i].effect` with `kind, seq` variables; other callers pass constants. nlopez99/mssb-decomp (rep_0568.c) has the same shape at the same 98.63.
- A standalone test file (same offsets, GC/2.6, same flags) reproduces our order for every spelling above. It put `addi r3` before `mr r5` only when r5's source had another instruction in the same block: with seq a u8 function parameter, MWCC emits `clrlwi r31, r31, 24` in the second call's block, then `addi`, `mr r5`. The target has no such instruction.
- The effect pointer set before the `_CC` test keeps its `addi` above the branch (7 differing instructions). A `CapBuffer *` set before the test, a block-local `CapBuffer *` and `void *` pair, an entry local assigned in the condition, the pointer assigned inside the argument list, one pointer local reused for both calls, raw `+ 0x68` and `+ 4` offsets, and `seq & 0xFF` on the second call only: all 98.63. `for (i = 1; i >= 0; i--)` stays a real loop.
- Test file, same flags: dead extra uses of the pointer, self-assignments, `if (p == p)`, an empty `if` or a `goto` to the call, an if/else that sets another local before the call, and one-pass loops all give our order or extra code.
- MWCC 2.5 and 2.7 give the same two-instruction difference. 3.0a3 compiles the function very differently.
- Of all call blocks in the target objects, this is the only one where independent argument moves come out `addi`, `mr`, `li`.
worked:
- Use the two buffers at offsets 0x64 and 0. The effect in each starts at +4.
next: needs a fresh reader. From the MWCC backend source: the scheduler that runs before register colouring breaks ties by opcode rank (mr 0, addi 2, li 4), so independent `addi r3`, `li r4`, `mr r5` always come out mr, addi, li. The target order needs one more instruction in the `_CC` call block at scheduling time that a later pass removes, for example a copy of seq or of the pointer that colouring coalesces, or a repeated extension that the forward peephole turns into `mr`. GC/2.6 does not fold an `addi` from an earlier block into `mr r3` (see the pointer set before the `_CC` test), and value numbering removes copies inside the block before scheduling. Look for a source form whose extra copy or extension survives until scheduling.

## Open questions
- Identify the animation sequence 0x6B that marks the captain preview as settled.
