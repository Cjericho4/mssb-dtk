# main/main/graphics/shadow_blob  (.text 100.00%, 15/15 functions matched)
Status: complete

## Open questions
- `.bss` scores 50%. TexSlotTable is 0xD3C bytes, and dtk sized `lbl_802D3D80` 0xD40 because of alignment padding. The link is still sha1-exact.
- The flag argument of fn_8003A550 is declared `int` in `scene_effects.c`, but it is u8 here. The argument is only truncated.
