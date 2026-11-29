# menus/menus/rep_0788 (src/menus/rep_0788.c)

State after fable-3, 2026-11-29: 62 -> 12 unmatched. Almost every function here is a slot state
machine `void f(DrawingSceneStruct* scene, MenusResourceSlot* slot)`: `fn_2_53BC8(slot)` gives
the next command, then a `switch (slot->state)`. Recipe and tools: `.agent/lessons/2026-11-29-fable-3.md`.

## Near-misses left in the tree (bodies are written, each has a comment above it)

* `fn_2_2F544` (registers, 6 lines): `out`/`state` come out as r6/r5, target r5/r6. Five
  declaration/initialisation orders tried; `id`, `i` follow declaration order, the first two do not.
* `fn_2_28EA0`, `fn_2_2926C` (registers, 7 and 8 lines): in the case 2 block (the one after the
  `fn_8006C79C` call) charID/resetFlag are r27/r28, target r28/r27; the case 8 block is right.
  Tried: block locals, function-scope locals, static inline (with and without charID parameter),
  reversed declarations. `s32 resetFlag` read through the `signedResetFlags` union view is needed
  (`lbz r27; extsb r27, r27`, later `cmpwi r27, 0` with no extsb).
* `fn_2_2A77C` (19 lines, case 2): target copies `stars` to r8 and loads `lbl_2_bss_1A824C` with
  `addi; lwz 0()`. Locals for all three values give `lwz lbl@l(r)`; the star call written inside
  the index expression gives the `addi` form but no `mr r8, r3`.
* `fn_2_2A338` (35 lines, cases 2/8): instructions agree, registers and the same single-`lwz`
  load of `lbl_2_bss_1A824C` differ. Probably wants the locals in another shape.

## Not attempted / blocked

* `fn_2_3039C`: reads `lbl_2_data_3764` as `*(s16*)(table + row + stage * 2)` with an unscaled
  row (`row = slot->unkA + unk_0x19772A`). Needs a byte-offset view of that table; the rest is
  three `fn_800363D8(scene, index, n, 0x66, digit)` calls (hundreds, tens, ones) in cases 2 and 8/17.
* `fn_2_207FC`, `fn_2_20328` (twins, scene reset): about 100 stores into MenusSceneState, most
  fields still padding, and a `memcpy(state + 0x40EE, lbl_2_data_3F98[unk441C], 0x1FE)` that
  overlaps `_pad40EE` + `choices[51]`, followed by a 32-bit store at 0x42EC, which is inside the
  last record of `choices` as declared (51 records of 10 bytes fit 0x40EE..0x42EC exactly, so the
  array probably starts at 0x40EE). The header owner has to reshape this before the twins can be
  written. The opening switch is `fn_2_20CB0(lbl_8034E9A0.players[0])` inlined (keep the
  stand-alone body and add a static inline copy); the 20-store and 9-store runs are counted loops
  (`copiedFlags[i] = 0` or `= state[0x15F1 + i]`, `choiceGrid[i][0] = inMemRoster[0][i]` s16 at 0x24).
* `fn_2_338D4`: digit display with `fn_80036270` and an int-to-float store into obj->pos.x.
* `fn_2_24800`, `fn_2_1D440`, `fn_2_20D08`: large scene drivers, not looked at.

## Facts

* Jump tables of this unit live in `auto_04_00000000_data.s` (no data split); functions with one
  still match (the `jumptable_2_data_X` vs `@NNN` label lines in the diff are noise).
* `obj->field_0x5C >> 16` is the animation frame, `field_0x68` the play mode (0 stop, 1 play,
  4 play backwards), `flags & 2` visible, `unk64` the animation id.
* `slot->unk_0x14` is the texture/animation entry from `fn_8000F988`, `slot->unk_0x12` its alpha
  (low byte of `obj->field_0x58`), `lbl_80366B18.entries[n].unk_0x2F` its dirty flag.
