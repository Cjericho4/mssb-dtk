#include <string.h>
#include "mssbTypes.h"

// Stable merge sort of `count` elements of `size` bytes at `base`; `scratch`
// must hold `count` elements. `cmp` returns > 0 when its first argument sorts
// after its second.
void fn_800C07BC(void* base, void* scratch, u32 count, u32 size, s32 (*cmp)(const void*, const void*)) {
    u32 left;
    u32 right;
    u32 out;
    u8* src;
    u32 halfBytes;
    u8* upper;
    u8* upperScratch;
    u32 half;

    if (count > 1) {
        half = count / 2;
        upper = base;
        upper += half * size;
        halfBytes = half * size;
        upperScratch = (u8*)scratch + halfBytes;
        fn_800C07BC(base, scratch, half, size, cmp);
        fn_800C07BC(upper, upperScratch, count - half, size, cmp);
        memcpy(scratch, base, halfBytes);
        left = out = 0;
        right = half;
        while (left < half && right < count) {
            if (cmp((u8*)scratch + left * size, (u8*)base + right * size) <= 0) {
                src = (u8*)scratch + left++ * size;
            } else {
                src = (u8*)base + right++ * size;
            }
            memcpy((u8*)base + out++ * size, src, size);
        }
        if (left < half) {
            memcpy((u8*)base + out * size, (u8*)scratch + left * size, size * (half - left));
        }
    }
}
