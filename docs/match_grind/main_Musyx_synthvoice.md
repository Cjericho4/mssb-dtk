# main/Musyx/synthvoice  (.text 96.27%, 17/22 functions matched)
readability pass pending: voiceFree, synthInitAllocationAids, voiceUnblock, voiceKill

| function | status | pct | what is left (one line) |
|---|---|---|---|
| vidRemoveVoiceReferences | pending | 96.26 | target is 6 instructions longer; check parent/child branch order and whether each vidRemove call expands at its own site |
| vidMakeNew | pending | 91.67 | after a collision re-roll the target re-tests `vid < nvl->vid` and branches to the loop top without re-reading `nvl` |
| voiceSetPriority | pending | 97.72 | target is 3 instructions shorter; voiceRemovePriority has no target symbol and is probably inlined in the original |
| voiceAllocateFind | pending | 78.76 | prologue saves r22..r31 where the target saves r23..r31; root and overflow registers differ |
| voiceAllocate | pending | 95.00 | register choice around `voiceList[voice]` and the `mr r3,r0` at exit |

## voiceAllocateFind
worked:
- Loops 1 and 3 read `synthVoice[v].` instead of `sv->`, which was never assigned. Loop 2 was already correct. The old baseline read an unassigned local, so the score drop is expected.
- Removed the unused `SYNTH_VOICE *sv` local. Codegen-neutral.
next: the prologue saves r22..r31 (`_savegpr_22`) where the target saves r23..r31 (`_savegpr_23`). The target keeps `root` in r23 and `overflow` in r29. Suspected cause: the `limit`/`overflow` scope, or the shape of the first `while` against the target's `if (count >= maxVoices)`.

## voiceAllocate
worked:
- Restructured to `voice = find(...); if (voice != -1) { ...body... } return voice;`. The target uses `beq` to a shared exit, not an early return: 83.90 -> 95.00.
next: the target keeps `voice` in r0 and `vl` in r4/r6, and emits `mr r3,r0` at exit. Try the declaration order of `vl` and `voice`, or fold `vl` into direct index use.

## vidMakeNew
next: after a collision re-roll the target re-tests `vid < nvl->vid` and branches back to the loop top without re-reading `nvl`. The target is 4 instructions shorter overall. Try the re-roll inside a `do`/`while` that re-checks the break condition, or two break sites.

## vidRemoveVoiceReferences
next: the target is 6 instructions longer. Check the parent/child branch order, and whether each `vidRemove` call expands at its own site.

## voiceSetPriority
next: the target is 3 instructions shorter (588 vs 600 bytes). voiceRemovePriority has no target symbol, so it is probably inlined into voiceSetPriority and voiceFree in the original. Making it a static inline needs a change to `include/musyx/synth.h`.

## Open questions
- `vidList` layout: the target addresses `voicePrioSortVoices`, `voicePrioSortVoicesRoot` and `voicePrioSortRootList` as `vidList+0x800`, `+0x900` and `+0xA00`. `symbols.txt` gives one `vidList` object of 0xE00 bytes. Ours defines them as separate globals declared in `include/musyx/musyx_priv.h`. Matching needs one block with those arrays as fields, which means changing shared header declarations.
- No symbol in the target for `voiceBlock`, `voiceRemovePriority`, `voiceInitPrioSort` and `voiceInitFreeList`. The last two are static inline here. `voiceBlock` and `voiceRemovePriority` are declared in `include/musyx/synth.h`, and `stream.c` calls `voiceBlock`, so their home in the original is unclear.
- `include/musyx/musyx_priv.h` declares `voicePrioSortVoices[64]` twice (lines 23 and 25). Harmless.
- Enum-shaped sentinels with no enum: `0xFF` list index and midi sentinels (`voiceList`, `voicePrioSortVoices`, `midi`, `midiSet`), `0xFFFF` root sentinel in `voicePrioSortRootList`, and `0xFFFFFFFF` for `vid` in `get_newvid` and `vidGetInternalId`. Left as literals.
