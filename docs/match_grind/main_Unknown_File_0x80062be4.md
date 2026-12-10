# main/Unknown/File_0x80062be4  (.text 99.74%, 7/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_80062D94 | exhausted | 98.70 | Loop register numbering: target has ptr r7, table r8, *ptr r9, i r10. Ours puts i in r7/r8 first. |

## fn_80062D94

dead ends:
- Loop counter as u32 or s16: 98.70 / 96.85.
- `i` declared before `ptr` in the shared inline: 98.89 (C60 99.35). A second, D94-only copy of the inline: 99.07, not kept since it duplicates the inline for +0.37.
- Body written directly in D94 with no inline, with an if-wrap or early return, in three declaration orders: 96.76 / 82.4.
- The 0x28 check moved into the inline: 83-89 for D94, 92 for C60.
- boneSlot variants: obj pointer param, s32 index, s32 id (97.69). Table read as `((u16 *)(table + 0x162))[id]` (96.76). Swapped param order. Assignment in the condition. No gain.
- For-loop with break: 43.33. `i++` before `ptr++`: 96.85. Final test through `*ptr`: 78.43.
- match_sweep: 0 applicable variants.

worked:
- Slot lookup as the while condition, not a body break: 55.9 / 73.3 to 98.2 / 97.2 (C60 / D94).
- boneSlot as `static inline int boneSlot(s8 index, u16 id)` with if and return 0xFFFF: 97.22 to 98.52 (D94).
- `((s8 *)obj)[0x254]` passed to fn_800324EC: 98.52 to 98.70 (D94).

## Open questions
- `.sdata2` scores 66.67%. The only gap is the 4-byte tail pad of the 0.5f pool (dtk sized it 8).
- fn_80062D94 is declared with a frame argument in `File_0x8004c094.c` but ignores it. The asm takes only obj.
- The first argument of fn_8004B1C0 (the lbl_80108BF0 byte) is a particle-type index, where 0xB means none.
- 0x80062F38-0x80063028 (fn_80062F38, fn_80063010) joined by the default rule. They fit here: fn_80063010 installs fn_80062F38 as `Actor.unk94` and callers (rep_0F60.c, model.c, rep_0610.c) call it beside fn_80062ED4, which sets `sBone.unk137` on the same actor. No evidence against the split.
- Callers declare fn_80062ED4 / fn_80063010 as `void` (rep_0F60.c, model.c) or `u32` (rep_0610.c); both return int 0 and take `(void*, Actor**)`.
