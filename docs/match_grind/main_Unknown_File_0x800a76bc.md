# main/Unknown/File_0x800a76bc  (.text 99.99%, 3/4 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| initializeDVDSystem | pending | 99.95 | pooled static offsets differ (fileInfo, readThreadStack, thread2Stack) and the base relocation name differs; the TU spans need merging (see open questions) |

## initializeDVDSystem
worked:
- three file statics (thread2Stack[0x1000], readThreadStack[0x1000], DVDFileInfo) in place of one extern struct: 98.37
dead ends:
- extern 0x2040-byte struct with a pointer local: 68.89. The base register is re-materialised for each access.
- `u8 *buf` with raw offsets: 80.28. Same base-register miss.
- one static struct of the same shape: 68.89. A single static is not pooled.
- declaration order of the three statics: no effect. The pool order is first-use order across the TU.
- drafting fn_800A77A0/fn_800A7A80/fn_800A7AD4 in this unit: no effect (none of them touch the statics).
next: merge dvdsys.c (0x800A6900) through this unit into one TU with .bss 0x802EAF80..0x802ECFC0, so manageFileReadingProcess's use of thread2Stack comes first in the pool.

## Open questions
- lbl_802EAF80 is this TU's static pool. manageFileReadingProcess (dvdsys.c, earlier in .text) also uses it. So the original TU spans at least 0x800A6900..0x800A7AD8. The .bss ownership cannot be settled by this split alone.
- fn_800A77A0 and fn_800A7A80 belong with dvdsys.c: manageFileReadingProcess recreates the thread2 thread with fn_800A77A0 and passes fn_800A7A80 as its DVD read callback; all three use the same LoadState offsets (0x6C0..0x708) through the same `LS` macro. They also post ARQ requests with fn_800A6890/fn_800A68D4 (File_0x800a64e0 range) as callbacks. Supports merging the split, not a placement against it.
- LoadState.loadType (0x717) values 0..4 select the transfer mode (0/3 decompress paths, 2 to ARAM, 3 from ARAM, 1/4 plain read); enum-shaped, no enum exists.
- ARQ owner id 0x7D0 is a bare constant in dvdsys.c and here; no name exists.
- LoadState fields 0x630 (OSSemaphore), 0x63C (ARQRequest[4]), 0x6BC..0x6C8 and 0x6E4..0x708 are still addressed by offset (`LS` macro); naming them means editing the shared header and re-diffing every includer.
- The LoadState header gained readThread, thread2, driveStatusHandlers and _6D8. All other objects are byte-identical outside the debug sections.
