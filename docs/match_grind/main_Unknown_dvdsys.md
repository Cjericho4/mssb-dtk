# main/Unknown/dvdsys  (.text 71.55% report, 1/7 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| manageFileReadingProcess | pending | 34.48 | Frame and saved GPRs: target is stwu -0x20 saving r27-r31, ours is -0x30 saving r25-r31. Target is 896 bytes, ours 840. The state-2 branch order (0x717 test before 0x366) differs. |
| fn_800A6C80 | pending | 88.58 | Order of the callback in the ARQ-remove call, and the trailing stores. |
| fn_800A6D10 | pending | 93.84 | Order of the 0x710 update against the interrupt disable. |
| fn_800A6E24 | pending | 90.26 | Register allocation of the instructions, dest and length args. Target keeps them in r27-r29. Ours uses r28 and r29 for the base pointer. |
| fn_800A6F94 | pending | 86.52 | Order of the chunk-size min computation, and the layout of the fileInfo and cancel branches. |
| ARAMTransfer | pending | 82.03 | Ordering and register use across the OSPanic calls. The alloc blocks and the ARQ block are present. |

## manageFileReadingProcess

worked:
- Switch on the cancel state (0..4) instead of an if-chain: 30.09 to 32.78.
- Drive status index through `(s8)(u8)` truncation (target has clrlwi before extsb): 34.41. extabindex back to 91.67.

next: Scope the locals (instructions, len, idx, alignedLen) away from the calls. They are live across calls, which costs the extra frame and saved GPRs.

## fn_800A6C80

worked:
- unk722 clear moved before the cancel check, and one DVDCancelAsync call with the callback chosen first: 86.94.
- Signed compare on the cancel byte 0x715 (the target uses cmpwi): 88.44.

next: The callback and order of the ARQ-remove call, and the trailing stores.

## fn_800A6D10

worked:
- Draft as written: 93.84.

next: Order of the 0x710 update against the interrupt disable.

## fn_800A6E24

worked:
- Same cancel-block fix as fn_800A6C80: 90.26.

next: Register allocation of the instructions, dest and length args.

## fn_800A6F94

worked:
- Draft as written: 86.52.

next: Order of the chunk-size min computation, and the fileInfo and cancel branch layout.

## ARAMTransfer

worked:
- Shared cancel-block fix: 82.03.

next: Ordering and register use across the OSPanic calls.

## Open questions
- Placement: fn_800A750C (tail, placed by default rule) is called only from File_0x800a8518.c, whose two callers store LoadState.entryNum via ConvertPathToEntryNum just before; its `path` argument is unused. Evidence for that unit is call-site only plus a shared global (weak); it is not adjacent to File_0x800a8518.
- The unit has six functions. The original .c held only manageFileReadingProcess and ARAMTransfer. fn_800A6C80, fn_800A6D10, fn_800A6E24 and fn_800A6F94 were added as global definitions with placeholder names.
- `LoadState` (include/Unknown/File_0x800a7568.h) has no named fields for 0x6C0-0x6C8, 0x6D0, 0x6D4, 0x6E0-0x6F8, 0x704-0x720 or 0x723. The .c reads them through a local `LS(type, off)` macro. Naming them in the header would not change the layout, but the header is shared, so it was not done.
- The .c declares `lbl_803C7420` (u8[0x398]), `lbl_802EAF80` (u8[0x2040]), and fn_800A68D4, fn_800A7A80 and fn_800A77A0 locally. No shared header declares them.
- Proposed names, not applied, from the asm: fn_800A6C80 cancels the pending read and removes the ARQ owner request. fn_800A6D10 advances the read cursor under interrupt disable and restarts a read chunk. fn_800A6E24 starts a new file load. fn_800A6F94 is the DVD read completion callback.
