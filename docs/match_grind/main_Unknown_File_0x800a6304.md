# main/Unknown/File_0x800a6304  (.text 95.04%, 3/5 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_800A6354 | pending | 97.07 | Register assignment only. Target: base pointer r6, values2 r7, new_val r7. Ours: base r5, values2 r6, new_val r5. Target loads values2 into r7 before `count2++`. |
| fn_800A6418 | pending | 82.59 | Schedule and register assignment of `new_val + param_1`. Target computes the sum into r4 before the store. Ours computes it after the `values1[count1]._00` store. Target keeps new_val in r5, ours in r3. |

## fn_800A6354

dead ends:
- Local pointer `lbl_803C6780_struct *p = &data;` in place of `data.` throughout: 97.07, no change. Reverted.

next: Statement order around the `count2++` and the values2 load. Not chased yet.

## fn_800A6418

dead ends:
- `data.tempValue = ...` moved above the two `values1[count1]` stores: 29.66. Reverted.
- Two `values1[count1]` stores swapped (`_04` then `_00`): 82.41, slightly worse. Reverted.

next: A `static inline` helper for the `_00 + _04` pair. Not tried yet.
