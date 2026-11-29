#include "challenge/rep_7BF0.h"
#pragma pool_data on
/* The bat simulation editor addresses all of its initialized tables from one base. */
extern ChallengeScriptData lbl_1_rodata_7C40, lbl_1_rodata_7C4C, lbl_1_rodata_7C64, lbl_1_rodata_7C84;
extern ChallengeScriptData lbl_1_rodata_7C98, lbl_1_rodata_7CAC, lbl_1_rodata_7CB8, lbl_1_rodata_7CC4;
extern ChallengeScriptData lbl_1_rodata_7CD0, lbl_1_rodata_7CDC, lbl_1_rodata_7CE8, lbl_1_rodata_7CF4;
extern ChallengeScriptData lbl_1_rodata_7D00, lbl_1_rodata_7D0C, lbl_1_rodata_7D18, lbl_1_rodata_7D24;
extern ChallengeScriptData lbl_1_rodata_7D30, lbl_1_rodata_7D3C, lbl_1_rodata_7D48, lbl_1_rodata_7D54;
extern ChallengeScriptData lbl_1_rodata_7D60, lbl_1_rodata_7D6C, lbl_1_rodata_7D78, lbl_1_rodata_7D84;
extern ChallengeScriptData lbl_1_rodata_7D90, lbl_1_rodata_7D9C, lbl_1_rodata_7DA8, lbl_1_rodata_7DB4;
extern ChallengeScriptData lbl_1_rodata_7DC0;

ChallengeScriptGlobals lbl_1_data_11300 = {
    {150000, 50000, 6250, 12500}, 5000, 500000, 2000000, {0, 0, 0}, {0, 0, 0}, 19, 0, 0
};

static struct {
    s32 stiffness, damping, restitution, radiusCap, radiusCut, massCut, speedCap, omegaCap, massCoefficient;
} batEnvironment = {
    100000000, 100, 100, 980665, 100, 100, 1000, 314000, 0
};

static Vec batPreviewCorners[8] = {
    {-0.5f, -0.5f, -0.5f},
    {0.5f, -0.5f, -0.5f},
    {0.5f, 0.5f, -0.5f},
    {-0.5f, 0.5f, -0.5f},
    {-0.5f, -0.5f, 0.5f},
    {0.5f, -0.5f, 0.5f},
    {0.5f, 0.5f, 0.5f},
    {-0.5f, 0.5f, 0.5f},
};

static u32 batPreviewFaceColors[6] = {
    0xFF0000FF, 0x00FF00FF, 0x0000FFFF, 0xFFFF00FF, 0xFF00FFFF, 0x00FFFFFF
};

static u32 batPreviewDisplayList[18] = {
    0x00000000, 0x00000000, 0x80001800, 0x00010002, 0x00030004, 0x01070106,
    0x01050100, 0x02040205, 0x02010201, 0x03050306, 0x03020302, 0x04060407,
    0x04030403, 0x05070504, 0x05000500, 0x00000000, 0x00000000, 0x00000000,
};

static ChallengeScriptData* defaultScriptData = &lbl_1_rodata_7C40;
ChallengeScriptData* lbl_1_data_11424[3] = {
    &lbl_1_rodata_7C4C, &lbl_1_rodata_7C64, &lbl_1_rodata_7C84
};

static ChallengeScriptEntry firstScriptEntries[] = {
    /* BACK TO PREV MENU */
    {8, &lbl_1_rodata_7C98, 0, 0, 0, 0, 0, NULL, 0x100, -1, fn_1_28AE0},
    /* BAT MENU */
    {8, &lbl_1_rodata_7CAC, 0, 0, 0, 0, 0, NULL, 0x100, 1, fn_1_28AE0},
    {0},
};

static ChallengeScriptEntry previewScriptEntries[] = {
    /* MAIN MENU */
    {8, &lbl_1_rodata_7C40, 0, 0, 0, 0, 0, NULL, 0x100, 0, fn_1_28AE0},
    {8, NULL, 0, 0, 0, 0, 0, NULL, 0x700, 0, fn_1_289E0},
    /* SIM NUM */
    {0, &lbl_1_rodata_7CB8, 1, 100, 1, 10, 20, &lbl_1_data_11300.mode, 0, 0, NULL},
    /* LENGTH */
    {1, &lbl_1_rodata_7CC4, 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300.bounds[0], 0, 0, NULL},
    /* CENTER */
    {1, &lbl_1_rodata_7CD0, 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300.bounds[1], 0, 0, NULL},
    /* RADIUS */
    {1, &lbl_1_rodata_7CDC, 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300.bounds[2], 0, 0, NULL},
    /* MASS */
    {1, &lbl_1_rodata_7CE8, 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300.bounds[3], 0, 0, NULL},
    /* FIRST POS */
    {1, &lbl_1_rodata_7CF4, -10000000, 10000000, 1000, 100, 10000, &lbl_1_data_11300.height, 0, 0, NULL},
    /* FIRST ROT */
    {1, &lbl_1_rodata_7D00, -18000000, 18000000, 100000, 10000, 1000000, &lbl_1_data_11300.rotation, 0, 0, NULL},
    /* VEL   X */
    {1, &lbl_1_rodata_7D0C, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.position[0], 0, 0, NULL},
    /* VEL   Y */
    {1, &lbl_1_rodata_7D18, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.position[1], 0, 0, NULL},
    /* VEL   Z */
    {1, &lbl_1_rodata_7D24, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.position[2], 0, 0, NULL},
    /* OMEGA X */
    {1, &lbl_1_rodata_7D30, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.normal[0], 0, 0, NULL},
    /* OMEGA Y */
    {1, &lbl_1_rodata_7D3C, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.normal[1], 0, 0, NULL},
    /* OMEGA Z */
    {1, &lbl_1_rodata_7D48, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.normal[2], 0, 0, NULL},
    /* AIR REG */
    {1, &lbl_1_rodata_7D54, -10000000, 10000000, 10, 100, 1000, &lbl_1_data_11300.frame, 0, 0, NULL},
    /* ENV K */
    {1, &lbl_1_rodata_7D60, -100000000, 100000000, 10000, 100000, 1000000, &batEnvironment.stiffness, 0, 0, NULL},
    /* ENV D */
    {1, &lbl_1_rodata_7D6C, -100000000, 100000000, 100, 1000, 10000, &batEnvironment.damping, 0, 0, NULL},
    /* ENV E */
    {1, &lbl_1_rodata_7D78, -100000000, 100000000, 10, 100, 1000, &batEnvironment.restitution, 0, 0, NULL},
    /* ENV MK */
    {1, &lbl_1_rodata_7D84, 0, 100000000, 1000, 10000, 100000, &batEnvironment.massCoefficient, 0, 0, NULL},
    /* ENV R CAP */
    {1, &lbl_1_rodata_7D90, 0, 100000000, 1000, 10000, 100000, &batEnvironment.radiusCap, 0, 0, NULL},
    /* ENV R CUT */
    {1, &lbl_1_rodata_7D9C, 0, 100000000, 10, 100, 1000, &batEnvironment.radiusCut, 0, 0, NULL},
    /* ENV M CUT */
    {1, &lbl_1_rodata_7DA8, 0, 100000000, 1000, 10000, 100000, &batEnvironment.massCut, 0, 0, NULL},
    /* ENV S CAP */
    {1, &lbl_1_rodata_7DB4, 0, 100000000, 100, 1000, 10000, &batEnvironment.speedCap, 0, 0, NULL},
    /* ENV O CAP */
    {1, &lbl_1_rodata_7DC0, 0, 100000000, 1000, 10000, 100000, &batEnvironment.omegaCap, 0, 0, NULL},
    {0},
};

static ChallengeScriptEntry* previewScripts[] = {firstScriptEntries, previewScriptEntries};

#pragma pool_data off

/* Keep the model, script editor and camera in retail BSS order. */
#pragma cplusplus on
#pragma pool_data on
#pragma force_active on
Rep7BF0View471D8 lbl_1_bss_47068;
ChallengeScript lbl_1_bss_471BC;
Rep7978Camera lbl_1_bss_471D8;
#pragma force_active reset
#pragma pool_data off
#pragma cplusplus off

#pragma pool_data on
/* The bat simulation editor addresses all of its initialized tables from one base. */
extern ChallengeScriptData lbl_1_rodata_7C40, lbl_1_rodata_7C4C, lbl_1_rodata_7C64, lbl_1_rodata_7C84;
extern ChallengeScriptData lbl_1_rodata_7C98, lbl_1_rodata_7CAC, lbl_1_rodata_7CB8, lbl_1_rodata_7CC4;
extern ChallengeScriptData lbl_1_rodata_7CD0, lbl_1_rodata_7CDC, lbl_1_rodata_7CE8, lbl_1_rodata_7CF4;
extern ChallengeScriptData lbl_1_rodata_7D00, lbl_1_rodata_7D0C, lbl_1_rodata_7D18, lbl_1_rodata_7D24;
extern ChallengeScriptData lbl_1_rodata_7D30, lbl_1_rodata_7D3C, lbl_1_rodata_7D48, lbl_1_rodata_7D54;
extern ChallengeScriptData lbl_1_rodata_7D60, lbl_1_rodata_7D6C, lbl_1_rodata_7D78, lbl_1_rodata_7D84;
extern ChallengeScriptData lbl_1_rodata_7D90, lbl_1_rodata_7D9C, lbl_1_rodata_7DA8, lbl_1_rodata_7DB4;
extern ChallengeScriptData lbl_1_rodata_7DC0;

ChallengeScriptGlobals lbl_1_data_11300 = {
    {150000, 50000, 6250, 12500}, 5000, 500000, 2000000, {0, 0, 0}, {0, 0, 0}, 19, 0, 0
};

static struct {
    s32 stiffness, damping, restitution, radiusCap, radiusCut, massCut, speedCap, omegaCap, massCoefficient;
} batEnvironment = {
    100000000, 100, 100, 980665, 100, 100, 1000, 314000, 0
};

static Vec batPreviewCorners[8] = {
    {-0.5f, -0.5f, -0.5f},
    {0.5f, -0.5f, -0.5f},
    {0.5f, 0.5f, -0.5f},
    {-0.5f, 0.5f, -0.5f},
    {-0.5f, -0.5f, 0.5f},
    {0.5f, -0.5f, 0.5f},
    {0.5f, 0.5f, 0.5f},
    {-0.5f, 0.5f, 0.5f},
};

static u32 batPreviewFaceColors[6] = {
    0xFF0000FF, 0x00FF00FF, 0x0000FFFF, 0xFFFF00FF, 0xFF00FFFF, 0x00FFFFFF
};

static u32 batPreviewDisplayList[18] = {
    0x00000000, 0x00000000, 0x80001800, 0x00010002, 0x00030004, 0x01070106,
    0x01050100, 0x02040205, 0x02010201, 0x03050306, 0x03020302, 0x04060407,
    0x04030403, 0x05070504, 0x05000500, 0x00000000, 0x00000000, 0x00000000,
};

static ChallengeScriptData* defaultScriptData = &lbl_1_rodata_7C40;
ChallengeScriptData* lbl_1_data_11424[3] = {
    &lbl_1_rodata_7C4C, &lbl_1_rodata_7C64, &lbl_1_rodata_7C84
};

static ChallengeScriptEntry firstScriptEntries[] = {
    /* BACK TO PREV MENU */
    {8, &lbl_1_rodata_7C98, 0, 0, 0, 0, 0, NULL, 0x100, -1, fn_1_28AE0},
    /* BAT MENU */
    {8, &lbl_1_rodata_7CAC, 0, 0, 0, 0, 0, NULL, 0x100, 1, fn_1_28AE0},
    {0},
};

static ChallengeScriptEntry previewScriptEntries[] = {
    /* MAIN MENU */
    {8, &lbl_1_rodata_7C40, 0, 0, 0, 0, 0, NULL, 0x100, 0, fn_1_28AE0},
    {8, NULL, 0, 0, 0, 0, 0, NULL, 0x700, 0, fn_1_289E0},
    /* SIM NUM */
    {0, &lbl_1_rodata_7CB8, 1, 100, 1, 10, 20, &lbl_1_data_11300.mode, 0, 0, NULL},
    /* LENGTH */
    {1, &lbl_1_rodata_7CC4, 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300.bounds[0], 0, 0, NULL},
    /* CENTER */
    {1, &lbl_1_rodata_7CD0, 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300.bounds[1], 0, 0, NULL},
    /* RADIUS */
    {1, &lbl_1_rodata_7CDC, 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300.bounds[2], 0, 0, NULL},
    /* MASS */
    {1, &lbl_1_rodata_7CE8, 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300.bounds[3], 0, 0, NULL},
    /* FIRST POS */
    {1, &lbl_1_rodata_7CF4, -10000000, 10000000, 1000, 100, 10000, &lbl_1_data_11300.height, 0, 0, NULL},
    /* FIRST ROT */
    {1, &lbl_1_rodata_7D00, -18000000, 18000000, 100000, 10000, 1000000, &lbl_1_data_11300.rotation, 0, 0, NULL},
    /* VEL   X */
    {1, &lbl_1_rodata_7D0C, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.position[0], 0, 0, NULL},
    /* VEL   Y */
    {1, &lbl_1_rodata_7D18, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.position[1], 0, 0, NULL},
    /* VEL   Z */
    {1, &lbl_1_rodata_7D24, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.position[2], 0, 0, NULL},
    /* OMEGA X */
    {1, &lbl_1_rodata_7D30, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.normal[0], 0, 0, NULL},
    /* OMEGA Y */
    {1, &lbl_1_rodata_7D3C, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.normal[1], 0, 0, NULL},
    /* OMEGA Z */
    {1, &lbl_1_rodata_7D48, -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300.normal[2], 0, 0, NULL},
    /* AIR REG */
    {1, &lbl_1_rodata_7D54, -10000000, 10000000, 10, 100, 1000, &lbl_1_data_11300.frame, 0, 0, NULL},
    /* ENV K */
    {1, &lbl_1_rodata_7D60, -100000000, 100000000, 10000, 100000, 1000000, &batEnvironment.stiffness, 0, 0, NULL},
    /* ENV D */
    {1, &lbl_1_rodata_7D6C, -100000000, 100000000, 100, 1000, 10000, &batEnvironment.damping, 0, 0, NULL},
    /* ENV E */
    {1, &lbl_1_rodata_7D78, -100000000, 100000000, 10, 100, 1000, &batEnvironment.restitution, 0, 0, NULL},
    /* ENV MK */
    {1, &lbl_1_rodata_7D84, 0, 100000000, 1000, 10000, 100000, &batEnvironment.massCoefficient, 0, 0, NULL},
    /* ENV R CAP */
    {1, &lbl_1_rodata_7D90, 0, 100000000, 1000, 10000, 100000, &batEnvironment.radiusCap, 0, 0, NULL},
    /* ENV R CUT */
    {1, &lbl_1_rodata_7D9C, 0, 100000000, 10, 100, 1000, &batEnvironment.radiusCut, 0, 0, NULL},
    /* ENV M CUT */
    {1, &lbl_1_rodata_7DA8, 0, 100000000, 1000, 10000, 100000, &batEnvironment.massCut, 0, 0, NULL},
    /* ENV S CAP */
    {1, &lbl_1_rodata_7DB4, 0, 100000000, 100, 1000, 10000, &batEnvironment.speedCap, 0, 0, NULL},
    /* ENV O CAP */
    {1, &lbl_1_rodata_7DC0, 0, 100000000, 1000, 10000, 100000, &batEnvironment.omegaCap, 0, 0, NULL},
    {0},
};

static ChallengeScriptEntry* previewScripts[] = {firstScriptEntries, previewScriptEntries};

#pragma pool_data off

// .text:0x0002858C size:0x434
/* Update free-camera orientation, translation and zoom from controller axes. */
void fn_1_2858C(Rep7978Camera* camera, u16 buttons, u16 held, u16 pressed, ChallengeAxes* axes) {
    Mtx rotation;
    Quaternion quaternion;
    Vec movement;
    if (held & 0x10) {
        fn_1_273D8(camera);
    } else {
        camera->angleX -= (((3.1415927f * camera->turnSpeed) / 180.0f) * (s8)axes->bytes[2] / 128.0f) / 60.0f;
        camera->angleY += (((3.1415927f * camera->turnSpeed) / 180.0f) * (s8)axes->bytes[3] / 128.0f) / 60.0f;
        while (camera->angleX < -3.1415927f) camera->angleX += 6.2831855f;
        while (camera->angleX >= 3.1415927f) camera->angleX -= 6.2831855f;
        if (camera->angleY < -3.1385248f) camera->angleY = -3.1385248f;
        else if (camera->angleY > 3.1385248f) camera->angleY = 3.1385248f;
        movement.y = movement.x = 0.0f;
        movement.z = 1.0f;
        PSVECCrossProduct(&movement, &camera->up, &camera->direction);
        PSVECNormalize(&camera->direction, &camera->direction);
        C_QUATRotAxisRad(&quaternion, &camera->direction, camera->angleY);
        PSMTXQuat(rotation, &quaternion);
        PSMTXMultVec(rotation, &movement, &camera->direction);
        C_QUATRotAxisRad(&quaternion, &camera->up, camera->angleX);
        PSMTXQuat(rotation, &quaternion);
        PSMTXMultVec(rotation, &camera->direction, &camera->direction);
        movement.x = (camera->moveSpeed * -(s8)axes->bytes[0] / 128.0f) / 60.0f;
        movement.z = (camera->moveSpeed * (s8)axes->bytes[1] / 128.0f) / 60.0f;
        movement.y -= (camera->moveSpeed * axes->bytes[4] / 150.0f) / 60.0f;
        movement.y += (camera->moveSpeed * axes->bytes[5] / 150.0f) / 60.0f;
        PSMTXMultVec(rotation, &movement, &movement);
        PSVECAdd(&camera->eye, &movement, &camera->eye);
        camera->height += camera->width * ((buttons & 0x400) != 0) / 60.0f;
        camera->height -= camera->width * ((buttons & 0x800) != 0) / 60.0f;
        camera->height = 0.1f * (camera->height == 0.0f) + camera->height * (camera->height != 0.0f);
        camera->scale = 1.0f / camera->height;
    }
}

// .text:0x000289C0 size:0x20
void fn_1_289C0(Rep7978Camera* camera) {
    fn_1_273D8(camera);
}

// .text:0x000289E0 size:0x100
s32 fn_1_289E0(ChallengeScript* script, u16 buttons) {
    ChallengeScriptGlobals* globals = &lbl_1_data_11300;
    switch ((s8)globals->selection) {
    case 0:
        if (buttons & 0x100) globals->selection = 2;
        else if (buttons & 0x400) {
            globals->pending = 1;
            globals->selection = 1;
        }
        break;
    case 1:
        if (buttons & 0x100) globals->selection = 2;
        else if (buttons & 0x200) globals->selection = 0;
        else if (buttons & 0x400) globals->pending = 1;
        break;
    case 2:
        if (buttons & 0x100) globals->selection = 1;
        else if (buttons & 0x200) globals->selection = 0;
        break;
    }
    script->entries[script->timer].data = lbl_1_data_11424[(s8)globals->selection];
    return 0;
}

// .text:0x00028AE0 size:0x154
s32 fn_1_28AE0(ChallengeScript* script, u16 buttons) {
    return 0;
}

#pragma pool_data on

// .text:0x00028C34 size:0xB4
/* Select the preview script, fill its optional first choice, and count the entries. */
void fn_1_28C34(ChallengeScript* script, s32 mode, ChallengeScriptData* data) {
    script->data = data != NULL ? data : defaultScriptData;
    script->kind = 0x10;
    script->state = 0;
    script->timer = 0;
    script->enabled = 1;
    script->entries = previewScripts[mode];
    if (mode == 1 && previewScriptEntries[1].data == NULL) {
        previewScriptEntries[1].data = lbl_1_data_11424[(s8)lbl_1_data_11300.selection];
    }
    for (script->count = 0; script->entries[script->count].data != NULL; script->count++) {
    }
}

#pragma pool_data off

// .text:0x00028CE8 size:0x374
void fn_1_28CE8(DrawingSceneStruct* scene) {
    return;
}

// .text:0x0002905C size:0x300
struct ChallengeTransformScript;
extern struct ChallengeTransformScript lbl_1_data_1133C;
void fn_800383BC(Rep7BF0View471D8* view);
void fn_80037054(Rep7BF0View471D8* view, struct ChallengeTransformScript* script);
void fn_1_2905C(void) {
    Mtx rotation;
    switch ((s8)lbl_1_data_11300.selection) {
    case 0:
        fn_80037768(&lbl_1_bss_47068, 2, lbl_1_data_11300.mode,
            lbl_1_data_11300.bounds[0] / 100000.0f, lbl_1_data_11300.bounds[1] / 100000.0f,
            lbl_1_data_11300.bounds[2] / 100000.0f, lbl_1_data_11300.bounds[3] / 100000.0f);
        lbl_1_bss_47068.direction.x = 0;
        lbl_1_bss_47068.direction.y = lbl_1_data_11300.height / 100000.0f;
        lbl_1_bss_47068.direction.z = 0;
        lbl_1_bss_47068.localPosition.x = lbl_1_data_11300.position[0] / 100000.0f;
        lbl_1_bss_47068.localPosition.y = lbl_1_data_11300.position[1] / 100000.0f;
        lbl_1_bss_47068.localPosition.z = lbl_1_data_11300.position[2] / 100000.0f;
        PSMTXMultVec(lbl_1_bss_47068.transform, &lbl_1_bss_47068.localPosition, &lbl_1_bss_47068.worldPosition);
        lbl_1_bss_47068.normal.x = lbl_1_data_11300.normal[0] / 100000.0f;
        lbl_1_bss_47068.normal.y = lbl_1_data_11300.normal[1] / 100000.0f;
        lbl_1_bss_47068.normal.z = lbl_1_data_11300.normal[2] / 100000.0f;
        PSMTXRotRad(rotation, 'X', 0.017453292f * (lbl_1_data_11300.rotation / 100000.0f));
        C_QUATMtx(&lbl_1_bss_47068.rotation, rotation);
        fn_800383BC(&lbl_1_bss_47068);
        break;
    case 1:
        if ((s8)lbl_1_data_11300.pending == 0) break;
        lbl_1_data_11300.pending = 0;
    case 2:
        lbl_1_bss_47068.frame = lbl_1_data_11300.frame / 100000.0f;
        fn_80037054(&lbl_1_bss_47068, &lbl_1_data_1133C);
        break;
    }
}

// .text:0x0002935C size:0xB8
void fn_1_2935C(Rep7BF0View471D8* view) {
    fn_80037768(view, 2, lbl_1_data_11300.mode, (f32)lbl_1_data_11300.bounds[0] / 100000.0f, (f32)lbl_1_data_11300.bounds[1] / 100000.0f, (f32)lbl_1_data_11300.bounds[2] / 100000.0f, (f32)lbl_1_data_11300.bounds[3] / 100000.0f);
}

// .text:0x00029414 size:0x78
void fn_1_29414(DrawingSceneStruct* scene) {
    if (scene->flag14 != 0) {
        fn_80048BEC(&lbl_1_bss_471BC, 0, 0);
    }
    fn_1_272DC(&lbl_1_bss_471D8, 0);
    fn_1_AF4(10, 10, 1.0f);
    fn_1_28CE8(scene);
}

// .text:0x0002948C size:0x15C
void fn_1_2948C(void) {
    return;
}

// .text:0x000295E8 size:0x460
void fn_1_295E8(void) {
    return;
}

// .text:0x00029A48 size:0x54
void fn_1_29A48(void) {
    fn_800AD038(lbl_80366158.unk8);
    fn_800A97D0(0x10, 0x1E);
    lbl_803CC1B8->currentDrawingItem->loadingState = 1;
    fn_800B0A14_removeQueue();
}

// .text:0x00029A9C size:0x1C0
void fn_1_29A9C(void) {
    return;
}
