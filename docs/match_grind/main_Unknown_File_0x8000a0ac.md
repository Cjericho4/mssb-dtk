# main/Unknown/File_0x8000a0ac  (.text 100.00%, 5/5 functions matched)

Status: complete

## Open questions
- The output record layouts are raw u8* offsets. Callers in updateMenuOrBackgroundUI and updateHUDRelatedUI share them.
- The bitfield views use placeholder names (bitN, lo, hi). There is no evidence yet for the flag meanings.
- fn_8000B9C8 (gap function placed by default) relocates a UILayout (File_0x8000ba3c.h) and is called only from spani_default.c (fn_80035750, diskReadRelated). It shares nothing with the interpolation functions here; the UILayout handlers in File_0x8000ba3c.c, which starts right after it, are a closer fit.
- The word at UILayout+0xC is relocated only when unk6 is 0. UILayout has no field there yet; it is addressed by raw offset.
- File_0x80035838.h declares `void fn_8000B9C8(void *arg0)`; the definition takes `UILayout *`.
