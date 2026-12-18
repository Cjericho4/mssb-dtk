# main/main/system/merge_sort  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- `-cpp_exceptions on` is the original setting: the target has an extab/extabindex entry for fn_800C07BC (`0x80006C40`, `0x80008DC0`).
- Prototype disagreement: `include/game/stadium/stadium_framework.h` and `src/main/effects/particle_effects.c` declare `int count, int size` and `s32 (*cmp)(const f32*, const f32*)`; the body compares and divides unsigned (`cmplwi`, `cmplw`, `srwi`), so `u32 count, u32 size` and a `const void*` comparator are what the definition uses. The callers pass `fn_80032038`, an f32 comparator.
- Unit is ready for the Matching flip in configure.py (not done here).
