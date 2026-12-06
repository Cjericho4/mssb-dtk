# main/Unknown/sprt  (.text 60.17%, 12/23 functions matched)
readability pass pending: fn_800B0D28, fn_800B117C, DrawNullSprite, fn_800B12DC, renderSprite, DrawSprite_TexObj, fn_800B1388, setTextRenderingMode, fn_800B216C, fn_800B21A8

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800B0D38 | pending | 93.33 | stride and store order |
| AllocateSprite | pending | 67.87 | prologue and ordering of the two shift loops; register set |
| fn_800B1188 | pending | 84.49 | load lbl_803CBB34 before the sth stores; lfsu on lbl_801115B0 |
| fn_800B13C0 | pending | 86.31 | register order: count r26, ids r28, src r30, dst r29 |
| fn_800B1468 | pending | 98.16 | r29/r31 pointer roles |
| DrawSprite | pending | 26.13 | stmw r27-r31 prologue; `mr. r29,r6` (texObj test merged with copy) |
| fn_800B1EBC | pending | 81.06 | prologue and register set |
| fn_800B2240 | pending | 94.00 | GXSetFog colour argument; texObj register |
| fn_800B251C | pending | 64.95 | pointer-store ordering in the rewind loop |
| fn_800B27DC | pending | 85.17 | u32 to f32 conversion form |
| fn_800B2854 | pending | 42.91 | statement order at the top (half, count, memcpy); prologue |

## fn_800B0D38
dead ends:
- base + off with a separate off variable: 61.67.
worked:
- base[idx*12] and base[idx*12+0x120] through a byte pointer, storing 0x120 first.
next: stride and store order.

## AllocateSprite
dead ends:
- Approximate draft: 7.85, replaced by the decoded version.
worked:
- Faithful decode of the asm: hi and lo record walks, shifts, memmove, DCStoreRange tail.
next: prologue and ordering of the shift loops, and the register set.

## fn_800B1188
dead ends:
- Load lbl_803CBB34 early and interleave the sth and stfs stores: 76.93, reverted.
next: the target loads lbl_803CBB34 before the sth stores and uses lfsu on lbl_801115B0.

## fn_800B13C0
next: register order (count r26, ids r28, src r30, dst r29).

## fn_800B1468
dead ends:
- ids pointer walk (`u32* ids++`): 90.79, reverted.
next: r29 and r31 pointer roles.

## DrawSprite
dead ends:
- Approximate draft with pointer caching: 27.05, replaced.
- Decoded blocks A-D with cached locals, or with globals used directly: logged as 0.00. The table shows the decoded form at 26.05. The log does not say which form stayed.
next: reproduce the stmw r27-r31 prologue and the `mr. r29,r6` texObj test merged with the copy.

## fn_800B1EBC
dead ends:
- Byte conversions as (f32)(u32): no change.
worked:
- Decoded version with popcount, texture block and reserve: from 34.41 to 55.20.
next: prologue and register set. The dead pow2 loop is omitted, and it has no effect on the score.

## fn_800B2240
next: GXSetFog colour argument and the texObj register.

## fn_800B251C
worked:
- Decoded rewind and rebuild version: from 33.06 to 64.33.
next: pointer-store ordering in the rewind loop.

## fn_800B27DC
dead ends:
- Signed index type: 73.33, reverted.
worked:
- `!(1-idx)` offset and an (f32)idx cast: from 45.80 to 85.17.
next: u32 to f32 conversion form.

## fn_800B2854
dead ends:
- Approximate draft: 13.71, replaced.
worked:
- Decoded faithful version: setup, per-k entries, rewind tail.
next: statement order at the top (half, count, memcpy) and the prologue.

## Open questions
- .sdata2 is at 64.71% in the log. The target has 5 constants (1.0f, 2^52+2^31, "sprt.c", 0.0f, 2^52). Ours has 4. The missing 2^52 comes from the u8 to f32 conversions in fn_800B1EBC, so it should appear once that function matches.
- extab and extabindex follow the function sizes. They should move with DrawSprite, AllocateSprite and fn_800B2854.
- fn_800B21A8 is declared `void` in scene_effects.c and minigame_effects.c, but `(int mode)` in the header. This is pre-existing and was not changed.
