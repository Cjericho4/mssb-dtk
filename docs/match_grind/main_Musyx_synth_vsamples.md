# main/Musyx/synth_vsamples  (.text 100.00%, 5/5 functions matched)
Status: complete

## Open questions
- Six functions in the .c have no target asm (`sndVirtualSampleAllocateBuffers`, `sndVirtualSampleFreeBuffers`, `sndVirtualSampleSetCallback`, `vsARAMDMACallback`, `sndVirtualSampleARAMUpdate`, `sndVirtualSampleEndPlayback`). They are unreferenced and dead-stripped from the linked DOL.
- Enum-shaped values with no enum in the repo, left literal: `smpType` 5/6, `VS_BUFFER.state` 0-3, callback reason 0-3 (start, update, end, ARAM DMA done), and the `0xFF` no-buffer sentinel in `vs.voices`.
