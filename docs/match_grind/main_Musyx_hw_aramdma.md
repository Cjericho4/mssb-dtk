# main/Musyx/hw_aramdma  (.text 98.30%, 11/12 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| aramStoreData | pending | 95.47 | no remaining-diff note in log after the 3-argument change |

## aramStoreData
worked:
- Third argument added: `(void *src, unsigned long len, unsigned long *aramWrite)`. aramWrite is threaded from s_data InsertData (passing &lbl_803CC32C->aramBase) through dataAddSampleReference to hwSaveSample. The two-argument form scored 8.97.
- Body follows the target: early return on overflow; NULL-callback path with one aramUploadData; callback path in chunks of aramUploadChunkSize.

## Open questions
- aramSetUploadCallback (88 bytes), aramAllocateStreamBuffer (236 bytes) and aramFreeStreamBuffer (248 bytes) are in our .o. None is in the target's hw_aramdma .text range, and no other target asm has them. Their home is unknown, and they lower the .text percentage. This may be a splits.txt or symbols issue.
- aramTop is 8 bytes in symbols.txt (`.sbss:0x803CC3C0; size:0x8`), and the .sbss range ends at 0x803CC3C8. Ours is `static unsigned long aramTop`, 4 bytes. Either the 4 bytes are a dtk gap, or the object is 8 bytes. Not changed. aramTop is `static` here but global in the target.
