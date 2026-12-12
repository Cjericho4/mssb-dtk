# menus/menus/rep_0F60  (.text 95.64%, 20/25 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_8EA80 | pending | 98.83 | Object store and index truncation order |
| fn_2_8E8A4 | pending | 96.76 | Constant lifetime and frame size |
| fn_2_8E6A4 | pending | 98.36 | Object store and index truncation order |
| fn_2_8DCD8 | pending | 99.95 | Register choice in the model count comparison |
| fn_2_8D270 | pending | 63.84 | Character asset and hand setup |

## fn_2_8EA80

See fn_2_8E6A4. The target uses r3 for the object array before it truncates the next argument in r3. MWCC keeps the array in r4.

## fn_2_8E8A4

The target keeps 0x1C in r25 through the assignment loop. MWCC loads the value in r0 in the loop and reserves 0x20 stack bytes instead of 0x30.

## fn_2_8E6A4

The caller stores the object in the slot before it narrows the index to u8. MWCC schedules the conversion ahead of the store. Keep the three selector modes in fn_2_8D9DC and the unconditional per-slot call to fn_2_8D270.

## fn_2_8DCD8

The only mismatch is the model count at +0x197746. Retail loads the signed halfword into r3 and compares it to r9. MWCC uses r0.

## fn_2_8D270

Check the per-character archive offsets and the actor bone array before changing the hand switch. Preserve the sequence queue at +0x64. fn_2_8CCCC writes the requested sequence even when the transition mode is not 3. In fn_2_8C910 the 19 asset triples precede banks in groups of 7, 2 and 7. Keep the source index as int and use s32 indices for the last six bank offsets.
