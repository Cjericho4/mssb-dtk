#include "menus/gap_71EC4.h"
extern void (*lbl_2_data_2A2EC[])(Rep0B08Obj*);
extern void fn_800625A4(s32 index, s32 command); /* gap_80062578.h; header clashes here (lbl_803C66B0 view) */

extern void (*lbl_2_data_2A1E8[])(Rep0B08Obj*);
#include "UnknownHeaders.h"
#include "musyx/musyx.h"
#include "menus/gap_D08.h"
#include "menus/gap_16870.h"
#include "menus/rep_0568.h"
#include "menus/rep_10C0.h"
#include "menus/rep_0438.h"

extern MenusSceneScript lbl_2_data_2AF4C;
extern MenusSceneScript lbl_2_data_2DC8C;
extern u8 lbl_2_data_2DC84[];
extern MenusSceneScript lbl_2_data_2B4DC;
extern MenusSceneScript lbl_2_data_2AADC;
extern MenusSceneScript lbl_2_data_2D33C;
extern s32 lbl_2_bss_A840;
extern s8 lbl_2_data_2E2EC[]; /* -1 closes the option prompt */
#include "menus/gap_8782C.h"
#include "game/rep_3448.h"
#include "static/UnknownHomes_Static.h"
extern void fn_800363D8(DrawingSceneStruct* scene, s32 index, s32 enabled, s32 value, s32 order);

extern void fn_80053FE8(void);
extern u8 lbl_800FE5D4[12];
extern u8 lbl_800FE930[][6];
extern u8 fn_80067B40(u8 side, u8 charID, u8 value);
extern s32 fn_80036214(DrawingSceneStruct* scene, s32 pane, s32 list, s32 index);
extern void fn_80051D00(void);
extern s32 fn_80042DA8(DrawingSceneStruct* scene, s32 index, s32 value);
extern void fn_8004E2EC(void);
extern void fn_8004F964(void);
extern void fn_800626EC(s32);
extern void fn_80062674(s32);
#include "menus/gap_1254.h"

static inline Struct_80371C30_Inner* menuPane(DrawingSceneStruct* scene, s32 index) {
    return lbl_80371C30[scene->unkIndex + index].obj;
}

static inline Struct_80371C30_Inner* lineupSidePane(DrawingSceneStruct* scene, s32 side, s32 offset) {
    return lbl_80371C30[side + (scene->unkIndex + offset)].obj;
}

static inline void drawRosterRating(DrawingSceneStruct* scene, s32 side, s32 rating, u8 stat) {
    s32 texture;
    lineupSidePane(scene, side, 0x97)->flags |= 2;
    lineupSidePane(scene, side, 0x97)->field_0x5C = 0;
    lineupSidePane(scene, side, 0x97)->field_0x68 = 1;
    lbl_80371C30[((scene->unkIndex + 0x9B) + stat) + side * 4].obj->field_0x5C = (rating - 1) << 16;
    texture = fn_80036214(scene, 0xAB, 0, (rating + 1) / 2 - 1);
    lbl_80371C30[((scene->unkIndex + 0xA3) + stat) + side * 4].obj->field_0x5C = (rating - 1) << 16;
    lbl_80371C30[((scene->unkIndex + 0xA3) + stat) + side * 4].obj->field_0x58 = texture;
}

static inline void menuSetTransition(u8 mode) {
    lbl_8034E978.state = mode;
    lbl_8034E978.previous = lbl_8034E978.current;
    lbl_8034E978.current = lbl_800FEF70.entries[mode].next;
}

// .text:0x00071EC4 size:0x38
void fn_2_71EC4(Rep0B08Obj* obj) {
    lbl_2_data_2A1E8[obj->state](obj);
}

// .text:0x00071EFC size:0x24
void fn_2_71EFC(Rep0B08Obj* obj) {
    Rep0B08Obj* target = &lbl_2_bss_1A8248->rep0B08Objects[obj->index];
    target->unkC0 = 0;
}

// .text:0x00071F20 size:0x40
void fn_2_71F20(Rep0B08Obj* obj) {
    obj->callback = lbl_2_data_2A2EC[obj->variant];
    obj->callback(obj);
}

// .text:0x00071F60 size:0xD8
void fn_2_71F60(void) {
    s32 i;
    if (lbl_2_bss_1A8248->unk44F2 == 1 || lbl_2_bss_1A8248->unk44F2 == 2 || lbl_2_bss_1A8248->unk44F2 == 3) return;
    for (i = 0; i < 8; i++) {
        Rep0B08Obj* obj = &lbl_2_bss_1A8248->rep0B08Objects[i];
        obj->callback = lbl_2_data_2A2EC[obj->variant];
        obj->callback(obj);
    }
    if (lbl_2_bss_1A824C->flag1972BC) {
        lbl_2_bss_1A824C->flag1972BC = 0;
        fn_800B0A14_removeQueue();
    }
}

// .text:0x00072038 size:0x1C
void fn_2_72038(s32 index, s16 value) {
    Rep0B08Obj* obj = &lbl_2_bss_1A8248->rep0B08Objects[index];
    obj->unkB4 = value;
}

// .text:0x00072054 size:0x28
void fn_2_72054(s32 index, u8 variant) {
    Rep0B08Obj* obj = &lbl_2_bss_1A8248->rep0B08Objects[index];
    obj->variant = variant;
    obj->state = 0;
}

// .text:0x0007207C size:0x518
void fn_2_7207C(void) {
    return;
}

// .text:0x00072594 size:0x9C
void fn_2_72594(void) {
    DrawingSceneStruct* scene;
    s32 i;
    fn_80034E20(scene = lbl_803CC1B8, &lbl_2_data_2AADC);
    i = 0;
    do {
        fn_800363D8(scene, i + 7, 1, 50, 3 - i);
        i++;
    } while (i < 4);
    fn_800363D8(scene, 2, 1, 53, 0);
    lbl_803CC1B8->unk_00 = fn_2_7207C;
}

// .text:0x00072630 size:0x2C
void fn_2_72630(void) {
    fn_800B0A5C_insertQueue(fn_2_72594, 0x3000);
}

// .text:0x0007265C size:0x1B8
/* Open the select-grid scene. Challenge mode queues its two extra scenes once.
 * The 54-byte flag scan chooses transition 1 (none set) or 2 (some set);
 * challenge always uses transition 0x13. This does not select a texture:
 * fn_80051D00 is the queued DOL grid-scene initializer. */
void fn_2_7265C(void) {
    GameInitVariables* settings;
    s32 i;
    s32 transition;
    s32 any = 0;
    settings = &g_d_GameSettings;
    if (settings->GameModeSelected == 5 && lbl_803C5EA4.rosterSceneQueued == 0) {
        lbl_803C5EA4.rosterSceneQueued = 1;
        fn_800B0A5C_insertQueue(fn_80053FE8, 0x3000);
        fn_800B0A5C_insertQueue(fn_2_82DE8, 0x3000);
    }
    for (i = 0; i < 54; i++) {
        if (lbl_80361B20.characterFlags[i] != 0) {
            any = 1;
            break;
        }
    }
    if (settings->GameModeSelected != 5) {
        if (any) transition = 2;
        else transition = 1;
    } else transition = 0x13;
    lbl_8034E978.state = transition;
    lbl_8034E978.previous = lbl_8034E978.current;
    lbl_8034E978.current = lbl_800FEF70.entries[transition].next;
    fn_800B0A5C_insertQueue(fn_80051D00, 0x3000);
}

// .text:0x00072814 size:0xAC
void fn_2_72814(DrawingSceneStruct* scene) {
    s32 first;
    if ((u32)__cntlzw(1 - lbl_803CBBC4.unk3) >> 5) {
        first = !!fn_80042DA8(scene, 0, 0);
        if (first + !!fn_80042DA8(scene, 1, 0) == 2) {
            lbl_803CBBC4.unk3 = 0;
            lbl_803CBBC4.unk2 = 0;
            lbl_803CBBC4.unk0 = 0;
            lbl_803CBBC4.unk4 = 1;
        }
    }
}

// .text:0x000728C0 size:0x7C
void fn_2_728C0(DrawingSceneStruct* scene) {
    if ((u32)__cntlzw(lbl_803CBBC4.unk2) >> 5) {
        lbl_80371C30[scene->unkIndex].obj->field_0x5C = 0x190000;
        lbl_80371C30[scene->unkIndex].obj->field_0x68 = 4;
        lbl_80371C30[scene->unkIndex + 1].obj->field_0x5C = 0x190000;
        lbl_80371C30[scene->unkIndex + 1].obj->field_0x68 = 4;
        lbl_803CBBC4.unk2 = 1;
        lbl_803CBBC4.unk3 = 1;
    }
}

// .text:0x0007293C size:0xA4
void fn_2_7293C(DrawingSceneStruct* scene) {
    s32 first;
    if ((u32)__cntlzw(1 - lbl_803CBBC4.unk3) >> 5) {
        first = !!fn_80042DA8(scene, 0, 25);
        if (first + !!fn_80042DA8(scene, 1, 25) == 2) {
            lbl_803CBBC4.unk3 = 0;
            lbl_803CBBC4.unk2 = 0;
            lbl_803CBBC4.unk0 = 0;
        }
    }
}

// .text:0x000729E0 size:0x78
void fn_2_729E0(DrawingSceneStruct* scene) {
    if ((u32)__cntlzw(lbl_803CBBC4.unk2) >> 5) {
        lbl_80371C30[scene->unkIndex].obj->field_0x5C = 0x190000;
        lbl_80371C30[scene->unkIndex].obj->field_0x68 = 1;
        lbl_80371C30[scene->unkIndex + 1].obj->field_0x5C = 0x190000;
        lbl_80371C30[scene->unkIndex + 1].obj->field_0x68 = 1;
        lbl_803CBBC4.unk2 = 1;
        lbl_803CBBC4.unk3 = 1;
    }
}

// .text:0x00072A58 size:0x30
void fn_2_72A58(void) {
    if ((u32)__cntlzw(1 - lbl_803CBBC4.unk3) >> 5) {
        lbl_803CBBC4.unk3 = 0;
        lbl_803CBBC4.unk2 = 0;
        lbl_803CBBC4.unk0 = 0;
    }
}

// .text:0x00072A88 size:0x22C
void fn_2_72A88(void) {
    return;
}

// .text:0x00072CB4 size:0xAC
void fn_2_72CB4(DrawingSceneStruct* scene) {
    s32 first;
    if ((u32)__cntlzw(1 - lbl_803CBBC4.unk3) >> 5) {
        first = !!fn_80042DA8(scene, 0, 0);
        if (first + !!fn_80042DA8(scene, 1, 0) == 2) {
            lbl_803CBBC4.unk3 = 0;
            lbl_803CBBC4.unk2 = 0;
            lbl_803CBBC4.unk0 = 0;
            lbl_803CBBC4.unk4 = 1;
        }
    }
}

// .text:0x00072D60 size:0x7C
void fn_2_72D60(DrawingSceneStruct* scene) {
    if ((u32)__cntlzw(lbl_803CBBC4.unk2) >> 5) {
        lbl_80371C30[scene->unkIndex].obj->field_0x5C = 0x190000;
        lbl_80371C30[scene->unkIndex].obj->field_0x68 = 4;
        lbl_80371C30[scene->unkIndex + 1].obj->field_0x5C = 0x190000;
        lbl_80371C30[scene->unkIndex + 1].obj->field_0x68 = 4;
        lbl_803CBBC4.unk2 = 1;
        lbl_803CBBC4.unk3 = 1;
    }
}

// .text:0x00072DDC size:0x78
void fn_2_72DDC(DrawingSceneStruct* scene) {
    s32 first;
    if ((u32)__cntlzw(1 - lbl_803CBBC4.unk3) >> 5) {
        first = !!fn_80042DA8(scene, 0, 25);
        if (first == 1) {
            lbl_803CBBC4.unk3 = 0;
            lbl_803CBBC4.unk2 = 0;
            lbl_803CBBC4.unk0 = 0;
        }
    }
}

// .text:0x00072E54 size:0x1D4
void fn_2_72E54(void) {
    return;
}

// .text:0x00073028 size:0x4
void fn_2_73028(void) {
    return;
}

// .text:0x0007302C size:0x60
/* Find the active character on this Challenge captain page. */
s32 fn_2_7302C(void) {
    s32 i;
    for (i = 0; i < (lbl_80361B20.challengeCaptainPage ? 6 : 5); i++) {
        if (lbl_8034E9A0.players[0] == lbl_800FE930[lbl_80361B20.challengeCaptainPage][i]) {
            break;
        }
    }
    return i;
}

// .text:0x0007308C size:0x6CC
void fn_2_7308C(void) {
    return;
}

// .text:0x00073758 size:0x170
/* Open the first team's roster display and assign the eight non-captain portraits. */
void fn_2_73758(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    s32 slot;
    fn_80034E20(scene, &lbl_2_data_2AF4C);
    for (slot = 1; slot < 9; slot++) {
        lbl_80371C30[slot + (scene->unkIndex + 3)].obj->field_0x5C = lbl_803C6724.teams[0][slot] << 16;
    }
    lbl_803CBCD8.unk5 = 0;
    lbl_803CC1B8->unk_00 = fn_2_7308C;
}

// .text:0x000738C8 size:0xCC
void fn_2_738C8(void) {
    if (lbl_803CBBCC->previousSelection == 5) fn_800B0A5C_insertQueue(fn_80053FE8, 0);
    if (g_d_GameSettings.GameModeSelected == 5) {
        menuSetTransition(13);
        fn_800B0A5C_insertQueue(fn_8004E2EC, 0x3000);
    } else {
        menuSetTransition(0);
        fn_800B0A5C_insertQueue(fn_8004F964, 0x3000);
    }
}

// .text:0x00073994 size:0x1C0
void fn_2_73994(void) {
    return;
}

// .text:0x00073B54 size:0x40
s32 fn_2_73B54(s32 value) {
    extern s32 lbl_2_bss_A840;
    if (lbl_2_bss_A840 == 0 && value == 6) return 4;
    if (lbl_2_bss_A840 == 6 && value == 0) return 1;
    return 1;
}

// .text:0x00073B94 size:0x5C
s32 fn_2_73B94(s32 value) {
    extern s32 lbl_2_bss_A840;
    if (lbl_2_bss_A840 == 0 && value == 6) return 0x2D;
    if (lbl_2_bss_A840 == 6 && value == 0) return 0xE;
    if (lbl_2_bss_A840 <= value) return 0x1D;
    if (lbl_2_bss_A840 > value) return 0x2C;
}

// .text:0x00073BF0 size:0xCC
/* Choose the transition frame when moving between the seven menu entries. */
s32 fn_2_73BF0(s32 value) {
    extern s32 lbl_2_bss_A840;
    s32 frame;

    if (lbl_2_bss_A840 == 0 && value == 6) {
        if (lbl_8034E9A0.unk4752) frame = 54;
        else frame = 54;
    } else if (lbl_2_bss_A840 == 6 && value == 0) {
        if (lbl_8034E9A0.unk4752) frame = 8;
        else frame = 0;
    } else if (lbl_2_bss_A840 <= value) {
        if (lbl_8034E9A0.unk4752) frame = 23;
        else frame = 15;
    } else if (lbl_2_bss_A840 > value) {
        if (lbl_8034E9A0.unk4752) frame = 38;
        else frame = 30;
    }
    return frame;
}

// .text:0x00073CBC size:0x240
void fn_2_73CBC(struct DrawingSceneStruct* scene) {
    extern s32 lbl_2_bss_A844;
    s32 frame, i, ready, total;
    s32 mode = lbl_2_bss_F410.mainMode;
    if ((u32)__cntlzw(1 - lbl_803C66B0.state) >> 5) {
        ready = 0;
        total = 0;
        if (lbl_8034E9A0._pad474C[5] == 0) {
            for (i = 0; i < 7; i++) {
                if (lbl_2_bss_A840 == 0 && mode == 6) frame = 45;
                else if (lbl_2_bss_A840 == 6 && mode == 0) frame = 14;
                else if (lbl_2_bss_A840 <= mode) frame = 29;
                else if (lbl_2_bss_A840 > mode) frame = 44;
                if (lbl_2_bss_F410.mainMode == i) {
                    total++;
                    ready += !!fn_80042DA8(scene, i + 3, frame);
                }
                if (lbl_2_bss_A840 == 0 && mode == 6 && i == lbl_2_bss_A840) {
                    total++;
                    ready += !!fn_80042DA8(scene, i + 3, 0);
                } else if (lbl_2_bss_A840 == 6 && mode == 0 && i == lbl_2_bss_A840) {
                    total++;
                    ready += !!fn_80042DA8(scene, i + 3, 54);
                }
            }
            total++;
            ready += !!fn_80042DA8(scene, mode + 0x11, 14);
            total++;
            ready += !!fn_80042DA8(scene, 0x20, 10);
        }
        if (ready == total) {
            if (lbl_8034E9A0._pad474C[5]) lbl_2_bss_A844 = lbl_2_bss_A840;
            lbl_2_bss_A840 = mode;
            lbl_8034E9A0.unk4752 = 0;
            if (lbl_8034E9A0._pad474C[5] == 0) fn_80062674(0);
            lbl_803C66B0.state = 2;
            fn_800625A4(0, 0x57);
        }
    }
}

// .text:0x00073EFC size:0x5CC
void fn_2_73EFC(void) {
    return;
}

// .text:0x000744C8 size:0x50
void fn_2_744C8(void) {
    MenusInputFlags* input = &lbl_803C66B0;
    if ((u32)__cntlzw(1 - input->state) >> 5) {
        fn_80062674(0);
        input->state = 2;
    }
}

// .text:0x00074518 size:0x4C
void fn_2_74518(void) {
    MenusInputFlags* input = &lbl_803C66B0;
    if ((u32)__cntlzw(input->state) >> 5) {
        fn_800626EC(0);
        input->state = 1;
    }
}

// .text:0x00074564 size:0xD8
void fn_2_74564(DrawingSceneStruct* scene) {
    s32 i, total, count;
    s32 selected = lbl_2_bss_F410.unk0;
    if ((u32)__cntlzw(1 - lbl_803C66B0.state) >> 5) {
        total = 0;
        count = 0;
        for (i = 0; i < 7; i++) {
            if (selected == i) {
                count++;
                total += fn_80042DA8(scene, i + 3, 14) != 0;
            }
        }
        total += fn_80042DA8(scene, 32, 10) != 0;
        if (total == count + 1) {
            fn_80062674(0);
            lbl_803C66B0.state = 2;
            fn_800625A4(0, 87);
        }
    }
}

// .text:0x0007463C size:0x1C0
void fn_2_7463C(struct DrawingSceneStruct* scene) {
    s32 selected = lbl_2_bss_F410.unk0;
    s32 i;
    if ((u32)__cntlzw(lbl_803C66B0.state) >> 5) {
        for (i = 0; i < 7; i++) {
            if (selected == i) {
                lbl_80371C30[i + (scene->unkIndex + 3)].obj->flags |= 2;
                lbl_80371C30[i + (scene->unkIndex + 3)].obj->field_0x5C = 0;
                lbl_80371C30[i + (scene->unkIndex + 3)].obj->field_0x68 = 1;
                lbl_80371C30[i + (scene->unkIndex + 24)].obj->field_0x5C = 0;
                lbl_80371C30[i + (scene->unkIndex + 24)].obj->field_0x68 = 1;
            } else {
                lbl_80371C30[i + (scene->unkIndex + 24)].obj->field_0x5C = 0;
                lbl_80371C30[i + (scene->unkIndex + 24)].obj->field_0x68 = 0;
                lbl_80371C30[i + (scene->unkIndex + 3)].obj->flags &= ~2;
            }
        }
        if (lbl_8037169C._10 != 0) changeScene(1, 6);
        lbl_80371C30[scene->unkIndex + 32].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + 32].obj->field_0x68 = 1;
        fn_800626EC(0);
        lbl_803C66B0.state = 1;
    }
}

// .text:0x000747FC size:0x4DC
void fn_2_747FC(void) {
    return;
}

// .text:0x00074CD8 size:0xB4
void fn_2_74CD8(void) {
    DrawingSceneStruct* scene;
    s32 i;
    fn_80034E20(scene = lbl_803CC1B8, &lbl_2_data_2D33C);
    i = 0;
    do {
        fn_800363D8(scene, i + 24, 1, 54, i);
        i++;
    } while (i < 7);
    fn_800363D8(scene, 32, 1, 50, 0);
    lbl_2_bss_A840 = lbl_2_bss_F410.unk0;
    lbl_803CC1B8->unk_00 = fn_2_747FC;
}

// .text:0x00074D8C size:0x2C
void fn_2_74D8C(void) {
    fn_800B0A5C_insertQueue(fn_2_74CD8, 0x1000);
}

// .text:0x00074DB8 size:0x5C
s32 fn_2_74DB8(s32 value) {
    switch (value) {
    case 13:
    case 16:
    case 20:
    case 22:
    case 25:
    case 34:
    case 42:
    case 50:
    case 52:
        return 1;
    case 21:
    case 24:
    case 29:
    case 33:
    case 44:
    case 51:
    case 53:
        return 2;
    case 23:
    case 30:
    case 36:
    case 45:
        return 3;
    case 12:
    case 26:
    case 27:
    case 31:
    case 35:
    case 43:
    case 46:
    case 49:
        return 4;
    case 32:
        return 5;
    case 47:
        return 6;
    default: return 0;
    }
}

// .text:0x00074E14 size:0x12C
void fn_2_74E14(struct DrawingSceneStruct* scene, s32 side, s32 rating, u8 stat) {
    drawRosterRating(scene, side, rating, stat);
}

// .text:0x00074F40 size:0xC18
/* Refresh the roster/captain stat panel. Pane 0xB0+side is a charID-keyed
 * name animation (resource slot 1, layout 0x82); 0xAE+side is a hard-coded
 * colour label. Neither lookup uses uniqueIdx. Stat bars use the displayed
 * ratings at CharacterStats +0x37..0x3A, not the gameplay simulation values.
 * The roster cursor is an order value, so search order[] before reading teams[].
 * Retail assumes every ordinary cursor has an order[] entry. */
void fn_2_74F40(DrawingSceneStruct* scene, s32 index) {
    s32 charID;
    s32 i;
    s32 pitching, running, batting, fielding;
    s32 colour;
    u32 texture;
    MenusCharacterStats* stats;
    if (lbl_803CBBCC->selection == 9 || lbl_803C66B0.flags5D[index] == 0xB) {
        if (g_d_GameSettings.GameModeSelected != 5)
            charID = lbl_800FE5D4[lbl_2_bss_F410.selections[index]];
        else
            charID = lbl_800FE930[lbl_80361B20.challengeCaptainPage][lbl_2_bss_F410.selections[0]];
        stats = &lbl_8034E9A0.stats[charID / 9][charID % 9];
        pitching = stats->pitchingDisplay;
        running = stats->runningDisplay;
        batting = stats->battingDisplay;
        fielding = stats->fieldingDisplay;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x68 = 1;
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9C].obj->field_0x5C = (pitching - 1) << 16;
            texture = fn_80036214(scene, 0xAB, 0, (pitching + 1) / 2 - 1);
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9C + 8].obj->field_0x5C = (pitching - 1) << 16;
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9C + 8].obj->field_0x58 = texture;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x68 = 1;
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9E].obj->field_0x5C = (running - 1) << 16;
            texture = fn_80036214(scene, 0xAB, 0, (running + 1) / 2 - 1);
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9E + 8].obj->field_0x5C = (running - 1) << 16;
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9E + 8].obj->field_0x58 = texture;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x68 = 1;
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9B].obj->field_0x5C = (batting - 1) << 16;
            texture = fn_80036214(scene, 0xAB, 0, (batting + 1) / 2 - 1);
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9B + 8].obj->field_0x5C = (batting - 1) << 16;
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9B + 8].obj->field_0x58 = texture;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x68 = 1;
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9D].obj->field_0x5C = (fielding - 1) << 16;
            texture = fn_80036214(scene, 0xAB, 0, (fielding + 1) / 2 - 1);
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9D + 8].obj->field_0x5C = (fielding - 1) << 16;
            lbl_80371C30[scene->unkIndex + index * 4 + 0x9D + 8].obj->field_0x58 = texture;
        lbl_80371C30[scene->unkIndex + index + 0xAE].obj->flags &= ~2;
        return;
    }
    if (lbl_2_bss_F468.flags41[index]) {
        charID = lbl_2_bss_F410.gridPick[index];
        lbl_80371C30[scene->unkIndex + index + 0xB2].obj->flags &= ~2;
    } else if (lbl_2_bss_F468.cursor[index] != 9 && lbl_2_bss_F468.cursor[index] != 10) {
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.order[index][i] == (s8)lbl_2_bss_F468.cursor[index])
                charID = lbl_803C6724.teams[index][i];
        }
    } else charID = -1;
    if (charID != -1 && fn_80067B40(0, (u8)charID, 2) && g_d_GameSettings.GameModeSelected != 5) {
        lbl_80371C30[scene->unkIndex + index + 0xB2].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + index + 0xB2].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + index + 0xB2].obj->field_0x68 = 1;
        switch (charID) {
        case 13: case 16: case 20: case 22: case 25: case 34: case 42: case 50: case 52: colour = 1; break;
        case 21: case 24: case 29: case 33: case 44: case 51: case 53: colour = 2; break;
        case 23: case 30: case 36: case 45: colour = 3; break;
        case 12: case 26: case 27: case 31: case 35: case 43: case 46: case 49: colour = 4; break;
        case 32: colour = 5; break;
        case 47: colour = 6; break;
        default: colour = 0; break;
        }
        lbl_80371C30[scene->unkIndex + index + 0xAE].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + index + 0xAE].obj->field_0x5C = colour << 16;
    } else {
        lbl_80371C30[scene->unkIndex + index + 0xB2].obj->flags &= ~2;
        if (lbl_2_bss_F468.cursor[index] != 9 && lbl_2_bss_F468.cursor[index] != 10) {
            lbl_80371C30[scene->unkIndex + index + 0xAE].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + index + 0xAE].obj->field_0x5C = 0;
        }
    }
    lbl_80371C30[scene->unkIndex + index + 0xAC].obj->flags |= 2;
    if (charID >= 0 && charID < 54) {
        stats = &lbl_8034E9A0.stats[charID / 9][charID % 9];
        pitching = stats->pitchingDisplay;
        running = stats->runningDisplay;
        batting = stats->battingDisplay;
        fielding = stats->fieldingDisplay;
        lbl_80371C30[scene->unkIndex + index + 0xB0].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + index + 0xB0].obj->field_0x5C = charID << 16;
        lbl_80371C30[scene->unkIndex + index + 0xAC].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + index + 0xAC].obj->field_0x68 = 1;
    } else {
        lbl_80371C30[scene->unkIndex + index + 0xB0].obj->flags &= ~2;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->flags &= ~2;
        return;
    }
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x68 = 1;
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9C].obj->field_0x5C = (pitching - 1) << 16;
        texture = fn_80036214(scene, 0xAB, 0, (pitching + 1) / 2 - 1);
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9C + 8].obj->field_0x5C = (pitching - 1) << 16;
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9C + 8].obj->field_0x58 = texture;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x68 = 1;
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9E].obj->field_0x5C = (running - 1) << 16;
        texture = fn_80036214(scene, 0xAB, 0, (running + 1) / 2 - 1);
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9E + 8].obj->field_0x5C = (running - 1) << 16;
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9E + 8].obj->field_0x58 = texture;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x68 = 1;
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9B].obj->field_0x5C = (batting - 1) << 16;
        texture = fn_80036214(scene, 0xAB, 0, (batting + 1) / 2 - 1);
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9B + 8].obj->field_0x5C = (batting - 1) << 16;
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9B + 8].obj->field_0x58 = texture;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + index + 0x97].obj->field_0x68 = 1;
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9D].obj->field_0x5C = (fielding - 1) << 16;
        texture = fn_80036214(scene, 0xAB, 0, (fielding + 1) / 2 - 1);
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9D + 8].obj->field_0x5C = (fielding - 1) << 16;
        lbl_80371C30[scene->unkIndex + index * 4 + 0x9D + 8].obj->field_0x58 = texture;
}

// .text:0x00075B58 size:0x8C
void fn_2_75B58(void) {
    return;
}

// .text:0x00075BE4 size:0x4B4
/* Refresh the five team-chemistry stars after a pick. Average only nonzero
 * selectionFlags for non-captains; this does not load portraits or names. */
void fn_2_75BE4(struct DrawingSceneStruct* scene, s32 side) {
    s32 i, sum, average, count, stars;
    sum = 0;
    average = 0;
    count = 0;
    stars = 0;
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.selectionFlags[side][i] && lbl_803C6724.teams[side][i] != lbl_8034E9A0.players[side]) {
            sum += lbl_803C6724.selectionFlags[side][i];
            count++;
        }
    }
    if (count) average = sum / count;
    if (average >= 70) stars = 5;
    else if (average <= 69 && average >= 55) stars = 4;
    else if (average <= 54 && average >= 35) stars = 3;
    else if (average <= 34 && average >= 15) stars = 2;
    else if (average <= 14 && average > 0) stars = 1;
    lbl_8034E9A0.chemistryStars[side] = stars;
    for (i = 0; i < 5; i++) {
        if ((lbl_80371C30[((scene->unkIndex + 0x6E) + i) + side * 5].obj->field_0x5C >> 16) == 30) lbl_80371C30[((scene->unkIndex + 0x6E) + i) + side * 5].obj->field_0x68 = 1;
    }
    for (i = 0; i < stars; i++) {
        lbl_80371C30[((scene->unkIndex + 0x6E) + i) + side * 5].obj->field_0x5C = 0;
        lbl_80371C30[((scene->unkIndex + 0x6E) + i) + side * 5].obj->field_0x68 = 1;
    }
}

// .text:0x00076098 size:0x4
void fn_2_76098(void) {
    return;
}

// .text:0x0007609C size:0x30
void fn_2_7609C(s32 unused, u8 mode, u8 flag) {
    if (flag == 0) fn_2_8794(mode, 0);
}

// .text:0x000760CC size:0x240
void fn_2_760CC(DrawingSceneStruct* scene) {
    extern u8 lbl_2_data_2B3A4[];
    s32 current, previous, currentStar, previousStar;
    current = lbl_800FE930[lbl_80361B20.challengeCaptainPage][lbl_2_bss_F410.selections[0]];
    previous = lbl_800FE930[lbl_80361B20.challengeCaptainPage][lbl_803C6724.captainTableIndex[0]];
    currentStar = lbl_8034E9A0.stats[current / 9][current % 9].captainStar;
    previousStar = lbl_8034E9A0.stats[previous / 9][previous % 9].captainStar;
    menuPane(scene, 0x82)->field_0x5C = lbl_2_data_2B3A4[currentStar] << 16;
    fn_800363D8(scene, 0x89, 1, 3, lbl_2_data_2B3A4[currentStar]);
    fn_800363D8(scene, 0x8B, 1, 3, lbl_2_data_2B3A4[previousStar]);
    menuPane(scene, 0x7E)->field_0x5C = lbl_2_data_2B3A4[currentStar] << 16;
    menuPane(scene, 0x80)->field_0x5C = 0;
    menuPane(scene, 0x89)->field_0x5C = 0;
    menuPane(scene, 0x8B)->field_0x5C = 0xA0000;
    menuPane(scene, 0x78)->field_0x5C = 0;
    menuPane(scene, 0x7C)->field_0x5C = 0;
    menuPane(scene, 0x80)->field_0x68 = 1;
    menuPane(scene, 0x89)->field_0x68 = 1;
    menuPane(scene, 0x8B)->field_0x68 = 4;
    menuPane(scene, 0x78)->field_0x68 = 1;
    menuPane(scene, 0x7C)->field_0x68 = 1;
}

// .text:0x0007630C size:0x340
void fn_2_7630C(struct DrawingSceneStruct* scene, u8 pad) {
    extern u8 lbl_2_data_2B3A4[];
    u8 side;
    s32 current, previous, currentStar, previousStar;
    if (g_d_GameSettings._10 == 0) {
        side = lbl_803C66B0.padSide[0];
    } else {
        side = lbl_803C66B0.padSide[pad];
    }
    current = lbl_800FE5D4[lbl_2_bss_F410.selections[side]];
    previous = lbl_800FE5D4[lbl_803C6724.captainTableIndex[side]];
    currentStar = lbl_8034E9A0.stats[current / 9][current % 9].captainStar;
    previousStar = lbl_8034E9A0.stats[previous / 9][previous % 9].captainStar;
    lineupSidePane(scene, side, 0x82)->field_0x5C = lbl_2_data_2B3A4[currentStar] << 16;
    lineupSidePane(scene, side, 0x85)->field_0x5C = 10 << 16;
    lineupSidePane(scene, side, 0x87)->field_0x5C = 10 << 16;
    lineupSidePane(scene, side, 0x85)->field_0x68 = 0;
    lineupSidePane(scene, side, 0x87)->field_0x68 = 0;
    fn_800363D8(scene, side + 0x89, 1, 3, lbl_2_data_2B3A4[currentStar]);
    fn_800363D8(scene, side + 0x8B, 1, 3, lbl_2_data_2B3A4[previousStar]);
    lineupSidePane(scene, side, 0x7E)->field_0x5C = lbl_2_data_2B3A4[currentStar] << 16;
    lineupSidePane(scene, side, 0x1A)->flags |= 2;
    lineupSidePane(scene, side, 0x1A)->field_0x68 = 1;
    lineupSidePane(scene, side, 0x80)->field_0x5C = 0;
    lineupSidePane(scene, side, 0x89)->field_0x5C = 0;
    lineupSidePane(scene, side, 0x8B)->field_0x5C = 10 << 16;
    lineupSidePane(scene, side, 0x78)->field_0x5C = 0;
    lineupSidePane(scene, side, 0x7C)->field_0x5C = 0;
    lineupSidePane(scene, side, 0x80)->field_0x68 = 1;
    lineupSidePane(scene, side, 0x89)->field_0x68 = 1;
    lineupSidePane(scene, side, 0x8B)->field_0x68 = 4;
    lineupSidePane(scene, side, 0x78)->field_0x68 = 1;
    lineupSidePane(scene, side, 0x7C)->field_0x68 = 1;
}

// .text:0x0007664C size:0x4
void fn_2_7664C(void) {
    return;
}

// .text:0x00076650 size:0x224
void fn_2_76650(void) {
    return;
}

// .text:0x00076874 size:0x57C
void fn_2_76874(DrawingSceneStruct* scene, s32 side) {
    return;
}

// .text:0x00076DF0 size:0x8B0
void fn_2_76DF0(DrawingSceneStruct* scene, s32 side) {
    return;
}

// .text:0x000776A0 size:0x994
/* Per-pad roster scene maintenance (called by fn_2_81628 even when no command
 * is pending). This is the second preview path alongside command0xE:
 * cursor/grid hover changes refresh name/stats, and L's unk50 flag refreshes
 * the charID-keyed mini image at pane0x58+side*9+cursor. The remaining paths
 * animate Start/ready and the Z popup. */
void fn_2_776A0(DrawingSceneStruct* scene, s32 pad) {
    u8 side = lbl_803C66B0.padSide[pad];
    u16 buttons = lbl_8034E9A0.input[pad].unk2;
    s8 captainCursor;
    s32 i;
    s32 slot;
    s32 count;
    if (lbl_803C66B0.unk0 == 2 && lbl_2_bss_F468.flags45[side] == 0) {
        if (lbl_2_bss_F468.flags41[side] == 0) {
            if (lbl_2_bss_F468.prevCursor[side] != lbl_2_bss_F468.cursor[side]) fn_2_74F40(scene, side);
        } else if (lbl_2_bss_F468.previousGridPick[side] != lbl_2_bss_F410.gridPick[side]) fn_2_74F40(scene, side);
    }
    if ((buttons & 0x800) && lbl_803CBBCC->selection == 10) {
        if (lbl_2_bss_F468.startAllowed[side] && g_d_GameSettings.GameModeSelected != 5 &&
            lbl_2_bss_F468.startAnimating[side] == 0) {
            if (lbl_803C66B0.disabled[side]) {
                fn_80062674(side);
                lbl_803C66B0.flags[side] = 2;
            } else {
                if (g_d_GameSettings._10 == 0 && side != 0) lbl_803C66B0.flags5D[side] = 0;
                sndFXStartEx(0x1B8, lbl_800EFBA4.confirmVolume, 0x3F, 0);
            }
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.teams[side][i] == lbl_8034E9A0.players[side]) {
                    captainCursor = lbl_803C6724.order[side][i];
                    break;
                }
            }
            for (i = 0; i < 9; i++) {
                if (i != captainCursor) menuPane(scene, side * 9 + i + 0x34)->field_0x68 = 4;
            }
            menuPane(scene, side * 9 + captainCursor + 0x34)->field_0x68 = 1;
            fn_2_75BE4(scene, side);
            menuPane(scene, side + 0x91)->field_0x68 = 1;
            if (lbl_2_bss_F468.prevCursor[side] == 9) {
                menuPane(scene, side + 0x93)->field_0x68 = 4;
                menuPane(scene, pad + 0x95)->field_0x5C = 0xA0000;
                menuPane(scene, side + 0x95)->field_0x68 = 4;
            } else if (lbl_2_bss_F468.prevCursor[side] == 10) {
                menuPane(scene, side + 0x93)->field_0x68 = 4;
            } else {
                menuPane(scene, side * 9 + lbl_2_bss_F468.prevCursor[side] + 0x46)->field_0x5C = 0xF0000;
                menuPane(scene, side * 9 + lbl_2_bss_F468.prevCursor[side] + 0x46)->field_0x68 = 4;
                menuPane(scene, side + 0x93)->field_0x68 = 4;
            }
            for (i = 0; i < 9; i++) {
                menuPane(scene, side + 0x97)->flags &= ~2;
                menuPane(scene, side + 0xAC)->flags &= ~2;
                menuPane(scene, side * 9 + i + 0x22)->flags &= ~2;
            }
            lbl_2_bss_F468.startAnimating[side] = 1;
        }
    }
    if (lbl_803C66B0.unk0 == 2 && lbl_2_bss_F468.flags45[side] == 0) {
        if (lbl_2_bss_F468.unk50[side]) {
            for (slot = 0; slot < 9; slot++) {
                if (lbl_803C6724.order[side][slot] == lbl_2_bss_F468.cursor[side]) break;
            }
            menuPane(scene, side * 9 + lbl_2_bss_F468.cursor[side] + 0x58)->field_0x5C =
                lbl_803C6724.teams[side][slot] << 16;
            fn_2_74F40(scene, side);
            lbl_2_bss_F468.unk50[side] = 0;
        }
    }
    if (lbl_2_bss_F468.startAnimating[side]) {
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.teams[side][i] == lbl_8034E9A0.players[side]) {
                captainCursor = lbl_803C6724.order[side][i];
                break;
            }
        }
        if (!!fn_80042DA8(scene, side * 9 + captainCursor + 0x34, 20) == 1) {
            lbl_2_bss_F468.startAnimating[side] = 0;
            lbl_2_bss_F468.startAllowed[side] = 0;
        }
    }
    if (lbl_2_bss_F468.unk4B[side]) {
        if (lbl_2_bss_F468.flags45[side]) {
            switch (lbl_2_bss_F468.unk47[side]) {
            case 0: fn_2_76DF0(scene, side); return;
            case 1: fn_2_76874(scene, side); return;
            }
        } else {
            if (lbl_2_bss_F468.unk47[side] == 0) {
                if ((menuPane(scene, side + 0xB4)->field_0x5C >> 16) > 5)
                    menuPane(scene, side + 0xB4)->field_0x5C = 0x50000;
                menuPane(scene, side + 0xB4)->field_0x68 = 4;
                menuPane(scene, side + 0xB6)->field_0x68 = 4;
                menuPane(scene, side + 0xC6)->field_0x68 = 4;
                count = !!fn_80042DA8(scene, side + 0xB4, 0);
                count += !!fn_80042DA8(scene, side + 0xB6, 0);
                count += !!fn_80042DA8(scene, side + 0xC6, 0);
                if (count == 3) lbl_2_bss_F468.unk4B[side] = 0;
            } else {
                if ((menuPane(scene, side + 0xB4)->field_0x5C >> 16) > 5)
                    menuPane(scene, side + 0xB4)->field_0x5C = 0x50000;
                menuPane(scene, side + 0xB4)->field_0x68 = 4;
                menuPane(scene, side + 0xE2)->field_0x68 = 4;
                if (!!fn_80042DA8(scene, side + 0xE2, 0) == 1) lbl_2_bss_F468.unk4B[side] = 0;
            }
            lbl_2_bss_F468.unk49[side] = 0;
        }
    }
}

// .text:0x00078034 size:0x28
void fn_2_78034(s32 unused, s32 index) {
    u8* flag = &lbl_803C66B0.flags[index];
    if ((u32)__cntlzw(*flag) >> 5) {
        *flag = 1;
    }
}

// .text:0x0007805C size:0x310
void fn_2_7805C(void) {
    return;
}

// .text:0x0007836C size:0x754
void fn_2_7836C(void) {
    return;
}

// .text:0x00078AC0 size:0x4B8
void fn_2_78AC0(struct DrawingSceneStruct* scene, s32 side) {
    s32 i, ready;
    s8 held, slot, cursor;
    s32 total;
    held = lbl_2_bss_F468.unk61[side];
    cursor = lbl_2_bss_F468.cursor[side];
    if (held != -1) {
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.order[side][i] == held) slot = i;
        }
    }
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        lineupSidePane(scene, side, 0x0A)->field_0x5C = 15 << 16;
        lineupSidePane(scene, side, 0x0A)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x1E)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x93)->unk64 = 9;
        lineupSidePane(scene, side, 0x89)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x89)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x8D)->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x8D)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x6A)->field_0x68 = 1;
        if (g_d_GameSettings.GameModeSelected != 5) lineupSidePane(scene, side, 0x8F)->unk64 = 7;
        if (held != -1 && held != cursor) {
            lbl_80371C30[side * 9 + (held + (scene->unkIndex + 0x46))].obj->field_0x68 = 4;
            if (lbl_803C6724.teams[side][slot] != -1 && lbl_803C6724.teams[side][slot] != 54) {
                lbl_80371C30[side * 9 + (held + (scene->unkIndex + 0x34))].obj->field_0x5C = 10 << 16;
                lbl_80371C30[side * 9 + (held + (scene->unkIndex + 0x34))].obj->field_0x68 = 1;
            }
        }
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
    if (lbl_803C66B0.flags[side] == 1) {
        ready = 0;
        total = 0;
        total++;
        ready += !!fn_80042DA8(scene, side + 0x89, 5);
        total++;
        ready += !!fn_80042DA8(scene, side + 0x6A, 10);
        if (held != -1 && lbl_2_bss_F468.unk56 == 0 && held != cursor &&
            lbl_803C6724.teams[side][slot] != -1 && lbl_803C6724.teams[side][slot] != 54) {
            total++;
            ready += !!fn_80042DA8(scene, side * 9 + (held + 0x34), 20);
        }
        if (ready == total) {
            lbl_2_bss_F468.unk61[side] = -1;
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
            if (lbl_2_bss_F468.unk65[side]) {
                if (g_d_GameSettings.GameModeSelected == 5) {
                    fn_800625A4(0, 0x13);
                    fn_800625A4(1, 0x13);
                } else if (g_d_GameSettings._10 == 0) {
                    fn_800625A4(side, 0x11);
                } else {
                    fn_800625A4(side, 0x11);
                }
                lbl_2_bss_F468.unk65[side] = 0;
            } else if (lbl_2_bss_F468.unk56) {
                fn_800625A4(side, 0x0B);
            }
        }
    }
}

// .text:0x00078F78 size:0x1B4
void fn_2_78F78(struct DrawingSceneStruct* scene, s32 side) {
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        lineupSidePane(scene, side, 0xA)->flags |= 2;
        lineupSidePane(scene, side, 0xA)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x1E)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x89)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x89)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x8D)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x8D)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x6A)->field_0x68 = 4;
        if (g_d_GameSettings.GameModeSelected != 5) {
            lineupSidePane(scene, side, 0x8F)->unk64 = 8;
            lineupSidePane(scene, side, 0x8F)->field_0x5C = 0;
            lineupSidePane(scene, side, 0x8F)->field_0x68 = 1;
        }
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
    if (lbl_803C66B0.flags[side] == 1) {
        fn_80062674(side);
        lbl_803C66B0.flags[side] = 2;
    }
}

// .text:0x0007912C size:0x268
void fn_2_7912C(void) {
    return;
}

// .text:0x00079394 size:0x2A0
void fn_2_79394(struct DrawingSceneStruct* scene, s32 side) {
    s32 ready, total;
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        if (lbl_2_bss_F468.cursor[side] == 9) {
            lineupSidePane(scene, side, 0x95)->field_0x5C = 0;
            lineupSidePane(scene, side, 0x95)->field_0x68 = 1;
            lineupSidePane(scene, side, 0x91)->field_0x5C = 10 << 16;
            lineupSidePane(scene, side, 0x91)->field_0x68 = 4;
        } else if (lbl_2_bss_F468.cursor[side] == 10) {
            lineupSidePane(scene, side, 0x95)->field_0x5C = 10 << 16;
            lineupSidePane(scene, side, 0x95)->field_0x68 = 4;
            lineupSidePane(scene, side, 0x91)->field_0x5C = 0;
            lineupSidePane(scene, side, 0x91)->field_0x68 = 1;
        }
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
    if (lbl_803C66B0.flags[side] == 1) {
        ready = 0;
        total = 0;
        if (lbl_2_bss_F468.cursor[side] == 9) {
            ready = (lineupSidePane(scene, side, 0x95)->field_0x5C >> 16) >= 10;
            ready += (lineupSidePane(scene, side, 0x91)->field_0x5C >> 16) == 0;
            total = 2;
        } else if (lbl_2_bss_F468.cursor[side] == 10) {
            ready = (lineupSidePane(scene, side, 0x95)->field_0x5C >> 16) == 0;
            ready += (lineupSidePane(scene, side, 0x91)->field_0x5C >> 16) >= 10;
            total = 2;
        }
        if (ready == total) {
            lbl_2_bss_F468.prevCursor[side] = lbl_2_bss_F468.cursor[side];
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
        }
    }
}

// .text:0x00079634 size:0x54
void fn_2_79634(s32 unused, s32 index) {
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[index]) >> 5) {
        fn_80062674(index);
        lbl_803C66B0.flags[index] = 2;
    }
}

// .text:0x00079688 size:0xDC
void fn_2_79688(struct DrawingSceneStruct* scene, s32 side) {
    s32 slot;
    if (lbl_803C66B0.flags[side]) return;
    for (slot = 0; slot < 9; slot++) {
        lbl_80371C30[side * 9 + (scene->unkIndex + 0x46 + slot)].obj->field_0x68 = 4;
    }
    lineupSidePane(scene, side, 0x95)->field_0x5C = 10 << 16;
    lineupSidePane(scene, side, 0x95)->field_0x68 = 1;
}

// .text:0x00079764 size:0x1CC
void fn_2_79764(void) {
    return;
}

// .text:0x00079930 size:0x1F4
void fn_2_79930(struct DrawingSceneStruct* scene, s32 side) {
    s32 i;
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        for (i = 0; i < 9; i++) {
            s32 pos = lbl_803C6724.order[side][i];
            s32 ch = lbl_803C6724.teams[side][i];
            lbl_80371C30[side * 9 + (pos + (scene->unkIndex + 0x34))].obj->flags |= 2;
            lbl_80371C30[side * 9 + (pos + (scene->unkIndex + 0x34))].obj->field_0x5C = 0;
            lbl_80371C30[side * 9 + (pos + (scene->unkIndex + 0x34))].obj->field_0x68 = 1;
            lbl_80371C30[side * 9 + (pos + (scene->unkIndex + 0x58))].obj->field_0x5C = ch << 16;
        }
        fn_2_75BE4(scene, side);
        if (lbl_2_bss_F468.cursor[side] == 9) {
            lbl_80371C30[side + (scene->unkIndex + 0x93)].obj->field_0x5C = 0;
            lbl_80371C30[side + (scene->unkIndex + 0x93)].obj->field_0x68 = 1;
            lbl_80371C30[side + (scene->unkIndex + 0x95)].obj->field_0x5C = 0;
            lbl_80371C30[side + (scene->unkIndex + 0x95)].obj->field_0x68 = 1;
            lbl_80371C30[side + (scene->unkIndex + 0x91)].obj->field_0x5C = 10 << 16;
            lbl_80371C30[side + (scene->unkIndex + 0x91)].obj->field_0x68 = 4;
        }
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
}

// .text:0x00079B24 size:0x1D4
void fn_2_79B24(void) {
    return;
}

// .text:0x00079CF8 size:0x2B4
void fn_2_79CF8(void) {
    return;
}

// .text:0x00079FAC size:0x1E8
void fn_2_79FAC(void) {
    return;
}

// .text:0x0007A194 size:0x2CC
void fn_2_7A194(void) {
    return;
}

// .text:0x0007A460 size:0x158
void fn_2_7A460(DrawingSceneStruct* scene, s32 index) {
    s32 total;
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[index]) >> 5) {
        total=!!fn_80042DA8(scene,index,40);
        total+=!!fn_80042DA8(scene,index+2,40);
        total+=!!fn_80042DA8(scene,index+0x85,30);
        total+=!!fn_80042DA8(scene,index+0x1C,30);
        total+=!!fn_80042DA8(scene,index+0x6A,50);
        if(total==5) {
            lbl_80371C30[12+scene->unkIndex+index].obj->flags &=~2;
            lbl_80371C30[18+scene->unkIndex+index].obj->flags &=~2;
            fn_80062674(index);
            lbl_803C66B0.flags[index]=2;
        }
    }
}

// .text:0x0007A5B8 size:0x190
void fn_2_7A5B8(struct DrawingSceneStruct* scene, s32 side) {
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        lbl_80371C30[scene->unkIndex + side].obj->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 2)->field_0x5C = 20 << 16;
        lbl_80371C30[scene->unkIndex + side].obj->field_0x68 = 1;
        lineupSidePane(scene, side, 2)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x85)->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x85)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x1C)->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x1C)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x6A)->field_0x5C = 30 << 16;
        lineupSidePane(scene, side, 0x6A)->field_0x68 = 1;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE || side == 0) lineupSidePane(scene, side, 0x93)->flags &= ~2;
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
}

// .text:0x0007A748 size:0x290
void fn_2_7A748(struct DrawingSceneStruct* scene, s32 side) {
    s32 ready;
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[side]) >> 5) {
        ready = !!fn_80042DA8(scene, side, 0);
        ready += !!fn_80042DA8(scene, side + 2, 0);
        ready += !!fn_80042DA8(scene, side + 0x85, 0);
        ready += !!fn_80042DA8(scene, side + 0x6A, 0);
        if (ready == 4) {
            lbl_80371C30[scene->unkIndex + side].obj->unk64 = 71;
            lineupSidePane(scene, side, 0x2)->unk64 = 71;
            lineupSidePane(scene, side, 0x97)->unk64 = 120;
            lineupSidePane(scene, side, 0x99)->unk64 = 121;
            (&lbl_80371C30[scene->unkIndex])[0x1C].obj->flags &= ~2;
            (&lbl_80371C30[scene->unkIndex])[0x1D].obj->flags &= ~2;
            (&lbl_80371C30[scene->unkIndex])[0x1E].obj->flags &= ~2;
            (&lbl_80371C30[scene->unkIndex])[0x1F].obj->flags &= ~2;
            (&lbl_80371C30[scene->unkIndex])[0x78].obj->flags |= 2;
            (&lbl_80371C30[scene->unkIndex])[0x79].obj->flags |= 2;
            (&lbl_80371C30[scene->unkIndex])[0x7C].obj->flags |= 2;
            (&lbl_80371C30[scene->unkIndex])[0x7D].obj->flags |= 2;
            (&lbl_80371C30[scene->unkIndex])[0x80].obj->flags |= 2;
            (&lbl_80371C30[scene->unkIndex])[0x81].obj->flags |= 2;
            (&lbl_80371C30[scene->unkIndex])[0xF].obj->field_0x68 = 0;
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
        }
    }
}

// .text:0x0007A9D8 size:0x28C
void fn_2_7A9D8(struct DrawingSceneStruct* scene, s32 side) {
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        lbl_80371C30[scene->unkIndex + side].obj->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x2)->field_0x5C = 20 << 16;
        lbl_80371C30[scene->unkIndex + side].obj->field_0x68 = 4;
        lineupSidePane(scene, side, 0x2)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x4)->field_0x5C = 30 << 16;
        lineupSidePane(scene, side, 0x4)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x85)->field_0x5C = 10 << 16;
        lineupSidePane(scene, side, 0x85)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x89)->field_0x5C = 5 << 16;
        lineupSidePane(scene, side, 0x89)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x6A)->field_0x5C = 10 << 16;
        lineupSidePane(scene, side, 0x6A)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x34)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x93)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x8F)->field_0x68 = 4;
        lineupSidePane(scene, side, 0xB2)->flags &= ~2;
        lineupSidePane(scene, side, 0xAE)->flags &= ~2;
        lineupSidePane(scene, side, 0x97)->flags &= ~2;
        lineupSidePane(scene, side, 0xAC)->flags &= ~2;
        lineupSidePane(scene, side, 0xC)->flags &= ~2;
        lineupSidePane(scene, side, 0x12)->flags &= ~2;
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
}

// .text:0x0007AC64 size:0x1D8
void fn_2_7AC64(void) {
    return;
}

// .text:0x0007AE3C size:0x11BC
void fn_2_7AE3C(void) {
    return;
}

// .text:0x0007BFF8 size:0x1864
void fn_2_7BFF8(void) {
    return;
}

// .text:0x0007D85C size:0x25C
void fn_2_7D85C(void) {
    return;
}

// .text:0x0007DAB8 size:0x6DC
/* UI command 0xE: move roster focus from prevCursor to cursor. The card and
 * controller badge play focus animations; the mini portrait's charID frame is
 * retained. fn_2_74F40 refreshes the hovered character's name and ratings.
 * A picked-up card in swap mode is held at its resting frames. */
void fn_2_7DAB8(DrawingSceneStruct* scene, s32 side) {
    s32 current;
    s32 previous;
    s32 currentSlot;
    s32 previousSlot;
    s32 heldSlot;
    s32 held;
    s32 i;
    s32 base = side * 9;
    if (lbl_803C66B0.flags[side] != 0) return;
    current = lbl_2_bss_F468.cursor[side];
    previous = lbl_2_bss_F468.prevCursor[side];
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.order[side][i] == current) currentSlot = i;
        if (lbl_803C6724.order[side][i] == previous) previousSlot = i;
    }
    if (previous != 9 && previous != 10 && previous < 9) {
        if (previous != lbl_2_bss_F468.unk61[side]) {
            menuPane(scene, base + previous + 0x46)->field_0x5C = 0xF0000;
            menuPane(scene, base + previous + 0x46)->field_0x68 = 4;
            if (lbl_803C6724.teams[side][previousSlot] != -1 && lbl_803C6724.teams[side][previousSlot] != 54) {
                menuPane(scene, base + previous + 0x34)->field_0x5C = 0xA0000;
                menuPane(scene, base + previous + 0x34)->field_0x68 = 1;
            }
        }
        menuPane(scene, base + previous + 0x22)->flags &= ~2;
    }
    if (current != 9 && current != 10 && current < 9 && current != lbl_2_bss_F468.unk61[side]) {
        menuPane(scene, base + current + 0x46)->field_0x5C = 0;
        menuPane(scene, base + current + 0x46)->field_0x68 = 1;
        if (lbl_803C6724.teams[side][currentSlot] != -1 && lbl_803C6724.teams[side][currentSlot] != 54) {
            menuPane(scene, base + current + 0x34)->field_0x5C = 0x140000;
            menuPane(scene, base + current + 0x34)->field_0x68 = 4;
        }
        if (lbl_2_bss_F468.flags41[side] == 0) {
            menuPane(scene, base + current + 0x22)->flags |= 2;
            menuPane(scene, base + current + 0x22)->field_0x68 = 1;
        }
    }
    fn_2_74F40(scene, side);
    if (current == 9) menuPane(scene, side + 0x95)->field_0x68 = 1;
    else if (current == 10) menuPane(scene, side + 0x91)->field_0x68 = 1;
    else {
        if ((menuPane(scene, side + 0x95)->field_0x5C >> 16) > 10) {
            menuPane(scene, side + 0x95)->field_0x5C = 0xA0000;
            menuPane(scene, side + 0x95)->field_0x68 = 4;
        }
        if ((menuPane(scene, side + 0x91)->field_0x5C >> 16) > 10 || previous == 10) {
            menuPane(scene, side + 0x91)->field_0x5C = 0xA0000;
            menuPane(scene, side + 0x91)->field_0x68 = 4;
        }
    }
    if (lbl_2_bss_F468.unk5F[side]) {
        held = lbl_2_bss_F468.unk61[side];
        if (previous == held || current == held) {
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.order[side][i] == held) heldSlot = i;
            }
            lbl_2_bss_F468.unk61[side] = held;
            if (lbl_803C6724.teams[side][heldSlot] != -1 && lbl_803C6724.teams[side][heldSlot] != 54) {
                menuPane(scene, base + held + 0x34)->field_0x5C = 0xA0000;
                menuPane(scene, base + held + 0x34)->field_0x68 = 0;
            }
            menuPane(scene, base + held + 0x46)->field_0x5C = 0xF0000;
            menuPane(scene, base + held + 0x46)->field_0x68 = 0;
            if (current == held) menuPane(scene, base + held + 0x22)->flags |= 2;
        } else menuPane(scene, base + held + 0x22)->flags &= ~2;
    }
    fn_800626EC(side);
    lbl_803C66B0.flags[side] = 1;
}

// .text:0x0007E194 size:0x1EC
void fn_2_7E194(DrawingSceneStruct* scene, s32 side) {
    s32 ready, total, i;
    s8 captainPosition;
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[side]) >> 5) {
        ready = 0;
        total = 0;
        total++;
        ready += !!fn_80042DA8(scene, side + 0x1C, 10);
        total++;
        ready += !!fn_80042DA8(scene, side + 0x6A, 10);
        total++;
        ready += !!fn_80042DA8(scene, side + 0x89, 5);
        if (g_d_GameSettings._10 == 0 && side == 0) {
            /* Retail assumes the opposing captain is in one of its nine slots. */
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.teams[1][i] == lbl_8034E9A0.players[1])
                    captainPosition = lbl_803C6724.order[1][i];
            }
            total++;
            ready += !!fn_80042DA8(scene, captainPosition + 0x3D, 20);
        }
        if (ready == total) {
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
        }
    }
}

// .text:0x0007E380 size:0x4E0
void fn_2_7E380(struct DrawingSceneStruct* scene, s32 side) {
    s32 i;
    s8 captainPosition;
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        lineupSidePane(scene, side, 0x0C)->flags |= 2;
        lineupSidePane(scene, side, 0x12)->flags |= 2;
        lineupSidePane(scene, side, 0x0C)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x0E)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x12)->field_0x5C = 10 << 16;
        lineupSidePane(scene, side, 0x12)->field_0x68 = 4;
        lineupSidePane(scene, side, 0xB6)->flags |= 2;
        lineupSidePane(scene, side, 0x1C)->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x1C)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x6A)->field_0x5C = 30 << 16;
        lineupSidePane(scene, side, 0x6A)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x93)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x93)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x95)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x8F)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x8F)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x89)->field_0x5C = 10 << 16;
        lineupSidePane(scene, side, 0x89)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x97)->field_0x68 = 1;
        lineupSidePane(scene, side, 0xAC)->field_0x68 = 1;
        if (g_d_GameSettings._10 == 0 && side == 0) {
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.teams[1][i] == lbl_8034E9A0.players[1]) captainPosition = lbl_803C6724.order[1][i];
            }
            for (i = 0; i < 9; i++) {
                if (side == 0) {
                    if (i != captainPosition) {
                        lineupSidePane(scene, i, 0x4F)->flags &= ~2;
                    } else {
                        lineupSidePane(scene, captainPosition, 0x3D)->field_0x68 = 1;
                        lineupSidePane(scene, captainPosition, 0x4F)->field_0x68 = 4;
                        lineupSidePane(scene, captainPosition, 0x4F)->flags |= 2;
                    }
                }
                lbl_80371C30[i + (scene->unkIndex + 0x22) + 9].obj->flags &= ~2;
            }
            menuPane(scene, 0x94)->field_0x68 = 4;
            menuPane(scene, 0x96)->field_0x68 = 4;
            menuPane(scene, 0x90)->field_0x68 = 4;
            menuPane(scene, 0x92)->field_0x68 = 4;
            menuPane(scene, 0x98)->flags &= ~2;
            menuPane(scene, 0xAD)->flags &= ~2;
        }
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
}

// .text:0x0007E860 size:0x114
void fn_2_7E860(DrawingSceneStruct* scene, s32 index) {
    s32 count;
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[index]) >> 5) {
        count = !!fn_80042DA8(scene, index + 12, 10);
        count += !!fn_80042DA8(scene, index + 14, 14);
        count += !!fn_80042DA8(scene, index + 18, 10);
        count += !!fn_80042DA8(scene, index + 28, 20);
        count += !!fn_80042DA8(scene, index + 106, 30);
        if (count == 5) {
            fn_80062674(index);
            lbl_803C66B0.flags[index] = 2;
        }
    }
}

// .text:0x0007E974 size:0x508
void fn_2_7E974(struct DrawingSceneStruct* scene, s32 side) {
    s32 other;
    s32 i;
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        lineupSidePane(scene, side, 0x0C)->flags |= 2;
        lineupSidePane(scene, side, 0x12)->flags |= 2;
        lineupSidePane(scene, side, 0x0C)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x0C)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x0E)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x0E)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x10)->field_0x5C = lbl_8034E9A0.captainBanner[side] << 16;
        lineupSidePane(scene, side, 0x12)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x12)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x14)->field_0x5C = lbl_8034E9A0.captainBanner[side] << 16;
        lineupSidePane(scene, side, 0xB6)->flags &= ~2;
        lineupSidePane(scene, side, 0x1C)->field_0x5C = 10 << 16;
        lineupSidePane(scene, side, 0x1C)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x6A)->field_0x5C = 10 << 16;
        lineupSidePane(scene, side, 0x6A)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x93)->field_0x5C = 10 << 16;
        lineupSidePane(scene, side, 0x93)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x8F)->field_0x5C = 10 << 16;
        lineupSidePane(scene, side, 0x8F)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x89)->field_0x5C = 5 << 16;
        lineupSidePane(scene, side, 0x89)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x97)->field_0x68 = 4;
        lineupSidePane(scene, side, 0xAC)->field_0x68 = 4;
        if (g_d_GameSettings._10 == 0) {
            other = ((u32)__cntlzw(lbl_8034E9A0.controllerIndices[0])) >> 5;
            if (lbl_2_bss_F468.flags37[1]) menuPane(scene, 0x98)->field_0x68 = 4;
        }
        if (g_d_GameSettings._10 == 0 && lbl_2_bss_F468.flags37[0] && side == 0) {
            for (i = 0; i < 9; i++) {
                lbl_80371C30[(scene->unkIndex + 0x4F) + i].obj->flags |= 2;
                lbl_80371C30[(scene->unkIndex + 0x4F) + i].obj->unk64 = (s8)other + 0x11;
                lbl_80371C30[(scene->unkIndex + 0x4F) + i].obj->field_0x5C = 0;
                lbl_80371C30[(scene->unkIndex + 0x4F) + i].obj->field_0x68 = 0;
            }
            other = (s8)other;
            lineupSidePane(scene, other, 0x8F)->field_0x68 = 1;
            lineupSidePane(scene, other, 0x91)->field_0x5C = 0;
            lineupSidePane(scene, other, 0x91)->field_0x68 = 1;
        }
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
}

// .text:0x0007EE7C size:0xEC
void fn_2_7EE7C(DrawingSceneStruct* scene, s32 index) {
    s32 value = lbl_2_bss_F468.states[index];
    if (lbl_2_bss_F468.flags41[index] != 0) {
        s32 slot = scene->unkIndex + value;
        slot += index * 9;
        slot += 0x22;
        lbl_80371C30[slot].obj->flags &= ~2;
    } else {
        s32 slot = scene->unkIndex + value;
        slot += index * 9;
        slot += 0x22;
        lbl_80371C30[slot].obj->flags |= 2;
    }
    fn_2_74F40(scene, index);
    {
        u8 flag = lbl_2_bss_F468.flags59[index];
        lbl_803C66B0.flags5D[index] = 0;
        if (flag != 0) fn_800625A4(index, 0x1A);
    }
}

// .text:0x0007EF68 size:0xC8
void fn_2_7EF68(struct DrawingSceneStruct* scene, s32 side) {
    s32 i;
    for (i = 0; i < 9; i++) {
        if (i == lbl_2_bss_F468.cursor[side]) {
            lbl_80371C30[side * 9 + (i + (scene->unkIndex + 0x22))].obj->flags |= 2;
        }
    }
}

// .text:0x0007F030 size:0x28C
void fn_2_7F030(void) {
    return;
}

// .text:0x0007F2BC size:0x458
void fn_2_7F2BC(struct DrawingSceneStruct* scene, s32 side) {
    s32 i, previousSlot, slot, position, previous;
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        position = lbl_2_bss_F468.cursor[side];
        previous = lbl_2_bss_F468.prevCursor[side];
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.order[side][i] == position) slot = i;
            if (lbl_803C6724.order[side][i] == previous) previousSlot = i;
        }
        if (position != 9 && position != 10) {
            if (lbl_803C6724.teams[side][slot] != -1 && lbl_803C6724.teams[side][slot] != 54) {
                lbl_80371C30[side * 9 + (position + (scene->unkIndex + 0x34))].obj->field_0x5C = 0;
                lbl_80371C30[side * 9 + (position + (scene->unkIndex + 0x34))].obj->field_0x68 = 1;
            }
            lbl_80371C30[side * 9 + (position + (scene->unkIndex + 0x46))].obj->field_0x5C = 0;
            lbl_80371C30[side * 9 + (position + (scene->unkIndex + 0x46))].obj->field_0x68 = 1;
            lbl_80371C30[side * 9 + (position + (scene->unkIndex + 0x22))].obj->flags |= 2;
        }
        if (previous != 9 && previous != 10) {
            if (lbl_2_bss_F468.prevCursor[side] != lbl_2_bss_F468.cursor[side]) {
                lbl_80371C30[side * 9 + (previous + (scene->unkIndex + 0x46))].obj->field_0x5C = 15 << 16;
                lbl_80371C30[side * 9 + (previous + (scene->unkIndex + 0x46))].obj->field_0x68 = 4;
                if (lbl_8034E9A0.players[side] == lbl_803C6724.teams[side][previousSlot]) {
                    lbl_80371C30[side * 9 + (previous + (scene->unkIndex + 0x34))].obj->field_0x68 = 1;
                } else {
                    lbl_80371C30[side * 9 + (previous + (scene->unkIndex + 0x34))].obj->field_0x68 = 4;
                }
            }
            lbl_80371C30[side * 9 + (previous + (scene->unkIndex + 0x22))].obj->flags &= ~2;
        }
        fn_2_75BE4(scene, side);
        fn_2_74F40(scene, side);
        if ((lineupSidePane(scene, side, 0x93)->field_0x5C >> 16) == 10 &&
            lbl_8034E9A0.players[side] != lbl_803C6724.teams[side][previousSlot]) {
            lineupSidePane(scene, side, 0x93)->field_0x5C = 10 << 16;
            lineupSidePane(scene, side, 0x93)->field_0x68 = 4;
            lineupSidePane(scene, side, 0x95)->field_0x5C = 10 << 16;
            lineupSidePane(scene, side, 0x95)->field_0x68 = 4;
        } else if ((lineupSidePane(scene, side, 0x8F)->field_0x5C >> 16) == 10 && position == 10) {
            lineupSidePane(scene, side, 0x91)->field_0x5C = 10 << 16;
            lineupSidePane(scene, side, 0x91)->field_0x68 = 4;
        }
        if (position == previous) lbl_80371C30[side * 9 + (position + (scene->unkIndex + 0x34))].obj->field_0x68 = 4;
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
}

// .text:0x0007F714 size:0x1A8
void fn_2_7F714(void) {
    return;
}

// .text:0x0007F8BC size:0x240
/* UI command 0xF: a confirmed pick animates its roster card, assigns the
 * mini portrait (common resource 1, sequence 0x83, frame = charID), refreshes
 * chemistry and name/stat previews, then waits for animation completion.
 * order[] maps the visible cursor position back to the underlying team slot. */
void fn_2_7F8BC(struct DrawingSceneStruct* scene, s32 side) {
    s8 slot;
    s32 i;
    s8 cursor;
    s32 ch;
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        cursor = lbl_2_bss_F468.cursor[side];
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.order[side][i] == cursor) {
                slot = i;
                break;
            }
        }
        ch = lbl_803C6724.teams[side][slot];
        lbl_80371C30[side * 9 + (cursor + (scene->unkIndex + 0x34))].obj->flags |= 2;
        lbl_80371C30[side * 9 + (cursor + (scene->unkIndex + 0x34))].obj->field_0x5C = 0;
        lbl_80371C30[side * 9 + (cursor + (scene->unkIndex + 0x34))].obj->field_0x68 = 1;
        lbl_80371C30[side * 9 + (cursor + (scene->unkIndex + 0x58))].obj->field_0x5C =
            ch << 16;
        fn_2_75BE4(scene, side);
        fn_2_74F40(scene, side);
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
}

// .text:0x0007FAFC size:0x5B4
void fn_2_7FAFC(struct DrawingSceneStruct* scene, s32 side) {
    extern u8 lbl_2_data_2B3A4[];
    extern struct _ChallengeSaveData starMissionCompletionTracker;
    s32 current, previous, previousStar, currentStar, ready;
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        menuPane(scene, side)->field_0x5C = 30 << 16;
        lineupSidePane(scene, side, 2)->field_0x5C = 30 << 16;
        menuPane(scene, side)->field_0x68 = 4;
        lineupSidePane(scene, side, 2)->field_0x68 = 4;
        lineupSidePane(scene, side, 4)->unk64 = 80;
        lineupSidePane(scene, side, 4)->field_0x5C = 0;
        lineupSidePane(scene, side, 4)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x85)->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x85)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x89)->field_0x5C = 10 << 16;
        lineupSidePane(scene, side, 0x89)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x82)->flags |= 2;
        lineupSidePane(scene, side, 0x7A)->flags |= 2;
        if (g_d_GameSettings._10 == 0 && side != 0) {
            if (lbl_8034E9A0.controllerIndices[0] == 0) lineupSidePane(scene, side, 0x7A)->field_0x5C = 1 << 16;
            else lineupSidePane(scene, side, 0x7A)->field_0x5C = 0;
        } else {
            lineupSidePane(scene, side, 0x7A)->field_0x5C = lbl_8034E9A0.controllerIndices[side] << 16;
        }
        if (g_d_GameSettings.GameModeSelected != 5) {
            current = lbl_800FE5D4[lbl_2_bss_F410.selections[side]];
            previous = lbl_800FE5D4[lbl_803C6724.captainTableIndex[side]];
        } else if (side) {
            current = previous = ((s8*)&starMissionCompletionTracker)[0x441F];
        } else {
            current = previous = ((MenusSceneState*)&starMissionCompletionTracker)->challengeCaptainID;
        }
        currentStar = lbl_8034E9A0.stats[current / 9][current % 9].captainStar;
        previousStar = lbl_8034E9A0.stats[previous / 9][previous % 9].captainStar;
        lineupSidePane(scene, side, 0x82)->field_0x5C = lbl_2_data_2B3A4[currentStar] << 16;
        lineupSidePane(scene, side, 0x7E)->field_0x5C = lbl_2_data_2B3A4[currentStar] << 16;
        fn_800363D8(scene, side + 0x89, 1, 3, lbl_2_data_2B3A4[currentStar]);
        fn_800363D8(scene, side + 0x8B, 1, 3, lbl_2_data_2B3A4[previousStar]);
        lineupSidePane(scene, side, 0x80)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x80)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x78)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x78)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x7C)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x7C)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x97)->unk64 = 120;
        lineupSidePane(scene, side, 0x97)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x97)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x99)->unk64 = 121;
        fn_2_74F40(scene, side);
        lineupSidePane(scene, side, 0xAC)->field_0x68 = 4;
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
    if (lbl_803C66B0.flags[side] == 1) {
        ready = !!fn_80042DA8(scene, side, 20);
        ready += !!fn_80042DA8(scene, side + 2, 20);
        ready += !!fn_80042DA8(scene, side + 0x85, 10);
        ready += !!fn_80042DA8(scene, side + 0x89, 5);
        if (ready == 4) {
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
        }
    }
}

// .text:0x000800B0 size:0x23C
void fn_2_800B0(struct DrawingSceneStruct* scene, s32 side) {
    s32 ready;
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        lbl_80371C30[scene->unkIndex + side].obj->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x2)->field_0x5C = 20 << 16;
        lbl_80371C30[scene->unkIndex + side].obj->field_0x68 = 1;
        lineupSidePane(scene, side, 0x2)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x80)->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x80)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x78)->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x78)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x7C)->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x7C)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x97)->unk64 = 0x77;
        lineupSidePane(scene, side, 0x97)->field_0x5C = 0;
        lineupSidePane(scene, side, 0x97)->flags &= ~2;
        lineupSidePane(scene, side, 0xB0)->flags &= ~2;
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
    if (lbl_803C66B0.flags[side] == 1) {
        ready = !!fn_80042DA8(scene, side, 30);
        ready += !!fn_80042DA8(scene, side + 2, 30);
        if (ready == 2) {
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
        }
    }
}

// .text:0x000802EC size:0x214
void fn_2_802EC(struct DrawingSceneStruct* scene) {
    s32 ready;
    if ((u32)__cntlzw(lbl_803C66B0.flags[1]) >> 5) {
        menuPane(scene, 0x81)->flags |= 2;
        menuPane(scene, 0x81)->field_0x5C = 0;
        menuPane(scene, 0x81)->field_0x68 = 1;
        menuPane(scene, 0x84)->flags &= ~2;
        menuPane(scene, 0x84)->field_0x68 = 0;
        menuPane(scene, 0x7D)->field_0x5C = 0;
        menuPane(scene, 0x7D)->field_0x68 = 1;
        menuPane(scene, 0x98)->flags |= 2;
        menuPane(scene, 0x86)->field_0x5C = 0;
        menuPane(scene, 0x86)->field_0x68 = 1;
        menuPane(scene, 0x8A)->field_0x5C = 0;
        menuPane(scene, 0x8A)->field_0x68 = 1;
        fn_2_7630C(scene, 1);
        fn_2_74F40(scene, 1);
        fn_800626EC(1);
        lbl_803C66B0.flags[1] = 1;
    }
    if (lbl_803C66B0.flags[1] == 1) {
        ready = !!fn_80042DA8(scene, 0x81, 20);
        ready += !!fn_80042DA8(scene, 0x7D, 20);
        ready += !!fn_80042DA8(scene, 0x86, 10);
        ready += !!fn_80042DA8(scene, 0x8A, 5);
        if (ready == 4) {
            fn_80062674(1);
            lbl_803C66B0.flags[1] = 2;
        }
    }
}

// .text:0x00080500 size:0xDC
void fn_2_80500(DrawingSceneStruct* scene, s32 index) {
    u8 singlePlayer;
    if ((u32)__cntlzw(lbl_803C66B0.flags[index]) >> 5) {
        singlePlayer = (u32)__cntlzw(lbl_8034E9A0.controllerIndices[0]) >> 5;
        lbl_80371C30[scene->unkIndex + 0x7B].obj->field_0x5C = singlePlayer << 16;
        lbl_80371C30[scene->unkIndex + 0x19].obj->field_0x5C = (singlePlayer + 4) << 16;
        fn_800626EC(index);
        lbl_803C66B0.flags[index] = 1;
    }
    if (lbl_803C66B0.flags[index] == 1) {
        fn_80062674(index);
        lbl_803C66B0.flags[index] = 2;
        g_d_GameSettings._10 = 0;
    }
}

// .text:0x000805DC size:0x250
void fn_2_805DC(struct DrawingSceneStruct* scene, s32 side) {
    s32 ready;
    u8 controllerFrame;
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        menuPane(scene, 0x81)->flags &= ~2;
        menuPane(scene, 0x84)->flags |= 2;
        menuPane(scene, 0x84)->field_0x68 = 1;
        menuPane(scene, 0x98)->flags &= ~2;
        menuPane(scene, 0x86)->field_0x5C = 10 << 16;
        menuPane(scene, 0x86)->field_0x68 = 4;
        menuPane(scene, 0x8A)->field_0x5C = 5 << 16;
        menuPane(scene, 0x8A)->field_0x68 = 4;
        menuPane(scene, 0x79)->field_0x5C = 20 << 16;
        menuPane(scene, 0x79)->field_0x68 = 4;
        menuPane(scene, 0x7D)->field_0x5C = 20 << 16;
        menuPane(scene, 0x7D)->field_0x68 = 4;
        controllerFrame = !lbl_8034E9A0.controllerIndices[0];
        menuPane(scene, 0x7B)->field_0x5C = controllerFrame << 16;
        menuPane(scene, 0x19)->field_0x5C = (controllerFrame + 4) << 16;
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
    if (lbl_803C66B0.flags[side] == 1) {
        ready = !!fn_80042DA8(scene, 0x86, 0);
        ready += !!fn_80042DA8(scene, 0x8A, 0);
        if (ready == 2) {
            if (g_d_GameSettings._10 == 1 && lbl_2_bss_100B8.actionFlags[0] == 0) fn_2_16A74(1, 0);
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
            g_d_GameSettings._10 = 0;
        }
    }
}

// .text:0x0008082C size:0xAC
void fn_2_8082C(DrawingSceneStruct* scene, s32 index) {
    s32 first;
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[index]) >> 5) {
        first = !!fn_80042DA8(scene, index + 0x89, 5);
        if (first + !!fn_80042DA8(scene, index + 0x8B, 10) == 2) {
            fn_80062674(index);
            lbl_803C66B0.flags[index] = 2;
        }
    }
}

// .text:0x000808D8 size:0x284
void fn_2_808D8(void) {
    return;
}

// .text:0x00080B5C size:0xD0
void fn_2_80B5C(DrawingSceneStruct* scene, s32 index) {
    s32 count;
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[index]) >> 5) {
        count = !!fn_80042DA8(scene, index, 0);
        count += !!fn_80042DA8(scene, index + 2, 0);
        count += !!fn_80042DA8(scene, index + 0x89, 10);
        if (count == 3) {
            fn_80062674(index);
            lbl_803C66B0.flags[index] = 2;
        }
    }
}

// .text:0x00080C2C size:0x1E0
void fn_2_80C2C(struct DrawingSceneStruct* scene, s32 side) {
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        if (lbl_803C66B0.disabled[side] != 0) {
            fn_80062674(side);
            lbl_803C66B0.flags5D[side] = 2;
        }
        lbl_80371C30[scene->unkIndex + side].obj->field_0x5C = 20 << 16;
        lineupSidePane(scene, side, 0x2)->field_0x5C = 20 << 16;
        lbl_80371C30[scene->unkIndex + side].obj->field_0x68 = 4;
        lineupSidePane(scene, side, 0x2)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x4)->field_0x5C = 30 << 16;
        lineupSidePane(scene, side, 0x4)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x89)->field_0x68 = 1;
        lineupSidePane(scene, side, 0x80)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x78)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x7C)->field_0x68 = 4;
        lineupSidePane(scene, side, 0x97)->field_0x68 = 4;
        lineupSidePane(scene, side, 0xAC)->field_0x68 = 4;
        (&lbl_80371C30[scene->unkIndex])[0x84].obj->flags &= ~2;
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
}

// .text:0x00080E0C size:0x150
void fn_2_80E0C(struct DrawingSceneStruct* scene, s32 side) {
    s32 ready, total;
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[side]) >> 5) {
        ready = 0;
        total = 0;
        total++;
        ready += !!fn_80042DA8(scene, side, 20);
        total++;
        ready += !!fn_80042DA8(scene, side + 2, 20);
        if (side == 0 || lbl_2_bss_100B8.actionFlags[0] != 0 || g_d_GameSettings._10 != 0) {
            total++;
            ready += !!fn_80042DA8(scene, side + 0x85, 10);
            total++;
            ready += !!fn_80042DA8(scene, side + 0x87, 10);
            total++;
            ready += !!fn_80042DA8(scene, side + 0x89, 5);
            total++;
            ready += !!fn_80042DA8(scene, side + 0x8B, 10);
        }
        if (ready == total) {
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
        }
    }
}

// .text:0x00080F5C size:0x6CC
void fn_2_80F5C(struct DrawingSceneStruct* scene, s32 side) {
    if ((u32)__cntlzw(lbl_803C66B0.flags[side]) >> 5) {
        menuPane(scene, side)->unk64 = 71;
        lineupSidePane(scene, side, 2)->unk64 = 71;
        lineupSidePane(scene, side, 4)->unk64 = 80;
        menuPane(scene, side)->field_0x5C = 0;
        lineupSidePane(scene, side, 2)->field_0x5C = 0;
        menuPane(scene, side)->field_0x68 = 1;
        lineupSidePane(scene, side, 2)->field_0x68 = 1;
        lineupSidePane(scene, side, 4)->field_0x5C = 0;
        lineupSidePane(scene, side, 4)->field_0x68 = 1;
        (&lbl_80371C30[scene->unkIndex])[6].obj->field_0x68 = 1;
        (&lbl_80371C30[scene->unkIndex])[8].obj->field_0x68 = 1;
        lineupSidePane(scene, side, 0x12)->flags &= ~2;
        lineupSidePane(scene, side, 0x0C)->flags &= ~2;
        lineupSidePane(scene, side, 0x99)->unk64 = 121;
        if (side && lbl_2_bss_100B8.actionFlags[0] == 0 && g_d_GameSettings._10 == 0) {
            lineupSidePane(scene, side, 0x80)->flags &= ~2;
            lineupSidePane(scene, side, 0x7A)->field_0x68 = 0;
            lineupSidePane(scene, side, 0x97)->flags &= ~2;
            (&lbl_80371C30[0x84])[scene->unkIndex].obj->flags |= 2;
            (&lbl_80371C30[0x84])[scene->unkIndex].obj->field_0x68 = 1;
        } else {
            if (g_d_GameSettings.GameModeSelected == 5) {
                (&lbl_80371C30[scene->unkIndex])[0x84].obj->flags &= ~2;
                (&lbl_80371C30[scene->unkIndex])[0x98].obj->flags &= ~2;
                (&lbl_80371C30[scene->unkIndex])[0xAD].obj->flags &= ~2;
            } else if (side && lbl_803C5EA4.unk5) {
                menuPane(scene, side)->unk64 = 71;
                lineupSidePane(scene, side, 2)->unk64 = 71;
                lineupSidePane(scene, side, 4)->unk64 = 80;
                menuPane(scene, side)->field_0x5C = 20 << 16;
                lineupSidePane(scene, side, 2)->field_0x5C = 20 << 16;
                menuPane(scene, side)->field_0x68 = 1;
                lineupSidePane(scene, side, 2)->field_0x68 = 1;
                lineupSidePane(scene, side, 4)->field_0x68 = 1;
                (&lbl_80371C30[scene->unkIndex])[0x84].obj->flags &= ~2;
                lineupSidePane(scene, side, 0x97)->flags |= 2;
                lineupSidePane(scene, side, 0x97)->field_0x5C = 0;
                lineupSidePane(scene, side, 0x97)->field_0x68 = 1;
                lineupSidePane(scene, side, 0x7A)->field_0x5C = lbl_8034E9A0.controllerIndices[1] << 16;
                (&lbl_80371C30[scene->unkIndex])[0x19].obj->field_0x5C = lbl_8034E9A0.controllerIndices[1] << 16;
                lineupSidePane(scene, side, 0x1A)->flags |= 2;
                lineupSidePane(scene, side, 0x1A)->field_0x68 = 1;
                if (lbl_803C66B0.flags5D[0] == 4 && lbl_803C66B0.flags[0] == 1) {
                    fn_80062674(0);
                    lbl_803C66B0.flags[0] = 2;
                }
            }
            fn_2_7630C(scene, side);
            lineupSidePane(scene, side, 0x80)->flags |= 2;
            lineupSidePane(scene, side, 0x80)->field_0x5C = 0;
            lineupSidePane(scene, side, 0x80)->field_0x68 = 1;
            lineupSidePane(scene, side, 0x85)->field_0x5C = 0;
            lineupSidePane(scene, side, 0x87)->field_0x5C = 0;
            lineupSidePane(scene, side, 0x85)->field_0x68 = 1;
            lineupSidePane(scene, side, 0x87)->field_0x68 = 1;
            lineupSidePane(scene, side, 0x89)->field_0x5C = 0;
            lineupSidePane(scene, side, 0x8B)->field_0x5C = 5 << 16;
            lineupSidePane(scene, side, 0x89)->field_0x68 = 1;
            lineupSidePane(scene, side, 0x8B)->field_0x68 = 1;
            lineupSidePane(scene, side, 0x78)->field_0x5C = 0;
            lineupSidePane(scene, side, 0x78)->field_0x68 = 1;
            lineupSidePane(scene, side, 0x7C)->field_0x5C = 0;
            lineupSidePane(scene, side, 0x7C)->field_0x68 = 1;
            fn_2_74F40(scene, side);
        }
        lineupSidePane(scene, side, 0xAC)->flags &= ~2;
        fn_800626EC(side);
        lbl_803C66B0.flags[side] = 1;
    }
}

// .text:0x00081628 size:0x1174
void fn_2_81628(void) {
    return;
}

// .text:0x0008279C size:0x554
void fn_2_8279C(void) {
    return;
}

// .text:0x00082CF0 size:0xF8
void fn_2_82CF0(void) {
    DrawingSceneStruct* scene = lbl_8034E9A0.scene;
    if (lbl_803C5EA4.unk36 != 0) {
        lbl_80371C30[scene->unkIndex].obj->field_0x5C = 0;
        (&lbl_80371C30[1])[scene->unkIndex].obj->field_0x5C = 0x280000;
        lbl_80371C30[scene->unkIndex + 2].obj->unk64 = lbl_803C5EA4.unk38 + 0x123;
        lbl_80371C30[scene->unkIndex + 3].obj->unk64 = lbl_803C5EA4.unk37 + 0x123;
        lbl_80371C30[scene->unkIndex].obj->field_0x68 = 1;
        (&lbl_80371C30[1])[scene->unkIndex].obj->field_0x68 = 4;
        lbl_803C5EA4.unk36 = 0;
    }
    if (lbl_8034E9A0.unk48AF != 0) {
        lbl_8034E9A0.unk48AF = 0;
        fn_80034CEC((u32)scene);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x00082DE8 size:0x70
void fn_2_82DE8(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    lbl_8034E9A0.scene = scene;
    lbl_8034E9A0.unk48AF = 0;
    lbl_803C5EA4.unk37 = 0;
    lbl_803C5EA4.unk38 = 0;
    fn_80034E20(scene, &lbl_2_data_2B4DC);
    lbl_803CC1B8->unk_00 = fn_2_82CF0;
}

// .text:0x00082E58 size:0x68
void fn_2_82E58(void) {
    if (lbl_803CBBCC->previousSelection != 11 && g_d_GameSettings.GameModeSelected != 5) {
        fn_800B0A5C_insertQueue(fn_2_82DE8, 0x3000);
    }
    fn_800B0A5C_insertQueue(fn_2_8279C, 0x3000);
}

// .text:0x00082EC0 size:0x630
void fn_2_82EC0(void) {
    return;
}

// .text:0x000834F0 size:0x1B4
void fn_2_834F0(void) {
    return;
}

// .text:0x000836A4 size:0xA0
void fn_2_836A4(void) {
    if (lbl_803C50E8.pending) fn_800B0A5C_insertQueue(fn_80053FE8, 0);
    lbl_8034E978.previous = lbl_8034E978.current;
    lbl_8034E978.state = 12;
    lbl_8034E978.current = lbl_800FEF70.nextC8;
    if (lbl_803CBBCC->previousSelection != 9) fn_800B0A5C_insertQueue(fn_2_82DE8, 0x3000);
    fn_800B0A5C_insertQueue(fn_2_834F0, 0x3000);
}

// .text:0x00083744 size:0x94
void fn_2_83744(DrawingSceneStruct* scene) {
    if (lbl_80371C30[scene->unkIndex].obj->field_0x5C >> 16 == 0x14) {
        lbl_80371C30[scene->unkIndex].obj->field_0x68 = 1;
    }
    if (lbl_80371C30[scene->unkIndex].obj->field_0x5C >> 16 == 0x1E) {
        lbl_803CBCD8.unk4 = 1;
        fn_80062674(0);
        lbl_803C66B0.unk31 = 2;
    }
}

// .text:0x000837D8 size:0x19C
void fn_2_837D8(DrawingSceneStruct* scene) {
    MenusInputFlags* input = &lbl_803C66B0;
    s32 ready, option;
    if ((u32)__cntlzw(input->optionState) >> 5) {
        menuPane(scene, 0)->field_0x68 = 4;
        menuPane(scene, 1)->field_0x5C = 0;
        menuPane(scene, 1)->field_0x68 = 0;
        menuPane(scene, 2)->field_0x68 = 1;
        menuPane(scene, 5)->field_0x68 = 1;
        menuPane(scene, 3)->field_0x68 = 1;
        menuPane(scene, 4)->field_0x5C = 0x280000;
        menuPane(scene, 4)->field_0x68 = 4;
        fn_800626EC(0);
        input->optionState = 1;
    }
    if (input->optionState == 1) {
        ready = !!fn_80042DA8(scene, 0, 10);
        ready += !!fn_80042DA8(scene, 4, 20);
        if (ready == 2) {
            option = lbl_2_bss_F410.option;
            if (lbl_80361B20.unkF5 == 0 && option != 0) option--;
            lbl_2_data_2E2EC[0] = option;
            fn_80062674(0);
            input->optionState = 2;
        }
    }
}

// .text:0x00083974 size:0x1C0
void fn_2_83974(DrawingSceneStruct* scene) {
    MenusInputFlags* input = &lbl_803C66B0;
    s32 ready;
    if ((u32)__cntlzw(input->optionState) >> 5) {
        menuPane(scene, 0)->field_0x5C = 0xA0000;
        menuPane(scene, 1)->field_0x5C = 0;
        menuPane(scene, 0)->field_0x68 = 1;
        menuPane(scene, 1)->field_0x68 = 0;
        menuPane(scene, 2)->field_0x68 = 4;
        menuPane(scene, 3)->field_0x68 = 4;
        menuPane(scene, 5)->field_0x68 = 4;
        menuPane(scene, 4)->field_0x68 = 1;
        fn_800626EC(0);
        input->optionState = 1;
    }
    if (input->optionState == 1) {
        ready = !!fn_80042DA8(scene, 0, 20);
        ready += !!fn_80042DA8(scene, 2, 0);
        ready += !!fn_80042DA8(scene, 5, 0);
        ready += !!fn_80042DA8(scene, 3, 0);
        if (ready == 4) {
            lbl_2_data_2E2EC[0] = lbl_2_bss_F410.option;
            fn_80062674(0);
            input->optionState = 2;
        }
    }
}

// .text:0x00083B34 size:0x660
void fn_2_83B34(void) {
    return;
}

// .text:0x00084194 size:0x1F4
void fn_2_84194(DrawingSceneStruct* scene) {
    MenusInputFlags* input = &lbl_803C66B0;
    s32 ready;
    if ((u32)__cntlzw(input->optionState) >> 5) {
        menuPane(scene, 0)->field_0x5C = 0xA0000;
        menuPane(scene, 1)->field_0x5C = 0xA0000;
        menuPane(scene, 0)->field_0x68 = 4;
        menuPane(scene, 1)->field_0x68 = 4;
        menuPane(scene, 2)->field_0x68 = 4;
        menuPane(scene, 3)->field_0x68 = 4;
        menuPane(scene, 5)->field_0x68 = 4;
        menuPane(scene, 4)->field_0x68 = 4;
        fn_800626EC(0);
        input->optionState = 1;
    }
    if (input->optionState == 1) {
        ready = !!fn_80042DA8(scene, 0, 0);
        ready += !!fn_80042DA8(scene, 1, 0);
        ready += !!fn_80042DA8(scene, 2, 0);
        ready += !!fn_80042DA8(scene, 3, 0);
        ready += !!fn_80042DA8(scene, 5, 0);
        if (ready == 5) {
            lbl_2_data_2E2EC[0] = lbl_2_bss_F410.option;
            fn_80062674(0);
            input->optionState = 2;
            lbl_2_data_2E2EC[0] = -1;
            fn_80034CEC((u32)scene);
            fn_800B0A14_removeQueue();
        }
    }
}

// .text:0x00084388 size:0x220
void fn_2_84388(DrawingSceneStruct* scene) {
    MenusInputFlags* input = &lbl_803C66B0;
    s32 ready, option, i, pane;
    if ((u32)__cntlzw(input->optionState) >> 5) {
        menuPane(scene, 0)->field_0x5C = 0;
        menuPane(scene, 0)->field_0x68 = 1;
        option = lbl_2_bss_F410.option;
        menuPane(scene, 4)->field_0x5C = 0;
        menuPane(scene, 4)->field_0x68 = 1;
        for (i = 6; i < 12; i++) {
            pane = scene->unkIndex;
            pane += i;
            lbl_80371C30[pane].obj->field_0x58 = (lbl_80371C30[pane].obj->field_0x58 & ~0xFF) | 0xFF;
        }
        pane = scene->unkIndex;
        pane += option;
        pane += 6;
        lbl_80371C30[pane].obj->field_0x5C = 0x10000;
        option = scene->unkIndex + option;
        option += 6;
        lbl_80371C30[option].obj->field_0x68 = 1;
        fn_800626EC(0);
        input->optionState = 1;
    }
    if (input->optionState == 1) {
        ready = !!fn_80042DA8(scene, 0, 10);
        ready += !!fn_80042DA8(scene, 4, 20);
        if (ready == 2) {
            lbl_2_data_2E2EC[0] = lbl_2_bss_F410.option;
            fn_80062674(0);
            input->optionState = 2;
        }
    }
}

// .text:0x000845A8 size:0xA00
void fn_2_845A8(void) {
    return;
}

// .text:0x00084FA8 size:0x160
void fn_2_84FA8(void) {
    DrawingSceneStruct* scene;
    s32 i;
    s8 option;
    fn_80034E20(scene=lbl_803CC1B8,&lbl_2_data_2DC8C);
    for(i=0;i<6;i++) {
        if(lbl_80361B20.unkF5==0 && lbl_2_data_2DC84[i]==1) option=6;
        else option=lbl_2_data_2DC84[i];
        fn_800363D8(scene,i+6,2,30,option);
    }
    if(lbl_80361B20.unkF5==0 && lbl_2_data_2DC84[lbl_2_bss_F410.option]==1) option=18;
    else option=lbl_2_data_2DC84[lbl_2_bss_F410.option];
    if(lbl_2_bss_F410.option!=0) fn_800363D8(scene,0,1,32,option);
    lbl_803CBCD8.unk4=0;
    scene->unk18=0;
    lbl_803CC1B8->unk_00=fn_2_845A8;
}

// .text:0x00085108 size:0x54
void fn_2_85108(void) {
    lbl_8034E978.state = 5;
    lbl_8034E978.previous = lbl_8034E978.current;
    lbl_8034E978.current = lbl_800FEF70.next;
    fn_800B0A5C_insertQueue(fn_2_84FA8, 0x3000);
}

// .text:0x0008515C size:0x4
void fn_2_8515C(void) {
    return;
}

// .text:0x00085160 size:0x48
void fn_2_85160(void) {
    if (--lbl_803CC1B8->loadingState == 0) {
        fn_800625A4(0, 4);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x000851A8 size:0x168
/* Advance the first menu input sequence and queue its delayed transition. */
void fn_2_851A8(void) {
    MenusInputFlags* input;
    switch (lbl_803CC1B8->loadingState) {
    case 0:
        fn_800625A4(0, 0);
        lbl_803CC1B8->loadingState++;
    case 1:
        input = &lbl_803C66B0;
        if (input->resetData[0] == 0) {
            input->resetData[0] = 1;
            fn_800626EC(0);
            switch ((s32)lbl_803C66B0.flags5D[0]) {
            case 0: case 1: case 2: case 3: break;
            case 4: fn_80062674(0); break;
            }
        }
        if (input->resetData[0] == 1) {
            switch ((s32)lbl_803C66B0.flags5D[0]) {
            case 0: case 1: case 2:
                input->resetData[0] = 2;
                fn_80062674(0);
                break;
            case 3:
                if ((s32)lbl_2_bss_F410.unk0 == 0) {
                    input->resetData[0] = 2;
                    fn_800B0A5C_insertQueue(fn_2_85160, lbl_803CC1B8->priority)->unk10 = 180;
                } else fn_800625A4(0, 4);
                break;
            case 4:
                input->resetData[0] = 2;
                fn_80062674(0);
                fn_800B0A14_removeQueue();
                break;
            }
        }
        break;
    }
}

// .text:0x00085310 size:0x1A0
s32 fn_2_85310(u16 held, u16 pressed, u16 directions) {
    /* Local view of MenusGameChoiceState while this prompt owns F410. */
    typedef struct ChoicePrompt { s32 choice; s32 idleFrames; } ChoicePrompt;
    s32 done = 0;
    if (directions & 3) {
        sndFXStartEx(0x1B7, lbl_800EFBA4.menuVolume, 63, 0);
        if ((s32)lbl_2_bss_F410.unk0 == 1) fn_800625A4(0, 1);
        else fn_800625A4(0, 2);
        lbl_2_bss_F410.unk0 ^= 1;
    } else if (pressed & 0x100) {
        sndFXStartEx(0x1B8, lbl_800EFBA4.confirmVolume, 63, 0);
        fn_800625A4(0, 3);
        done = 1;
    } else if (pressed & 0x200) {
        sndFXStartEx(0x1B9, lbl_800EFBA4.alertVolume, 63, 0);
        if ((s32)lbl_2_bss_F410.unk0 == 1) {
            fn_800625A4(0, 3);
            done = 1;
        } else {
            fn_800625A4(0, 2);
            lbl_2_bss_F410.unk0 = 1;
        }
    }
    if (held | pressed | directions) {
        ((ChoicePrompt*)&lbl_2_bss_F410)->idleFrames = 600;
    } else if (--((ChoicePrompt*)&lbl_2_bss_F410)->idleFrames == 0) {
        fn_800625A4(0, 3);
        done = 1;
    }
    return done;
}

// .text:0x000854B0 size:0x18C
void fn_2_854B0(void) {
    extern void fn_8004CA08(s32 frames);
    extern void fn_8004C9FC(void);
    extern void fn_80023CF4(BOOL progressive);
    extern s32 fn_8004A34C(MenusQueueState* prompt, s8 context, u8 message, s8 arg, u8 option);
    u16 next;
    switch (lbl_803CBBCC->state) {
    case 0:
        fn_8004CA08(600);
        fn_8004A34C(&lbl_803C50E8, 0, 0x4A, 0, 0);
        lbl_803CBBCC->state = 2;
        break;
    case 2:
        switch (lbl_803C50E8.state45) {
        case 2:
        case 4:
            fn_8004C9FC();
            fn_80023CF4(lbl_803C50E8.state45 == 2);
            next = 4;
            if (lbl_803C50E8.state45 == 2) next = 3;
            lbl_803CBBCC->state = next;
            break;
        }
        break;
    case 3:
        fn_8004A34C(&lbl_803C50E8, 0, 0x4B, 0, 0);
        lbl_803CBBCC->state = 6;
        break;
    case 4:
        fn_8004A34C(&lbl_803C50E8, 0, 0x4C, 0, 0);
        lbl_803CBBCC->state = 6;
        break;
    case 6:
        switch (lbl_803C50E8.state45) {
        case 2:
            fn_2_11A0(1);
            fn_8004CA08(-1);
            break;
        }
        break;
    }
}
