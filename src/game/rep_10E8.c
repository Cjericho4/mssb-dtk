#include "game/rep_10E8.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/pad.h"

/* The DOL's per-controller pad state (updated by fn_800A9520); gap_5985C.c declares its own
   partial view, so this one stays out of the header. */
typedef struct Rep10E8Pad {
    /* 0x00 */ u16 buttons;    /* held */
    /* 0x02 */ u16 newButtons; /* pressed this frame */
    /* 0x04 */ u16 unk_0x4;
    u8 _pad6[0xA];
    /* 0x10 */ s8 stickX;
    /* 0x11 */ s8 stickY;
    u8 _pad12[0x2];
    /* 0x14 */ u8 triggerL;
    /* 0x15 */ u8 triggerR;
    u8 _pad16[0xA];
} Rep10E8Pad;
STATIC_ASSERT(sizeof(Rep10E8Pad) == 0x20);
extern Rep10E8Pad lbl_803C77B8[4];

// .text:0x0006CD88 size:0x57C mapped:0x806ABE1C
void fn_3_6CD88(s32 controller) {
    return;
}

// .text:0x0006D304 size:0x19C mapped:0x806AC398
// Copies the four pads into g_Controls each frame and turns an analog trigger pulled to 120 or
// more into the digital L / R button (held, and newly pressed only if it was not held before).
void fn_3_6D304(void) {
    /* Non-matching: registers only (23 lines) in the copy at the top of the loop. The target has
       the zero for unk_0xE in r3 and the pad words in r0, r4, r3 with the previous buttons in r5;
       here the zero takes r0, the words r4, r5 and the previous buttons r6. Pointer locals,
       direct indexing, locals for the pad words, every position of the zero store, the type of
       `previous` and the trigger order were tried. */
    s32 i;
    u16 previous;

    for (i = 0; i < 4; i++) {
        g_Controls[i].unk_0xE = 0;
        previous = g_Controls[i].buttonInput;
        g_Controls[i].buttonInput = lbl_803C77B8[i].buttons;
        g_Controls[i].newButtonInput = lbl_803C77B8[i].newButtons;
        g_Controls[i]._08 = lbl_803C77B8[i].unk_0x4;
        g_Controls[i].right_left = lbl_803C77B8[i].stickX;
        g_Controls[i].up_down = lbl_803C77B8[i].stickY;
        g_Controls[i].leftTriggerDistance = lbl_803C77B8[i].triggerL;
        g_Controls[i].rightTriggerDistance = lbl_803C77B8[i].triggerR;
        if ((g_Controls[i].newButtonInput & PAD_TRIGGER_L) && (previous & PAD_TRIGGER_L)) {
            g_Controls[i].newButtonInput &= 0xFFFF & ~PAD_TRIGGER_L;
        }
        if ((f32)(u8)g_Controls[i].leftTriggerDistance >= 120.0f) {
            if (!(previous & PAD_TRIGGER_L)) {
                g_Controls[i].newButtonInput |= PAD_TRIGGER_L;
            }
            g_Controls[i].buttonInput |= PAD_TRIGGER_L;
        }
        if ((g_Controls[i].newButtonInput & PAD_TRIGGER_R) && (previous & PAD_TRIGGER_R)) {
            g_Controls[i].newButtonInput &= 0xFFFF & ~PAD_TRIGGER_R;
        }
        if ((f32)(u8)g_Controls[i].rightTriggerDistance >= 120.0f) {
            if (!(previous & PAD_TRIGGER_R)) {
                g_Controls[i].newButtonInput |= PAD_TRIGGER_R;
            }
            g_Controls[i].buttonInput |= PAD_TRIGGER_R;
        }
        fn_3_6CD88(i);
    }
}

