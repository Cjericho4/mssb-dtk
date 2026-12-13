# menus/menus/rep_0F60  (.text 99.92%, 22/25 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_8EA80 | pending | 99.94 | Register for the record address |
| fn_2_8E8A4 | pending | 97.43 | Constant lifetime and frame size |
| fn_2_8E6A4 | pending | 99.92 | Register for the record address |

## fn_2_8EA80

See fn_2_8E6A4. The same two instructions differ in this caller. A separate record pointer in fn_2_8D9DC does not change the score.

## fn_2_8E8A4

Retail keeps CHAR_ID_TOADSWORTH in r25 through the loop. MWCC loads it into r5 inside the loop and reserves 0x20 stack bytes instead of 0x30. A named constant before the loop does not change this.

## fn_2_8E6A4

Retail computes the address of the record at +0xC04 in r0. MWCC uses r4. Keep the model slot as s16 after the selector switch. Assigning the slot before the switch lowers fn_2_8D9DC to 95.45%.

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
