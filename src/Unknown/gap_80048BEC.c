#include "Unknown/gap_80048BEC.h"

// .text:0x80048BEC size:0x28
void fn_80048BEC(Gap80048BECTiming* timing) {
    s32 count = timing->limit;
    if (timing->requested < count) count = timing->requested;
    while (count > 0) count--;
}

// .text:0x80048C14 size:0x8
void fn_80048C14(s32 value) {
    lbl_803CBCE8 = value;
}

// .text:0x80048C1C size:0xC
void fn_80048C1C(void) {
    return;
}

// .text:0x80048C28 size:0x124
// Sample the eleven GPU counters and retain their extrema over a 300-sample window.
void fn_80048C28(void) {
    int i;
    if (lbl_803CBCE8 != 0) {
        GXSetDrawSync(0xABCD);
        while (GXReadDrawSync() != 0xABCD) {
        }
        GXReadGPMetric(&lbl_802E4B28.current[0], &lbl_802E4B28.current[1]);
        GXReadVCacheMetric(&lbl_802E4B28.current[2], &lbl_802E4B28.current[3], &lbl_802E4B28.current[4]);
        GXReadPixMetric(&lbl_802E4B28.current[5], &lbl_802E4B28.current[6], &lbl_802E4B28.current[7],
                        &lbl_802E4B28.current[8], &lbl_802E4B28.current[9], &lbl_802E4B28.current[10]);
        if (--lbl_803CB838 == 0) {
            memset(lbl_802E4B28.maximum, 0, sizeof(lbl_802E4B28.maximum));
            memset(lbl_802E4B28.minimum, 0xFF, sizeof(lbl_802E4B28.minimum));
            lbl_803CB838 = 300;
        }
        for (i = 11; i-- != 0;) {
            if (lbl_802E4B28.minimum[i] > lbl_802E4B28.current[i]) {
                lbl_802E4B28.minimum[i] = lbl_802E4B28.current[i];
            }
            if (lbl_802E4B28.maximum[i] < lbl_802E4B28.current[i]) {
                lbl_802E4B28.maximum[i] = lbl_802E4B28.current[i];
            }
        }
    }
}

// .text:0x80048D4C size:0xB4
void fn_80048D4C(void) {
    if (lbl_803CBCE8 != 0) {
        GXSetGPMetric(lbl_800FB4C8[lbl_803CB83C[0]], lbl_800FB554[lbl_803CB83C[1]]);
        GXClearGPMetric();
        if (lbl_800FB4C8[lbl_803CB83C[0]] == 0x22) {
            GXReadGP0Metric();
        }
        if (lbl_800FB554[lbl_803CB83C[1]] == 0x15) {
            GXReadGP1Metric();
        }
        GXSetVCacheMetric(0xF);
        GXClearVCacheMetric();
        GXClearPixMetric();
    }
}

// .text:0x80048E00 size:0xA8
s32 fn_80048E00(s32 which, s32 value) {
    s32 max = 0x23;
    if (which != 0) max = 0x17;
    if (value >= max) {
        value = 0;
    } else if (value < 0) {
        value = max - 1;
    }
    if (value != lbl_803CB83C[which]) {
        lbl_803CB83C[which] = value;
        memset(lbl_802E4B28.maximum, 0, 0x2C);
        memset(lbl_802E4B28.minimum, 0xFF, 0x2C);
        lbl_803CB838 = 300;
    }
    return value;
}

// .text:0x80048EA8 size:0x10
s32 fn_80048EA8(s32 index) {
    return lbl_803CB83C[index];
}

// .text:0x80048EB8 size:0x368
/* FAKEMATCH: the three empty stubs below are kept out of line so fn_8004A1BC still calls them. */
#pragma dont_inline on
void startGameRelated(void) {
    return;
}

// .text:0x80049220 size:0x2AC
void fn_80049220(u8 player) {
    return;
}

// .text:0x800494CC size:0x3AC
void fn_800494CC(u8 player) {
    return;
}
#pragma dont_inline reset

// .text:0x80049878 size:0x408
/* FAKEMATCH: kept out of line while it is an empty stub, so its callers still call it. */
#pragma dont_inline on
void possiblyTransferDataBetweenDifferentRels(void) {
    return;
}
#pragma dont_inline reset

// .text:0x80049C80 size:0xBC
// Leaves the current scene for scene 3 unless lbl_803C66B0 blocks it: in game mode 5 with
// lbl_8037169C.unk12 clear it first requests scene (1, 6); then saves the previous scene, clears
// lbl_803C5EE0 and sends command 0x29.
/* FAKEMATCH: fn_8004A1BC calls this out of line in the original. */
#pragma dont_inline on
void fn_80049C80(void) {
    if (lbl_803C66B0.unk55 != 0 || lbl_803C66B0.unk56 != 0) {
        return;
    }
    if (g_d_GameSettings.mode == 5 && lbl_8037169C.unk12 == 0) {
        changeScene(1, 6);
    }
    lbl_803C5EA4.unk36 = 1;
    lbl_803C5EA4.previousScene = lbl_803C5EA4.scene;
    lbl_803C5EA4.scene = 3;
    possiblyTransferDataBetweenDifferentRels();
    memset(lbl_803C5EE0, 0, sizeof(lbl_803C5EE0));
    fn_800569C8();
    fn_800625A4(0, 0x29);
}
#pragma dont_inline reset

// .text:0x80049D3C size:0x50
/* FAKEMATCH: fn_8004A1BC calls this out of line in the original. */
#pragma dont_inline on
void fn_80049D3C(void) {
    s32 i;
    u8 mode = g_d_GameSettings.mode;
    if (mode == 6) return;
    if (lbl_803C5F04.enabled == 0) return;
    for (i = 0; i < (mode == 6 ? 4 : 2); i++) {
    }
}
#pragma dont_inline reset

// .text:0x80049D8C size:0x370
/* Adjust the selected pregame option and play its sound when the value changes. */
void fn_80049D8C(u8 direction, u8 port) {
    s32 index;
    s32 limit = 0;
    lbl_803C5F04.previous[port] = lbl_803C5F04.selected[port];
    index = lbl_803C5F04.selected[port];
    if (index == 0 && !lbl_803C5F04.enabled) {
        return;
    }
    lbl_803C5F04.direction[port] = direction;
    if (direction == 0) {
        if (!lbl_803C5F04.enabled) {
            if (index == 2 || index == 4) goto increment;
decrement:
            lbl_803C5F04.groupB[index] = lbl_803C5F04.groupA[index];
            lbl_803C5F04.groupA[index]--;
            switch (index) {
            case 3: limit = 5; break;
            case 1: case 2: case 4: limit = 2; break;
            }
            if ((s8)lbl_803C5F04.groupA[index] < 0) {
                lbl_803C5F04.groupA[index] = limit - 1;
            }
            if ((s8)lbl_803C5F04.groupB[index] != (s8)lbl_803C5F04.groupA[index]) {
                fn_800625A4(port, 0x30);
                sndFXRelated(2);
            }
        } else {
            lbl_803C5F04.quadsB[port].value[index] = lbl_803C5F04.quadsA[port].value[index];
            switch (index) {
            case 0:
                if ((s8)lbl_803C5F04.quadsA[port].a != 0) {
                    lbl_803C5F04.quadsA[port].a = 0;
                }
                break;
            case 1:
                if ((s8)lbl_803C5F04.quadsA[port].b != 0) {
                    lbl_803C5F04.quadsA[port].b = 0;
                }
                break;
            case 2:
                if ((s8)lbl_803C5F04.quadsA[port].c != 0) {
                    lbl_803C5F04.quadsA[port].c = 0;
                }
                break;
            case 3:
                if ((s8)lbl_803C5F04.quadsA[port].d == 0) {
                    lbl_803C5F04.quadsA[port].d = 1;
                }
                break;
            }
            if (lbl_803C5F04.quadsB[port].value[index] != lbl_803C5F04.quadsA[port].value[index]) {
                fn_800625A4(port, 0x30);
                sndFXRelated(2);
            }
        }
    } else {
        if (!lbl_803C5F04.enabled) {
            if (index == 2 || index == 4) goto decrement;
increment:
            lbl_803C5F04.groupB[index] = lbl_803C5F04.groupA[index];
            lbl_803C5F04.groupA[index]++;
            switch (index) {
            case 3: limit = 5; break;
            case 1: case 2: case 4: limit = 2; break;
            }
            if ((s8)lbl_803C5F04.groupA[index] == limit) {
                lbl_803C5F04.groupA[index] = 0;
            }
            if ((s8)lbl_803C5F04.groupB[index] != (s8)lbl_803C5F04.groupA[index]) {
                fn_800625A4(port, 0x30);
                sndFXRelated(2);
            }
        } else {
            lbl_803C5F04.quadsB[port].value[index] = lbl_803C5F04.quadsA[port].value[index];
            switch (index) {
            case 0:
                if ((s8)lbl_803C5F04.quadsA[port].a == 0) {
                    lbl_803C5F04.quadsA[port].a = 1;
                }
                break;
            case 1:
                if ((s8)lbl_803C5F04.quadsA[port].b == 0) {
                    lbl_803C5F04.quadsA[port].b = 1;
                }
                break;
            case 2:
                if ((s8)lbl_803C5F04.quadsA[port].c == 0) {
                    lbl_803C5F04.quadsA[port].c = 1;
                }
                break;
            case 3:
                if ((s8)lbl_803C5F04.quadsA[port].d != 0) {
                    lbl_803C5F04.quadsA[port].d = 0;
                }
                break;
            }
            if (lbl_803C5F04.quadsB[port].value[index] != lbl_803C5F04.quadsA[port].value[index]) {
                fn_800625A4(port, 0x30);
                sndFXRelated(2);
            }
        }
    }
}

// .text:0x8004A0FC size:0xC0
void fn_8004A0FC(void) {
    s32 i;
    lbl_803C5F04.groupA[0] = 0;
    lbl_803C5F04.groupB[0] = 0;
    lbl_803C5F04.groupA[1] = 1;
    lbl_803C5F04.groupA[2] = 1;
    lbl_803C5F04.groupA[3] = 2;
    lbl_803C5F04.groupA[4] = 0;
    lbl_803C5F04.groupB[1] = 1;
    lbl_803C5F04.groupB[2] = 1;
    lbl_803C5F04.groupB[3] = 2;
    lbl_803C5F04.groupB[4] = 0;
    for (i = 0; i < 4; i++) {
        lbl_803C5F04.quadsA[i].a = 0;
        lbl_803C5F04.quadsA[i].b = 0;
        lbl_803C5F04.quadsA[i].c = 0;
        lbl_803C5F04.quadsA[i].d = 1;
        lbl_803C5F04.quadsB[i].a = 0;
        lbl_803C5F04.quadsB[i].b = 0;
        lbl_803C5F04.quadsB[i].c = 0;
        lbl_803C5F04.quadsB[i].d = 1;
    }
}

// .text:0x8004A1BC size:0x100
// Queue task of the mode set-up: step 0 leaves the scene, 1 waits for player 0's request to
// clear, 2 and 3 run fn_800494CC / fn_80049220 for both players, 4 waits for resource
// lbl_800FB5B0 (id 6) and restarts, 5 starts the game; fn_80049D3C runs every time.
void fn_8004A1BC(void) {
    s32 i;

    switch (lbl_803C5F04.step) {
    case 0:
        fn_80049C80();
        break;
    case 1:
        if (lbl_803C66B0.unk5D == 0) {
            lbl_803C5F04.step++;
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            fn_800494CC(i);
        }
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            fn_80049220(i);
        }
        break;
    case 4:
        if (fn_80035838(lbl_800FB5B0, 6)) {
            lbl_803C5F04.unk32 = 1;
            lbl_803C5F04.step = 0;
        }
        break;
    case 5:
        startGameRelated();
        break;
    }
    fn_80049D3C();
}

// .text:0x8004A2BC size:0x6C
void fn_8004A2BC(void) {
    switch (lbl_803CBBCC->step) {
    case 0:
        fn_800B0A5C_insertQueue(fn_8004A1BC, 0x2000);
        lbl_803C5F04.unk2C = 0;
        lbl_803CBBCC->step++;
        break;
    case 1:
        break;
    }
}

// .text:0x8004A328 size:0x24
BOOL fn_8004A328(Gap80048BECObj* obj) {
    if (obj->state != 0) {
        return FALSE;
    }
    obj->state = 2;
    return TRUE;
}

// .text:0x8004A34C size:0x26C
/* Configure the selected prompt and attach its task to the initiating controller. */
s32 fn_8004A34C(Gap80048BECPromptController* controller, s8 a, u8 index, s8 b, u8 option) {
    Gap80048BECPromptTask* task = NULL;
    controller->prompt = index;
    controller->argA = a;
    controller->argB = b;
    controller->enabled = 1;
    if (lbl_800FB5C0[index].kind == 10) {
        if (lbl_803C50E8.queued) {
            if (lbl_803C50E8.active) {
                fn_8004CC18();
                lbl_803C50E8.active = 0;
                lbl_803C50E8.queued = 0;
            } else if (lbl_803C50E8.previous != lbl_800FB5C0[index].message) {
                lbl_803C50E8.previous = lbl_800FB5C0[index].message;
                fn_8004CA14(0, lbl_800FB5C0[index].message);
            }
        } else {
            fn_8004CC4C(lbl_800FB5C0[index].kind, 1, lbl_800FB5C0[index].style, option, lbl_800FB5C0[index].message);
            if (lbl_800FB5C0[index].changesMenu) lbl_803C5F74.promptChanged = 1;
            fn_800B0A5C_insertQueue(fn_8004D0F0, 0x3000);
            lbl_803C50E8.active = 0;
            lbl_803C50E8.queued = 1;
            lbl_803C50E8.previous = lbl_800FB5C0[index].message;
        }
    } else {
        if (lbl_803C50E8.queued) {
            fn_8004CC18();
            lbl_803C50E8.queued = 0;
            lbl_803C50E8.active = 0;
        }
        lbl_803C50E8.kind = lbl_800FB5C0[index].kind;
        lbl_803C50E8.message = lbl_800FB5C0[index].message;
        lbl_803C50E8.style = lbl_800FB5C0[index].style;
        lbl_803C50E8.changesMenu = lbl_800FB5C0[index].changesMenu;
        lbl_803C50E8.option = option;
        lbl_803C50E8.state45 = 0;
        switch (lbl_800FB5C0[index].task) {
        case 0:
            task = fn_800B0A5C_insertQueue(fn_8004A9E0, 0x8000);
            task->active = 1;
            break;
        case 1:
            task = fn_800B0A5C_insertQueue(fn_8004A7D0, 0x8000);
            task->active = 1;
            break;
        case 2:
            task = fn_800B0A5C_insertQueue(fn_8004A5B8, 0x8000);
            task->active = 1;
            break;
        case 3:
            task = fn_800B0A5C_insertQueue(fn_8004A7D0, 1);
            task->active = 0;
            break;
        }
    }
    if (task != NULL) {
        task->controller = controller;
        task->state = 0;
        task->controller->status = 0;
    }
    return 1;
}

// .text:0x8004A5B8 size:0x218
/* Drive a menu selection task and close it on the confirm button. */
void fn_8004A5B8(void) {
    Gap80048BECPromptTask* task = lbl_803CC1B8;
    u8 port = task->controller->port;
    s32 pressed = lbl_803C77B8[port].pressed & 0x100;
    lbl_803CBBCC->controllerMask |= 1 << port;
    switch (task->state) {
    case 0:
        lbl_803C50E8.state44 = 0;
        lbl_803C50E8.state45 = 0;
        lbl_803C50E8.interrupted = 0;
        ++task->state;
        break;
    case 1:
        fn_8004CC4C(lbl_803C50E8.kind, 1, lbl_803C50E8.style, lbl_803C50E8.option, lbl_803C50E8.message);
        if (lbl_803C50E8.changesMenu) lbl_803C5F74.promptChanged = 1;
        fn_800B0A5C_insertQueue(fn_8004D0F0, 0x3000);
        task->state = 3;
        break;
    case 2:
        task->state = 3;
        task->choice = 0;
        break;
    case 3:
        if (lbl_803C50E8.interrupted) {
            fn_8004CC18();
            lbl_803C50E8.interrupted = 0;
            task->choice = 0;
            task->state = 5;
            break;
        }
        switch (fn_8004CA6C(pressed)) {
        case 0: task->choice = 0; break;
        case 1: fn_8004CC2C(); break;
        case 3: task->choice = 2; task->state = 5; break;
        case 2: fn_8004CC2C(); break;
        case 4: task->choice = 2; task->state = 5; break;
        }
        break;
    case 4:
        task->delay = 15;
        ++task->state;
        break;
    case 5:
        lbl_803C50E8.state44 = 1;
        lbl_803C50E8.state45 = task->choice;
        fn_800B0A14_removeQueue();
        task->active = 0;
        task->state = 0;
        break;
    }
}

// .text:0x8004A7D0 size:0x210
/* Drive a menu selection task and publish its result when it leaves the draw queue. */
void fn_8004A7D0(void) {
    Gap80048BECPromptTask* task = lbl_803CC1B8;
    u8 port = task->controller->port;
    u16 pressed = lbl_803C77B8[port].pressed;
    lbl_803CBBCC->controllerMask |= 1 << port;
    switch (task->state) {
    case 0:
        lbl_803C50E8.state44 = 0;
        lbl_803C50E8.state45 = 0;
        lbl_803C50E8.interrupted = 0;
        ++task->state;
        break;
    case 1:
        fn_8004CC4C(lbl_803C50E8.kind, 1, lbl_803C50E8.style, lbl_803C50E8.option, lbl_803C50E8.message);
        if (lbl_803C50E8.changesMenu) lbl_803C5F74.promptChanged = 1;
        fn_800B0A5C_insertQueue(fn_8004D0F0, 0x3000);
        ++task->state;
        break;
    case 2:
        if (lbl_803C50E8.interrupted) {
            fn_8004CC18();
            lbl_803C50E8.interrupted = 0;
            task->choice = 0;
            task->state = 3;
            break;
        }
        switch (fn_8004CA6C(pressed)) {
        case 0: task->choice = 0; break;
        case 1: fn_8004CC2C(); break;
        case 3: task->choice = 2; task->state = 5; break;
        case 2: fn_8004CC2C(); break;
        case 4: task->choice = 4; task->state = 5; break;
        }
        break;
    case 3:
        task->state = 4;
        break;
    case 4:
        task->delay = 100;
        ++task->state;
        break;
    case 5:
        lbl_803C50E8.state44 = 1;
        lbl_803C50E8.state45 = task->choice;
        fn_800B0A14_removeQueue();
        task->active = 0;
        task->state = 0;
        break;
    }
}

// .text:0x8004A9E0 size:0x1F8
/* Open the prompt, wait for confirmation or cancel, and return the choice to the calling task. */
void fn_8004A9E0(void) {
    Gap80048BECPromptTask* task = lbl_803CC1B8;
    u8 port = task->controller->port;
    u16 pressed = lbl_803C77B8[port].pressed;
    lbl_803CBBCC->controllerMask |= 1 << port;
    switch (task->state) {
    case 0:
        task->delay = 15;
        ++task->state;
        break;
    case 1:
        fn_8004CC4C(lbl_803C50E8.kind, 1, lbl_803C50E8.style, lbl_803C50E8.option, lbl_803C50E8.message);
        if (lbl_803C50E8.changesMenu) lbl_803C5F74.promptChanged = 1;
        fn_800B0A5C_insertQueue(fn_8004D0F0, 0x3000);
        ++task->state;
        break;
    case 2:
        if (task->delay) {
            --task->delay;
        } else {
            task->choice = 0;
            task->state = 3;
        }
        break;
    case 3:
        if (pressed & 0x100) {
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            ++task->state;
            task->choice = 1;
        } else if (pressed & 0x200) {
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            ++task->state;
            task->choice = 4;
        }
        break;
    case 4:
        task->delay = 15;
        ++task->state;
        break;
    case 5:
        if (task->delay) {
            --task->delay;
        } else {
            lbl_803CC1B8->parent->choice = task->choice;
            fn_800B0A14_removeQueue();
        }
        break;
    }
}

// .text:0x8004ABD8 size:0x8
void Set_803cb848(s32 value) {
    lbl_803CB848 = value;
}

// .text:0x8004ABE0 size:0x8
s32 fn_8004ABE0(void) {
    return lbl_803CBCFC;
}

// .text:0x8004ABE8 size:0x18
s32 fn_8004ABE8(BOOL clear) {
    s32 value = lbl_803CBD00;
    if (clear) {
        lbl_803CBD00 = 0;
    }
    return value;
}

// .text:0x8004AC00 size:0xC4
// Animation event handler: for Mario, raises lbl_803CBD00 while the frame is inside
// [lbl_803CBCF8, lbl_803CB850] and sets lbl_803CBCFC only on frame 0.5; Monty goes to
// fn_8004C19C. Nothing in mode 1.
void fn_8004AC00(Gap80048BECObj* obj, s32 unused, s32 colorIndex, f32 frame) {
    if (lbl_80366158.mode == 1) {
        return;
    }
    if (obj->id == CHAR_ID_MARIO) {
        if (frame >= (f32)lbl_803CBCF8 && frame <= (f32)lbl_803CB850) {
            lbl_803CBD00 = 1;
            if (0.5 == frame) {
                lbl_803CBCFC = 1;
            } else {
                lbl_803CBCFC = 0;
            }
        }
    } else if (obj->id == CHAR_ID_MONTY) {
        fn_8004C19C(obj, unused, colorIndex, frame);
    }
}

// .text:0x8004ACC4 size:0x18
s32 fn_8004ACC4(BOOL clear) {
    s32 value = lbl_803CBD04;
    if (clear) {
        lbl_803CBD04 = 0;
    }
    return value;
}

// .text:0x8004ACDC size:0x18
s32 fn_8004ACDC(BOOL clear) {
    s32 value = lbl_803CBD08;
    if (clear) {
        lbl_803CBD08 = 0;
    }
    return value;
}

// .text:0x8004ACF4 size:0x60
void fn_8004ACF4(Gap80048BECObj* obj, f32 value, s32 b, s32 c) {
    switch (obj->id) {
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
        if (value < 0.5f) lbl_803CBD04 = 1;
        break;
    }
    lbl_800FBE64[2].actor(obj, value, b, c);
}

// .text:0x8004AD54 size:0xC4
// Effect colour row (lbl_800FC0FC index) for the stadium `mode` (g_d_GameSettings +0x09) and
// the low 7 bits of the slot's unk275.
s32 fn_8004AD54(u32 mode, u32 character) {
    s32 kind = character & 0x7F;
    s32 result;

    switch (mode) {
    case 0:
        if (kind == 1) {
            result = 1;
        } else {
            result = 0;
        }
        break;
    case 1:
        result = 5;
        break;
    case 2:
        if (kind == 1) {
            result = 11;
        } else {
            result = 10;
        }
        break;
    case 3:
        if (kind == 1) {
            result = 7;
        } else {
            result = 6;
        }
        break;
    case 4:
        if (kind == 10) {
            result = 4;
        } else if (kind == 1) {
            result = 3;
        } else {
            result = 2;
        }
        break;
    case 5:
        if (kind == 10) {
            result = 9;
        } else {
            result = 8;
        }
        break;
    case 6:
        result = 12;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

// .text:0x8004AE18 size:0x190
// Footstep effect of an actor slot: colours lbl_800FBEA4 for the stadium and the surface the
// slot is on, emits five particles from the slot's position along its facing direction, and
// (except for the Boos, who float) reports the foot positions flagged in unk276 to
// fn_8002F1AC as ids 2 * slot and 2 * slot + 1.
void fn_8004AE18(s32 slot) {
    Gap80048BECObj* obj = g_hugeAnimStruct.slotPtrs[slot];
    f32 mtx[3][4];
    Vec direction;

    /* FAKEMATCH: the (u32) << 24 >> n forms give the target's clrlslwi for green and blue (as in
       fn_8004C19C); the row is looked up once per component in the target too. */
    lbl_800FBEA4.color = (lbl_800FC0FC[fn_8004AD54(g_d_GameSettings.unk9, obj->unk275)].r << 24) |
                         (((u32)lbl_800FC0FC[fn_8004AD54(g_d_GameSettings.unk9, obj->unk275)].g << 24) >> 8) |
                         (((u32)lbl_800FC0FC[fn_8004AD54(g_d_GameSettings.unk9, obj->unk275)].b << 24) >> 16);
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 1.0f;
    PSMTXRotRad(mtx, 'Y', obj->rotation.y);
    PSMTXMultVec(mtx, &direction, &direction);
    fn_80030D88(&obj->position, &direction, lbl_803CB84C, 5);
    if (obj->id == CHAR_ID_BOO || obj->id == CHAR_ID_KINGBOO) {
        return;
    }
    if (obj->unk276 & 2) {
        getAnimRelatedCoordinates(slot, 0x1E, &direction);
        fn_8002F1AC(&direction, slot * 2);
    }
    if (obj->unk276 & 4) {
        getAnimRelatedCoordinates(slot, 0x22, &direction);
        fn_8002F1AC(&direction, slot * 2 + 1);
    }
}

// .text:0x8004AFA8 size:0x210
void fn_8004AFA8(void) {
    return;
}

// .text:0x8004B1B8 size:0x8
void fn_8004B1B8(s32 value) {
    lbl_803CBD0C = value;
}

// .text:0x8004B1C0 size:0x48
void fn_8004B1C0(s32 index, s32 a, s32 b, s32 c) {
    if (index != 11) lbl_800FBE64[index].integer(a, b, c);
}

// .text:0x8004B208 size:0x68
void fn_8004B208(s32 a, s32 index, s32 c) {
    s32 slot;
    if (lbl_803CB848 != 0 && index >= 0 && index < 0x75) {
        slot = lbl_800FBDEC[index];
        if (slot != 11) lbl_800FBE64[slot].integer(a, index, c);
    }
}

// .text:0x8004B270 size:0x14
void fn_8004B270(void) {
    lbl_803CBD0C = 0;
    lbl_803CBD08 = 0;
    lbl_803CBD04 = 0;
}

// .text:0x8004B284 size:0x468
void fn_8004B284(void) {
    return;
}

// .text:0x8004B6EC size:0xC8
// Bowser Jr.'s per-frame slot update (from fn_80011468): shows one of the two bones 75 / 76 and
// hides the other, chosen by bit 28 of the slot-7 key animation's state (bone 75 shown when the
// bit is clear or there is no animation).
void fn_8004B6EC(Gap80048BECObj* obj, Gap80048BECActor** actor) {
    BOOL clear;

    if (obj == NULL || obj->slotTable7 == NULL) {
        clear = TRUE;
    } else {
        clear = ((fn_80024D2C((Gap80048BECKeyAnimation*)obj->slotTable7->animation) >> 28) & 1) ^ 1;
    }
    if (clear) {
        if (obj->boneIndices[75] != 0xFFFF) {
            fn_800B2BE4(*actor, obj->boneIndices[75]);
        }
        if (obj->boneIndices[76] != 0xFFFF) {
            fn_800B2BA8(*actor, obj->boneIndices[76], NULL, 0);
        }
    } else {
        if (obj->boneIndices[75] != 0xFFFF) {
            fn_800B2BA8(*actor, obj->boneIndices[75], NULL, 0);
        }
        if (obj->boneIndices[76] != 0xFFFF) {
            fn_800B2BE4(*actor, obj->boneIndices[76]);
        }
    }
}

// .text:0x8004B7B4 size:0x40
s32 fn_8004B7B4(Gap80048BECObj* obj, Gap80048BECActor** actor) {
    if (obj->boneIndices[76] != 0xFFFF) fn_800B2BA8(*actor, obj->boneIndices[76], NULL, 0);
    return 0;
}

// .text:0x8004B7F4 size:0x2F8
/* Update the two hand items for Goomba and Paragoomba during fielding and batting. */
void fn_8004B7F4(Gap80048BECObj* obj, struct Gap80048BECActor** model) {
    s32 pair;
    s32 first;
    Gap80048BECKeyAnimation* animations[2];
    u16 items[2];
    /* The caller fn_80011468 dispatches only these two character IDs here. */
    switch (obj->id) {
    case CHAR_ID_GOOMBA: pair = 1; break;
    case CHAR_ID_PARAGOOMBA: pair = 2; break;
    }
    if ((obj->animation >= 0x69 && obj->animation < 0x75) || obj->animation == -1) {
        fn_8001D180(obj->slotKind, lbl_800FC388[pair][0], 0);
        fn_8001D180(obj->slotKind, lbl_800FC388[pair][1], 0);
        fn_8001D180(obj->slotKind, 0, 0);
        fn_8001D180(obj->slotKind, 1, 0);
        return;
    }
    if (g_d_GameSettings.mode == 6) {
        if (obj->batting != 0) {
            s32 battingSide = obj->battingHand == 0;
            first = battingSide;
            fn_8001D180(obj->slotKind, !battingSide, 0);
        } else {
            s32 fieldingSide = obj->fieldingHand == 0;
            first = fieldingSide;
            fn_8001D180(obj->slotKind, !fieldingSide, 1);
        }
    } else if (g_d_GameSettings.mode == 7) {
        s32 battingSide = obj->battingHand == 0;
        first = battingSide;
        fn_8001D180(obj->slotKind, !battingSide, 0);
    } else if (obj->slotKind >= 9) {
        s32 battingSide = obj->battingHand == 0;
        first = battingSide;
        fn_8001D180(obj->slotKind, !battingSide, 0);
    } else {
        s32 fieldingSide = obj->fieldingHand == 0;
        first = fieldingSide;
        fn_8001D180(obj->slotKind, !fieldingSide, 1);
    }
    fn_8001D180(obj->slotKind, first, 0);
    items[first] = lbl_800FC388[pair][0];
    items[!first] = lbl_800FC388[pair][1];
    if (obj->handBank != NULL) {
        if (obj->batting == 0) {
            fn_8001D180(obj->slotKind, items[0], 0);
            fn_8001D180(obj->slotKind, items[1], 0);
            return;
        }
        animations[first] = (Gap80048BECKeyAnimation*)&obj->handBank->channels[0];
        animations[!first] = (Gap80048BECKeyAnimation*)&obj->handBank->channels[1];
        pair = 1;
        do {
            if (fn_80024D2C(animations[pair]) & 0x20000000) {
                fn_8001D180(obj->slotKind, items[pair], 1);
            } else {
                fn_8001D180(obj->slotKind, items[pair], 0);
            }
        } while (pair-- != 0);
    }
}

// .text:0x8004BAEC size:0x280
void fn_8004BAEC(void) {
    return;
}

// .text:0x8004BD6C size:0x144
// Model setup hook for Petey, Monty and the Goombas: calls fn_8001D180 for sub-items 0 and 1
// and the character's own pair, and calls fn_800B2B74 on the two bones that pair uses.
s32 fn_8004BD6C(Gap80048BECObj* obj, Gap80048BECActor** actor) {
    u16 boneA;
    u16 boneB;
    s32 itemA;
    s32 itemB;

    switch (obj->id) {
    case CHAR_ID_PETEY:
        boneA = obj->boneIndices[20];
        itemA = 2;
        boneB = obj->boneIndices[26];
        itemB = 3;
        break;
    case CHAR_ID_MONTY:
        boneA = obj->boneIndices[74];
        itemA = 4;
        boneB = obj->boneIndices[75];
        itemB = 5;
        break;
    case CHAR_ID_GOOMBA:
        boneA = obj->boneIndices[60];
        itemA = 6;
        boneB = obj->boneIndices[61];
        itemB = 7;
        break;
    case CHAR_ID_PARAGOOMBA:
        boneA = obj->boneIndices[60];
        itemA = 6;
        boneB = obj->boneIndices[61];
        itemB = 7;
        break;
    default:
        return 0;
    }
    fn_8001D180(obj->slotKind, 0, 0);
    fn_8001D180(obj->slotKind, 1, 0);
    fn_8001D180(obj->slotKind, itemA, 0);
    fn_8001D180(obj->slotKind, itemB, 0);
    if (boneA != 0xFFFF) {
        fn_800B2B74(*actor, boneA);
    }
    if (boneB != 0xFFFF) {
        fn_800B2B74(*actor, boneB);
    }
    return 0;
}

// .text:0x8004BEB0 size:0x1E4
// Animation event handler (animation 0x10, fielder on fire): while the frame is inside the
// character's window, emits the three effects of lbl_800FC488 from bone 4 plus the character's
// offset, aimed along the actor's facing.
void fn_8004BEB0(Gap80048BECObj* obj, f32 frame) {
    ControlExt control;
    Mtx matrix;
    Vec position;
    Vec direction;

    if (lbl_80366158.mode == 1) {
        return;
    }
    if (frame < (f32)lbl_800FBCA8[obj->id] || frame > (f32)lbl_800FBD14[obj->id]) {
        return;
    }
    position.x = (f32)lbl_800FC494[obj->id].x / 100000.0f;
    position.y = (f32)lbl_800FC494[obj->id].y / 100000.0f;
    position.z = (f32)lbl_800FC494[obj->id].z / 100000.0f;
    fn_8001B728(obj->slotKind, 4, (Gap80048BECVec*)&position);
    control.control.type = 0;
    CTRLSetRotation(&control.control, obj->rotation.x, obj->rotation.y, obj->rotation.z);
    CTRLBuildMatrix(&control.control, matrix);
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 1.0f;
    PSMTXMultVec(matrix, &direction, &direction);
    lbl_800FC488[0]->unk0 = lbl_800FC488[1]->unk0 = lbl_800FC488[2]->unk0 = lbl_803CBD0C;
    fn_80030D88(&position, &direction, lbl_800FC488[0], 5);
    fn_80030D88(&position, &direction, lbl_800FC488[1], 5);
    fn_80030D88(&position, &direction, lbl_800FC488[2], 5);
}

// .text:0x8004C094 size:0x74
void fn_8004C094(Gap80048BECEffectTarget* target) {
    Gap80048BECEffectParams params;
    Gap80048BECEffectParams* p = &params;
    if (target != NULL) {
        memcpy(p, lbl_803CB860, sizeof(Gap80048BECEffectParams));
        p->unk0 = lbl_803CBD0C;
        p->unkC = 120000;
        p->unk10 = 60000;
        fn_80031CA4(target, p);
    }
}

// .text:0x8004C108 size:0x94
void fn_8004C108(Gap80048BECEffectTarget* target, u8 index) {
    Gap80048BECEffectParams params;
    Gap80048BECEffectParams* p = &params;
    if (target != NULL) {
        memcpy(p, lbl_803CB860, sizeof(params));
        p->unk0 = lbl_803CBD0C;
        p->color = (lbl_803CB864[index].r << 24) | (((u32)lbl_803CB864[index].g << 24) >> 8) | (lbl_803CB864[index].b << 8);
        fn_80031CA4(target, p);
    }
}

// .text:0x8004C19C size:0x374
void fn_8004C19C(Gap80048BECObj* obj, s32 unused, s32 colorIndex, f32 frame) {
    return;
}

// .text:0x8004C510 size:0xE8
// Animation event handler: on frame 0 hands over to fn_80062D94; on the character's event
// frame (lbl_800FBD80[charID]) spawns the shared effect at the actor's bone-4 position on
// the ground (y = 0) in colour lbl_800FC0FC[colorIndex].
void fn_8004C510(Gap80048BECObj* obj, s32 unused, s32 colorIndex, f32 frame) {
    Gap80048BECVec pos;

    if (frame == 0.0f) {
        fn_80062D94(obj);
        return;
    }
    if (frame == (f32)lbl_800FBD80[obj->id]) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        fn_8001B728(obj->slotKind, 4, &pos);
        pos.y = 0.0f;
        lbl_803CB860->unk0 = lbl_803CBD0C;
        lbl_803CB860->color = (lbl_800FC0FC[colorIndex].r << 24) | (((u32)lbl_800FC0FC[colorIndex].g << 24) >> 8) |
                              (lbl_800FC0FC[colorIndex].b << 8);
        fn_80031CA4((Gap80048BECEffectTarget*)&pos, lbl_803CB860);
    }
}

// .text:0x8004C5F8 size:0x404
void fn_8004C5F8(void) {
    return;
}

// .text:0x8004C9FC size:0xC
void fn_8004C9FC(void) {
    lbl_803CB874 = lbl_803CB878;
}

// .text:0x8004CA08 size:0xC
void fn_8004CA08(s32 value) {
    lbl_803CB878 = value;
    lbl_803CB874 = value;
}

// .text:0x8004CA14 size:0x34
void fn_8004CA14(s32 a, s32 b) {
    fn_8000FE08(lbl_803C5F74.id, a, b);
}
