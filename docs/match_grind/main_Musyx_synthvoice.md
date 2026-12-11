# main/Musyx/synthvoice  (.text 97.16%, 19/22 functions matched)
readability pass pending: voiceFree, synthInitAllocationAids, voiceUnblock, voiceKill

| function | status | pct | what is left (one line) |
|---|---|---|---|
| voiceSetPriority | pending | 97.72 | target is 3 instructions shorter; voiceRemovePriority has no target symbol and is probably inlined in the original |
| voiceAllocateFind | pending | 78.76 | prologue saves r22..r31 where the target saves r23..r31; root and overflow registers differ |
| voiceAllocate | pending | 98.53 | one extra `clrlwi r5,r5,16`: the target takes `allocId` as a 32-bit value |

## voiceAllocateFind
worked:
- Loops 1 and 3 read `synthVoice[v].` instead of `sv->`, which was never assigned. Loop 2 was already correct. The old baseline read an unassigned local, so the score drop is expected.
- Removed the unused `SYNTH_VOICE *sv` local. Codegen-neutral.
next: the prologue saves r22..r31 (`_savegpr_22`) where the target saves r23..r31 (`_savegpr_23`). The target keeps `root` in r23 and `overflow` in r29. Suspected cause: the `limit`/`overflow` scope, or the shape of the first `while` against the target's `if (count >= maxVoices)`.

## voiceAllocate
dead ends:
- `u32 allocId` in the definition only: 100%, but it then disagrees with the `u16` prototype in `include/musyx/synth.h`.
- `u32 allocId` in the prototype as well: 100% here, but macStart in synthmacros falls from 97.61 to 96.94
worked:
- Restructured to `voice = find(...); if (voice != -1) { ...body... } return voice;`. The target uses `beq` to a shared exit, not an early return: 83.90 -> 95.00.
- `prev` and `next` read once each into an `s32` local inside the `!= 0xFF` tests, and the fx/music decrement as an `else if` chain: 95.00 -> 98.53.
next: find why macStart needs the `u16` prototype while the definition does not narrow. macStart's own `allocId` parameter type is the first thing to check.

## voiceSetPriority
next: the target is 3 instructions shorter (588 vs 600 bytes). voiceRemovePriority has no target symbol, so it is probably inlined into voiceSetPriority and voiceFree in the original. Making it a static inline needs a change to `include/musyx/synth.h`.

## vidMakeNew
dead ends:
- Reset plus `continue` inside the loop: 87.83. The same with the reset in an `if` arm and the advance in its `else`: 87.83. The target has one reset block; both forms emit two.
- `while (nvl != NULL && nvl->vid <= vid)` with reset plus `continue`: 79.64.
- Outer `do`/`while` on a restart flag: 92.46. The flag stays in a register.
- Outer `for (;;)` that re-tests the exit condition after the inner loop: 84.42. With `vidRoot` read once into a local before it: 92.10.
- The walk as a `static inline` helper that returns FALSE to restart (out-parameters for `vid`, `nvl`, `lvl`), called from an empty `while` or `do`/`while`: 92.54 either way.
worked:
- `goto retry` back to `lvl = NULL; nvl = vidRoot;`: 100. This is the source AxioDL/musyx has for this function under `#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 2)` (src/musyx/runtime/synthvoice.c); older versions have no restart.

## Open questions
- `vidList` layout: the target addresses `voicePrioSortVoices`, `voicePrioSortVoicesRoot` and `voicePrioSortRootList` as `vidList+0x800`, `+0x900` and `+0xA00`. `symbols.txt` gives one `vidList` object of 0xE00 bytes. Ours defines them as separate globals declared in `include/musyx/musyx_priv.h`. Matching needs one block with those arrays as fields, which means changing shared header declarations.
- No symbol in the target for `voiceBlock`, `voiceRemovePriority`, `voiceInitPrioSort` and `voiceInitFreeList`. The last two are static inline here. `voiceBlock` and `voiceRemovePriority` are declared in `include/musyx/synth.h`, and `stream.c` calls `voiceBlock`, so their home in the original is unclear.
- `include/musyx/musyx_priv.h` declares `voicePrioSortVoices[64]` twice (lines 23 and 25). Harmless.
- Enum-shaped sentinels with no enum: `0xFF` list index and midi sentinels (`voiceList`, `voicePrioSortVoices`, `midi`, `midiSet`), `0xFFFF` root sentinel in `voicePrioSortRootList`, and `0xFFFFFFFF` for `vid` in `get_newvid` and `vidGetInternalId`. Left as literals.
