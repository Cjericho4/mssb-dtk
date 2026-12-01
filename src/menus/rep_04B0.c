#include "menus/rep_04B0.h"
#include "menus/rep_0438.h"
#include "Dolphin/pad.h"
#include "musyx/musyx.h"
#include "menus/gap_71EC4.h"
#include "menus/gap_D08.h"
#include "menus/gap_0.h"
#include "menus/gap_13BA4.h"
extern void fn_800625A4(s32 index, s32 command);
#include "menus/gap_1254.h"
#include "static/UnknownHomes_Static.h"
#include "menus/rep_08E8.h"

#include "Dolphin/GX/GXTransform.h"
extern void C_MTXFrustum(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
extern void fn_800B806C(s32 index, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f, f32 scale);
extern Vec lbl_2_data_20EC;
extern f32 lbl_2_data_20F8[];
extern void QueueCharacterAnimation(s32 slot, s32 animation, u8 flags261, u8 flags264, s16 frames, u8 flags267, s32 flags26B);

extern void LITXForm(MenusLight* light, Mtx matrix);

extern MenusSceneAsset lbl_2_data_1DD4;
extern void fn_8001CB10(MenusSceneAsset* asset, s32 mode);
extern void fn_8001CCC8(void);
#include "menus/gap_16870.h"
#include "menus/gap_8782C.h"
extern u8 lbl_80108EC4[];
extern u8 lbl_2_bss_100B4;
extern u8 lbl_800FE5D4[0x350];
extern u8 lbl_800FE930[][6];
extern void fn_8004E504(s32 convert, s32 a, s32 b, s32 c, s32 d);
extern void fn_8004D4F0(s32 controller, s32 character, s32 enabled);
extern void fn_8004E5B4(s32 controller, s32 character, s32 enabled);
extern s32 fn_8004E62C(s32 controller, u16 buttons, u16 pressed, u16 held);
extern s32 fn_8004D57C(u16 buttons, u16 pressed, u16 held);

// .text:0x00014574 size:0x21C
void fn_2_14574(const MenusPlayerInput* input) {
    f32 value;
    if (input->buttons & PAD_BUTTON_UP) {
        if (input->unk0 & PAD_BUTTON_B) lbl_2_bss_1010C.position.x += 0.1f;
        else if (input->unk0 & PAD_BUTTON_A) lbl_2_bss_1010C.position.y += 1.0f;
        else if (input->unk0 & PAD_BUTTON_X) lbl_2_bss_1010C.position.z += 0.1f;
    } else if (input->buttons & PAD_BUTTON_DOWN) {
        if (input->unk0 & PAD_BUTTON_B) lbl_2_bss_1010C.position.x -= 0.1f;
        else if (input->unk0 & PAD_BUTTON_A) lbl_2_bss_1010C.position.y -= 0.1f;
        else if (input->unk0 & PAD_BUTTON_X) lbl_2_bss_1010C.position.z -= 0.1f;
    } else if (input->buttons & PAD_BUTTON_LEFT) {
        if (input->unk0 & PAD_BUTTON_B) {
            value = 320.0f + lbl_2_data_20F8[0];
            value -= 0.1;
            lbl_2_data_20F8[0] = value - 320.0f;
        }
        else if (input->unk0 & PAD_BUTTON_A) {
            value = 320.0f + lbl_2_data_20F8[1];
            value -= 0.1;
            lbl_2_data_20F8[1] = value - 320.0f;
        }
    } else if (input->buttons & PAD_BUTTON_RIGHT) {
        if (input->unk0 & PAD_BUTTON_B) {
            value = 320.0f + lbl_2_data_20F8[0];
            value += 0.1;
            lbl_2_data_20F8[0] = value - 320.0f;
        }
        else if (input->unk0 & PAD_BUTTON_A) {
            value = 320.0f + lbl_2_data_20F8[1];
            value += 0.1;
            lbl_2_data_20F8[1] = value - 320.0f;
        }
    }
}

static inline s32 updateCaptainHold(s32 previous, s32 current, u8 index, u8 value) {
    if (current != previous) {
        lbl_2_bss_100B8.holdTimers[index] = 1;
    } else if (lbl_2_bss_100B8.holdTimers[index] != 0) {
        if (++lbl_2_bss_100B8.holdTimers[index] >= 15) {
            lbl_2_bss_100B8.active[index] = 1;
            lbl_2_bss_100B8.holdTimers[index] = 0;
            fn_2_16A48(index, value);
        }
    }
    return lbl_2_bss_100B8.holdTimers[index];
}

static inline void assignCaptainCursor(s32 side, s32 controller) {
    switch (controller) {
    case 0: fn_8004E504(0, lbl_2_bss_F410.selections[side], -1, -1, -1); break;
    case 1: fn_8004E504(0, -1, lbl_2_bss_F410.selections[side], -1, -1); break;
    case 2: fn_8004E504(0, -1, -1, lbl_2_bss_F410.selections[side], -1); break;
    case 3: fn_8004E504(0, -1, -1, -1, lbl_2_bss_F410.selections[side]); break;
    }
}

// .text:0x00014790 size:0x428
void fn_2_14790(void) {
    return;
}

// .text:0x00014BB8 size:0xE8
static inline void animateCaptainPreview(u8 index, s32 state) {
    switch (state) {
    case 0: {
        s32 actor = index;
        AnimateCharacter(actor, 0x6A, 0, 1, 1, 0, 0, -1);
        QueueCharacterAnimation(actor, 0x6B, 1, 1, 0, 0, -1);
        lbl_2_bss_100B8.flags[index] = 0;
        break;
    }
    case 1:
        AnimateCharacter(index, 0x69, 1, 1, 1, 0, 0, -1);
        lbl_2_bss_100B8.flags[index] = 1;
        break;
    }
}

void fn_2_14BB8(u8 index, s32 state) {
    animateCaptainPreview(index, state);
}

// .text:0x00014CA0 size:0x318


static inline s32 challengeCaptainIndex(s32 character) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (character == lbl_800FE930[lbl_80361B20.challengeCaptainPage][i]) {
            character = i;
            break;
        }
    }
    return character;
}

void fn_2_14CA0(u8 side, const MenusPlayerInput* input) {
    s32 i;
    s32 character;
    s32 controller;
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        if (g_d_GameSettings._10 == 0 && side != 0) {
            controller = lbl_8034E9A0.controllerIndices[0] == 0;
            lbl_803C6028.unk74[controller] = 1;
        } else {
            controller = lbl_8034E9A0.controllerIndices[side];
            lbl_803C6028.unk74[controller] = 0;
        }
        assignCaptainCursor(side, controller);
        character = fn_8004E62C(controller, input->unk0, input->unk2, input->buttons);
        for (i = 0; i < 12; i++) {
            if (lbl_800FE5D4[i] == character) {
                character = i;
                break;
            }
        }
        lbl_2_bss_F410.selections[side] = character;
    } else {
        lbl_2_bss_F410.selections[0] = challengeCaptainIndex(fn_8004D57C(input->unk0, input->unk2, input->buttons));
    }
}

// .text:0x00014FB8 size:0x118
void fn_2_14FB8(s32 index) {
    s32 values[2];
    s32 i;
    values[0] = lbl_80108EC4[lbl_2_bss_F410.selections[0]];
    values[1] = lbl_80108EC4[lbl_2_bss_F410.selections[1]];
    do {
        values[index] = fn_2_14F8(0, 19);
        for (i = 0; i < 12; i++) {
            if (lbl_80108EC4[i] == values[index]) break;
        }
    } while (i == 12 || values[0] == values[1]);
    lbl_2_bss_F410.selections[index] = i;
}

// .text:0x000150D0 size:0x34
void fn_2_150D0(u8 index) {
    if (lbl_2_bss_100B8.active[index] == 0) {
        lbl_2_bss_100B8.active[index] = 1;
        lbl_2_bss_100B8.counters[index] = 0;
    }
}

// .text:0x00015104 size:0xB8


s32 fn_2_15104(s32 previous, s32 current, u8 index, u8 value) {
    return (u32)__cntlzw(updateCaptainHold(previous, current, index, value)) >> 5;
}

// .text:0x000151BC size:0x450
void fn_2_151BC(u8 side) {
    return;
}

// .text:0x0001560C size:0x484
void fn_2_1560C(u8 side) {
    return;
}

// .text:0x00015A90 size:0x6C
void fn_2_15A90(s32* value, u8 index, s32 maximum) {
    u16 buttons = lbl_8034E9A0.input[index].buttons;
    if (buttons & 1) {
        --*value;
        if (*value < 0) *value = maximum;
    } else if (buttons & 2) {
        ++*value;
        if (*value > maximum) *value = 0;
    }
}

// .text:0x00015AFC size:0x384
void fn_2_15AFC(s32 pad, u16 buttons, u16 pressed, u16 held) {
    s8 controllers[2];
    s32 character;
    s32 i;
    if (lbl_8034E9A0.controllerIndices[pad] == -1) return;

    if (lbl_803297E0.captainPickerOpen[lbl_803C66B0.padSide[pad]]) {
        if (g_d_GameSettings._10 == 0 && lbl_803C66B0.padSide[0] == 1) {
            controllers[lbl_803C66B0.padSide[pad]] = lbl_803C66B0.padSide[0];
        } else {
            controllers[lbl_803C66B0.padSide[pad]] = lbl_8034E9A0.controllerIndices[lbl_803C66B0.padSide[pad]];
        }
        if ((u32)lbl_803C6028.randomTimer[controllers[lbl_803C66B0.padSide[pad]]] >> 31) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                character = fn_8004E62C(controllers[lbl_803C66B0.padSide[pad]], buttons, pressed, held);
                for (i = 0; i < 12; i++) {
                    if (lbl_800FE5D4[i] == character) {
                        character = i;
                        break;
                    }
                }
                lbl_2_bss_F410.selections[lbl_803C66B0.padSide[pad]] = character;
                fn_800625A4(lbl_803C66B0.padSide[pad], 3);
            } else {
                lbl_2_bss_F410.selections[0] = challengeCaptainIndex(fn_8004D57C(buttons, pressed, held));
                fn_2_12238();
                lbl_803CBBC4.unk0 = 3;
            }
            lbl_803297E0.captainPickerOpen[lbl_803C66B0.padSide[pad]] = 0;
        }
    } else if (lbl_803297E0.captainPickerOpen[lbl_803C66B0.padSide[pad]] == 0) {
        if (pressed & PAD_BUTTON_A) {
            if ((u8)fn_2_35D0(lbl_803C66B0.padSide[pad]) == 0) fn_2_1560C(lbl_803C66B0.padSide[pad]);
        } else if (pressed & PAD_BUTTON_B) {
            if ((u8)fn_2_35D0(lbl_803C66B0.padSide[pad]) == 0) fn_2_151BC(lbl_803C66B0.padSide[pad]);
        } else if (pressed & PAD_TRIGGER_R) {
            if ((u8)fn_2_35D0(lbl_803C66B0.padSide[pad]) == 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                lbl_803297E0.captainPickerOpen[lbl_803C66B0.padSide[pad]] = 1;
            }
        } else if (pressed & PAD_TRIGGER_Z) {
            if ((u8)fn_2_35D0(lbl_803C66B0.padSide[pad]) == 0 && lbl_2_bss_100B8.actionFlags[lbl_803C66B0.padSide[pad]] == 0) {
                lbl_2_bss_F468.flags45[lbl_803C66B0.padSide[pad]] = 1;
                lbl_2_bss_F468.unk4B[lbl_803C66B0.padSide[pad]] = 1;
                lbl_2_bss_F468.unk47[lbl_803C66B0.padSide[pad]] = 0;
                sndFXStartEx(0x1BF, lbl_800EFBA4.unk8, 0x3F, 0);
            }
        }
    }
}

// .text:0x00015E80 size:0x59C
void fn_2_15E80(u8 pad) {
    return;
}

// .text:0x0001641C size:0x44
void fn_2_1641C(void) {
    fn_2_1A88();
    lbl_8034E9A0.unk46FC = 0;
    lbl_8034E9A0.unk46FD = -1;
    lbl_8034E9A0.unk46FE = -1;
    lbl_8034E9A0.unk46FF = -1;
    lbl_8034E9A0.unk4729 = 0;
}

// .text:0x00016460 size:0x204
void fn_2_16460(void) {
    return;
}

// .text:0x00016664 size:0x68
void fn_2_16664(void) {
    hugeAnimStruct* anim = &g_hugeAnimStruct;
    MenusLightMatrixState* state = &lbl_2_bss_10164;
    f32 (*matrix)[4] = state->matrix;
    s32 i = 0;
    do {
        LITXForm(anim->menuLights[i], matrix);
        i++;
    } while (i < 4);
}

// .text:0x000166CC size:0x58
void fn_2_166CC(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    u8 stadium = settings->StadiumID;
    settings->StadiumID = 0;
    fn_8001CB10(&lbl_2_data_1DD4, 4);
    fn_8001CCC8();
    settings->StadiumID = stadium;
}

// .text:0x00016724 size:0x14C
void fn_2_16724(void) {
    Mtx44 projection;
    Vec* position = &lbl_2_data_20EC;
    lbl_2_bss_1010C.position.x = position->x;
    lbl_2_bss_1010C.position.y = position->y;
    lbl_2_bss_1010C.position.z = position->z;
    lbl_2_bss_1010C.target.x = 0.0f;
    lbl_2_bss_1010C.target.y = 0.0f;
    lbl_2_bss_1010C.target.z = 10.0f;
    C_MTXFrustum(projection, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(projection, GX_PERSPECTIVE);
    fn_800B806C(0, -240.0f, 240.0f, -320.0f, 320.0f, -512.0f, -1.0f, 1280.0f);
    lbl_2_bss_1010C.flags = 0;
    lbl_2_bss_1010C.value = 0.0f;
    lbl_2_bss_1010C.state = 0;
    lbl_2_bss_1010C.step = 0;
}
