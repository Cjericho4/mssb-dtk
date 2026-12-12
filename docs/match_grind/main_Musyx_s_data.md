# main/Musyx/s_data  (.text 100.00%, 6/6 functions matched)
Status: complete

## Open questions
- `SDATA_STACK` is a linked list through `next`, headed by `lbl_803CC330`, with `lbl_803CC32C` as the stack groups are pushed to. Only one stack is ever set up in this unit. `lbl_803CC328` and `unk4` (-2) have no reader here, so they keep their placeholder names.
- Enum-shaped values with no enum: the `dataType` argument of InsertData (0 macro, 1 sample, 2 keymap, 3 layer, 4 curve) and `GROUP_DATA.type` (0 song group, 1 FX group).
