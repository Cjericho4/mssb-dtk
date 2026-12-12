# menus/menus/rep_0F60  (.text 99.80%, 21/25 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_8EA80 | pending | 98.83 | Object store and index truncation order |
| fn_2_8E8A4 | pending | 96.76 | Constant lifetime and frame size |
| fn_2_8E6A4 | pending | 98.36 | Object store and index truncation order |
| fn_2_8DCD8 | pending | 99.95 | Register choice in the model count comparison |

## fn_2_8EA80

See fn_2_8E6A4. The target uses r3 for the object array before it truncates the next argument in r3. MWCC keeps the array in r4.

## fn_2_8E8A4

The target keeps 0x1C in r25 through the assignment loop. MWCC loads the value in r0 in the loop and reserves 0x20 stack bytes instead of 0x30.

## fn_2_8E6A4

The caller stores the object in the slot before it narrows the index to u8. MWCC schedules the conversion ahead of the store. Keep the three selector modes in fn_2_8D9DC and the unconditional per-slot call to fn_2_8D270.

## fn_2_8DCD8

The only mismatch is the model count at +0x197746. Retail loads the signed halfword into r3 and compares it to r9. MWCC uses r0. Keep the counter as s32. An int counter drops the score to 94.61%, and caching the count across the loop drops it to 21.59%.

## Challenge map model loading

- In fn_2_8C910 the 19 model triples precede three animation groups of 7, 2 and 7. Use an int source index and s32 indices for the last six offsets.
- fn_2_8D270 relocates up to 15 nonzero archive words. A null layout at word 1 stops the load. A present word 5 initializes the animation state. The code uses that state without another null check.
- Each model record at +0xC04 has a 0x27C stride. The lookup table at +0x162 stores 120 u16 indices. Read each bone ID through the bone pointer array. Skip 0xFFFF. The code has no upper-bound check on the other IDs.
- The character byte at +0x252 selects attached hands. Monty uses 4 and 5. Petey uses 2 and 3. Goomba and Paragoomba use 6 and 7. Other characters use 1 and 0. Paragoomba also calls fn_800637D4 before initSpecialHandBones.
- fn_2_8CCCC writes the sequence ID at +0x64 even if the transition mode is not 3. Mode 3 becomes 1.
