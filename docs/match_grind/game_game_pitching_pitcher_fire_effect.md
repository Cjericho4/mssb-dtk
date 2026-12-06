# game/game/pitching/pitcher_fire_effect  (.text 98.34%, 2/4 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_CB538 | exhausted | 96.16 | mode parameter in r29 (ours) vs r28 (target), with knock-on scheduling of `cmpwi mode,2` and the texture and table address setup |
| animatePitchersHandOnFire | pending | 99.88 | slot0 and slot1 pointer registers swapped (r28/r30); slot2 in r29 is right |

## fn_3_CB538
dead ends:
- Random declaration-order permutations of the 10 locals (300 tries): the best is 96.16, the same as the original. Many orders are worse.
- Set type s32, u32 or BOOL: same. u8 or s8: 87.9. u32 for i: 95.5.
- Ternary for set: 95.2.
- For-loop forms of the slot[1..2] loop (pointer plus index, &slot[i]): 94.9 and 94.6.
next: none logged.

## animatePitchersHandOnFire
dead ends:
- 120 random declaration-order permutations: the best is 99.78, the same as the original.
- Six assignment orders of slot0, slot1 and slot2: 99.78 at best (the original order).
- `slots + N`, `slot2 - k`, `slot0 + 1`, `&slot0[1]`: 99.78, 96.2, 95.8.
- No `slots` local (`&lbl_3_data_17DC0[N]`): same. Direct `lbl[N]` in the calls: 95.3. `slots[N].field`: 86.1.
- Chained texture store: 99.66. u32 texture local, either declaration position: same.
next: none logged.

## Open questions
- None recorded.
