#include "Unknown/gap_800528AC.h"
#include <string.h>

// .text:0x800528AC size:0x8
void fn_800528AC(s32 value) {
    lbl_803CBD10 = value;
}

// .text:0x800528B4 size:0xC
void fn_800528B4(void) {
    lbl_803CBD10 = 0x0;
}

// .text:0x800528C0 size:0xA8
void fn_800528C0(s16* screenX, s16* screenY, f32 x, f32 y, f32 z) {
    Gap800528ACVec v;
    f32 halfWidth;
    f32 halfHeight;
    v.x = x;
    v.y = y;
    v.z = z;
    PSMTXMultVec(lbl_803C639C[0].view, &v, &v);
    PSMTX44MultVec(lbl_803C639C[0].projection, &v, &v);
    halfWidth = 320.0f;
    halfHeight = 224.0f;
    *screenX = v.x * halfWidth + halfWidth;
    *screenY = -v.y * halfHeight + halfHeight;
}

static inline void projectRosterView(Gap800528ACCamera* camera, s32 side, f32 left, f32 right, f32 viewL, f32 viewR) {
    f32 scale = 1.0f / camera->zoom;
    C_MTXFrustum(camera->projection, -0.175f * scale, 0.175f * scale, left * scale, right * scale, 1.0f, 512.0f);
    fn_800B806C(side, -240.0f * scale, 240.0f * scale, viewL * scale, viewR * scale, -512.0f, -1.0f, 1280.0f);
}
static inline void beginRosterView(Gap800528ACCamera* camera) {
    if ((u32)lbl_803CBD10 != 0U) {
        ((void (*)(Gap800528ACCamera*))lbl_803CBD10)(camera);
    }
    makeLookAtMatrix(camera->view, &camera->eye, &camera->up, &camera->target);
    projectRosterView(camera, 0, 0.25f, -0.25f, -320.0f, 320.0f);
    fn_80011640(camera->view, camera->view);
}

// .text:0x80052968 size:0x408
/* Update the single-view or split-view roster cameras, then save the two camera states. */
void fn_80052968(void) {
    if ((s32)lbl_803CB880 == 1) {
        beginRosterView(&lbl_803C639C[0]);
        projectRosterView(&lbl_803C639C[0], 0, 0.25f, -0.25f, -320.0f, 320.0f);
    } else if ((s32)lbl_803CB880 == 2) {
        beginRosterView(&lbl_803C639C[1]);
        projectRosterView(&lbl_803C639C[1], 1, 0.375f, -0.125f, -160.0f, 160.0f);
        beginRosterView(&lbl_803C639C[0]);
        projectRosterView(&lbl_803C639C[0], 0, 0.125f, -0.375f, -160.0f, 160.0f);
    }
    memcpy(&lbl_803C639C[2], &lbl_803C639C[0], 2 * sizeof(Gap800528ACCamera));
    fn_800369DC(lbl_803C639C[0].zoom);
}

/* Both roster transitions install the same two camera views. */
static inline void setupRosterCameras(void) {
    s32 i;
    Gap800528ACCamera* camera;
    lbl_803CB880 = 1;
    camera = lbl_803C639C;
    for (i = 0; i < 2; i++, camera++) {
        f32 scale;
        camera->eye.x = 0.0f;
        camera->eye.y = -1.0f;
        camera->eye.z = -5.0f;
        camera->target.x = 0.0f;
        camera->target.y = -1.0f;
        camera->target.z = -4.0f;
        camera->up.x = 0.0f;
        camera->up.y = 1.0f;
        camera->up.z = 0.0f;
        camera->zoom = 1.0f;
        scale = 1.0f / *(volatile f32*)&camera->zoom;
        C_MTXFrustum(camera->projection, -0.175f * scale, 0.175f * scale, 0.25f * scale, -0.25f * scale, 1.0f, 512.0f);
        fn_800B806C(0, -240.0f * scale, 240.0f * scale, -320.0f * scale, 320.0f * scale, -512.0f, -1.0f, 1280.0f);
    }
    lbl_803C60BC.target.x = 0.0f;
    lbl_803C60BC.target.y = -1.0f;
    lbl_803C60BC.target.z = 0.0f;
    lbl_803C60BC.direction.x = 0.0f;
    lbl_803C60BC.direction.y = -1.0f;
    lbl_803C60BC.direction.z = 1.0f;
    lbl_803C60BC.rotation.x = -3.1415927f;
    lbl_803C60BC.rotation.y = 0.0f;
    lbl_803C60BC.rotation.z = 0.0f;
    lbl_803C60BC.active = 1;
    lbl_803C60BC.mode = 0;
    lbl_803CBD10 = 0;
}

// .text:0x80052D70 size:0x228
void fn_80052D70(void) {
    setupRosterCameras();
}

// .text:0x80052F98 size:0x238
void possiblyTransitionBlackScreen(void) {
    setupRosterCameras();
    lbl_803CC1B8->callback = fn_80052968;
}

// .text:0x800531D0 size:0x640
void fn_800531D0(void) {
    return;
}

// .text:0x80053810 size:0x7D8
void fn_80053810(void) {
    return;
}

// .text:0x80053FE8 size:0x2DC
void fn_80053FE8(void) {
    return;
}

// .text:0x800542C4 size:0x64C
void fn_800542C4(void) {
    return;
}

// .text:0x80054910 size:0x1F0
void fn_80054910(void) {
    return;
}

// .text:0x80054B00 size:0x874
void fn_80054B00(void) {
    return;
}

// .text:0x80055374 size:0x424
void fn_80055374(void) {
    return;
}

// .text:0x80055798 size:0x254
void fn_80055798(void) {
    return;
}

// .text:0x800559EC size:0x734
void fn_800559EC(void) {
    return;
}

// .text:0x80056120 size:0x8A8
void fn_80056120(void) {
    return;
}

// .text:0x800569C8 size:0x11C
/* Selects screen transition `id`, keeping the previous target. */
static inline void setTransition(u8 id) {
    lbl_8034E978.id = id;
    lbl_8034E978.previous = lbl_8034E978.next;
    lbl_8034E978.next = lbl_800FEF70[id].next;
}

// Starts the fn_80056120 task (priority 0x3000) with the screen transition for the current
// settings: 6 or 7 normally and 0x14 or 0x15 in mode 5, the odd ones (with an fn_80053FE8 task)
// when unk_0x06 is 2.
void fn_800569C8(void) {
    if (g_d_GameSettings.unk_0x06 == 2) {
        fn_800B0A5C_insertQueue(fn_80053FE8, 0);
        if (g_d_GameSettings.mode == 5) {
            setTransition(0x15);
        } else {
            setTransition(7);
        }
    } else if (g_d_GameSettings.mode == 5) {
        setTransition(0x14);
    } else {
        setTransition(6);
    }
    fn_800B0A5C_insertQueue(fn_80056120, 0x3000);
}

// .text:0x80056AE4 size:0x48C
void drawStarProgressionMenu(void) {
    return;
}

// .text:0x80056F70 size:0x350
void someChallengeStarFunction(void) {
    return;
}

// .text:0x800572C0 size:0x430
void someChallengeStarFunction2(void) {
    return;
}

// .text:0x800576F0 size:0x518
void challengeCheckStarsMenuLoading(void) {
    return;
}

// .text:0x80057C08 size:0xA4
// Queue task (first run) of the challenge star menu: starts script lbl_80108048, gives the nine
// lineup objects their index (in the high half of unk5C) and character (fn_800363D8 on scene
// items 0x15..0x1D with the team's charIDs), then hands over to challengeCheckStarsMenuLoading.
void starMenu(void) {
    /* Non-matching: the task pointer is loaded into r3 then copied (target: r28 first), and the
       +12 object offset is folded into the load displacement (target adds 12 to the index). */
    Gap800528ACTask* task = lbl_803CC1B8;
    s32 i;

    fn_80034E20(task, &lbl_80108048);
    for (i = 0; i < 9; i++) {
        lbl_80371C30[task->index + i + 12].object->unk5C = i << 16;
        fn_800363D8(task, i + 0x15, 1, 0x83, inMemRoster[0][i].charID);
    }
    lbl_803CC1B8->callback = challengeCheckStarsMenuLoading;
}

// .text:0x80057CAC size:0x3A4
void fn_80057CAC(void) {
    return;
}

// .text:0x80058050 size:0x344
void fn_80058050(void) {
    return;
}

// .text:0x80058394 size:0x2B0
void fn_80058394(void) {
    return;
}

// .text:0x80058644 size:0x4DC
/* Populate the player detail card with fielding abilities, hit trajectory and batting stance. */
void fn_80058644(Gap800528ACTask* task) {
    s16 charID;
    s32 mask, slot;
    u8 pushPull, highLow, stance;
    if (!lbl_803297E0.abilityState[lbl_803297E0.selected]) {
        slot = lbl_803297E0.selectedSlot[lbl_803297E0.selected] - 1;
        charID = inMemRoster[lbl_803297E0.selected][slot].charID;
        mask = inMemRoster[lbl_803297E0.selected][slot].traits;
        pushPull = inMemRoster[lbl_803297E0.selected][slot].trajectoryPushPull;
        highLow = inMemRoster[lbl_803297E0.selected][slot].trajectoryHighLow;
        stance = inMemRoster[lbl_803297E0.selected][slot].battingStance;
        lbl_80371C30[task->index + 291].object->unk5C = charID << 16;
        lbl_80371C30[task->index + 292].object->unk5C = fn_80064918(charID) << 16;
        lbl_80371C30[task->index + 301].object->unk5C = charID << 16;
        fn_80059458(task, lbl_803297E0.selected, mask);
        lbl_80371C30[task->index + 295].object->unk5C = 0x0;
        lbl_80371C30[task->index + 296].object->unk5C = 0x10000;
        lbl_80371C30[task->index + 297].object->unk5C = 0x20000;
        lbl_80371C30[task->index + 298].object->unk5C = 0x30000;
        lbl_80371C30[task->index + 299].object->unk5C = 0x40000;
        lbl_80371C30[task->index + 300].object->unk5C = 0x50000;
        lbl_80371C30[task->index + 283].object->unk5C = 0;
        lbl_80371C30[task->index + 284].object->unk5C = 0;
        lbl_80371C30[task->index + 285].object->unk5C = 0;
        lbl_80371C30[task->index + 286].object->unk5C = 0;
        lbl_80371C30[task->index + 287].object->unk5C = 0;
        lbl_80371C30[task->index + 288].object->unk5C = 0;
        switch (pushPull) {
        case 0:
            lbl_80371C30[task->index + 283].object->playback = 1;
            lbl_80371C30[task->index + 284].object->playback = 0;
            lbl_80371C30[task->index + 285].object->playback = 0;
            break;
        case 1:
            if (!stance) {
                lbl_80371C30[task->index + 283].object->playback = 0;
                lbl_80371C30[task->index + 284].object->playback = 1;
                lbl_80371C30[task->index + 285].object->playback = 0;
            } else {
                lbl_80371C30[task->index + 283].object->playback = 0;
                lbl_80371C30[task->index + 284].object->playback = 0;
                lbl_80371C30[task->index + 285].object->playback = 1;
            }
            break;
        case 2:
            if (!stance) {
                lbl_80371C30[task->index + 283].object->playback = 0;
                lbl_80371C30[task->index + 284].object->playback = 0;
                lbl_80371C30[task->index + 285].object->playback = 1;
            } else {
                lbl_80371C30[task->index + 283].object->playback = 0;
                lbl_80371C30[task->index + 284].object->playback = 1;
                lbl_80371C30[task->index + 285].object->playback = 0;
            }
            break;
        }
        switch (highLow) {
        case 0:
            lbl_80371C30[task->index + 286].object->playback = 1;
            lbl_80371C30[task->index + 287].object->playback = 0;
            lbl_80371C30[task->index + 288].object->playback = 0;
            break;
        case 1:
            lbl_80371C30[task->index + 286].object->playback = 0;
            lbl_80371C30[task->index + 287].object->playback = 1;
            lbl_80371C30[task->index + 288].object->playback = 0;
            break;
        case 2:
            lbl_80371C30[task->index + 286].object->playback = 0;
            lbl_80371C30[task->index + 287].object->playback = 0;
            lbl_80371C30[task->index + 288].object->playback = 1;
            break;
        }
        lbl_80371C30[task->index + 302].object->flags |= 2;
        lbl_80371C30[task->index + 302].object->playback = 1;
        lbl_80371C30[task->index + 281].object->playback = 1;
        lbl_80371C30[task->index + 289].object->unk5C = 0;
        lbl_80371C30[task->index + 289].object->playback = 1;
        lbl_80371C30[task->index + 307].object->flags &= ~2;
        lbl_80371C30[task->index + 307].object->playback = 0;
        lbl_80371C30[task->index + 303].object->playback = 4;
        lbl_803297E0.abilityState[lbl_803297E0.selected] = 1;
    }
}

// .text:0x80058B20 size:0x2EC
void fn_80058B20(void) {
    return;
}

// .text:0x80058E0C size:0x64C
void fn_80058E0C(void) {
    return;
}

// .text:0x80059458 size:0x27C
#pragma dont_inline on
void fn_80059458(Gap800528ACTask* task, u8 side, s32 mask) {
    return;
}
#pragma dont_inline reset

// .text:0x800596D4 size:0x464
void fn_800596D4(void) {
    return;
}

// .text:0x80059B38 size:0x818
void starMissionRelated1(void) {
    return;
}

// .text:0x8005A350 size:0xC18
void fn_8005A350(void) {
    return;
}

// .text:0x8005AF68 size:0x330
void fn_8005AF68(void) {
    return;
}

// .text:0x8005B298 size:0x4C8
void fn_8005B298(void) {
    return;
}

// .text:0x8005B760 size:0x3FC
void fn_8005B760(void) {
    return;
}

// .text:0x8005BB5C size:0x3E4
void fn_8005BB5C(void) {
    return;
}

// .text:0x8005BF40 size:0x370
void fn_8005BF40(void) {
    return;
}

// .text:0x8005C2B0 size:0x314
void fn_8005C2B0(void) {
    return;
}

// .text:0x8005C5C4 size:0x26C
void fn_8005C5C4(void) {
    return;
}

// .text:0x8005C830 size:0x4B4
void fn_8005C830(void) {
    return;
}

// .text:0x8005CCE4 size:0x1130
void fn_8005CCE4(void) {
    return;
}

// .text:0x8005DE14 size:0xBC4
void fn_8005DE14(void) {
    return;
}

// .text:0x8005E9D8 size:0x2B0
void fn_8005E9D8(void) {
    return;
}

// .text:0x8005EC88 size:0x3E0
void fn_8005EC88(void) {
    return;
}

// .text:0x8005F068 size:0x6CC
void fn_8005F068(void) {
    return;
}

// .text:0x8005F734 size:0x29C
void fn_8005F734(void) {
    return;
}

// .text:0x8005F9D0 size:0x2D0
/* Advance the lineup panels after all five transition animations finish. */
void fn_8005F9D0(Gap800528ACTask* task, s32 side) {
    s32 count, expected;
    if ((u32)__cntlzw(1 - lbl_803C66B0.lineupPhase[side]) >> 5) {
        expected = 1;
        count = fn_80042DA8(task, side + 4, 20) != 0;
        if (g_d_GameSettings.mode != 5) {
            if (!g_d_GameSettings._pad8[8] && side != 0) {
                count += fn_80042DA8(task, side, 30) != 0;
                count += fn_80042DA8(task, side + 10, 10) != 0;
                count += fn_80042DA8(task, side + 18, 20) != 0;
                expected += 4;
                count += fn_80042DA8(task, side + 20, 10) != 0;
            } else {
                count += fn_80042DA8(task, side, 20) != 0;
                count += fn_80042DA8(task, side + 10, 10) != 0;
                count += fn_80042DA8(task, side + 18, 10) != 0;
                expected += 4;
                count += fn_80042DA8(task, side + 20, 10) != 0;
            }
        } else {
            count += fn_80042DA8(task, side, 20) != 0;
            count += fn_80042DA8(task, side + 10, 10) != 0;
            count += fn_80042DA8(task, 18, 10) != 0;
            expected += 4;
            count += fn_80042DA8(task, 20, 10) != 0;
        }
        if (count == expected) {
            if (!g_d_GameSettings._pad8[8]) {
                lbl_803297E0.phase[side] = 1;
                if (lbl_803297E0.phase[0] && lbl_803297E0.phase[1]) {
                } else {
                    return;
                }
                {
                    lbl_803297E0.phase[0] = lbl_803297E0.phase[1] = 0;
                    fn_80062674(0);
                    fn_80062674(1);
                    lbl_803C66B0.lineupPhase[0] = 2;
                    lbl_803C66B0.lineupPhase[1] = 2;
                    if (g_d_GameSettings.mode == 5) {
                        fn_800625A4(0, 0x45);
                    }
                }
            } else {
                fn_80062674(side);
                lbl_803C66B0.lineupPhase[side] = 2;
            }
        }
    }
}

// .text:0x8005FCA0 size:0x4E4
void fn_8005FCA0(void) {
    return;
}

// .text:0x80060184 size:0x1A18
void fn_80060184(void) {
    return;
}

// .text:0x80061B9C size:0x7D0
void fn_80061B9C(void) {
    return;
}

// .text:0x8006236C size:0x20C
/* Choose the next roster screen and enqueue its menu tasks. */
void SetMenuNumber(void) {
    s32 i;
    u8 found = 0;
    s16 id;
    u8 screen;
    if (g_d_GameSettings.unk_0x06 != 2) {
        if (g_d_GameSettings.mode == 5) {
            id = 22;
        } else {
            for (i = 0; i < 54; ++i) {
                if (lbl_80361B20.characterFlags[i] != 0) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                id = 4;
            } else {
                id = 3;
            }
        }
        lbl_8034E978.id = id;
        lbl_8034E978.previous = lbl_8034E978.next;
        lbl_8034E978.next = lbl_800FEF70[id].next;
    }
    screen = lbl_803297E0.screens[lbl_803297E0.selected];
    if (screen != 2 && screen != 3) {
        if (g_d_GameSettings.mode == 5 && lbl_803297E0.extraTask != 0 && lbl_80361B20.extraTaskShown == 0) {
            fn_800B0A5C_insertQueue(fn_8006CF6C, 0x3000);
        }
        fn_800B0A5C_insertQueue(fn_80061B9C, 0x3000);
    } else if (screen == 2) {
        fn_800B0A5C_insertQueue(fn_80058050, 0x3000);
    } else {
        fn_800B0A5C_insertQueue(starMenu, 0x3000);
    }
}
