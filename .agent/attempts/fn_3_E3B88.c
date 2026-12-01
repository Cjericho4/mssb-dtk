/* Castle mechanism update. Set fn_3_E3B88(struct CastleRotObj*) in the unit header.
 * The pending differences are predominantly the actor/global base and float register allocation.
 * The external update functions can call these same inline bodies. Preserve their stack layouts.
 */
static inline void shrinkCastleMechanism(CastleRotObj* obj) {
    if (obj->shrinkTimer == 0) {
        obj->unkC8 = 0;
        obj->unkC4 = 0;
    } else {
        obj->scale -= 1.0857142857142859 / obj->shrinkFrames;
        obj->pos.y = -(1.2 * obj->scale);
        CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
        CTRLSetScale(&obj->control, obj->scale, obj->scale, obj->scale);
        obj->shrinkTimer--;
    }
}

static inline void spawnCastleBallEffect(CastleRotObj* obj, f32 time, f32 speed) {
    f32 angle;
    f32 x;


    if (time >= 20.0 && time - speed < 20.0 && lbl_800E8754[4] != 0) {
        angle = -obj->curRotation;
        angle = 0.017453292f * angle;
        x = obj->scale * (5.0 * sinf_kludge(angle)) + obj->pos.x;
        fn_3_CB7E8(x, -2.0 * obj->scale, obj->scale * (-5.0 * cosf_kludge(angle)) + obj->pos.z);
    }
}

static inline void triggerCastleAppearance(CastleRotObj* obj, VecXYZ* center, Vec* diff) {

    if (obj->unkC7 == 0 && g_Ball.AtBat_ContactResult < 2 && !(g_Ball.AtBat_Contact_BallPos.y > 11.0)) {
        *center = obj->pos;
        center->y += 1.4;
        PSVECSubtract((Vec*)&g_Ball.AtBat_Contact_BallPos, (Vec*)center, diff);
        diff->y = 0.0f;
        if (PSVECMag(diff) <= 12.5 &&
            !((g_Ball.currentStarSwing2 == 12) | ((g_Ball.currentStarSwing2 == 11) |
              ((g_Ball.currentStarSwing2 == 3) | (g_Ball.currentStarSwing2 == 4))))) {
            obj->unkC4 = 1;
            fn_3_E25D0_inline((castleThwompObj*)obj, 1);
            if (obj->unkC9 == 0) {
                obj->unkC8 = fn_3_B7F70(100) / 70;
            } else {
                obj->unkC8 = 0;
            }
            obj->shrinkTimer = 0;
            obj->shrinkFrames = lbl_3_rodata_29F4[fn_3_B7F70(3)];
            obj->unkC7 = 1;
            playCastleSound(3);
        }
    }
}

static inline void setCastleRestRotation(CastleRotObj *arg0) {
    RotTableEntry *entries = lbl_3_data_18ED0.entries;
    CTRLSetRotation((Control*)arg0, 0.0f,
                    entries[arg0->rotIdx].rotValues[0], 0.0f);
    arg0->curRotation = entries[arg0->rotIdx].rotValues[0];
}

static inline void setCastleRestPose(CastleRotObj* obj) {
    obj->control.type = 0;
    CTRLSetTranslation(&obj->control, lbl_3_data_18ED0.defs[obj->rotIdx].pos.x, 0.24f + lbl_3_data_18ED0.defs[obj->rotIdx].pos.y, lbl_3_data_18ED0.defs[obj->rotIdx].pos.z);
    PSVECScale((Vec*)&lbl_3_data_18ED0.defs[obj->rotIdx].pos, 1.0f, (Vec*)&obj->pos);
    obj->pos.y -= 0.24f;
    setCastleRestRotation(obj);
    CTRLSetScale(&obj->control, 0.2f, 0.2f, 0.2f);
    obj->scale = 0.2f;
}

static inline void releaseCastleBall(CastleRotObj* obj) {
    if (obj->unkCA != 0) {
        fn_3_65F4();
        obj->unkCA = 0;
        obj->rotSpeed = 0.0f;
    }
}

static inline void resetCastleMechanism(CastleRotObj* obj) {
    setCastleRestPose(obj);
    fn_3_E25D0_inline((castleThwompObj*)obj, 0);
    obj->shrinkTimer = 0;
    obj->unkC4 = 0;
    obj->unkC7 = 0;
    obj->unkC8 = 0;
    releaseCastleBall(obj);
}

extern const f32 lbl_3_rodata_2AC0;
static inline void launchCastleBall(CastleRotObj* obj) {
    f32 speed = obj->anim->speed;
    s32 index = obj->animIndex;
    f32 ang;
    f32 x;
    f32 z;
    f32 t;

    if ((s32)index == 7) {
        obj->curRotation += obj->rotSpeed;
        CTRLSetRotation(&obj->control, 0.0f, obj->curRotation, 0.0f);
        return;
    }
    if (obj->animTime >= 20.0 && obj->animTime - speed < 20.0) {
        ang = obj->launchAngle;
        ang = lbl_3_rodata_2AC0 * ang;
        t = sin(ang);
        x = obj->pos.x + obj->scale * (5.0 * t);
        t = cos(ang);
        z = obj->pos.z + obj->scale * (-5.0 * t);
        g_Ball.AtBat_Contact_BallPos.x = x;
        g_Ball.AtBat_Contact_BallPos.y = 2.0 * obj->scale;
        g_Ball.AtBat_Contact_BallPos.z = z;
        t = sin(ang);
        g_Ball.physicsSubstruct.velocity.x = 0.1 * t;
        g_Ball.physicsSubstruct.velocity.y = 0.0f;
        t = cos(ang);
        g_Ball.physicsSubstruct.velocity.z = 0.1 * -t;
        fn_3_65F4();
        obj->unkCA = 0;
        playCastleSound(1);
    }
}

void fn_3_E3B88(CastleRotObj* actor) {
    CastleRotObj* obj = actor;
    if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        if (obj->unkC4 != 0) {
            resetCastleMechanism(obj);
        } else if (obj->unkC7 != 0) {
            setCastleRestRotation(obj);
            fn_3_E25D0_inline((castleThwompObj*)obj, 0);
            releaseCastleBall(obj);
            obj->unkC7 = 0;
        }
    } else {
        if (obj->unkCA != 0) {
            Mtx bone, world;
            Vec origin = {0.0f, 0.0f, 0.0f};
            PSMTXCopy(obj->anim->actor->boneArray[17]->forwardMtx, bone);
            CTRLBuildMatrix(&obj->control, world);
            PSMTXConcat(world, bone, world);
            PSMTXMultVec(world, &origin, &origin);
            origin.y *= -1.0f;
            g_Ball.AtBat_Contact_BallPos.x = origin.x;
            g_Ball.AtBat_Contact_BallPos.y = origin.y;
            g_Ball.AtBat_Contact_BallPos.z = origin.z;
        }
        if (g_Ball.AtBat_ContactResult >= 2 && obj->unkC4 != 0 && obj->unkC4 != 5) {
            obj->unkC4 = 5;
            if ((s32)obj->animIndex != 1) {
                fn_3_E25D0_inline((castleThwompObj*)obj, 9);
            } else {
                fn_800B4BC8(obj->anim->actor, 0);
            }
        }
        switch ((s32)obj->unkC4) {
        case 0: {
            Vec diff;
            VecXYZ center;
            triggerCastleAppearance(obj, &center, &diff);
            break;
        }
        case 1: fn_3_E3764(obj); break;
        case 2: fn_3_E3668(obj); break;
        case 3: launchCastleBall(obj); break;
        case 4: spawnCastleBallEffect(obj, obj->animTime, obj->anim->speed); break;
        case 5: shrinkCastleMechanism(obj); break;
        }
    }
    fn_3_E266C(obj);
    if (obj->unkC4 != 0 && obj->unkC4 < 5 && obj->unkC8 == 0) {
        fn_3_E2324(obj);
    }
}

