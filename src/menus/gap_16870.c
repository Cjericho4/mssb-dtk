#include "menus/gap_16870.h"
#include "UnknownHeaders.h"
#include "menus/rep_04B0.h"
#include "game/rep_1E08.h"

/* This translation unit inlines the preview queue and animation checks from rep_0568. */
static inline s32 enqueueCaptainPreview(s32 index) {
    s32 next = (lbl_2_bss_100B8.writeIndex + 1) % 10;
    if (next != lbl_2_bss_100B8.readIndex) {
        if (lbl_2_bss_1224 == NULL) {
            lbl_2_bss_1224 = (MenusAnimationTask*)fn_800B0A5C_insertQueue(fn_2_18398, 0xFFFF);
            if (lbl_2_bss_1224 != NULL) {
                lbl_2_bss_1224->current = 0;
                lbl_2_bss_1224->state = 0;
            } else {
                return 0;
            }
        }
        lbl_2_bss_100B8.commands[lbl_2_bss_100B8.writeIndex] = index;
        lbl_2_bss_100B8.writeIndex = next;
        lbl_2_bss_100B8.flags[index + 2] = 1;
        return 1;
    }
    return 0;
}

static inline void updateCaptainPreviewFlags(void) {
    AnimationStruct* anim;
    s32 i;
    for (i = 0; i < lbl_2_bss_100B8.count; i++) {
        anim = g_hugeAnimStruct.AnimationStructPtrs[i];
        if (anim != 0 && anim->animID == 0x6B) lbl_2_bss_100B8.flags[i] = 1;
    }
}

// .text:0x00016870 size:0x1C4
void fn_2_16870(void) {
    s32 i;
    for (i = 0; i < lbl_2_bss_100B8.count; i++) {
        if (lbl_2_bss_100B8.active[i] != 0 && enqueueCaptainPreview(i)) {
            lbl_2_bss_100B8.active[i] = 0;
        }
    }
    g_hugeAnimStruct.field269_0x307a = 5;
    g_hugeAnimStruct.field271_0x307c = 1;
    fn_2_16460();
    PSMTXCopy(lbl_2_bss_1010C.matrix, fn_80052768(0)->mtx);
    updateCaptainPreviewFlags();
}

// .text:0x00016A34 size:0x14
u8 fn_2_16A34(s32 index) {
    return lbl_2_bss_100B8.values[index];
}

// .text:0x00016A48 size:0x14
void fn_2_16A48(s32 index, u8 value) {
    lbl_2_bss_100B8.values[index] = value;
}

// .text:0x00016A5C size:0x18
u8 fn_2_16A5C(s32 index) {
    return g_hugeAnimStruct.fielderStructs[index].unk_25D;
}

// .text:0x00016A74 size:0x24
void fn_2_16A74(s32 index, s32 value) {
    g_hugeAnimStruct.fielderStructs[index].unk_25D = value != 0;
}
