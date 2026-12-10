# main/Musyx/s_data  (.text 96.38%, 2/6 functions matched)
readability pass pending: dataInitStack, sndPushGroup

| function | status | pct | what is left |
|---|---|---|---|
| InsertData | pending | 98.77 | stack-order and register shuffle; not attempted yet |
| sndPopGroup | pending | 96.44 | stack-order and register shuffle; not attempted yet |
| seqPlaySong | pending | 89.41 | stack-order and register shuffle; not attempted yet |
| sndSeqPlayEx | pending | 87.67 | target body is 292 bytes and separate from seqPlaySong (340 bytes); ours forwards to seqPlaySong |

## InsertData
next: stack-order and register shuffle.

## sndPopGroup
next: stack-order and register shuffle.

## seqPlaySong
next: stack-order and register shuffle.

## sndSeqPlayEx
next: check whether the target body inlines the seqPlaySong logic.

## Open questions
- These static helpers have no symbols in the target and are inlined into other functions or elsewhere: GetPoolAddr, GetMacroAddr, GetCurveAddr, GetKeymapAddr, GetLayerAddr, ScanIDList, ScanIDListReverse, the Insert* and Remove* helpers, InsertSamples, RemoveSamples, InsertFXTab, RemoveFXTab, sndSetSampleDataUploadCallback. They show as unmatched rows. A split or inline decision is needed; no source change here.
- dataInitStack: the target stores 0x328 twice (before and after the 0x330 store). Kept as is; the function is at 99.69 in the log.
