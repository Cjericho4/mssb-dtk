# main/Unknown/File_0x800a1a70  (.text 100.00%, 11/11 functions matched)
Status: complete

## Open questions
- This file is a Dolphin SDK library, so a Dolphin lib entry (like `src/Dolphin/gd`) may be the right home. Only `mw_version` was added to the Object entry. Nothing was moved.
- Parameter types are plain u32 and s32. The SDK has GX enums for them. `sprt.c` declares these functions with its own s32 and u16 types.
