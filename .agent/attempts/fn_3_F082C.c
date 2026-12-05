/* fn_3_F082C NONMATCHING (sta_c5.c), 23 differing lines of 480 (2026-12-05, fable-2).
 * Appended to the unit source this compiles as is (batch candidate). Remaining:
 *  1. Blocked: the inlined copy of fn_3_EF408 reads lbl_3_data_1B9A4 as `addi r6, r31, 0x184; lfsx f2, r6, r0;
 *     add r5, r6, r0; lfs f1, 8(r5)` (the table as an opaque object at data base + 0x184). Any overlay-struct or
 *     pointer-parameter spelling folds to `add r5, r31, r0; lfs 0x184(r5); lfs 0x18c(r5)`. Same pooled-statics
 *     problem as fn_3_EECF4 (see .agent/units/game__game__sta_c5.md).
 *  2. `ang = 0.017453292f * -obj->rot`: f0/f1 swapped (target: const in f0, rot in f1). `ang = -rot; ang *= k`
 *     flips the fmuls operands instead.
 * Structure: fielder loop with by-value fn_3_EF55C, then switch (unkC6) with inlined fn_3_EF21C (emit dust, takes the
 * data base), fn_3_EF7B4 (`!= 0` kept: test the inline's result with `!= 0`) and fn_3_EF408.
 * `next.y = obj->y + dy` needs dy as a local (a literal 0.0f folds away). c declared before ang (f31 / f30).
 * In the real file the three inlines should be `static inline` above fn_3_EF21C with one-line wrappers
 * (emitDustX wrapper = 70 lines off as written here: fn_3_EF21C keeps `d` as a local; faceSpotX wrapper 16 off).
 */
typedef struct DataX {
    s32 emitter0; u8 _pad4[0x154 - 0x4];
    s32 emitPeriod[3]; f32 emitScale[3]; u8 _pad16C[0x174 - 0x16C]; f32 emitArg174;
    u8 _pad178[0x184 - 0x178];
    StaC5Spot spots[7];
} DataX;
#define DX ((DataX*)&lbl_3_data_1B820)
static inline void emitDustX(StaC5SpotObj* obj, DataX* d) {
    s32 stadium; u8 vol; u8 pan; SND_VOICEID vid;
    if (g_GameLogic.gameStatus != 2) { return; }
    if (!fn_800527C4((Vec*)&obj->x)) { return; }
    switch (obj->unkC6) {
    case 0:
        if (obj->unkC7 % d->emitPeriod[0] == 0) { fn_80064430((Vec*)&obj->x, 0, d->emitScale[0], 0.0f); }
        break;
    case 1:
        if (obj->unkC7 % d->emitPeriod[1] == 0) { fn_80064430((Vec*)&obj->x, 0, d->emitScale[1], 0.0f); }
        break;
    case 2:
        if (obj->unkC7 % d->emitPeriod[2] == 0) {
            fn_80064430((Vec*)&obj->x, 1, d->emitScale[2], d->emitArg174);
            stadium = g_d_GameSettings.StadiumID;
            if (g_d_GameSettings.GameModeSelected == 6) { vol = lbl_3_data_84B8[0][8].vol; } else { vol = lbl_3_data_8404[stadium][8].vol; }
            vid = sndFXStartEx(lbl_3_data_81DC[stadium] + 8, vol, 0x3F, 0);
            if (g_d_GameSettings.GameModeSelected == 6) { pan = lbl_3_data_84B8[0][8].pan; } else { pan = lbl_3_data_8404[stadium][8].pan; }
            sndFXCtrl(vid, 0x5B, pan);
        }
        break;
    }
}
static inline void faceSpotX(StaC5SpotObj* obj, StaC5Spot* spots) {
    Vec toSpot; Vec facing; Vec cross; f32 ang; f32 dot;
    toSpot.x = spots[obj->spotIdx].x - obj->x;
    toSpot.y = 0.0f;
    toSpot.z = spots[obj->spotIdx].z - obj->z;
    PSVECNormalize(&toSpot, &toSpot);
    ang = -(0.017453292f * obj->rot);
    facing.x = cos(ang);
    facing.y = 0.0f;
    facing.z = sin(ang);
    PSVECNormalize(&facing, &facing);
    dot = PSVECDotProduct(&toSpot, &facing);
    if (dot < -1.0) { dot = -1.0f; }
    obj->turnAngle = 57.29578f * (f32)acos(dot);
    PSVECCrossProduct(&toSpot, &facing, &cross);
    if (cross.y < 0.0f) { obj->turnDir = 1; } else { obj->turnDir = -1; }
    obj->unkC6 = 0;
}
static inline s32 outsideX(EF55C_Arg arg0, u8 arg1) { return fn_3_EF55C(arg0, arg1) != 0; }
void fn_3_F082C(StaC5SpotObj* obj) {
    DataX* d = DX;
    Fielder* fielder;
    u32 i;
    Vec next;
    f32 c; f32 ang; f32 s; f32 dx; f32 dy; f32 dz; s32 out;

    for (i = 0; i < 9; i++) {
        fielder = &g_Fielders[i];
        if (fielder == NULL) {
            break;
        }
        if (!fn_3_EF55C(*(EF55C_Arg*)fielder->pos, obj->unkC5) && fielder->unk15C <= 0.0f) {
            obj->unkC1 = i;
            obj->unkC6 = 2;
            fn_3_B97DC(obj->animState, lbl_3_bss_B154[1]);
            return;
        }
    }
    switch (obj->unkC6) {
    case 0:
        emitDustX(obj, d);
        if (obj->turnAngle > 0.0f) {
            if (obj->turnAngle < 0.5) {
                obj->rot += obj->turnDir * obj->turnAngle;
                obj->turnAngle = 0.0f;
            } else {
                obj->rot += 0.5 * obj->turnDir;
                obj->turnAngle -= 0.5;
            }
            obj->unkC7++;
        } else {
            obj->unkC7 = 0;
            obj->unkC6 = 1;
        }
        break;
    case 1:
        if (obj->unkC7 < 20) {
            obj->unkC7++;
            ang = 0.017453292f * -obj->rot;
            c = cos(ang);
            s = sin(ang);
            dx = 0.08 * c;
            dy = 0.0f;
            dz = 0.08 * s;
            next.x = obj->x + dx;
            next.y = obj->y + dy;
            next.z = obj->z + dz;
            if (outsideX(*(EF55C_Arg*)&next, obj->unkC5) != 0) {
                faceSpotX(obj, d->spots);
            } else {
                obj->x = next.x;
                obj->y = next.y;
                obj->z = next.z;
            }
        } else {
            if (fn_3_B7F70(10) < 8) {
                obj->unkC6 = 0;
                obj->turnAngle = fn_3_B7F70(60) + 1;
                obj->turnDir = fn_3_B7F70(2) * -1 + 1;
            }
            obj->unkC7 = 0;
        }
        emitDustX(obj, d);
        break;
    }
    CTRLSetTranslation(&obj->control, obj->x, -obj->y, obj->z);
    CTRLSetRotation(&obj->control, 0.0f, obj->rot, 0.0f);
}
