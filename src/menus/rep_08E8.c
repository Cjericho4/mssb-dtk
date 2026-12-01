#include "menus/rep_08E8.h"
#include "game/rep_1E08.h"
#include "math.h"
#include "Dolphin/gx.h"
#include "string.h"
#include "UnknownHeaders.h"
#include "menus/rep_0B08.h"
#include "menus/rep_10C0.h"
#include "menus/gap_3C03C.h"
#include "menus/gap_4B1AC.h"
#include "menus/rep_0F60.h"
#include "menus/gap_0.h"
#include "menus/gap_1B1BC.h"

extern u32 fn_80062890(s32 index);
extern f32 lbl_2_bss_55BC;
extern Vec lbl_2_data_13304;
extern Vec lbl_2_data_13310;
extern MenusAnimationResource lbl_2_data_12EC0[];

extern f32 lbl_2_bss_55B8;
extern Vec lbl_2_data_132EC;
extern Vec lbl_2_data_132F8;

static inline f32 menuMovementAngle(f32 x, f32 y) {
    if (0.0f == x && 0.0f == y) return 0.0f;
    return (f32)atan2(y, x);
}

extern s32 lbl_2_data_38B8;
extern s32 lbl_2_data_3840[][3];
extern s32 lbl_2_data_387C[][3];
extern f32 lbl_2_data_3804[][3];

extern u32 lbl_803CBD0C;
extern MenusEffectState* lbl_2_data_13374[];
extern void fn_80031CA4(Vec* position, MenusEffectState* state);

extern MenusDisplayConfig lbl_2_data_13228[];
extern u16 lbl_2_data_13238[];
extern void LITXForm(MenusLight* light, Mtx matrix);

// .text:0x00046C88 size:0x78
void fn_2_46C88(s32 index, s32 mode) {
    Vec position;
    fn_2_68690(0);
    fn_2_68DAC(index, &position);
    PSVECScale(&position, 2.0f, &position);
    lbl_2_data_13374[0]->type = lbl_803CBD0C;
    fn_80031CA4(&position, lbl_2_data_13374[0]);
}

// .text:0x00046D00 size:0x34
BOOL fn_2_46D00(void) {
    if (lbl_2_bss_1A8248->unk441C == 5 && lbl_2_bss_1A8248->unk4422 >= 6) return TRUE;
    return FALSE;
}

// .text:0x00046D34 size:0x60
static inline void updateChallengeCoins(s32 amount) {
    lbl_2_bss_1A8248->previousCounter = lbl_2_bss_1A8248->counter;
    lbl_2_bss_1A8248->counter += amount;
    if (lbl_2_bss_1A8248->counter > 999) lbl_2_bss_1A8248->counter = 999;
    if (lbl_2_bss_1A8248->counter < 0) lbl_2_bss_1A8248->counter = 0;
}

void fn_2_46D34(s32 amount) {
    updateChallengeCoins(amount);
}

// .text:0x00046D94 size:0x530
void fn_2_46D94(void) {
    return;
}

// .text:0x000472C4 size:0x234
void fn_2_472C4(void) {
    return;
}

// .text:0x000474F8 size:0x4
void fn_2_474F8(void) {
    return;
}

// .text:0x000474FC size:0x44
void fn_2_474FC(void) {
    hugeAnimStruct* anim = &g_hugeAnimStruct;
    if (anim->animBankPtr != NULL) {
        fn_800ACFB0(anim->animBankPtr);
        anim->animBankPtr = NULL;
    }
}

// .text:0x00047540 size:0x23C
void fn_2_47540(void) {
    return;
}

// .text:0x0004777C size:0x44
void fn_2_4777C(void) {
    hugeAnimStruct* anim = &g_hugeAnimStruct;
    if (anim->modelDataPtr != NULL) {
        fn_800ACFB0(anim->modelDataPtr);
        anim->modelDataPtr = NULL;
    }
}

// .text:0x000477C0 size:0x134
void fn_2_477C0(void) {
    u32 maxSize = 0;
    s32 i;
    s32 entry;
    u8* buffer;
    for (i = 0; i < 54; i++) {
        u32 size;
        entry = i * 19;
        size = (lbl_2_data_12EC0 + entry)->size & 0x0FFFFFFF;
        if (maxSize < size) maxSize = size;
    }
    maxSize = (maxSize + 31) & ~31u;
    buffer = _OSAllocFromHeap(32, maxSize * 4);
    g_hugeAnimStruct.modelDataPtr = buffer;
    for (i = 0; i < 4; i++) {
        g_hugeAnimStruct.fielderStructs[i].aux = (struct MenusAnimationAux*)buffer;
        buffer += maxSize;
    }
}

// .text:0x000478F4 size:0x208
void fn_2_478F4(void) {
    return;
}

// .text:0x00047AFC size:0x28
void fn_2_47AFC(void) {
    s32 i;
    for (i = 0; i < 13; i++) {}
}

// .text:0x00047B24 size:0x1D8
void fn_2_47B24(void) {
    return;
}

// .text:0x00047CFC size:0x2FC
void fn_2_47CFC(void) {
    return;
}

// .text:0x00047FF8 size:0x1C0
void fn_2_47FF8(void) {
    return;
}

// .text:0x000481B8 size:0x3C
void fn_2_481B8(void) {
    Fn52768Result* camera = fn_80052768(0);
    fn_800BD670((HugeAnimCtrlObj*)g_hugeAnimStruct.ctrlOrBonePtr, (s32)camera->mtx);
}

// .text:0x000481F4 size:0x5AC
void fn_2_481F4(void) {
    return;
}

// .text:0x000487A0 size:0x23C
void fn_2_487A0(void) {
    s32 i;
    GXLoadPosMtxImm(fn_80052768(0)->mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetColorUpdate(GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    for (i = -24; i < 25; i++) {
        f32 offset = (f32)i;
        GXBegin(GX_LINES, GX_VTXFMT0, 4);
        GXPosition3f32(-24.0f, 0.0f, offset);
        GXColor4u8(0, 255, 0, 200);
        GXPosition3f32(24.0f, 0.0f, offset);
        GXColor4u8(0, 255, 0, 200);
        GXPosition3f32(offset, 0.0f, -24.0f);
        GXColor4u8(0, 255, 0, 200);
        GXPosition3f32(offset, 0.0f, 24.0f);
        GXColor4u8(0, 255, 0, 200);
    }
}

// .text:0x000489DC size:0x40
void fn_2_489DC(void) {
    fn_800A7D4C(12, (BdcArrayElement*)&lbl_2_data_13228[lbl_803CBBC0]);
}

// .text:0x00048A1C size:0x1C4
void fn_2_48A1C(void) {
    Vec position;
    Vec delta;
    AnimationStruct* actor = &g_hugeAnimStruct.fielderStructs[lbl_2_bss_1A824C->animationIndex];
    memcpy(&position, &actor->unk34, sizeof(Vec));
    PSVECSubtract(&position, &lbl_2_data_13310, &delta);
    delta.x *= -1.0f;
    delta.z *= -1.0f;
    position.x += lbl_803C77B8.controllers[lbl_2_bss_1A824C->inputIndex].stickX / 768.0f;
    position.z += lbl_803C77B8.controllers[lbl_2_bss_1A824C->inputIndex].stickY / 768.0f;
    if (0.0f != delta.x || 0.0f != delta.z) {
        lbl_2_bss_55BC = menuMovementAngle(delta.z, delta.x);
    }
    memcpy(&lbl_2_data_13310, &actor->unk34, sizeof(Vec));
    actor->unk34.x = position.x;
    actor->unk34.y = position.y;
    actor->unk34.z = position.z;
    actor->unk40.x = lbl_2_data_13304.x;
    actor->unk40.y = lbl_2_bss_55BC;
    actor->unk40.z = lbl_2_data_13304.z;
}

// .text:0x00048BE0 size:0x128
void fn_2_48BE0(void) {
    Vec position;
    Vec delta;
    AnimationStruct* actor = &g_hugeAnimStruct.fielderStructs[lbl_2_bss_1A824C->animationIndex];
    memcpy(&position, &actor->unk34, sizeof(Vec));
    PSVECSubtract(&position, &lbl_2_data_132F8, &delta);
    delta.x *= -1.0f;
    delta.z *= -1.0f;
    if (0.0f != delta.x || 0.0f != delta.z) {
        lbl_2_bss_55B8 = menuMovementAngle(delta.z, delta.x);
    }
    memcpy(&lbl_2_data_132F8, &actor->unk34, sizeof(Vec));
    actor->unk34.x = position.x;
    actor->unk34.y = position.y;
    actor->unk34.z = position.z;
    actor->unk40.x = lbl_2_data_132EC.x;
    actor->unk40.y = lbl_2_bss_55B8;
    actor->unk40.z = lbl_2_data_132EC.z;
}

// .text:0x00048D08 size:0x4C
void fn_2_48D08(void) {
    AnimationStruct* anim = &g_hugeAnimStruct.fielderStructs[lbl_2_bss_1A824C->animationIndex];
    anim->unk34.x = 0.0f;
    anim->unk34.y = 0.0f;
    anim->unk34.z = 0.0f;
    anim->unk40.x = 0.0f;
    anim->unk40.y = 0.0f;
    anim->unk40.z = 0.0f;
}

// .text:0x00048D54 size:0x60
void fn_2_48D54(void) {
    s32 i = 0;
    do {
        Fn52768Result* camera = fn_80052768(0);
        LITXForm(g_hugeAnimStruct.menuLights[i], camera->mtx);
        i++;
    } while (i < 4);
}

// .text:0x00048DB4 size:0x2B8
void fn_2_48DB4(void) {
    return;
}

// .text:0x0004906C size:0x110
void fn_2_4906C(void) {
    return;
}

// .text:0x0004917C size:0xC3C
void fn_2_4917C(u16* text, s32 value, s32 flags, s32 mode, s32 extra) {
    return;
}

// .text:0x00049DB8 size:0xA4
void fn_2_49DB8(s32 x, s32 y, s32 value, s32 flags, s32 z, s32 mode, s32 extra, s32 a, s32 b, s32 c) {
    u16* text = _OSAllocFromHeap(16, 64);
    fn_2_4917C(text, value, flags, mode, extra);
    fn_2_513E0(text, x, y, z, extra, a, b, c);
    if (text != 0) fn_800ACFB0(text);
}

// .text:0x00049E5C size:0xA0
void fn_2_49E5C(s32 x, s32 y, s32 value, s32 flags, s32 mode, s32 extra, s32 a, s32 b, s32 c) {
    u16* text = _OSAllocFromHeap(16, 64);
    fn_2_4917C(text, value, flags, mode, extra);
    fn_2_513E0(text, x, y, 0, extra, a, b, c);
    if (text != 0) fn_800ACFB0(text);
}

// .text:0x00049EFC size:0x80
s32 fn_2_49EFC(u16* text, u16 font) {
    s32 width = 0;
    while (*text != 0x4000) {
        u16 code = *text;
        if (code == 0x4003) width += lbl_2_data_13238[font];
        else if (code == 0x4002) width += (u32)lbl_2_data_13238[font] >> 1;
        else if (!(code & 0x4000)) {
            if (code & 0x8000) width += lbl_2_data_13238[font];
            else width += (u32)lbl_2_data_13238[font] >> 1;
        }
        text++;
    }
    return width;
}

// .text:0x00049F7C size:0xE8
void fn_2_49F7C(void) {
    return;
}

// .text:0x0004A064 size:0x4
void fn_2_4A064(void) {
    return;
}

// .text:0x0004A068 size:0x2C
s32 fn_2_4A068(u16* text) {
    u16* end = text;
    while (*end != 0x4000) end++;
    return end - text;
}

// .text:0x0004A094 size:0x30
u16* fn_2_4A094(u16* dst, u16* src) {
    u16* start = dst;
    while (*src != 0x4000) *dst++ = *src++;
    *dst = *src;
    return start;
}

// .text:0x0004A0C4 size:0x8C
void fn_2_4A0C4(void) {
    return;
}

// .text:0x0004A150 size:0x3C
s16 fn_2_4A150(s16 angle) {
    if (angle < 0) {
        while (angle < 0) angle += 0x1000;
    }
    if (angle >= 0x1000) {
        while (angle >= 0x1000) angle -= 0x1000;
    }
    return angle;
}

// .text:0x0004A18C size:0x5C
f32 fn_2_4A18C(f32 angle) {
    if (angle >= 3.1415927f) {
        while (angle >= 3.1415927f) angle -= 6.2831855f;
    }
    if (angle < -3.1415927f) {
        while (angle < -3.1415927f) angle = 6.2831855f + angle;
    }
    return angle;
}

// .text:0x0004A1E8 size:0x4C
f32 fn_2_4A1E8(f32 x, f32 y) {
    if (x == 0.0f && y == 0.0f) return 0.0f;
    return (f32)atan2(y, x);
}

// .text:0x0004A234 size:0x90
s32 fn_2_4A234(f32 x, f32 y) {
    s32 angle;
    if (0.0f == x) {
        if (y >= 0.0f) return 0x400;
        return 0xC00;
    }
    angle = (s32)((2048.0f * (f32)atan2(y, x)) / 3.1415927f);
    if ((s16)angle < 0) return (s16)(angle + 0x1000);
    return angle;
}

// .text:0x0004A2C4 size:0x4C
s32 fn_2_4A2C4(f32 angle) {
    if (angle < 0.0f) angle = 6.2831855f + angle;
    return (s32)((2048.0f * angle) / 3.1415927f);
}

// .text:0x0004A310 size:0x30
s16 fn_2_4A310(s16 a, s16 b) {
    s16 result = __abs(a - b);
    if (result > 0x800) result = 0x1000 - result;
    return result;
}

// .text:0x0004A340 size:0x3A8
void fn_2_4A340(void) {
    return;
}

static inline void finishChallengeResult(void) {
    lbl_2_bss_1A824C->displayedResult[2] = 10000;
    lbl_2_bss_1A824C->displayedResult[3] = lbl_2_bss_1A824C->unk197798;
}

// .text:0x0004A6E8 size:0x434
void fn_2_4A6E8(void) {
    if (lbl_2_bss_1A823C->state == 3) {
        if (lbl_2_bss_1A824C->unk197843 == 0) {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->resultComponents[0];
            lbl_2_bss_1A824C->displayedResult[1] = lbl_2_bss_1A824C->resultComponents[2];
            finishChallengeResult();
        } else if (lbl_2_bss_1A824C->unk197843 == 1) {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->resultComponents[1];
            lbl_2_bss_1A824C->displayedResult[1] = lbl_2_bss_1A824C->resultComponents[3];
            finishChallengeResult();
        } else {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->unk197796;
            lbl_2_bss_1A824C->displayedResult[1] = 10000;
            finishChallengeResult();
        }
    } else if (lbl_2_bss_1A823C->state == 5) {
        if (lbl_2_bss_1A824C->unk197843 == 0) {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->resultBaseCoins;
            lbl_2_bss_1A824C->displayedResult[1] = lbl_2_bss_1A824C->resultBonusCoins;
            finishChallengeResult();
            lbl_2_bss_1A824C->unk_0x1976A8 = fn_80062890(14);
        } else if (lbl_2_bss_1A824C->unk197843 == 1) {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->resultOtherCoins;
            lbl_2_bss_1A824C->displayedResult[1] = 10000;
            finishChallengeResult();
            lbl_2_bss_1A824C->unk_0x1976A8 = fn_80062890(15);
        } else {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->unk197796;
            lbl_2_bss_1A824C->displayedResult[1] = 10000;
            finishChallengeResult();
            lbl_2_bss_1A824C->unk_0x1976A8 = fn_80062890(15);
        }
    } else if (lbl_2_bss_1A823C->state == 4) {
        if (lbl_2_bss_1A824C->unk197843 == 0) {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->unk197778;
            lbl_2_bss_1A824C->displayedResult[1] = 10000;
            finishChallengeResult();
        } else if (lbl_2_bss_1A824C->unk197843 == 1) {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->unk19777A;
            lbl_2_bss_1A824C->displayedResult[1] = 10000;
            finishChallengeResult();
        } else {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->unk197796;
            lbl_2_bss_1A824C->displayedResult[1] = 10000;
            finishChallengeResult();
        }
    } else {
        if (lbl_2_bss_1A824C->unk197843 == 0) {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->resultMinigameCoins;
            lbl_2_bss_1A824C->displayedResult[1] = 10000;
            finishChallengeResult();
            lbl_2_bss_1A824C->unk_0x1976A8 = fn_80062890(14);
        } else if (lbl_2_bss_1A824C->unk197843 == 1) {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->resultMinigameOtherCoins;
            lbl_2_bss_1A824C->displayedResult[1] = 10000;
            finishChallengeResult();
            lbl_2_bss_1A824C->unk_0x1976A8 = fn_80062890(15);
        } else {
            lbl_2_bss_1A824C->displayedResult[0] = lbl_2_bss_1A824C->unk197796;
            lbl_2_bss_1A824C->displayedResult[1] = 10000;
            finishChallengeResult();
            lbl_2_bss_1A824C->unk_0x1976A8 = fn_80062890(15);
        }
    }
}

// .text:0x0004AB1C size:0x1DC
void fn_2_4AB1C(void) {
    return;
}

// .text:0x0004ACF8 size:0x1EC
void fn_2_4ACF8(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    fn_2_4B2D0();
    if (lbl_2_bss_1A824C->unk197843 == 0) {
        updateChallengeCoins(settings->challengeMinigame_baseCoinsEarned);
        lbl_2_bss_1A824C->resultMinigameCoins = settings->challengeMinigame_baseCoinsEarned;
        lbl_2_bss_1A824C->unk197798 = settings->challengeMinigame_baseCoinsEarned;
    } else if (lbl_2_bss_1A824C->unk197843 == 1) {
        updateChallengeCoins(lbl_2_data_38B8);
        lbl_2_bss_1A824C->resultMinigameOtherCoins = lbl_2_data_38B8;
        lbl_2_bss_1A824C->unk197798 = lbl_2_data_38B8;
    } else if (lbl_2_bss_1A824C->unk197843 == 2) {
        lbl_2_bss_1A824C->unk197796 = 0;
        lbl_2_bss_1A824C->unk197798 = 0;
    }
    if (lbl_2_bss_1A8248->minigameAttempts > 0) lbl_2_bss_1A8248->minigameAttempts--;
    if (lbl_2_bss_1A824C->unk197843 == 0 && !lbl_2_bss_1A8248->minigameCleared) {
        lbl_2_bss_1A8248->minigameCleared = 1;
    }
}

// .text:0x0004AEE4 size:0x2C8
void fn_2_4AEE4(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 coins;
    fn_2_4B2D0();
    if (lbl_2_bss_1A824C->unk197843 == 0) {
        lbl_2_bss_1A824C->resultBaseCoins = lbl_2_data_3840[lbl_2_bss_1A8248->unk4420][settings->_3A];
        lbl_2_bss_1A824C->resultBonusCoins = settings->_20[settings->_35][0] *
            lbl_2_data_3804[lbl_2_bss_1A8248->unk4420][settings->_3A];
        coins = lbl_2_bss_1A824C->resultBaseCoins + lbl_2_bss_1A824C->resultBonusCoins;
        updateChallengeCoins(coins);
        lbl_2_bss_1A824C->resultWinCoins = coins;
        lbl_2_bss_1A824C->unk197798 = coins;
    } else if (lbl_2_bss_1A824C->unk197843 == 1) {
        coins = lbl_2_data_387C[lbl_2_bss_1A8248->unk4420][settings->_3A];
        updateChallengeCoins(coins);
        lbl_2_bss_1A824C->resultOtherCoins = coins;
        lbl_2_bss_1A824C->unk197798 = coins;
    } else if (lbl_2_bss_1A824C->unk197843 == 2) {
        lbl_2_bss_1A824C->unk197796 = 0;
        lbl_2_bss_1A824C->unk197798 = 0;
    }
    if (lbl_2_bss_1A8248->stageAttempts[lbl_2_bss_1A8248->unk4420] > 0) {
        lbl_2_bss_1A8248->stageAttempts[lbl_2_bss_1A8248->unk4420]--;
    }
    if (lbl_2_bss_1A824C->unk197843 == 0 && !(lbl_2_bss_1A8248->choiceMask & (1 << lbl_2_bss_1A8248->unk4420))) {
        lbl_2_bss_1A8248->unk4423++;
        lbl_2_bss_1A8248->choiceMask |= 1 << lbl_2_bss_1A8248->unk4420;
    }
}
