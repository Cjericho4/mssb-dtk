# main/Unknown/File_0x800a6304  (.text 99.29%, 4/5 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_800A6354 | pending | 97.07 | Register assignment only. Target: base pointer r6, values2 r7, new_val r7. Ours: base r5, values2 r6, new_val r5. Target loads values2 into r7 before `count2++`. |

## fn_800A6354

dead ends:
- Local pointer `lbl_803C6780_struct *p = &data;` in place of `data.` throughout: 97.07, no change. Reverted.
- `values2[count2]._00` read into a local before a separate `count2++` (the shape that matched fn_800A6418): 97.07, no change
- The same read with the increment folded in (`values2[count2++]._00`), with and without the local: 82.24

next: Statement order around the `count2++` and the values2 load. Not chased yet.
