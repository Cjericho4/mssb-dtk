# main/Unknown/File_0x800a76bc  (.text 99.95%, 0/1 functions matched)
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
next: merge File_0x800a6900 through File_0x800a76bc (plus fn_800A77A0) into one unit with .bss 0x802EAF80..0x802ECFC0. That should give the same pool order as the target.

## Open questions
- lbl_802EAF80 is this TU's static pool. manageFileReadingProcess (File_0x800a6900, earlier in .text) also uses it. So the original TU spans at least 0x800A6900..0x800A77A0. The .bss ownership cannot be settled by this split alone.
- The LoadState header gained readThread, thread2, driveStatusHandlers and _6D8. All other objects are byte-identical outside the debug sections.
