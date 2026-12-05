/* fn_3_F4FBC NONMATCHING (sta_c5.c), 80 differing lines of 484, all registers (2026-12-05, fable-2).
 * Appended to the unit source this compiles as is (batch candidate; v0 is the function, v1/v2 wrappers).
 * Target: obj r30, bss r31, and in case 0 the inlined fn_3_F4DAC has step r29, i r30 (i reuses obj's register).
 * This candidate: obj r29, step r29, i r30; as a result the settings pointer / stadium of the sound inline swap
 * too, and three volatile temps around `step += 100 / num` (target r5 = num, r0 = 100, r4 = r).
 * Tried: 24 declaration orders of step/i/r in the inline x position of bss; i initialised late (i becomes
 * volatile); bss-pointer parameter instead of the two byte pointers; own bss local in the inline; static
 * functions under #pragma auto_inline; the body pasted into case 0 (block and function scope, both orders);
 * obj derived from &arg->control. fn_3_F4DAC as a wrapper of the inline is 32 lines off (keeps its own body);
 * fn_3_F4C4C as a wrapper of setVelX matches.
 * Needs: fn_3_F31E0 typed (StaC5PlacedObj* obj, f32 x, f32 z); StaC5Bss_AEE0 fields unk1, unk2 (u8).
 * Structure is right: face the ball (clamped to 90 degrees), then state 0 picks the drift target once per
 * play, state 1 launches when the ball starts falling, state 2 launches toward a ground ball.
 */
void fn_3_F31E0x(StaC5PlacedObj* obj, f32 x, f32 z);
#define F31E0(o,x,z) ((void (*)(StaC5PlacedObj*, f32, f32))fn_3_F31E0)(o,x,z)
static inline void pickDriftX(u8* first, u8* num) {
    Vec v;
    Vec n;
    Vec ref = {0.0f, 0.0f, 1.0f};
    u8 step = 100 / *num;
    u8 i = 0;
    f32 mag;
    f32 ang;
    f32 t;
    u8 r;
    StadiumObjectElem* obj;

    v.x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
    v.y = 0.0f;
    v.z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
    PSVECNormalize(&v, &n);
    mag = PSVECMag(&v);
    ang = 57.29578f * (f32)acos(PSVECDotProduct(&n, &ref));
    if (ang < 18.0f) {
        r = fn_3_B7F70(100);
        while (r / step) {
            step += 100 / *num;
            i++;
        }
        obj = &lbl_3_common_bss_350E4[0].src[i + *first];
    } else if (n.x < 0.0f) {
        obj = &lbl_3_common_bss_350E4[0].src[*first];
    } else {
        obj = &lbl_3_common_bss_350E4[0].src[*first + 1];
    }
    t = ang / 45.0f;
    if (!(mag > 90.0 * (1.0 - t) + 73.0f * t)) {
        if (mag > 52.0f) {
            obj->unkC4 = 1;
        } else {
            obj->unkC4 = 2;
        }
    }
}
static inline void setVelX(StaC5DriftObj* obj) {
    f32 rad;
    f32 s;
    f32 c;

    rad = -obj->angle;
    rad = 0.017453292f * rad;
    s = sin(rad);
    obj->vel.x = 3.0f * s;
    obj->vel.y = 0.0f;
    c = cos(rad);
    obj->vel.z = 3.0f * -c;
    PSVECScale(&obj->vel, -1.0f, &obj->vel);
}

void v1(void); void v2(StaC5DriftObj* obj); void v0(StaC5DriftObj* obj);
void v1(void) { pickDriftX(&lbl_3_bss_B21F, &lbl_3_bss_B220); }
void v2(StaC5DriftObj* obj) { setVelX(obj); }
typedef struct BssQ { u8 unk0; u8 unk1; u8 unk2; u8 _pad3[0x33F - 0x3]; u8 unk33F; u8 unk340; } BssQ;
void v0(StaC5DriftObj* obj) {
    BssQ* bss = (BssQ*)&lbl_3_bss_AEE0;
    Vec v;
    Vec n;
    Vec back = {0.0f, 0.0f, -1.0f};
    f32 dot;
    f32 angle;
    f32 mag;

    if (g_Ball.deadBallReason == 0) {
        v.x = g_Ball.AtBat_Contact_BallPos.x - obj->pos.x;
        v.y = 0.0f;
        v.z = g_Ball.AtBat_Contact_BallPos.z - obj->pos.z;
        PSVECNormalize(&v, &v);
        dot = PSVECDotProduct(&v, &back);
        if (dot > 1.0f) {
            dot = 1.0f;
        } else if (dot < -1.0f) {
            dot = -1.0f;
        }
        angle = 57.29578f * (f32)acos(dot);
        if (angle > 90.0f) {
            angle = 90.0f;
        }
        if (v.x < 0.0f) {
            angle = 360.0f - angle;
        }
        obj->angle = -angle;
        CTRLSetRotation(&obj->control, 0.0f, obj->angle, 0.0f);
    }
    switch (obj->unkC4) {
    case 0:
        if (g_Ball.AtBat_ContactResult < 2) {
            if (bss->unk2 == 0) {
                bss->unk2 = 1;
                if (fn_3_B7F70(100) + 1 > 63) {
                    bss->unk1 = 1;
                }
            }
            if (bss->unk1 == 0) {
                pickDriftX(&bss->unk33F, &bss->unk340);
                bss->unk1 = 1;
            }
        }
        break;
    case 1:
        if (g_Ball.physicsSubstruct.velocity.y < 0.0f) {
            obj->partner->unkC1 = 1;
            setVelX(obj);
            obj->unkC4 = 3;
            v.x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            v.y = 0.0f;
            v.z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
            mag = PSVECMag(&v);
            if (mag > 68.0f) {
                PSVECNormalize(&v, &n);
                PSVECScale(&n, 68.0f, &v);
            }
            if (mag < 52.0f) {
                PSVECNormalize(&v, &n);
                PSVECScale(&n, 52.0f, &v);
            }
            F31E0(obj->partner, v.x, v.z);
            playStadiumSound(0);
        }
        break;
    case 2:
        v.x = g_Ball.AtBat_Contact_BallPos.x;
        v.y = 0.0f;
        v.z = g_Ball.AtBat_Contact_BallPos.z;
        if (g_Ball.AtBat_ContactResult >= 2) {
            obj->unkC4 = 0;
        } else if (PSVECMag(&v) > 52.0f) {
            if (v.z < 45.0f) {
                v.z = 45.0f;
            }
            F31E0(obj->partner, v.x, v.z);
            setVelX(obj);
            obj->partner->unkC1 = 1;
            obj->unkC4 = 3;
            playStadiumSound(0);
        }
        break;
    }
}
