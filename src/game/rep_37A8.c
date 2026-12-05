#include "game/rep_37A8.h"
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "Dolphin/os.h"
#include "game/gap_5985C.h"
#include "stl/mem.h"
#include "game/rep_1838.h"
#include "game/gap_9CD90.h"
#include "game/m_sound.h"
#include "game/rep_AC8.h"
#include "game/rep_3310.h"
#include "game/rep_3880.h"
#include "musyx/musyx.h"
#include <math.h>
#include "Dolphin/mtx.h"
#include "Dolphin/GX/GXTexture.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXTev.h"
#include "Dolphin/GX/GXTransform.h"

typedef struct {
    u8 _00[0x28];
    u8 unk28;
} Lbl80366158_37A8;
extern Lbl80366158_37A8 lbl_80366158;
extern s32 lbl_3_bss_B7E4;

/* File-local bss block starting at 0xB7C0 (accessed via a single base). */
typedef struct {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01; /* lbl_3_bss_B7C1 */
    /* 0x02 */ u8 _pad2[2];
    /* 0x04 */ GXTexObj texObj;
    /* 0x24 */ s32 counter; /* lbl_3_bss_B7E4 */
    /* 0x28 */ u8 _pad28[0x40 - 0x28];
    /* 0x40 */ u8 texData[0x40]; /* lbl_3_bss_B800 */
} Rep37A8Bss_B7C0;
extern Rep37A8Bss_B7C0 lbl_3_bss_B7C0;
extern u8 lbl_3_bss_B800[0x20][2];
extern s8 lbl_3_data_266A4;


typedef struct {
    s16 min;
    s16 max;
} RandomRange_37A8;
extern RandomRange_37A8 lbl_3_data_21EAC[4];

typedef struct WallBallCountdown {
    u8 _pad0[0x2];
    s16 unk_0x2; // 0x02
    s16 unk_0x4; // 0x04
    s16 unk_0x6; // 0x06
    u8 _pad8[0x2];
    s16 unk_0xA; // 0x0A
    s16 unk_0xC; // 0x0C (transitionFrames in rep_3310's ProgressScaleTiming view)
    u8 _padE[0x2];
    s16 unk_0x10; // 0x10
    u8 _pad12[0x2];
    s16 unk_0x14; // 0x14
    u8 _pad16[0x2];
    s16 unk_0x18; // 0x18
    s16 unk_0x1A; // 0x1A
    s16 unk_0x1C; // 0x1C
    u8 _pad1E[0x2];
    s16 unk_0x20; // 0x20
    s16 countdown; // 0x22
    u8 _pad24[0x2];
    s16 unk_0x26; // 0x26
    u8 _pad28[0x2];
    s16 unk_0x2A; // 0x2A
    s16 unk_0x2C; // 0x2C
    s16 unk_0x2E; // 0x2E
} WallBallCountdown;
extern WallBallCountdown lbl_3_data_21E68;
extern f32 lbl_3_data_21D2C[2];

typedef struct {
    s16 startSeconds; /* 0x00 */
    s16 endSeconds;   /* 0x02 */
    s16 holdSeconds;  /* 0x04 */
} WallBallBonusWindow;
STATIC_ASSERT(sizeof(WallBallBonusWindow) == 0x6);
/* Rows 0-3: solo difficulty; row 4: multiplayer. */
extern WallBallBonusWindow lbl_3_data_21DC8[5][2];
extern u8 lbl_3_data_21E10[8];
extern RandomRange_37A8 lbl_3_data_21DC4;
extern RandomRange_37A8 lbl_3_data_21E04;
extern f32 lbl_3_data_26698[3];
extern void fn_3_157570(void);
extern void fn_3_DE4FC(void);
extern void fn_3_154214(void);
extern u16 lbl_3_data_81FC[57];
extern u8 lbl_3_data_21E08[8];
extern u8 lbl_3_data_21E1C[2];
extern u8 lbl_3_data_2127C[8][5];
typedef struct {
    VecXYZ unk_0x00;  /* 0x00 item rest position */
    u8 _padC[0xC];
    VecXYZ unk_0x18;  /* 0x18 */
    VecXYZ unk_0x24;  /* 0x24 */
} WallBallItemSpot;
STATIC_ASSERT(sizeof(WallBallItemSpot) == 0x30);
extern WallBallItemSpot lbl_3_data_21BC4[];
/* Declared as in game/gap_106DFC.h, which cannot be included here (its lbl_80366158 view clashes with this unit's). */
void fn_3_108854(void);
void fn_3_10F550(u8 arg0, s16 arg1);
/* Declared as in game/rep_1188.h, which cannot be included here (its u8 LERPToNewRange_Float view clashes). */
void setFielderValues(s32 rosterID, s32 fielderIndex);
extern VecXYZ lbl_3_data_21B94[4];
extern u8 lbl_3_data_21E9C[4][4];
extern s8 lbl_3_data_21EBC[4];
extern s8 lbl_3_data_21EC0[4];
extern f32 lbl_3_data_21E24[17];
extern f32 lbl_3_data_47BC[];
/* Owning header Unknown/gap_8002244C.h (not includable here: its struct views clash); rep_1188.h has a u8 view. */
s32 LERPToNewRange_Float(s32 value, s32 min, s32 max, s32 outMin, s32 outMax);
extern s16 lbl_3_data_7F10[];
/* Panel item height by field_0x2B: [0] lowered, [1] raised. */
extern f32 lbl_3_data_21D1C[2][2];

/* Interpolates from `from` (t == 0) to `to` (t == n). FAKEMATCH: `to -= from` on the parameter sets the load order. */
static inline f32 lerpFrames(f32 to, f32 from, s16 t, s16 n) {
    to -= from;
    return to * ((f32)t / (f32)n) + from;
}

/* Character height table entry (cm) scaled by the size multiplier, in world units. */
static inline f32 charHeight(s32 charID) {
    return 0.01f * (lbl_3_data_7F10[charID] * charSizeMultipliers[charID][0]);
}

static inline void setRandomTarget(MinigameRandomTarget* target, s32 strength) {
    target->active = 1;
    target->value = RandomInt_Game_Range(lbl_3_data_21EAC[(u8)strength].min, lbl_3_data_21EAC[(u8)strength].max);
}

static inline void initRandomTargets(void) {
    MinigameRandomTarget* target = g_Minigame.randomTargets;
    s8 i;

    memset(g_Minigame._1D7C, 0, 0x78);
    i = 0;
    do {
        setRandomTarget(target, g_Minigame.players.aIStrength[i]);
        target++;
    } while (++i < 4);
}

// .text:0x00141C44 size:0x48 mapped:0x80780CD8
void fn_3_141C44(void) {
    lbl_3_bss_B7C1 += 1;
    if (lbl_3_bss_B7C1 >= 6U) {
        lbl_3_bss_B7C1 = 0;
        fn_800B993C();
    }
}

/* Index of texel (x, y) in a texture stored as 4x4 blocks (GX tile order). */
static inline s32 texelIndex(s32 x, s32 y, s32 width) {
    return width * ((y / 4) * 4) + (x / 4) * 4 * 4 + (y % 4) * 4 + x % 4;
}

/* Non-matching: 13 lines (registers). The target keeps `bss->texData` in r4 for both the first-texel read
 * (`lbz r30, 0(r4)`) and the fill loop; here the read folds to `lbz 0x40(r31)`. Tried texelIndex(0, 0, w)
 * offsets, nested inlines, 2-D array views, real statics with pool_data. Note: this header's GX_TG_MTX2X4 is 0. */
// Per-frame TEV stage setup for the pulsing wall glow: steps the pulse texture every other frame and binds it.
// .text:0x00141C8C size:0x2A4 mapped:0x80780D20
void fn_3_141C8C(s32 arg0, s32* stage, s32* coord, s32* map, u8* numTexGens, u8* numStages) {
    Rep37A8Bss_B7C0* bss = &lbl_3_bss_B7C0;
    Mtx identity;
    Mtx scale;
    Mtx trans;
    s32 level;
    s32 i;

    bss->counter += (lbl_80366158.unk28 == 0);
    if (!(bss->counter & 1)) {
        u8* tex = bss->texData;
        level = tex[texelIndex(0, 0, 4) * 4];
        level += lbl_3_data_266A4 * 2;
        if (level > 0xFF) {
            level = 0xFF;
        } else if (level < 0) {
            level = 0;
        }
        for (i = 0; i < 32; i += 2) {
            tex[i] = level;
        }
        DCFlushRange(bss->texData, 0x40);
        if (level + lbl_3_data_266A4 * 2 > 0xFF || level + lbl_3_data_266A4 * 2 < 0) {
            lbl_3_data_266A4 *= -1;
        }
    }
    GXLoadTexObj(&bss->texObj, *map);
    PSMTXIdentity(identity);
    PSMTXScale(scale, 0.5f, -0.5f, 0.0f);
    PSMTXTrans(trans, 0.5f, 0.5f, 1.0f);
    PSMTXConcat(trans, scale, scale);
    GXLoadTexMtxImm(identity, *map * 3 + GX_TEXMTX0, GX_MTX3x4);
    GXLoadTexMtxImm(scale, *map * 3 + GX_PTTEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(*coord, GX_TG_MTX2X4, GX_TG_POS, *map * 3 + GX_TEXMTX0, GX_TRUE, *map * 3 + GX_PTTEXMTX0);
    GXSetTevOrder(*stage, *coord, *map, GX_COLOR_NULL);
    GXSetTevColorIn(*stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(*stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    (*stage)++;
    (*coord)++;
    (*map)++;
    (*numTexGens)++;
    (*numStages)++;
    bss->unk_0x01++;
    if (bss->unk_0x01 >= 6U) {
        bss->unk_0x01 = 0;
        fn_800B993C();
    }
}

// .text:0x00141F30 size:0x100 mapped:0x80780FC4
void fn_3_141F30(void) {
    s32 level;
    s32 i;
    u8* p;

    lbl_3_bss_B7E4 += (lbl_80366158.unk28 == 0);
    if (lbl_3_bss_B7E4 & 1) {
        return;
    }
    level = lbl_3_bss_B800[0][0];
    level += lbl_3_data_266A4 * 2;
    p = lbl_3_bss_B800[0];
    if (level > 0xFF) {
        level = 0xFF;
    } else if (level < 0) {
        level = 0;
    }
    for (i = 0; i < 32; i += 2) {
        p[i] = level;
    }
    DCFlushRange(lbl_3_bss_B800, 0x40);
    if (level + lbl_3_data_266A4 * 2 > 0xFF || level + lbl_3_data_266A4 * 2 < 0) {
        lbl_3_data_266A4 *= -1;
    }
}

// Index of texel (x, y) in a texture stored as 4x4 blocks (GX tile order).
// .text:0x00142030 size:0x58 mapped:0x807810C4
s32 fn_3_142030(s32 x, s32 y, s32 width) {
    return texelIndex(x, y, width);
}

/* FAKEMATCH: same body as fn_3_142088, which only matches written out; fn_3_146A90 needs it with the bss
 * base passed in (hoisted to its prologue). */
static inline void initPulseTexture(Rep37A8Bss_B7C0* bss) {
    u32 y;
    s32 x;
    u8* p;
    u32 off;
    s32 width;

    /* FAKEMATCH: width in a local (not a literal argument) keeps the y terms out of the x sum. */
    width = 4;
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            off = texelIndex(x, y, width) * 4;
            if (off < 32) {
                p = bss->texData;
                p += off;
                p[0] = p[2] = 0xFF;
                p[1] = p[3] = 0x96;
            } else {
                p = bss->texData;
                p += off;
                p[0] = p[2] = 0;
                p[1] = p[3] = 0;
            }
        }
    }
    GXInitTexObj(&bss->texObj, bss->texData, 4, 4, GX_TF_RGBA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(&bss->texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    lbl_3_data_266A4 = -1;
    bss->counter = 0;
    bss->unk_0x01 = 0;
}

// Fills the 4x4 RGBA8 pulse texture (first 32 bytes FF/96 pairs, rest zero) and resets the pulse state.
// .text:0x00142088 size:0x1D4 mapped:0x8078111C
void fn_3_142088(void) {
    Rep37A8Bss_B7C0* bss = &lbl_3_bss_B7C0;
    u32 y;
    s32 x;
    u8* p;
    u32 off;
    s32 width;

    /* FAKEMATCH: width in a local (not a literal argument) keeps the y terms out of the x sum. */
    width = 4;
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            off = texelIndex(x, y, width) * 4;
            if (off < 32) {
                p = bss->texData;
                p += off;
                p[0] = p[2] = 0xFF;
                p[1] = p[3] = 0x96;
            } else {
                p = bss->texData;
                p += off;
                p[0] = p[2] = 0;
                p[1] = p[3] = 0;
            }
        }
    }
    GXInitTexObj(&bss->texObj, bss->texData, 4, 4, GX_TF_RGBA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(&bss->texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    lbl_3_data_266A4 = -1;
    bss->counter = 0;
    bss->unk_0x01 = 0;
}

// .text:0x0014225C size:0x28 mapped:0x807812F0
void fn_3_14225C(void) {
    fn_800B9948(fn_3_141C8C);
}

/* Non-matching: registers only (3-way rotation). Target: target pointer r28, _1B50 walker r27, controller r26;
 * here r26/r28/r27. Same shape as fn_3_142C18 (target pointer must outrank the strength-reduced walker).
 * Declaration orders, two-pointer prologues and a frames pointer made no difference. */
// CPU input for wall ball: per player, decides when to press/hold/release the crouch button from the incoming ball timing.
// .text:0x00142284 size:0x2EC mapped:0x80781318
void fn_3_142284(void) {
    s32 frames[4];
    MinigameRandomTarget* target = g_Minigame.randomTargets;
    s32 strength;
    s8 controller;
    s8 i;

    i = 0;
    do {
        controller = g_Minigame.players.characterIndex[i];
        if (controller >= 0 && controller < 4) {
            frames[i] = fn_3_142570(i);
            if (g_Minigame.players.battingHandedness[i] != 0) {
                memset(&g_Minigame._1D7C[controller], 0, sizeof(InputStruct));
                strength = g_Minigame.players.aIStrength[i];
                switch ((s8)target->_2) {
                case 0:
                    if (frames[i] >= 0) {
                        switch (fn_3_9E5A0(lbl_3_data_21E9C[(u8)strength], 4)) {
                        case 0:
                            if (frames[i] > LERPToNewRange_Float(g_Minigame._1B50[i], 0, lbl_3_data_21E68.unk_0x26,
                                                                 lbl_3_data_21E68.unk_0x4, lbl_3_data_21E68.unk_0x6) + 3) {
                                if (fn_3_1428F0(i, 0)) {
                                    target->_2 = 1;
                                }
                            } else {
                                g_Minigame._1D7C[controller].newButtonInput |= 4;
                                g_Minigame._1D7C[controller].buttonInput |= 4;
                                target->_2 = 2;
                            }
                            break;
                        case 1:
                            if (frames[i] > lbl_3_data_21E68.unk_0x4 + 3) {
                                if (fn_3_1428F0(i, 0)) {
                                    target->_2 = 1;
                                }
                            } else {
                                g_Minigame._1D7C[controller].newButtonInput |= 4;
                                g_Minigame._1D7C[controller].buttonInput |= 4;
                                target->_2 = 2;
                            }
                            break;
                        case 2:
                            g_Minigame._1D7C[controller].newButtonInput |= 4;
                            g_Minigame._1D7C[controller].buttonInput |= 4;
                            target->_2 = 2;
                            break;
                        case 3:
                            if (fn_3_1428F0(i, 1)) {
                                target->_2 = 1;
                            }
                            break;
                        }
                    } else {
                        if (fn_3_1428F0(i, 0)) {
                            target->_2 = 1;
                        }
                    }
                    break;
                case 1:
                    if (g_Minigame._1C92[i] < 0) {
                        target->_2 = 0;
                    }
                    break;
                case 2:
                    g_Minigame._1D7C[controller].buttonInput |= 4;
                    if (g_Minigame._1CA5[i] != 1) {
                        target->_2 = 3;
                    }
                    break;
                case 3:
                    if (frames[i] >= 0) {
                        g_Minigame._1D7C[controller].buttonInput |= 4;
                    } else {
                        target->_2 = 4;
                    }
                    break;
                case 4:
                    if (g_Minigame._1CA5[i] != 3) {
                        target->_2 = 0;
                    }
                    break;
                }
            }
        } else {
            frames[i] = -1;
        }
        target++;
    } while (++i < 4);
}

// Frames until the nearest threat reaches the player: a ball flying straight at them or a pending coin; 0 if a ball is in reach, -1 if none.
// .text:0x00142570 size:0x380 mapped:0x80781604
s32 fn_3_142570(s8 player) {
    Fielder* fielder = &g_Fielders[g_Minigame.minigameFielderIndex[player]];
    f32 speed;
    f32 dx;
    f32 dz;
    f32 radius;
    f32 dist;
    s32 best = 10000;
    u8 found = FALSE;
    MinigameObject* obj;
    s8 i;

    radius = lbl_3_data_21E24[2] + lbl_3_data_47BC[fielder->unk1C9];
    i = 0;
    do {
        obj = &g_Minigame.objects[i];
        if (obj->active != 0) {
            dx = fielder->pos[0] - obj->pos.x;
            dz = fielder->pos[2] - obj->pos.z;
            dist = dolsqrtf2(dx * dx + dz * dz);
            if (dist < radius) {
                return 0;
            }
            dx /= dist;
            dz /= dist;
            speed = dolsqrtf2(obj->rot.x * obj->rot.x + obj->rot.z * obj->rot.z);
            if (dx * (obj->rot.x / speed) + dz * (obj->rot.z / speed) >= 0.9994f) {
                s32 frames = (dist - radius) / speed;
                if (frames < best) {
                    best = frames;
                }
                found = TRUE;
            }
        }
    } while (++i < 40);
    i = 0;
    do {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 6 && g_Minigame._1B84[i] == 5 &&
            player == -1 - (s8)g_Minigame._1BE8[i]) {
            s32 frames = lbl_3_data_21E68.unk_0x2E - g_Minigame.wallBall_coinsVisibleFrameCounter[i];
            if (frames >= 0) {
                if (frames < best) {
                    best = frames;
                }
                found = TRUE;
            }
        }
    } while (++i < 50);
    if (!found) {
        return -1;
    }
    return best;
}

/* Non-matching: 9 lines (registers) in the prologue only. The target keeps `&g_Minigame + player * 4` in r29,
 * loads value/active through it (0x1dcc/0x1dcf) and then turns r29 into `target` in place; here the base is r6
 * and `addi r29, r6, 0x1dcc` comes first. Declaration/assignment orders and a timer local brute-forced. */
// CPU panel choice for wall ball: picks which open panel to aim at (or a plain swing) and presses the matching buttons.
// .text:0x001428F0 size:0x328 mapped:0x80781984
u8 fn_3_1428F0(s8 player, u8 force) {
    MinigameRandomTarget* target;
    s8 controller;
    s32 strength;
    s8 choice;
    u8 found;
    s8 openCount;
    s8 group;
    u8 kind;
    s8 i;
    s8 special;

    special = -1;
    found = FALSE;
    openCount = 0;
    choice = g_Minigame.randomTargets[player].active;
    target = &g_Minigame.randomTargets[player];
    controller = g_Minigame.players.characterIndex[player];
    strength = g_Minigame.players.aIStrength[player];
    if (g_Minigame.randomTargets[player].value >= 0) {
        target->value--;
    }
    group = g_Minigame.wallBall_coinGroupMembers[player][0];
    if (group < 0) {
        return FALSE;
    }
    i = 0;
    do {
        if (g_Minigame.progressItems[i].field_0x2A == 2) {
            openCount++;
            if (g_Minigame.progressItems[choice].unk_0x2C == 4) {
                special = i;
                break;
            }
        }
    } while (++i < 3);
    if (special < 0 && target->value >= 0 && !force) {
        return FALSE;
    }
    kind = g_Minigame._1B84[group];
    if (kind != 5 || (openCount != 0 && RandomInt_Game(100) >= lbl_3_data_21EC0[strength])) {
        if (openCount == 0) {
            return FALSE;
        }
        if (RandomInt_Game(100) < lbl_3_data_21EBC[strength]) {
            found = TRUE;
        }
        if (!found) {
            if (g_Minigame.progressItems[choice].field_0x2A == 2 &&
                (kind == g_Minigame.progressItems[choice].unk_0x2C || kind == 5 ||
                 g_Minigame.progressItems[choice].unk_0x2C == 4)) {
                found = TRUE;
            }
        }
        if (!found) {
            i = 0;
            do {
                if (g_Minigame.progressItems[i].field_0x2A == 2 &&
                    (kind == g_Minigame.progressItems[i].unk_0x2C || kind == 5 ||
                     g_Minigame.progressItems[i].unk_0x2C == 4)) {
                    choice = i;
                    found = TRUE;
                    break;
                }
            } while (++i < 3);
        }
    }
    if (found) {
        switch (choice) {
        case 0:
            g_Minigame._1D7C[controller].newButtonInput |= 0x102;
            g_Minigame._1D7C[controller].buttonInput |= 0x102;
            break;
        case 1:
            g_Minigame._1D7C[controller].newButtonInput |= 0x108;
            g_Minigame._1D7C[controller].buttonInput |= 0x108;
            break;
        case 2:
            g_Minigame._1D7C[controller].newButtonInput |= 0x101;
            g_Minigame._1D7C[controller].buttonInput |= 0x101;
            break;
        }
        target->active = choice;
    } else {
        g_Minigame._1D7C[controller].newButtonInput |= 0x200;
        g_Minigame._1D7C[controller].buttonInput |= 0x200;
    }
    target->value = RandomInt_Game_Range(lbl_3_data_21EAC[(u8)strength].min, lbl_3_data_21EAC[(u8)strength].max);
    return TRUE;
}

// .text:0x00142C18 size:0x90 mapped:0x80781CAC
void fn_3_142C18(void) {
    return;
}

/* FAKEMATCH: same body as fn_3_142CA8, which only matches written out (as a wrapper its registers change). */
static inline void collectPendingPoints(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            g_Minigame.miniGameCurrentPoints[i] += g_Minigame.pendingPoints[i][j];
            g_Minigame.pendingPoints[i][j] = 0;
        }
        g_Minigame._1B80[i] = 0;
    }
}

// .text:0x00142CA8 size:0x10C mapped:0x80781D3C
void fn_3_142CA8(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            g_Minigame.miniGameCurrentPoints[i] += g_Minigame.pendingPoints[i][j];
            g_Minigame.pendingPoints[i][j] = 0;
        }
        g_Minigame._1B80[i] = 0;
    }
}

// Throws a panel item's ball at its chosen player (arcing, type 2) from the item's raised or lowered muzzle.
// .text:0x00142DB4 size:0x31C mapped:0x80781E48
void fn_3_142DB4(s32 idx) {
    MinigameProgressItem* item = &g_Minigame.progressItems[idx];
    MinigameObject* obj;
    Fielder* fielder;
    s32 i;
    s32 charID;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;

    for (i = 0; i < 40; i++) {
        if (g_Minigame.objects[i].active == 0) {
            break;
        }
    }
    if (i < 40) {
        obj = &g_Minigame.objects[i];
        if (item->field_0x2B != 0) {
            obj->pos.x = lbl_3_data_21BC4[idx].unk_0x24.x;
            obj->pos.y = lbl_3_data_21BC4[idx].unk_0x24.y;
            obj->pos.z = lbl_3_data_21BC4[idx].unk_0x24.z;
        } else {
            obj->pos.x = lbl_3_data_21BC4[idx].unk_0x18.x;
            obj->pos.y = lbl_3_data_21BC4[idx].unk_0x18.y;
            obj->pos.z = lbl_3_data_21BC4[idx].unk_0x18.z;
        }
        obj->unk_0x22 = item->unk_0x35;
        fielder = &g_Fielders[item->unk_0x34];
        obj->_1C = item->unk_0x35;
        dy = lbl_3_data_21B94[g_Minigame._1CAD[item->unk_0x35]].y - obj->pos.y;
        dz = lbl_3_data_21B94[g_Minigame._1CAD[item->unk_0x35]].z - obj->pos.z;
        charID = fielder->unk_0x17A;
        height = charHeight(charID);
        height = lbl_3_data_21D2C[1] + height;
        dy += height;
        dx = lbl_3_data_21B94[g_Minigame._1CAD[item->unk_0x35]].x - obj->pos.x;
        obj->rot.x = dx / lbl_3_data_21E68.unk_0x2C;
        obj->rot.y = dy / lbl_3_data_21E68.unk_0x2C;
        obj->rot.z = dz / lbl_3_data_21E68.unk_0x2C;
        obj->_18 = 0.0f;
        obj->active = 2;
        obj->unk_0x20 = 0;
        fn_3_15730C(i, obj->pos.x, -obj->pos.y, obj->pos.z);
    }
}

/* Launches a free minigame object from spawn point `index` toward the player's target. */
static inline void launchBall(s32 index, s32 player) {
    MinigameObject* obj;
    Fielder* fielder;
    s32 i;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;

    for (i = 0; i < 40; i++) {
        if (g_Minigame.objects[i].active == 0) {
            break;
        }
    }
    if (i < 40) {
        obj = &g_Minigame.objects[i];
        fn_3_118358(index, (Vec*)&obj->pos);
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[player]];
        dy = lbl_3_data_21B94[g_Minigame._1CAD[player]].y - obj->pos.y;
        dz = lbl_3_data_21B94[g_Minigame._1CAD[player]].z - obj->pos.z;
        height = charHeight(fielder->unk_0x17A);
        height = lbl_3_data_21D2C[1] + height;
        dy += height;
        dx = lbl_3_data_21B94[g_Minigame._1CAD[player]].x - obj->pos.x;
        obj->rot.x = dx / lbl_3_data_21E68.unk_0x2A;
        obj->rot.y = dy / lbl_3_data_21E68.unk_0x2A;
        obj->rot.z = dz / lbl_3_data_21E68.unk_0x2A;
        obj->active = 1;
        obj->unk_0x20 = 0;
        obj->_1C = player;
        fn_3_15730C(i, obj->pos.x, -obj->pos.y, obj->pos.z);
    }
}

/* FAKEMATCH: launchBall above is the same body; this one only matches written out (as a wrapper obj and i
 * swap registers). */
// Launches a free minigame object from spawn point `index` toward the player's target, reaching it in unk_0x2A frames.
// .text:0x001430D0 size:0x288 mapped:0x80782164
void fn_3_1430D0(s32 index, s32 player) {
    MinigameObject* obj;
    Fielder* fielder;
    s32 i;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;

    for (i = 0; i < 40; i++) {
        if (g_Minigame.objects[i].active == 0) {
            break;
        }
    }
    if (i < 40) {
        obj = &g_Minigame.objects[i];
        fn_3_118358(index, (Vec*)&obj->pos);
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[player]];
        dy = lbl_3_data_21B94[g_Minigame._1CAD[player]].y - obj->pos.y;
        dz = lbl_3_data_21B94[g_Minigame._1CAD[player]].z - obj->pos.z;
        height = charHeight(fielder->unk_0x17A);
        height = lbl_3_data_21D2C[1] + height;
        dy += height;
        dx = lbl_3_data_21B94[g_Minigame._1CAD[player]].x - obj->pos.x;
        obj->rot.x = dx / lbl_3_data_21E68.unk_0x2A;
        obj->rot.y = dy / lbl_3_data_21E68.unk_0x2A;
        obj->rot.z = dz / lbl_3_data_21E68.unk_0x2A;
        obj->active = 1;
        obj->unk_0x20 = 0;
        obj->_1C = player;
        fn_3_15730C(i, obj->pos.x, -obj->pos.y, obj->pos.z);
    }
}

// Moves one flying ball a frame (bounce off the floor, expire) and knocks down the first standing player it touches.
// .text:0x00143358 size:0x3BC mapped:0x807823EC
void fn_3_143358(s32 slotIdx) {
    MinigameObject* obj = &g_Minigame.objects[slotIdx];
    Fielder* fielder;
    Vec dir;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;
    f32 dist;
    s32 i;

    obj->unk_0x20++;
    if (obj->unk_0x20 > lbl_3_data_21E68.unk_0x14) {
        obj->active = 0;
        return;
    }
    obj->pos.x += obj->rot.x;
    obj->pos.y += obj->rot.y;
    obj->pos.z += obj->rot.z;
    if (obj->active == 2) {
        obj->rot.y += obj->_18;
    }
    if (obj->pos.y < lbl_3_data_21E24[13]) {
        if (obj->pos.z < 0.0f) {
            if (obj->active == 2) {
                g_Minigame._1C9E[obj->_1C] = 0;
            }
            obj->active = 0;
            return;
        }
        obj->rot.y = -obj->rot.y;
    }
    for (i = 0; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        if (g_Minigame._1CA5[i] != 0) {
            continue;
        }
        dx = obj->pos.x - fielder->pos[0];
        dz = obj->pos.z - fielder->pos[2];
        dx2 = dx * dx;
        dz2 = dz * dz;
        dist = dolsqrtf2(dx2 + dz2);
        if (lbl_3_data_21E24[2] + lbl_3_data_47BC[fielder->unk1C9] > dist) {
            if (obj->active == 2) {
                g_Minigame._1C9E[obj->_1C] = 0;
            }
            obj->active = 0;
            if (g_Minigame._1C9A[i] != 0) {
                return;
            }
            g_Minigame._1C9A[i] = 1;
            g_Minigame._1B34[i + 4] = lbl_3_data_21E68.unk_0x1C;
            g_Minigame._1B50[i] = 0;
            dir.x = obj->rot.x;
            dir.y = 0.0f;
            dir.z = obj->rot.z;
            PSVECNormalize(&dir, &dir);
            fielder->unk38 = dir.x;
            fielder->unk3C = dir.z;
            fielder->unk50 = lbl_3_data_21E24[15];
            g_Minigame.unk_0x1DF4[i] = 1;
            fn_3_6C854(g_Minigame.players.characterIndex[i], 2);
            if (g_Minigame._1CB1[i] < 0xFFFE) {
                g_Minigame._1CB1[i]++;
            } else {
                g_Minigame._1CB1[i] = 0xFF;
            }
            return;
        }
    }
}

/* FAKEMATCH: same body as fn_3_143714, which only matches written out (as a wrapper its registers change). */
static inline void updateBalls(void) {
    s32 i;

    i = 0;
    do {
        if (g_Minigame.objects[i].active != 0) {
            fn_3_143358(i);
        }
        i += 1;
    } while (i < 40);
}

// .text:0x00143714 size:0x5C mapped:0x807827A8
void fn_3_143714(void) {
    s32 i;

    i = 0;
    do {
        if (g_Minigame.objects[i].active != 0) {
            fn_3_143358(i);
        }
        i += 1;
    } while (i < 40);
}

/* Extends an acos angle (0..pi) to 0..2pi using the sign of x.
 * FAKEMATCH: kept as an inline; written in place the angle and x swap float registers. */
static inline f32 fullCircleAngle(f32 angle, f32 x) {
    if (x < 0.0f) {
        angle = 6.283185258507729 - angle;
    }
    return angle;
}

// Picks the fielder a panel item targets (random among free ones unless forced) and turns the item to face them.
// .text:0x00143770 size:0x27C mapped:0x80782804
s32 fn_3_143770(MinigameProgressItem* item) {
    s32 freeSlots[4];
    s32 anySlots[4];
    Vec toFielder;
    Vec forward = { 0.0f, 0.0f, -1.0f };
    s32 freeCount;
    s32 anyCount;
    s32* slots;
    s32* count;
    s32 i;
    f32 angle;

    if (item->unk_0x2E == 0) {
        for (i = 0; i < 4; i++) {
            freeSlots[i] = -1;
        }
        freeCount = 0;
        anyCount = 0;
        for (i = 0; i < 4; i++) {
            if (g_Minigame._1C9A[i] == 0) {
                if (g_Minigame._1C9E[i] == 0) {
                    freeSlots[freeCount] = i;
                    freeCount++;
                }
                anySlots[i] = i;
                anyCount++;
            }
        }
        if (freeCount == 0) {
            if (anyCount == 0) {
                for (anyCount = 0; anyCount < 4; anyCount++) {
                    anySlots[anyCount] = anyCount;
                }
            }
            slots = anySlots;
            count = &anyCount;
        } else {
            slots = freeSlots;
            count = &freeCount;
        }
        item->unk_0x35 = slots[fn_3_9EE24(*count)];
        item->unk_0x34 = g_Minigame.minigameFielderIndex[item->unk_0x35];
        g_Minigame._1C9E[item->unk_0x35] = 1;
    } else {
        item->unk_0x34 = g_Minigame.minigameFielderIndex[item->unk_0x2F[0]];
    }
    PSVECSubtract((Vec*)g_Fielders[item->unk_0x34].pos, (Vec*)&item->pos, &toFielder);
    toFielder.y = 0.0f;
    if (PSVECMag(&toFielder)) {
        PSVECNormalize(&toFielder, &toFielder);
    }
    angle = acos(PSVECDotProduct(&toFielder, &forward));
    item->rotationY = -fullCircleAngle(angle, toFielder.x);
    return TRUE;
}

// Open panel item: a raised one volleys a ball at every player each unk_0x18 frames, a lowered one serves its queued players.
// .text:0x001439EC size:0x5C0 mapped:0x80782A80
void fn_3_1439EC(s32 idx) {
    MinigameProgressItem* item = &g_Minigame.progressItems[idx];
    s32 i;

    if (item->field_0x2B != 0) {
        item->unk_0x20++;
        if (item->unk_0x20 == 1) {
            item->unk_0x2E = 0;
        }
        if (item->unk_0x20 >= lbl_3_data_21E68.unk_0x18) {
            item->unk_0x20 = 0;
            for (i = 0; i < 4; i++) {
                launchBall(idx, i);
                fn_3_90064(0x2DA);
            }
            item->unk_0x2E = 1;
        }
    } else if (item->unk_0x2E != 0) {
        item->unk_0x26++;
        if (item->unk_0x26 == lbl_3_data_21E68.unk_0x1A) {
            launchBall(idx, item->unk_0x2F[0]);
            item->unk_0x34 = -1;
            item->unk_0x2F[0] = item->unk_0x2F[1];
            item->unk_0x2F[1] = item->unk_0x2F[2];
            item->unk_0x2F[2] = item->unk_0x2F[3];
            item->unk_0x2F[3] = -1;
            if (item->unk_0x2F[0] < 0) {
                item->unk_0x2E = 0;
            }
            item->unk_0x26 = 0;
            fn_3_90064(0x2DA);
        }
    }
}

// .text:0x00143FAC size:0x80 mapped:0x80783040
void fn_3_143FAC(s32 arg0) {
    if (g_Minigame._1CA2 == 2) {
        s32 i;
        for (i = 0; i < 3; i++) {
            if (g_Minigame.progressItems[i].field_0x2A == 2) {
                g_Minigame.progressItems[i].field_0x2A = 3;
                g_Minigame.progressItems[i].field_0x1A = 0;
            }
        }
    }
    fn_3_1439EC(arg0);
}

// Counts down a panel item's respawn timer (frames) and, when it expires, places it in a random free wall slot.
// .text:0x0014402C size:0x210 mapped:0x807830C0
void fn_3_14402C(s32 idx) {
    s32 freeSlots[4];
    s32 count;
    s32 i;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    if (g_Minigame.progressItems[idx].field_0x1C < 0) {
        g_Minigame.progressItems[idx].field_0x1C = RandomInt_Game_Range(lbl_3_data_21DC4.min, lbl_3_data_21DC4.max);
        return;
    }
    if (g_Minigame._1CA3 != 0) {
        return;
    }
    if (g_Minigame._1CA2 != 0) {
        return;
    }
    g_Minigame.progressItems[idx].field_0x1C--;
    if (g_Minigame.progressItems[idx].field_0x1C != 0) {
        return;
    }
    for (i = 0, count = 0; i < 4; i++) {
        if (g_Minigame._1CA9[i] == 0) {
            freeSlots[count] = i;
            count++;
        }
    }
    g_Minigame.progressItems[idx].unk_0x2C = freeSlots[fn_3_9EE24(count)];
    g_Minigame._1CA9[g_Minigame.progressItems[idx].unk_0x2C] = 1;
    g_Minigame.progressItems[idx].unk_0x2D = lbl_3_data_21E10[g_Minigame.progressItems[idx].unk_0x2C];
    g_Minigame.progressItems[idx].field_0x1C = lbl_3_data_21E68.unk_0xA;
    g_Minigame.progressItems[idx].unk_0x18 = 0;
    g_Minigame.progressItems[idx].field_0x1A = 0;
    g_Minigame.progressItems[idx].unk_0x1E = 0;
    g_Minigame.progressItems[idx].field_0x2A = 1;
    g_Minigame.progressItems[idx].field_0x2B = 0;
    g_Minigame.progressItems[idx].pos.y = lbl_3_data_21D1C[0][1];
    g_Minigame.progressItems[idx].unk_0x22 =
        lbl_3_data_21E04.min + RandomInt_Game_Range(lbl_3_data_21E04.min, lbl_3_data_21E04.max);
    g_Minigame.progressItems[idx].unk_0x24 = g_Minigame.progressItems[idx].unk_0x22;
    g_Minigame.progressItems[idx].unk_0x34 = -1;
    g_Minigame.progressItems[idx].unk_0x14 = 0.0f;
    g_Minigame.progressItems[idx].unk_0xC = 0.0f;
    g_Minigame.progressItems[idx].rotationY = lbl_3_data_26698[idx];
}

// Opens and closes the timed bonus panel (progress item 1) during its per-difficulty time windows (seconds * 60 frames).
// .text:0x0014423C size:0x200 mapped:0x807832D0
void fn_3_14423C(void) {
    MinigameProgressItem* item;
    u32 start;
    u32 end;
    s32 i;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    if (g_Minigame._1CA3 != 0) {
        if (g_Minigame.progressItems[1].field_0x2A != 2) {
            return;
        }
        if (g_Minigame.progressItems[1].unk_0x18 <
            lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][g_Minigame._1CA4 - 1].holdSeconds * 60) {
            return;
        }
        g_Minigame.progressItems[1].field_0x2A = 3;
        g_Minigame.progressItems[1].unk_0x2E = 0;
        g_Minigame.progressItems[1].field_0x1A = 0;
        return;
    }
    if (g_Minigame._1CA4 >= 2) {
        return;
    }
    if (g_Minigame.multiPlayerInd == 0) {
        start = lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][g_Minigame._1CA4].startSeconds * 60;
        end = lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][g_Minigame._1CA4].endSeconds * 60;
    } else {
        start = lbl_3_data_21DC8[4][g_Minigame._1CA4].startSeconds * 60;
        end = lbl_3_data_21DC8[4][g_Minigame._1CA4].endSeconds * 60;
    }
    if (g_Minigame._17C0 < start || g_Minigame._17C0 > end) {
        g_Minigame._1CA2 = 0;
        return;
    }
    for (i = 0; i < 3; i++) {
        if (g_Minigame.progressItems[i].field_0x2A != 0) {
            break;
        }
    }
    if (i < 3) {
        if (g_Minigame._1CA2 == 0) {
            g_Minigame._1CA2 = 2;
        }
        return;
    }
    item = &g_Minigame.progressItems[1];
    item->field_0x2A = 1;
    item->field_0x2B = 1;
    item->unk_0x2C = 4;
    item->unk_0x2D = lbl_3_data_21E10[g_Minigame._1CA4 + 4];
    item->unk_0x18 = 0;
    item->field_0x1A = 0;
    item->field_0x1C = lbl_3_data_21E68.unk_0xA;
    item->unk_0x20 = 0;
    item->unk_0x2E = 0;
    item->pos.y = lbl_3_data_21D1C[1][1];
    for (i = 0; i < 4; i++) {
        item->unk_0x2F[i] = -1;
    }
    g_Minigame._1CA3 = 1;
    g_Minigame._1CA2 = 0;
    g_Minigame._1CA4++;
}

// .text:0x0014443C size:0x2E0 mapped:0x807834D0
void fn_3_14443C(void) {
    MinigameProgressItem* item;
    s32 i;
    s32 j;
    f32 raised;
    f32 lowered;

    fn_3_14423C();
    for (i = 0; i < 3; i++) {
        item = &g_Minigame.progressItems[i];
        if (item->unk_0x18 < 0x7FFE) {
            item->unk_0x18++;
        } else {
            item->unk_0x18 = 0x7FFF;
        }
        if (item->field_0x1A < 0x7FFE) {
            item->field_0x1A++;
        } else {
            item->field_0x1A = 0x7FFF;
        }
        if (item->unk_0x1E != 0) {
            if (item->unk_0x1E < 0x7FFE) {
                item->unk_0x1E++;
            } else {
                item->unk_0x1E = 0x7FFF;
            }
        }
        if (item->field_0x2A == 0) {
            fn_3_14402C(i);
        } else if (item->field_0x2A == 1) {
            item->field_0x1C--;
            raised = lbl_3_data_21D1C[item->field_0x2B][1];
            lowered = lbl_3_data_21D1C[item->field_0x2B][0];
            raised -= lowered;
            item->pos.y = raised * ((f32)item->field_0x1A / (f32)lbl_3_data_21E68.unk_0xA) + lowered;
            if (item->field_0x1C <= 0) {
                item->field_0x2A = 2;
                item->field_0x1A = 0;
            }
        } else if (item->field_0x2A == 2) {
            if (g_Minigame._1CA2 == 2) {
                for (j = 0; j < 3; j++) {
                    if (g_Minigame.progressItems[j].field_0x2A == 2) {
                        g_Minigame.progressItems[j].field_0x2A = 3;
                        g_Minigame.progressItems[j].field_0x1A = 0;
                    }
                }
            }
            fn_3_1439EC(i);
        } else if (item->field_0x2A == 3) {
            lowered = lbl_3_data_21D1C[item->field_0x2B][0];
            raised = lbl_3_data_21D1C[item->field_0x2B][1];
            raised = lowered - raised;
            item->pos.y = raised * ((f32)item->field_0x1A / (f32)lbl_3_data_21E68.unk_0xC) + lowered;
            if (item->field_0x1A >= lbl_3_data_21E68.unk_0xC) {
                item->field_0x2A = 0;
                item->field_0x1A = 0;
                g_Minigame._1CA9[item->unk_0x2C] = 0;
                if (g_Minigame._1CA3 != 0) {
                    g_Minigame._1CA3 = 0;
                }
            }
        } else if (item->field_0x2A == 4) {
            if (item->field_0x1C != 0) {
                item->field_0x1C--;
            }
            if (item->field_0x1A >= lbl_3_data_21E68.unk_0x10) {
                item->field_0x2A = 0;
                item->field_0x1A = 0;
            }
        }
    }
}

/* Non-matching: 33 lines (schedule/float registers). Remaining: delta.x loads (f3/f4 swapped) and the
 * kind-5 lob branch (three int-to-float conversions of frames, y = -g * frames * 0.5f) order. */
// Throws a player's coin from the hand bone toward the fielder's target point (straight, timed lob, or arm-strength based).
// .text:0x0014471C size:0x3C0 mapped:0x807837B0
void fn_3_14471C(s32 player) {
    VecXYZ delta;
    Fielder* fielder = &g_Fielders[g_Minigame.minigameFielderIndex[player]];
    s32 controller = g_Minigame.players.characterIndex[player];
    s32 index = g_Minigame._1C8E[player];
    f32 dz2;
    f32 dx2;
    f32 dist;
    f32 scale;
    s32 frames;

    if (fielder->unk_0x17A == CHAR_ID_PETEY) {
        getAnimRelatedCoordinates(controller, 9, &delta);
    } else if (fielder->unk1C7 == 0) {
        getAnimRelatedCoordinates(controller, 25, &delta);
    } else {
        getAnimRelatedCoordinates(controller, 19, &delta);
    }
    g_Minigame.wallBall_coinCoordinates[index].x = delta.x;
    g_Minigame.wallBall_coinCoordinates[index].y = -delta.y;
    g_Minigame.wallBall_coinCoordinates[index].z = delta.z;
    delta.x = fielder->unk_0x10C.x - g_Minigame.wallBall_coinCoordinates[index].x;
    delta.y = fielder->unk_0x10C.y - g_Minigame.wallBall_coinCoordinates[index].y;
    delta.z = fielder->unk_0x10C.z - g_Minigame.wallBall_coinCoordinates[index].z;
    if (g_Minigame.wallBall_coinsVisibleInd[index] == 4) {
        if (g_Minigame._1B84[index] != 5) {
            dx2 = delta.x * delta.x;
            dz2 = delta.z * delta.z;
            dist = dolsqrtf2(dx2 + dz2);
            if (player == 0 || player == 3) {
                scale = lbl_3_data_21E24[8] / dist;
            } else {
                scale = lbl_3_data_21E24[9] / dist;
            }
            g_Minigame.wallBall_coinVelocity[index].x = delta.x * scale;
            g_Minigame.wallBall_coinVelocity[index].z = delta.z * scale;
            g_Minigame.wallBall_coinVelocity[index].y = lbl_3_data_21E24[10];
        } else {
            frames = lbl_3_data_21E68.unk_0x2E + 10;
            g_Minigame.wallBall_coinVelocity[index].x = delta.x / frames;
            g_Minigame.wallBall_coinVelocity[index].z =
                (fielder->unk_0x10C.z - g_Minigame.wallBall_coinCoordinates[index].z) / frames;
            g_Minigame.wallBall_coinVelocity[index].y = -lbl_3_data_21E24[11] * frames * 0.5f;
        }
        g_Minigame.wallBall_coinsVisibleInd[index] = 6;
    } else {
        scale = LERPToNewRange_Float(fielder->throwingArm, 0, 100, lbl_3_data_21E1C[0], lbl_3_data_21E1C[1]);
        g_Minigame.wallBall_coinVelocity[index].x = delta.x / scale;
        g_Minigame.wallBall_coinVelocity[index].y = delta.y / scale;
        g_Minigame.wallBall_coinVelocity[index].z = delta.z / scale;
        g_Minigame.wallBall_coinsVisibleInd[index] = 5;
    }
    g_Minigame.wallBall_coinsVisibleFrameCounter[index] = 0;
    if (g_Minigame._1B84[index] == 5) {
        fn_3_90064(0x308);
    }
}

// Ramps a wall-ball player's crouch (Fielder 0xC) down while the button is held and back up on release, over unk_0x20 frames.
// .text:0x00144ADC size:0x1DC mapped:0x80783B70
void fn_3_144ADC(s32 i) {
    InputStruct* in = &g_Controls[g_Minigame.players.characterIndex[i]];
    Fielder* f = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
    f32 to;
    f32 from;

    if (g_Minigame.players.battingHandedness[i] != 0) {
        in = &g_Minigame._1D7C[g_Minigame.players.characterIndex[i]];
    }
    if ((&g_Minigame._1B34[8])[i] < 0x7FFE) {
        (&g_Minigame._1B34[8])[i]++;
    } else {
        (&g_Minigame._1B34[8])[i] = 0x7FFF;
    }
    switch (g_Minigame._1CA5[i]) {
    case 1:
        to = lbl_3_data_21D2C[0];
        from = lbl_3_data_21D2C[1];
        to -= from;
        f->unk_0xC = to * ((f32)(&g_Minigame._1B34[8])[i] / (f32)lbl_3_data_21E68.unk_0x20) + from;
        if ((&g_Minigame._1B34[8])[i] >= lbl_3_data_21E68.unk_0x20) {
            g_Minigame._1CA5[i] = 2;
            (&g_Minigame._1B34[8])[i] = 0;
        }
        break;
    case 2:
        if (!(in->buttonInput & 4)) {
            g_Minigame._1CA5[i] = 3;
            (&g_Minigame._1B34[8])[i] = 0;
        }
        break;
    case 3:
        /* FAKEMATCH: the same interpolation through the inline; written out as in case 1 it swaps f3/f4. */
        f->unk_0xC = lerpFrames(lbl_3_data_21D2C[1], lbl_3_data_21D2C[0], (&g_Minigame._1B34[8])[i], lbl_3_data_21E68.unk_0x20);
        if ((&g_Minigame._1B34[8])[i] >= lbl_3_data_21E68.unk_0x20) {
            g_Minigame._1CA5[i] = 0;
            (&g_Minigame._1B34[8])[i] = 0;
        }
        break;
    }
}

// .text:0x00144CB8 size:0x704 mapped:0x80783D4C
void fn_3_144CB8(void) {
    return;
}

// .text:0x001453BC size:0x714 mapped:0x80784450
void fn_3_1453BC(s32 idx) {
    return;
}

extern VecXYZ lbl_3_data_21D34[4][3];
/* Places coin `idx` at its slot position within its owner's wall section.
 * FAKEMATCH: same body as fn_3_145AD0, which only matches written out (the inline changes its registers). */
static inline void setCoinPosition(s32 idx) {
    s32 group = g_Minigame.wallBall_coinGroup[idx];
    s32 i;

    for (i = 0; i < 3; i++) {
        if (g_Minigame.wallBall_coinGroupMembers[group][i] == idx) {
            break;
        }
    }
    g_Minigame.wallBall_coinCoordinates[idx].x = lbl_3_data_21D34[g_Minigame._1CAD[group]][i].x;
    g_Minigame.wallBall_coinCoordinates[idx].y = lbl_3_data_21D34[g_Minigame._1CAD[group]][i].y;
    g_Minigame.wallBall_coinCoordinates[idx].z = lbl_3_data_21D34[g_Minigame._1CAD[group]][i].z;
}

// .text:0x00145AD0 size:0xC8 mapped:0x80784B64
void fn_3_145AD0(s32 idx) {
    s32 group = g_Minigame.wallBall_coinGroup[idx];
    s32 i;

    for (i = 0; i < 3; i++) {
        if (g_Minigame.wallBall_coinGroupMembers[group][i] == idx) {
            break;
        }
    }
    g_Minigame.wallBall_coinCoordinates[idx].x = lbl_3_data_21D34[g_Minigame._1CAD[group]][i].x;
    g_Minigame.wallBall_coinCoordinates[idx].y = lbl_3_data_21D34[g_Minigame._1CAD[group]][i].y;
    g_Minigame.wallBall_coinCoordinates[idx].z = lbl_3_data_21D34[g_Minigame._1CAD[group]][i].z;
}

/* Non-matching: 3 lines. In the open-panel scan the target stores the first index with the live zero register
 * (`stw r4, 8(r1)`, r4 = the 0 used for the stores above); here the loop counter gets its own `li r6, 0`.
 * Tried counter types, init placement, explicit first iteration, do/while. Same loop matches in fn_3_14402C. */
// Refills each player's three coin slots: a full set when the newest is empty, otherwise shifts and adds one (every unk_0x2-th is kind 5).
// .text:0x00145B98 size:0x320 mapped:0x80784C2C
void fn_3_145B98(void) {
    s32 openPanels[4];
    s32 player;
    s32 idx;
    s32 slot;
    s32 count;
    s32 i;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    for (player = 0; player < 4; player++) {
        if (g_Minigame.players.characterIndex[player] < 0) {
            continue;
        }
        if (g_Minigame.wallBall_coinGroupMembers[player][2] < 0) {
            for (slot = 0; slot < 3; slot++) {
                for (idx = 0; idx < 50; idx++) {
                    if (g_Minigame.wallBall_coinsVisibleInd[idx] == 0) {
                        g_Minigame.wallBall_coinGroupMembers[player][slot] = idx;
                        g_Minigame.wallBall_coinGroup[idx] = player;
                        g_Minigame.wallBall_coinsVisibleInd[idx] = 2;
                        g_Minigame.wallBall_coinsVisibleFrameCounter[idx] = 0;
                        g_Minigame._1B84[idx] = RandomInt_Game(4);
                        g_Minigame._1C1A[idx] = 0;
                        g_Minigame._1C4C[idx] = 0;
                        g_Minigame._1C8A[player]++;
                        setCoinPosition(idx);
                        break;
                    }
                }
            }
        } else if (g_Minigame.wallBall_coinGroupMembers[player][0] < 0) {
            g_Minigame.wallBall_coinGroupMembers[player][0] = g_Minigame.wallBall_coinGroupMembers[player][1];
            g_Minigame.wallBall_coinGroupMembers[player][1] = g_Minigame.wallBall_coinGroupMembers[player][2];
            for (idx = 0; idx < 50; idx++) {
                if (g_Minigame.wallBall_coinsVisibleInd[idx] == 0) {
                    g_Minigame.wallBall_coinGroupMembers[player][2] = idx;
                    g_Minigame.wallBall_coinGroup[idx] = player;
                    g_Minigame.wallBall_coinsVisibleInd[idx] = 2;
                    g_Minigame.wallBall_coinsVisibleFrameCounter[idx] = 0;
                    g_Minigame._1C1A[idx] = 0;
                    g_Minigame._1C4C[idx] = 0;
                    g_Minigame._1C8A[player]++;
                    if (g_Minigame._1C8A[player] <= lbl_3_data_21E68.unk_0x2) {
                        for (i = 0, count = 0; i < 4; i++) {
                            if (g_Minigame._1CA9[i] == 1) {
                                openPanels[count] = i;
                                count++;
                            }
                        }
                        if (count == 0) {
                            g_Minigame._1B84[idx] = RandomInt_Game(4);
                        } else {
                            g_Minigame._1B84[idx] = openPanels[RandomInt_Game(count)];
                        }
                    } else {
                        g_Minigame._1B84[idx] = 5;
                        g_Minigame._1C8A[player] = 0;
                    }
                    break;
                }
            }
        }
    }
}

/* FAKEMATCH: same body as fn_3_145EB8, which only matches written out (as a wrapper its registers change). */
static inline void updateCoins(void) {
    s32 i;
    s32 group;
    s32 j;
    fn_3_145B98();
    for (i = 0; i < 50; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 5 || g_Minigame.wallBall_coinsVisibleInd[i] == 6) {
            fn_3_1453BC(i);
        } else if (g_Minigame.wallBall_coinsVisibleInd[i] == 2) {
            group = g_Minigame.wallBall_coinGroup[i];
            for (j = 0; j < 3; j++) {
                if (g_Minigame.wallBall_coinGroupMembers[group][j] == i) break;
            }
            g_Minigame.wallBall_coinCoordinates[i].x = lbl_3_data_21D34[g_Minigame._1CAD[group]][j].x;
            g_Minigame.wallBall_coinCoordinates[i].y = lbl_3_data_21D34[g_Minigame._1CAD[group]][j].y;
            g_Minigame.wallBall_coinCoordinates[i].z = lbl_3_data_21D34[g_Minigame._1CAD[group]][j].z;
        }
    }
}

// .text:0x00145EB8 size:0x13C mapped:0x80784F4C
void fn_3_145EB8(void) {
    s32 i;
    s32 group;
    s32 j;
    fn_3_145B98();
    for (i = 0; i < 50; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 5 || g_Minigame.wallBall_coinsVisibleInd[i] == 6) {
            fn_3_1453BC(i);
        } else if (g_Minigame.wallBall_coinsVisibleInd[i] == 2) {
            group = g_Minigame.wallBall_coinGroup[i];
            for (j = 0; j < 3; j++) {
                if (g_Minigame.wallBall_coinGroupMembers[group][j] == i) break;
            }
            g_Minigame.wallBall_coinCoordinates[i].x = lbl_3_data_21D34[g_Minigame._1CAD[group]][j].x;
            g_Minigame.wallBall_coinCoordinates[i].y = lbl_3_data_21D34[g_Minigame._1CAD[group]][j].y;
            g_Minigame.wallBall_coinCoordinates[i].z = lbl_3_data_21D34[g_Minigame._1CAD[group]][j].z;
        }
    }
}

// .text:0x00145FF4 size:0x1B0 mapped:0x80785088

void fn_3_145FF4(void) {
    u32 i;
    fn_3_157570();
    fn_3_DE4FC();
    if (g_Minigame.soloMinigameDifficulty <= 2 && g_Minigame.multiPlayerInd == 0) {
        if (g_Minigame.players._18E8[(s8)g_Minigame._1908] == 1 &&
            g_Minigame.challenge_minigame_haven_tWonYetIndicator == 0) {
            g_Minigame._1A37 = 1;
        } else {
            g_Minigame._1A37 = 2;
        }
    }
    fn_3_5A6D4(14);
    for (i = 0; i < 50; i++) {
        g_Minigame.wallBall_coinsVisibleInd[i] = 0;
        g_Minigame.wallBall_coinGroup[i] = -1;
    }
    g_Minigame._1B4C = 60;
    for (i = 0; i < 3; i++) {
        fn_3_14402C(i);
        g_Minigame.progressItems[i].field_0x2A = 2;
        g_Minigame.progressItems[i].field_0x1C = 1;
        g_Minigame.progressItems[i].field_0x2B = 0;
    }
    fn_3_154214();
}

/* Ends the turn when the round timer runs out, then fades and resets the coins and panel items for the next turn. */
static inline void updateTurnEnd(void) {
    u32 i;
    if (g_Minigame.turnOverStatus == 0) {
        if (g_Minigame._17C4 == 0) {
            g_Minigame.turnOverStatus = 1;
            fn_3_10F550(3, 0);
            sndFXStartEx(0x1BE, lbl_800EFBA4.unk7, 0x3F, 0);
        }
    } else {
        if (g_Minigame.turnOverStatus == 1) {
            g_Minigame.turnOverStatus = 2;
            g_GameLogic.CountdownUntilFade = lbl_3_data_21E68.countdown;
        }
        if (--g_GameLogic.CountdownUntilFade == 7) {
            changeScene(3, 6);
        }
        if (g_GameLogic.CountdownUntilFade <= 0) {
            fn_3_157570();
            fn_3_DE4FC();
            if (g_Minigame.soloMinigameDifficulty <= 2 && g_Minigame.multiPlayerInd == 0) {
                if (g_Minigame.players._18E8[(s8)g_Minigame._1908] == 1 &&
                    g_Minigame.challenge_minigame_haven_tWonYetIndicator == 0) {
                    g_Minigame._1A37 = 1;
                } else {
                    g_Minigame._1A37 = 2;
                }
            }
            fn_3_5A6D4(14);
            for (i = 0; i < 50; i++) {
                g_Minigame.wallBall_coinsVisibleInd[i] = 0;
                g_Minigame.wallBall_coinGroup[i] = -1;
            }
            g_Minigame._1B4C = 60;
            for (i = 0; i < 3; i++) {
                fn_3_14402C(i);
                g_Minigame.progressItems[i].field_0x2A = 2;
                g_Minigame.progressItems[i].field_0x1C = 1;
                g_Minigame.progressItems[i].field_0x2B = 0;
            }
            fn_3_154214();
        }
    }
}

// .text:0x001461A4 size:0x264 mapped:0x80785238
void fn_3_1461A4(void) {
    updateTurnEnd();
}

// In-play frame update: timers, coins, panel items, balls, CPU input, players, points and the turn end.
// .text:0x00146408 size:0x520 mapped:0x8078549C
void fn_3_146408(void) {
    /* FAKEMATCH (prototype): gap_106DFC.h declares fn_3_108854(void) returning void; its result is tested here. */
    if (((s32 (*)(void))fn_3_108854)() != 0) {
        return;
    }
    if (g_Minigame.turnOverStatus == 0) {
        g_Minigame._17C0++;
    }
    if (g_Minigame._17C4 != 0) {
        g_Minigame._17C4--;
        if (g_Minigame._17C4 < 600 && g_Minigame._17C4 != 0 && g_Minigame._17C4 % 60 == 0) {
            fn_3_90064(lbl_3_data_81FC[40]);
        }
    }
    updateCoins();
    fn_3_14443C();
    updateBalls();
    fn_3_142284();
    fn_3_144CB8();
    collectPendingPoints();
    updateTurnEnd();
}

// .text:0x00146928 size:0xA4 mapped:0x807859BC
void fn_3_146928(void) {
    initRandomTargets();
    changeScene(1, 6);
    fn_3_5A6D4(2);
}

// .text:0x001469CC size:0xC4 mapped:0x80785A60
void fn_3_1469CC(void) {
    switch (g_GameLogic._125) {
    case 0:
        fn_3_10F550(2, lbl_3_data_21278.unk0);
        changeScene(1, 6);
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        g_GameLogic._125 = 1;
        break;
    case 1:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > lbl_3_data_21278.unk0 + lbl_3_data_21278.unk1) {
            g_GameLogic._125 = 2;
        }
        break;
    case 2:
        fn_3_5A6D4(0);
        break;
    }
}

/* Non-matching: about 100 lines, registers plus the texture tail.
 * (a) first block: zero const r5 / &g_GameLogic r6 swapped; (b) per-player block: -1 in r0 and 0 in r5 swapped,
 * and the coin-member / lbl_3_data_21B94 walkers (r24/r25) swapped; (c) the inlined pulse-texture fill is not
 * unrolled in the target (mtctr 4, y/4*16 computed in the inner loop) while fn_3_142088's body unrolls by 2. */
// One-time setup for the minigame: scores, CPU strengths, players and their fielders, coins, panel items, texture.
// .text:0x00146A90 size:0x730 mapped:0x80785B24
void fn_3_146A90(void) {
    Rep37A8Bss_B7C0* bss = &lbl_3_bss_B7C0;
    s32 i;
    Fielder* fielder;
    s32 count;
    s32 j;

    if (g_GameLogic._125 == 0) {
        fn_3_59A90();
        g_Minigame._17C0 = 0;
        g_Minigame.turnOverStatus = 0;
        g_GameLogic.secondaryGameMode = 7;
        g_Minigame._1A37 = 0;
        for (i = 0; i < 4; i++) {
            g_Minigame.miniGameCurrentPoints[i] = 0;
            g_Minigame.miniGameLatestPoints[i] = 0;
            g_Minigame.minigamePointsPair[i].current = 0;
            g_Minigame.minigamePointsPair[i].latest = 0;
            g_Minigame.players.fielderRosterIDs[i] = -1;
            g_Minigame.minigameFielderIndex[i] = -1;
            g_Minigame._18FC[i] = -1;
            g_Minigame._1900[i] = -1;
            g_Minigame.players._18EC[i + 4] = 0;
        }
        g_Scores.highscore = 0;
        g_Minigame.pointsReqToWin_challenge = 0;
        g_Minigame.turnNumberWithinRound = 0;
        g_Minigame.minigamePlayerSelectedOrder = -1;
        g_Minigame.rosterID = -1;
        g_Minigame._17C0 = 0;
        if (g_Minigame.multiPlayerInd == 0) {
            g_Minigame._17C4 = lbl_3_data_21E08[g_Minigame.soloMinigameDifficulty] * 60;
            for (i = 0; i < 4; i++) {
                g_Minigame.players.aIStrength[i] =
                    lbl_3_data_2127C[g_Minigame.GameMode_MiniGame][g_Minigame.soloMinigameDifficulty];
            }
        } else {
            if (g_Minigame._1A3C != 0) {
                for (i = 0; i < 4; i++) {
                    g_Minigame.players.aIStrength[i] = lbl_3_data_2127C[7][0];
                }
            }
            g_Minigame._17C4 = lbl_3_data_21E08[4] * 60;
        }
        fn_3_591AC();
        fn_3_58870();
        count = 0;
        for (i = 0; i < 4; i++) {
            if (g_Minigame.players.characterIndex[i] >= 0) {
                g_Minigame.players.fielderRosterIDs[count] = i;
                g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[count]] = count + 2;
                setFielderValues(i, g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[count]]);
                fielder = &g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[count]]];
                g_Minigame.wallBall_coinGroupMembers[i][0] = -1;
                g_Minigame.wallBall_coinGroupMembers[i][1] = -1;
                g_Minigame.wallBall_coinGroupMembers[i][2] = -1;
                g_Minigame._1C8A[i] = 0;
                fielder->unk20D = i;
                fielder->pos[0] = lbl_3_data_21B94[count].x;
                g_Minigame._1B34[i] = -1;
                g_Minigame._1C92[i] = -1;
                fielder->pos[1] = lbl_3_data_21B94[count].y;
                g_Minigame._1C9A[i] = 0;
                fielder->pos[2] = lbl_3_data_21B94[count].z;
                g_Minigame._1B50[i] = 0;
                fielder->unk_0xC = lbl_3_data_21D2C[1];
                g_Minigame._1B80[i] = 0;
                fielder->unk1D2 = 0;
                g_Minigame._1CA5[i] = 0;
                fielder->unk50 = 0.0f;
                g_Minigame._1CAD[i] = i;
                fielder->unk48 = 1.5707964f;
                g_Minigame._1CB1[i] = 0;
                for (j = 0; j < 10; j++) {
                    g_Minigame.pendingPoints[i][j] = 0;
                }
                g_Minigame._1C9E[i] = 0;
                count++;
            }
        }
        for (i = 0; i < 100; i++) {
            g_Minigame.wallBall_coinsVisibleInd[i] = 0;
            g_Minigame.wallBall_coinGroup[i] = -1;
        }
        g_Minigame._1B4C = 60;
        fn_3_145B98();
        for (i = 0; i < 3; i++) {
            g_Minigame.progressItems[i].field_0x2A = 0;
            g_Minigame.progressItems[i].field_0x2B = 0;
            g_Minigame.progressItems[i].unk_0x2E = 0;
            g_Minigame.progressItems[i].field_0x1A = 0;
            g_Minigame.progressItems[i].field_0x1C = -1;
            g_Minigame.progressItems[i].unk_0x1E = 0;
            g_Minigame.progressItems[i].unk_0x20 = 0;
            g_Minigame.progressItems[i].unk_0x22 = 0;
            g_Minigame.progressItems[i].field_0x33 = 0xFF;
            g_Minigame.progressItems[i].pos.x = lbl_3_data_21BC4[i].unk_0x00.x;
            g_Minigame.progressItems[i].pos.y = lbl_3_data_21BC4[i].unk_0x00.y;
            g_Minigame.progressItems[i].pos.z = lbl_3_data_21BC4[i].unk_0x00.z;
            for (j = 0; j < 4; j++) {
                g_Minigame.progressItems[i].unk_0x2F[j] = -1;
            }
        }
        for (i = 0; i < 4; i++) {
            g_Minigame._1CA9[i] = 0;
        }
        g_Minigame._1CA2 = 0;
        g_Minigame._1CA3 = 0;
        g_Minigame._1CA4 = 0;
        if (g_Minigame.multiPlayerInd == 0) {
            g_Minigame._1B4E = RandomInt_Game_Range(lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][0].startSeconds,
                                                    lbl_3_data_21DC8[g_Minigame.soloMinigameDifficulty][0].endSeconds) *
                               60;
        } else {
            g_Minigame._1B4E =
                RandomInt_Game_Range(lbl_3_data_21DC8[4][0].startSeconds, lbl_3_data_21DC8[4][0].endSeconds) * 60;
        }
        minigamesSetSomePointers();
        minigamesGXStuff();
        minigamesSetSomePointers2();
        for (i = 0; i < 40; i++) {
            g_Minigame.objects[i].active = 0;
        }
        fn_3_157588(40);
        g_GameLogic._125++;
    } else {
        fn_3_5A6D4(5);
    }
    initPulseTexture(bss);
}
