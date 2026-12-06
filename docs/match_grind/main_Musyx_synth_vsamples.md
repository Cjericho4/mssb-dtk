# main/Musyx/synth_vsamples  (.text 97.61%, 4/5 functions matched)
readability pass pending: vsInit, vsSampleEndNotify, vsUpdateBuffer, vsSampleUpdates

| function | status | pct | what is left |
|---|---|---|---|
| vsSampleStartNotify | pending | 91.81 | Target saves one fewer callee-saved register (`_savegpr_26`; ours `_savegpr_27`), and r26-r31 are assigned differently. |

## vsSampleStartNotify

worked:
- Inlined vsNewInstanceID, vsAllocateBuffer and vsFreeBuffer into the body. vsFreeBuffer stays a static inline for vsSampleEndNotify. The separate non-static helper symbols are removed. Callees now match the target: 67.72 to 91.48.

next: Narrow the locals (sb, instID, addr) to see whether the saved-register count drops to 26.

## Open questions
- Six functions in the .c have no target asm in this unit: `sndVirtualSampleAllocateBuffers`, `sndVirtualSampleFreeBuffers`, `sndVirtualSampleSetCallback`, `vsARAMDMACallback`, `sndVirtualSampleARAMUpdate`, `sndVirtualSampleEndPlayback`. The target .text (0x800D24BC to 0x800D2E54) ends after vsSampleUpdates, so these probably belong to another split. They are left in the file.
- smpType values 5 and 6 have no enum in the repo. They stay literals.
- The `0xFF` "no buffer" sentinel in vsInit and the `i < 64` loop bound stay literal. A named constant may exist in the repo; none was found.
