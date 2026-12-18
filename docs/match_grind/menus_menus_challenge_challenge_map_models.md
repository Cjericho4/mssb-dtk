# menus/menus/challenge/challenge_map_models  (.text 99.92%, 22/25 functions matched; .data 100%)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_8EA80 | pending | 99.94 | Register for the record address in the inlined fn_2_8D9DC loop |
| fn_2_8E8A4 | pending | 97.43 | Constant lifetime and frame size in the inlined fn_2_8D9DC loop |
| fn_2_8E6A4 | pending | 99.92 | Register for the record address in the inlined fn_2_8D9DC loop |

All three differ only inside fn_2_8D9DC, which MWCC inlines into each caller's case 5 with a constant mode (0 in fn_2_8EA80, 1 in fn_2_8E8A4, 2 in fn_2_8E6A4). The out-of-line fn_2_8D9DC is 100%, so a fix must leave it unchanged.

## fn_2_8EA80

See fn_2_8E6A4. The same two instructions differ in this caller. A separate record pointer in fn_2_8D9DC does not change the score.

## fn_2_8E8A4

Retail keeps CHAR_ID_TOADSWORTH in r25 through the loop. MWCC loads it into r5 inside the loop and reserves 0x20 stack bytes instead of 0x30. With the constant hoisted, retail puts the record address in r4 and the objects offset in r0.
dead ends:
- A named constant before the loop in the caller.
- Case 1 through a local (`ch = CHAR_ID_TOADSWORTH; ...->character = ch;`, s8, u8 or int): tie.
- `(s8)CHAR_ID_TOADSWORTH`, a `default: break;`, an if/else chain instead of the switch (fn_2_8D9DC 85.76), case 1 alone without the switch (fn_2_8D9DC 25.82, this caller unchanged): the constant is never hoisted.
- The loop written out by hand in the caller: 93.14 (92.51 with `fn_2_8D270(i)`).
- A `static inline` helper above the caller that takes the character as a parameter (s8, u8 or int): tie.
- fn_2_8D9DC defined above its callers (learning only; breaks the reverse-order layout): tie.
- `inline` on fn_2_8D9DC: drops the out-of-line copy, callers unchanged.
- `mode` as s8, s16, u8 or u16: fn_2_8D9DC 98.59, callers unchanged.
- match_sweep on fn_2_8D9DC with the three callers (`--with`): nothing.
next: find what makes the constant a hoistable value in retail. The loop is the only difference, so compare with another MWCC loop in this repo that keeps a constant store value in a saved register across a call.

## fn_2_8E6A4

Retail computes the address of the record at +0xC04 in r0. MWCC uses r4. Keep the model slot as s16 after the selector switch. Assigning the slot before the switch lowers fn_2_8D9DC to 95.45%.
dead ends:
- `hugeAnimStruct.records + i`, `&(&hugeAnimStruct)->records[i]`: tie; a byte-offset cast: worse everywhere.
- `int modelSlot` or `fn_2_8D270(i)` directly: 98.36 here, 96.76 and 98.83 in the other callers.
- Swapping the order of case 0 and case 1 in the source: fn_2_8D9DC 81.79.

## Challenge map model loading

- fn_2_8DCD8 passes modelCount to initActorArray. The final loop comparison in fn_2_8DB14 leaves that signed halfword in r3. The allocator uses the count to reserve one 0x86A0-byte buffer per actor.
- In fn_2_8C910 the 19 model triples precede three animation groups of 7, 2 and 7. Use an int source index and s32 indices for the last six offsets.
- fn_2_8D270 relocates up to 15 nonzero archive words. A null layout at word 1 stops the load. A present word 5 initializes the animation state. The code uses that state without another null check.
- Each model record at +0xC04 has a 0x27C stride. The lookup table at +0x162 stores 120 u16 indices. Read each bone ID through the bone pointer array. Skip 0xFFFF. The code has no upper-bound check on the other IDs.
- The character byte at +0x252 selects attached hands. Monty uses 4 and 5. Petey uses 2 and 3. Goomba and Paragoomba use 6 and 7. Other characters use 1 and 0. Paragoomba also calls fn_800637D4 before initSpecialHandBones.
- fn_2_8CCCC writes the sequence ID at +0x64 even if the transition mode is not 3. Mode 3 becomes 1.

## Challenge map orientation

- The pointer at +0x2D94 addresses 0x28-byte actor entries. Position starts at +4 and rotation at +0x10. The setup loop also clears the callback at +0 and a byte at +0x26.
- fn_2_8ACE0 negates the X and Z deltas. It passes Z in f1 and X in f2 to fn_2_4A1E8. The caller reloads only f1 after the zero tests. The X product remains live in f2. The same code appears inline in fn_2_8AEE0.

## Open questions
- The item node (currentDrawingItem) is read through raw offsets: +0x14 s16 counter, +0x16 s16 file index, +0x28 s8 phase. MenuTableTask (text_53408.h) has the same +0x28 phase but a u16 at +0x14, so it does not fit; the three diffs are inside the inlined loop, not in these reads.
- lbl_2_data_2FE40 and lbl_2_data_2FE44 hold CharacterHandFiles and HandPoseEventSetFiles. Nothing in menus.rel references them; captain_model_load.c defines the same pair. Whether they are two pointers or one 2-element array is not known.
