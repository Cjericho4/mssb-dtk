# main/Musyx/hw_aramdma  (.text 100.00%, 12/12 functions matched)
Status: complete (stays NonMatching, see below)

## Open questions
- Flip blocked: aramQueueLo, aramQueueHi and aramStreamBuffers (.bss 0x80326430-0x80326D40) are missing from the unit's split. With the unit set to Matching, the auto bss object still defines them, our object adds file-static copies, .sbss shifts, and all four sha1 checks fail. The .bss is above 0x802E9F80, so claiming it makes the link order cyclic (docs/splits.md). Needs a per-TU split of the high .bss first.
- aramSetUploadCallback, aramAllocateStreamBuffer and aramFreeStreamBuffer are in our .o but not in the target. Their callers (hwSetSaveSampleCallback, hwInitStream, hwExitStream) are also absent from symbols.txt, so the original link dead-stripped them; the trial flip showed mwld strips them here too, and .text linked at the right addresses.
- aramTop is 8 bytes in symbols.txt (`.sbss:0x803CC3C0; size:0x8`), and the .sbss range ends at 0x803CC3C8. Ours is `static unsigned long aramTop`, 4 bytes. Either the 4 bytes are a dtk gap, or the object is 8 bytes. aramTop is `static` here but global in the target.
- aramStoreData's third argument points at the {aramBase, aramEnd, aramBase2} triple at SDATA_STACK+0x60C (s_data.c) and is indexed as u32[3]. The shared prototype in include/musyx/musyx_priv.h takes void *; a named type would need agreement with s_data.c and hardware.c.
