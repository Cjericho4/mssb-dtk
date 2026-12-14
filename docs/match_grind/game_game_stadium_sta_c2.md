# game/game/stadium/sta_c2  (.text 99.41%, 86/88 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadWarioPalace | pending | 97.50 | Register permutation: the first-loop temp takes r28 (target r24, below the placement pointers); two `entries[i]` loops are strength-reduced where the target multiplies. |
| palaceMinigameObjectLoading | pending | 97.04 | The target saves one more GPR and uses a 0x70 frame. |

## loadWarioPalace
dead ends:
- Multiplication by -0.017453292f removes fneg and adds a pool constant.
- A count > idx guard adds 12 bytes.
- The loader keeps the animation indices and link loop values in registers. The target spills them.
- `ids = ...` before the `_34` store, or `_34 = ids = ...`: the target stores the call result directly.
- Chomp actor loop `entries[i]`: casts to s32/int (no change), u16/u8 (adds clrlwi), `entries + i`, a byte-offset form, an inline entry getter, a zero base variable: all still strength-reduced or worse. The target multiplies i by 0x90 in this loop and in the chomp object loop, but strength-reduces the light loop.
- Chomp object loop as for or while, `i = usedAnims` or `usedAnims = i`: no change.
- `nado` local (from entry or o) for CTRLGetQuat and fn_3_D1110: 97.05 to 97.10 (helper is better).
- Sand and sun fill loops written as `for (; j < 11; j++)`: 95.7 to 96.5.
- Sand init order of done, j, k: no change.
- Spin loop through o instead of entry: lower.
- Declaration moves of chompCfg, sandCfg, starCfg, sunCfg (partial sweep): chompCfg after o gives 97.39 but only by moving which pointer takes r24; not kept.
worked:
- Keep the A8D0, A9D0 and ABD0 arrays separate so the compiler pools the section base.
- Use the initializers in .data from 0x182C0 to 0x188E4.
- Split the sun and star placement tables. Use ActorObjectTable entries and a byte flag for each terminator.
- `n` and `idx` declared before the placement counts (register order n, idx, chomp, tornado, sand, star, sun matches); propCount before chompAnims and done declared last (spill slots match).
- `ids = stadiumObjectCollision._34 = _OSAllocFromHeap(...)` as in sta_c5.
- Object arrays allocated straight into stadiumObjectCollision (no reuse of o), so o and entry keep separate registers as in the target.
- `[i]` instead of `[0]` in the first-iteration branch of the three effect loops (the target uses the walking pointer).
- Spin loop: the angle is computed into a local right after chompObj, before the stores.
- Chain loop: `link = entry` at the top, link used for the anchors, `link->_9C = i` after `entry = ++o`.
- Tornado loop: `palaceNadoInitQuat(entry)` inline helper (CTRLGetQuat plus fn_3_D1110); `entry->_D2[0]`.
- Sand phase store, star awarded/effect, ring and haze views through entry (the target uses the entry register).
next: Find why the first anim loop's temp (ids walk, then the second loop's i) is coloured before the placement pointers: target chompCfg r28, sand r27, star r26, sun r25, temp r24; ours temp r28 and the pointers one lower. Then retry the chomp loops' entries[i] strength reduction, which frees the register the target uses for palaceChainChompControl (r16).

## palaceMinigameObjectLoading
dead ends:
- An idx < objectCount guard adds 12 bytes. A u16 index changes the loop.
worked:
- Use a u8 terminator and a conditional assignment for the shadow flag. A ternary emits neg, or and srwi.
- Split the placement arrays as in loadWarioPalace.
- Count models and stadium objects separately. Store the head pointer before configuring a spinner.
next: Check whether the placement count stays live during model loading.

## Open questions
- `currentStarSwing2` is compared to raw 3, 4, 0xB and 0xC. No enum covers 0xB or 0xC.
- PalaceChompState names (asleep, awake, waking, stalking, attacking, hopping home) are Ghidra guesses. The values match palaceChainChompControl's switch.
- Zone bit names customZMode, zCompare, zAlways, zUpdate and the `_90b1` bit name are guesses.
- PalaceStarActor `_1A` is unnamed.
- Inlined fn_3_D511C and fn_3_D1110 copies in loadWarioPalace use `@NNN` rodata names where the target uses `lbl_3_rodata_*`.
