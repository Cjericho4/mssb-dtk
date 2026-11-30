#include "Unknown/File_0x8004abd8.h"
#include "Unknown/File_0x8004ac00.h"
#include "Unknown/File_0x8004ad54.h"
#include "game/ball/collision_primitives.h"
#include "Dolphin/mtx.h"
#include "HugeAnimStruct.h"
#include "Unknown/File_0x8001b80c.h"
#include "static/UnknownHomes_Static.h"

// 0x8004ABD8-0x8004B284: one translation unit by its .sdata/.sbss/.sdata2/.data
// (docs/splits.md, 2026-11-21): the former File_0x8004abd8.c, File_0x8004ac00.c
// and File_0x8004ad54.c plus fn_8004ACC4 ... fn_8004B270, which have no C yet.

extern BOOL changesToZeroOnBlackTransitionScreen;
extern s32 lbl_803CBCFC;
extern BOOL setHandOnFireAsPitcher;

void Set_803cb848(BOOL value) {
    changesToZeroOnBlackTransitionScreen = value;
}

s32 fn_8004ABE0(void) {
    return lbl_803CBCFC;
}

BOOL marioHandOnFire_endFireAnimation(BOOL clear) {
    BOOL wasOnFire = setHandOnFireAsPitcher;
    if (clear) {
        setHandOnFireAsPitcher = FALSE;
    }
    return wasOnFire;
}

extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;

extern s32 lbl_803CBCF8;
extern s32 lbl_803CB850;

void fn_8004C19C(fn_80024C6C_s* obj, int arg1, int arg2, f32 frame);

void newPitcherEnteringGame(fn_80024C6C_s* obj, int arg1, int arg2, f32 frame) {
    if (lbl_80366158._28 == 1) {
        return;
    }
    if (obj->_252 == 0) {
        if (frame >= (f32)lbl_803CBCF8 && frame <= (f32)lbl_803CB850) {
            setHandOnFireAsPitcher = TRUE;
            if (frame == 0.5) {
                lbl_803CBCFC = TRUE;
            } else {
                lbl_803CBCFC = FALSE;
            }
        }
    } else if (obj->_252 == 18) {
        fn_8004C19C(obj, arg1, arg2, frame);
    }
}

/* Effect-spawn parameters the foot / hand effects patch before spawning. */
typedef struct HandEffectParams {
    /* 0x00 */ u32 texture;
    /* 0x04 */ u8 _04[0x3C];
    /* 0x40 */ u32 color;
    /* 0x44 */ u8 _44[0xC];
} HandEffectParams; // size 0x50

typedef void (*HandEffectFn)();

extern HandEffectFn lbl_800FBE64[11];
extern HandEffectParams lbl_800FBEA4;
extern u32 lbl_800FBE90[5];
extern u8 lbl_800FBDEC[0x75];
extern u8 lbl_800FC0FC[][3];
extern HandEffectParams* lbl_803CB84C;
extern s32 lbl_803CBD04;
extern s32 lbl_803CBD08;
extern void* lbl_803CBD0C;
extern f32 lbl_803CC808;
extern void fn_8002F1AC(Vec* pos, s32 id);
extern void fn_8002F258(Vec* pos, s32 id, void* params);
extern void fn_80030D88(Vec* pos, Vec* vec, void* params, s32 count);

s32 fn_8004ACC4(BOOL clear) {
    s32 old = lbl_803CBD04;

    if (clear) {
        lbl_803CBD04 = 0;
    }
    return old;
}

s32 fn_8004ACDC(BOOL clear) {
    s32 old = lbl_803CBD08;

    if (clear) {
        lbl_803CBD08 = 0;
    }
    return old;
}

void fn_8004ACF4(fn_80024C6C_s* obj, int arg1, int arg2, f32 frame) {
    s8 state = obj->_252;

    if (state >= 0x30 && state < 0x34 && frame < lbl_803CC808) {
        lbl_803CBD04 = 1;
    }
    lbl_800FBE64[2](obj, arg1, arg2, frame);
}

int stadiumCollisionRelated(STADIUM_ID stadiumID, int collisionType) {
    int baseType = collisionType & 0x7F;
    int ret;

    switch (stadiumID) {
    case STADIUM_ID_MARIO_STADIUM:
        if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = 1;
        } else {
            ret = 0;
        }
        break;
    case STADIUM_ID_BOWSERS_CASTLE:
        ret = 5;
        break;
    case STADIUM_ID_WARIO_PALACE:
        if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = 11;
        } else {
            ret = 10;
        }
        break;
    case STADIUM_ID_YOHSI_PARK:
        if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = 7;
        } else {
            ret = 6;
        }
        break;
    case STADIUM_ID_PEACH_GARDEN:
        if (baseType == BALL_COLLISION_TYPE_WATER) {
            ret = 4;
        } else if (baseType == BALL_COLLISION_TYPE_GRASS) {
            ret = 3;
        } else {
            ret = 2;
        }
        break;
    case STADIUM_ID_DK_JUNGLE:
        if (baseType == BALL_COLLISION_TYPE_WATER) {
            ret = 9;
        } else {
            ret = 8;
        }
        break;
    case STADIUM_ID_TOY_FIELD:
        ret = 12;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

static inline void footEffect(s32 index) {
    u8* obj = (u8*)hugeAnimStruct.objects[index];
    Vec v;
    Mtx rot;
    u32 color;
    s32 type;

    color = (u8)lbl_800FC0FC[stadiumCollisionRelated(g_d_GameSettings.StadiumID, obj[0x275])][1] << 16;
    color = ((u8)lbl_800FC0FC[stadiumCollisionRelated(g_d_GameSettings.StadiumID, obj[0x275])][0] << 24) | color;
    type = stadiumCollisionRelated(g_d_GameSettings.StadiumID, obj[0x275]);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    lbl_800FBEA4.color = ((u8)lbl_800FC0FC[type][2] << 8) | color;
    PSMTXRotRad(rot, 'Y', *(f32*)(obj + 0x44));
    PSMTXMultVec(rot, &v, &v);
    fn_80030D88((Vec*)(obj + 0x34), &v, lbl_803CB84C, 5);
    if ((s8)obj[0x252] != 0xE && (s8)obj[0x252] != 0x25) {
        if (obj[0x276] & 2) {
            getAnimRelatedCoordinates(index, 0x1E, (struct _VecXYZ*)&v);
            fn_8002F1AC(&v, index * 2);
        }
        if (obj[0x276] & 4) {
            getAnimRelatedCoordinates(index, 0x22, (struct _VecXYZ*)&v);
            fn_8002F1AC(&v, index * 2 + 1);
        }
    }
}

void fn_8004AE18(s32 index) {
    footEffect(index);
}

void fn_8004AFA8(s32 index) {
    u8* obj = (u8*)hugeAnimStruct.objects[index];
    Vec v;

    lbl_803CB84C->texture = (u32)lbl_803CBD0C;
    lbl_800FBE90[0] = (u32)lbl_803CBD0C;
    if ((s8)obj[0x252] != 0xE && (s8)obj[0x252] != 0x25) {
        footEffect(index);
        if (obj[0x276] & 2) {
            getAnimRelatedCoordinates(index, 0x1E, (struct _VecXYZ*)&v);
            fn_8002F258(&v, index * 2, lbl_800FBE90);
        }
        if (obj[0x276] & 4) {
            getAnimRelatedCoordinates(index, 0x22, (struct _VecXYZ*)&v);
            fn_8002F258(&v, index * 2 + 1, lbl_800FBE90);
        }
    }
}

void fn_8004B1B8(void* texture) {
    lbl_803CBD0C = texture;
}

void fn_8004B1C0(s32 type, s32 a, s32 b, s32 c) {
    if (type != 0xB) {
        lbl_800FBE64[type](a, b, c);
    }
}

void fn_8004B208(s32 a, s32 index, s32 c) {
    s32 type;

    if (changesToZeroOnBlackTransitionScreen != 0 && index >= 0 && index < 0x75) {
        type = (s8)lbl_800FBDEC[index];
        if (type != 0xB) {
            lbl_800FBE64[type](a, index, c);
        }
    }
}

void fn_8004B270(void) {
    lbl_803CBD0C = NULL;
    lbl_803CBD08 = 0;
    lbl_803CBD04 = 0;
}
