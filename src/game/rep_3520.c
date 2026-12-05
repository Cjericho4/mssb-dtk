#include "game/rep_3520.h"
#include "game/rep_1838.h"
#include "game/rep_540.h"
#include "UnknownHeaders.h"
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "game/gap_106DFC.h"
#include "game/rep_3880.h"
#include "game/rep_D0.h"
#include "game/m_sound.h"
#include <math.h>
#include "Dolphin/GX/GXTexture.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXTev.h"

extern void changeScene(s32, s32);

typedef struct {
    u32 counter; /* 0x00 */
    u8 _pad4[0x38];
} Rep3520Bss_B704;

extern Rep3520Bss_B704 lbl_3_bss_B704;
extern u8 lbl_3_bss_B740[0x40];
extern s8 lbl_3_data_26580;
extern u32 fn_800247E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* File-local bss block starting at 0xB700 (accessed via a single base). */
typedef struct Rep3520Bss_B700 {
    /* 0x00 */ u8 _pad0[0x2];
    /* 0x02 */ s16 shakeFrames;
    /* 0x04 */ u32 counter;
    /* 0x08 */ GXTexObj texObj;
    /* 0x28 */ u8 _pad28[0x40 - 0x28];
    /* 0x40 */ u8 texData[0x40];
    /* 0x80 */ u8 ballCount;
    /* 0x81 */ u8 unk_0x81;
} Rep3520Bss_B700;
extern Rep3520Bss_B700 lbl_3_bss_B700;

// .text:0x00132EDC size:0x208 mapped:0x80771F70
void fn_3_132EDC(s32 arg0, s32* stage, s32* coord, s32* map, u8* numTexGens, u8* numStages) {
    Rep3520Bss_B700* bss = &lbl_3_bss_B700;
    s32 v;
    s32 i;

    bss->counter += (lbl_80366158._28 == 0);
    if (!(bss->counter & 1)) {
        u32 off = fn_800247E4(0, 0, 4, 4);
        u8* tex = bss->texData;
        tex += off;
        v = *tex;
        v += lbl_3_data_26580 * 2;
        if (v > 0xFF) {
            v = 0xFF;
        } else if (v < 0) {
            v = 0;
        }
        tex = bss->texData;
        for (i = 0; i < 32; i += 2) {
            tex[i] = v;
        }
        DCFlushRange(bss->texData, 0x40);
        if (v + lbl_3_data_26580 * 2 > 0xFF || v + lbl_3_data_26580 * 2 < 0) {
            lbl_3_data_26580 *= -1;
        }
    }
    GXLoadTexObj(&bss->texObj, *map);
    GXSetTexCoordGen2(*coord, GX_TG_MTX3X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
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
}

// .text:0x001330E4 size:0x11C mapped:0x80772178
void fn_3_1330E4(void) {
    s32 v;
    s32 i;

    lbl_3_bss_B704.counter += (lbl_80366158._28 == 0);
    if (lbl_3_bss_B704.counter & 1) {
        return;
    }
    v = lbl_3_bss_B740[fn_800247E4(0, 0, 4, 4)];
    v += lbl_3_data_26580 * 2;
    if (v > 0xFF) {
        v = 0xFF;
    } else if (v < 0) {
        v = 0;
    }
    for (i = 0; i < 32; i += 2) {
        lbl_3_bss_B740[i] = v;
    }
    DCFlushRange(lbl_3_bss_B740, 0x40);
    if (v + lbl_3_data_26580 * 2 > 0xFF || v + lbl_3_data_26580 * 2 < 0) {
        lbl_3_data_26580 *= -1;
    }
}

// .text:0x00133200 size:0x120 mapped:0x80772294
/* Builds the 4x4 two-tone beam texture and resets its pulse. */
static inline void initWallBallBeamTexture(Rep3520Bss_B700* bss) {
    u32 y;
    u32 x;
    u32 off;

    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            off = fn_800247E4(x, y, 4, 4);
            if (off < 32) {
                u8* p = bss->texData;
                p += off;
                p[0] = p[2] = 0xFF;
                p[1] = p[3] = 0x96;
            } else {
                u8* p = bss->texData;
                p += off;
                p[0] = p[2] = 0x96;
                p[1] = p[3] = 0x96;
            }
        }
    }
    GXInitTexObj(&bss->texObj, bss->texData, 4, 4, GX_TF_RGBA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(&bss->texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    lbl_3_data_26580 = -1;
    bss->counter = 0;
}

// Standalone copy of initWallBallBeamTexture.
void fn_3_133200(void) {
    Rep3520Bss_B700* bss = &lbl_3_bss_B700;
    u32 y;
    u32 x;
    u32 off;

    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            off = fn_800247E4(x, y, 4, 4);
            if (off < 32) {
                u8* p = bss->texData;
                p += off;
                p[0] = p[2] = 0xFF;
                p[1] = p[3] = 0x96;
            } else {
                u8* p = bss->texData;
                p += off;
                p[0] = p[2] = 0x96;
                p[1] = p[3] = 0x96;
            }
        }
    }
    GXInitTexObj(&bss->texObj, bss->texData, 4, 4, GX_TF_RGBA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(&bss->texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    lbl_3_data_26580 = -1;
    bss->counter = 0;
}

// .text:0x00133320 size:0x2C mapped:0x807723B4
/* Clears the four per-player state bytes for this frame. */
static inline void clearWallBallPlayerStates(void) {
    s8 i = 0;
    do {
        // Accessing the global directly with the index i
        // avoids the pre-calculation of the pointer.
        g_Minigame.player_states[i] = 0;
        i++;
    } while (i < 4);
}

// Standalone copy of clearWallBallPlayerStates.
/* FAKEMATCH: duplicated body; wrapping the inline changes this function's code. */
void fn_3_133320(void) {
    s8 i = 0;
    do {
        // Accessing the global directly with the index i
        // avoids the pre-calculation of the pointer.
        g_Minigame.player_states[i] = 0;
        i++;
    } while (i < 4);
}

// .text:0x0013334C size:0x1170 mapped:0x807723E0
void fn_3_13334C(void) {
    return;
}

// .text:0x001344BC size:0xF0 mapped:0x80773550
BOOL fn_3_1344BC(s32 a, s32 b) {
    f32 dxB = g_Fielders[g_Minigame.minigameFielderIndex[b]].pos[0] - lbl_3_data_21A48.x;
    f32 dzB = g_Fielders[g_Minigame.minigameFielderIndex[b]].pos[2] - lbl_3_data_21A48.z;
    f32 angA = atan2(g_Fielders[g_Minigame.minigameFielderIndex[a]].pos[2] - lbl_3_data_21A48.z,
                     g_Fielders[g_Minigame.minigameFielderIndex[a]].pos[0] - lbl_3_data_21A48.x);

    return fn_3_9FCA4(radToShortAngle(angA), radToShortAngle(atan2(dzB, dxB))) >= 0;
}

// .text:0x001345AC size:0xAC mapped:0x80773640
s16 fn_3_1345AC(s16 a, s16 b, s32 idx) {
    s16 d;

    if (a < 0 || b < 0) {
        return b;
    }
    d = fn_3_9FCA4(b, a) / lbl_3_data_21B8C[idx];
    if (d == 0 || __abs(d) > 1500) {
        return b;
    }
    return fn_3_9FE6C_normalizeAngle(a + d);
}

// .text:0x00134658 size:0x2B0 mapped:0x807736EC
/* Sort helper in the DOL (gap_8002244C); its own header still declares it (void). */
void fn_800246D4(s32 (*compare)(), Rep3520StealCandidate* first, Rep3520StealCandidate* last, s32 size, s32 count);
s32 fn_3_134908(UnknownObj_134908* a, UnknownObj_134908* b);
s32 fn_3_134918(f32* a, f32* b);

/* Quadrant of an XZ position: 0 = +x+z, 1 = -x+z, 2 = -x-z, 3 = +x-z. */
static inline s32 wallBallQuadrant(f32 x, f32 z) {
    if (x >= 0.0f) {
        if (z >= 0.0f) {
            return 0;
        } else {
            return 3;
        }
    } else {
        if (z >= 0.0f) {
            return 1;
        } else {
            return 2;
        }
    }
}

// CPU steal targeting: picks the nearest other player within 2 units who has points, else the richest one.
void fn_3_134658(u32 self, f32* outX, f32* outZ, s32* outQuadrant) {
    Rep3520StealCandidate candidates[4];
    u32 i;
    u32 count;
    f32 dx;
    f32 dz;

    count = 0;
    i = 0;
    do {
        if (i != self && g_Minigame.starDashStunType[i] == 0 &&
            g_Fielders[g_Minigame.minigameFielderIndex[i]].unk20F == 0) {
            dx = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos[0] -
                 g_Fielders[g_Minigame.minigameFielderIndex[self]].pos[0];
            dz = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos[2] -
                 g_Fielders[g_Minigame.minigameFielderIndex[self]].pos[2];
            candidates[count].distSq = dx * dx + dz * dz;
            candidates[count].points = g_Minigame.miniGameCurrentPoints[i];
            candidates[count].player = i;
            count++;
        }
    } while (++i < 4);
    if (count == 0) {
        return;
    }
    fn_800246D4((s32 (*)())fn_3_134918, candidates, candidates, sizeof(Rep3520StealCandidate), count);
    i = 0;
    do {
        if (candidates[i].distSq <= 4.0f && candidates[i].points > 0) {
            *outX = g_Fielders[g_Minigame.minigameFielderIndex[candidates[i].player]].pos[0];
            *outZ = g_Fielders[g_Minigame.minigameFielderIndex[candidates[i].player]].pos[2];
            *outQuadrant = wallBallQuadrant(*outX, *outZ);
            return;
        }
    } while (++i < count);
    fn_800246D4((s32 (*)())fn_3_134908, candidates, candidates, sizeof(Rep3520StealCandidate), count);
    if (candidates[0].points > 0) {
        *outX = g_Fielders[g_Minigame.minigameFielderIndex[candidates[0].player]].pos[0];
        *outZ = g_Fielders[g_Minigame.minigameFielderIndex[candidates[0].player]].pos[2];
        *outQuadrant = wallBallQuadrant(*outX, *outZ);
    }
}

// .text:0x00134908 size:0x10 mapped:0x8077399C
s32 fn_3_134908(UnknownObj_134908* a, UnknownObj_134908* b) {
    return b->value - a->value;
}

// .text:0x00134918 size:0x24 mapped:0x807739AC
s32 fn_3_134918(f32* a, f32* b) {
    if (*a < *b) {
        return -1;
    }
    return *a > *b;
}

// .text:0x0013493C size:0x344 mapped:0x807739D0
void fn_3_13493C(void) {
    return;
}

// .text:0x00134C80 size:0xCC mapped:0x80773D14
BOOL fn_3_134C80(u32 playerIdx, u32 a, u32 b, f32 x, f32 z) {
    if (g_Minigame._1D72 != 0 && playerIdx != (s8)g_Minigame._1D6D) {
        if (b == ((a + 1) & 3) || b == ((a + 2) & 3)) {
            return TRUE;
        }
    }
    return !!fn_3_134D4C(lbl_3_data_21A48.x, lbl_3_data_21A48.z, 4.5f,
                         g_Fielders[g_Minigame.minigameFielderIndex[playerIdx]].pos[0],
                         g_Fielders[g_Minigame.minigameFielderIndex[playerIdx]].pos[2], x, z);
}

// .text:0x00134D4C size:0x370 mapped:0x80773DE0
BOOL fn_3_134D4C(f32 ax, f32 az, f32 radius, f32 bx, f32 bz, f32 px, f32 pz) {
    return 0;
}

// .text:0x001350BC size:0x400 mapped:0x80774150
void fn_3_1350BC(void) {
    return;
}

// .text:0x001354BC size:0x64 mapped:0x80774550
/* fabs as a real inline function, as in MSL's math.h. Our math.h has it as a macro; the function form adds the
 * argument/result temporaries the target's float register allocation shows (see .agent/lessons). */
static inline f64 fabsInline(f64 x) { return __fabs(x); }

// TRUE when (x, z) is within the catch box of ball slot `idx`.
s32 fn_3_1354BC(s32 idx, f32 x, f32 z) {
    s32 ret = 0;
    f32 dx = fabsInline(g_Minigame.unkBB0[idx]._00 - x);
    f32 dz = fabsInline(g_Minigame.unkBB0[idx]._08 - z);

    if (dx <= lbl_3_rodata_35D8) {
        if (dz <= lbl_3_rodata_35DC) {
            ret = 1;
        }
    }
    return ret;
}

// .text:0x00135520 size:0xE0 mapped:0x807745B4
s32 fn_3_135520(f32 x, f32 z, f32 limit) {
    if (x >= 0.0f) {
        if (z >= 0.0f) {
            if (z <= limit) {
                return 1;
            }
            if (x <= limit) {
                return 2;
            }
        } else {
            if (x <= limit) {
                return 1;
            }
            if (z >= -limit) {
                return 2;
            }
        }
    } else {
        if (z >= 0.0f) {
            if (x >= -limit) {
                return 1;
            }
            if (z <= limit) {
                return 2;
            }
        } else {
            if (z >= -limit) {
                return 1;
            }
            if (x >= -limit) {
                return 2;
            }
        }
    }
    return 0;
}

// .text:0x00135600 size:0x4C mapped:0x80774694

// Reg Swap
void fn_3_135600(f32 x, f32 z, f32 *outX, f32 *outZ) {

    f32 diffZ = z - lbl_3_data_21A48.z;

    f32 diffX = x - lbl_3_data_21A48.x;

    *outX = (diffX * g_Minigame.unk1DF0) - (diffZ * g_Minigame.unk1DEC);

    *outZ = (diffX * g_Minigame.unk1DEC) + (diffZ * g_Minigame.unk1DF0);

}

// .text:0x0013564C size:0x4C mapped:0x807746E0


// Quadrant of an XZ position (see wallBallQuadrant).
s32 fn_3_13564C(f32 val1, f32 val2) {
    return wallBallQuadrant(val1, val2);
}

// .text:0x00135698 size:0x60 mapped:0x8077472C
s32 fn_3_135698(Struct_135698_Item* a, Struct_135698_Item* b) {
    if (a->field_0x11 && !b->field_0x11) return -1;
    if (!a->field_0x11 && b->field_0x11) return 1;
    if (a->field_0x0 < b->field_0x0) return -1;
    return (a->field_0x0 > b->field_0x0);
}

extern s8 lbl_3_data_21B88[4];
// .text:0x001356F8 size:0xAC mapped:0x8077478C
void fn_3_1356F8(void) {
    MinigameTargetSpeed* t;
    MinigameTargetSpeed* e;
    u8 strength;
    u32 i;
    f32 speed;

    t = g_Minigame.targetSpeeds;
    memset(g_Minigame._1D7C, 0, 0x78);
    i = 0;
    do {
        e = &t[i];
        strength = g_Minigame.players.aIStrength[i];
        e->unk4 = -1;
        if (RandomInt_Game(100) < lbl_3_data_21B88[strength]) {
            speed = 3.0f;
        } else {
            speed = 1.5f;
        }
        e->speed = speed;
    } while (++i < 4);
}

// .text:0x001357A4 size:0x98 mapped:0x80774838
void fn_3_1357A4(Vec* out, Vec* dir) {
    Vec base = {0.0f, 0.0f, 20.0f};
    Vec ofs;

    if (out == NULL || dir == NULL) {
        return;
    }
    PSVECNormalize(dir, &ofs);
    PSVECScale(&ofs, 3.5f, &ofs);
    out->x = base.x + ofs.x;
    out->z = base.z + ofs.z;
}

// .text:0x0013583C size:0xE8 mapped:0x807748D0
void fn_3_13583C(Vec* pos) {
    Vec center = {0.0f, 0.0f, 20.0f};
    Vec diff;
    Vec dir;

    if (pos != NULL) {
        PSVECSubtract(pos, &center, &diff);
        diff.y = 0.0f;
        if (PSVECMag(&diff) <= 3.5f) {
            Vec center2 = {0.0f, 0.0f, 20.0f};
            if (pos != NULL) {
                PSVECNormalize(&diff, &dir);
                PSVECScale(&dir, 3.5f, &dir);
                pos->x = center2.x + dir.x;
                pos->z = center2.z + dir.z;
            }
        }
    }
}

// .text:0x00135924 size:0x140 mapped:0x807749B8
static inline void fn_3_135924_pushOut(Vec* p, Vec* diff) {
    Vec center = {0.0f, 0.0f, 20.0f};
    Vec n;
    if (p != NULL) {
        PSVECNormalize(diff, &n);
        PSVECScale(&n, 3.5f, &n);
        p->x = center.x + n.x;
        p->z = center.z + n.z;
    }
}

static inline void fn_3_135924_clamp(Vec* p) {
    Vec center = {0.0f, 0.0f, 20.0f};
    Vec diff;
    if (p != NULL) {
        PSVECSubtract(p, &center, &diff);
        diff.y = 0.0f;
        if (PSVECMag(&diff) <= 3.5f) {
            fn_3_135924_pushOut(p, &diff);
        }
    }
}

/* Pushes low coins out of the 3.5-unit circle around the arena centre. */
static inline void keepWallBallCoinsOffCentre(void) {
    u32 i;
    Vec* coin;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 1 && g_Minigame.wallBall_coinCoordinates[i].y < 3.0f) {
            coin = (Vec*)&g_Minigame.wallBall_coinCoordinates[i];
            fn_3_135924_clamp(coin);
        }
    }
}

// Standalone copy of keepWallBallCoinsOffCentre.
/* FAKEMATCH: duplicated body; wrapping the inline changes this function's code. */
void fn_3_135924(void) {
    u32 i;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 1 && g_Minigame.wallBall_coinCoordinates[i].y < 3.0f) {
            fn_3_135924_clamp((Vec*)&g_Minigame.wallBall_coinCoordinates[i]);
        }
    }
}

// .text:0x00135A64 size:0x1B4 mapped:0x80774AF8
extern Vec lbl_3_data_219AC;
extern f32 lbl_3_data_47BC[];
void fn_3_25844(s32 fielderIdx, s32 arg1);

/* Non-matching: 33 register-only lines. Target allocates outer loop pointers r29/r28, base r27, fielder r26,
 * player r25, inner loop pointers r24/r23, beam r22, heading r21; this gives the inner pointers r29/r28. */
// Stuns any free player who walks into one of the four beams: drops their coins and starts the stun animation.
void fn_3_135A64(void) {
    Fielder* fielder;
    s32 player;
    s32 beam;
    s16 heading;
    f32 dist;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    if (g_Minigame._1D48 < 0.3f) {
        return;
    }
    for (player = 0; player < 4; player++) {
        if (g_Minigame.minigameFielderIndex[player] < 0 || player == (s8)g_Minigame._1D6D ||
            g_Minigame.starDashStunType[player] != 0) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[player]];
        if (fielder->unk203 != 0 && fielder->unk204 > 3) {
            continue;
        }
        /* FAKEMATCH: the heading is sign-extended after the call although rep_1838.h declares an s16 return. */
        heading = ((s32 (*)(f32, f32))fn_3_9FB8C)(fielder->pos[0] - lbl_3_data_219AC.x, fielder->pos[2] - lbl_3_data_219AC.z);
        for (beam = 0; beam < 4; beam++) {
            if (fn_3_9FCF8(heading, g_Minigame.starDashAngles[beam]) <= 0x200) {
                dist = fn_3_9EFD0(&g_Minigame.wallBallBeams[beam].start, &g_Minigame.wallBallBeams[beam].end,
                                  (VecXYZ*)fielder->pos, NULL);
                if (dist < lbl_3_data_21A54.unk_0x08 + lbl_3_data_47BC[fielder->unk1C9] && dist >= 0.0f) {
                    fn_3_1360BC(player);
                    g_Minigame.starDashStunType[player] = 3;
                    g_Minigame.wallBallStunFrames[player] = 0;
                    fn_3_25844(g_Minigame.minigameFielderIndex[player], 2);
                    fn_3_6C854(g_Minigame.players.characterIndex[player], 2);
                    break;
                }
            }
        }
    }
}

// .text:0x00135C18 size:0x220 mapped:0x80774CAC
// Lays the four rotating beams out from the arena centre and places (or spawns) their effect objects along each one.
void fn_3_135C18(void) {
    f32 dirX;
    f32 dirZ;
    f32 length;
    f32 outer;
    f32 step;
    f32 dist;
    s32 i;
    s32 j;
    s32 objectIdx;

    length = g_Minigame._1D48 * lbl_3_data_21A54.outerRadius - lbl_3_data_21A54.innerRadius;
    step = (lbl_3_data_21A54.outerRadius - lbl_3_data_21A54.innerRadius) / (f32)lbl_3_data_21A60.objectsPerBeam;
    outer = length + lbl_3_data_21A54.innerRadius;
    for (i = 0, objectIdx = 0; i < 4; i++) {
        fn_3_9F9C8(g_Minigame.starDashAngles[i], &dirX, &dirZ);
        dist = length;
        g_Minigame.wallBallBeams[i].start.x = dirX * lbl_3_data_21A54.innerRadius + lbl_3_data_21A48.x;
        g_Minigame.wallBallBeams[i].start.z = dirZ * lbl_3_data_21A54.innerRadius + lbl_3_data_21A48.z;
        g_Minigame.wallBallBeams[i].end.x = dirX * outer + lbl_3_data_21A48.x;
        g_Minigame.wallBallBeams[i].end.z = dirZ * outer + lbl_3_data_21A48.z;
        dirX = (g_Minigame.wallBallBeams[i].end.x - g_Minigame.wallBallBeams[i].start.x) / length;
        dirZ = (g_Minigame.wallBallBeams[i].end.z - g_Minigame.wallBallBeams[i].start.z) / length;
        for (j = 0; j < lbl_3_data_21A60.objectsPerBeam; j++, objectIdx++) {
            g_Minigame.objects[objectIdx].pos.x = dirX * dist + g_Minigame.wallBallBeams[i].start.x;
            g_Minigame.objects[objectIdx].pos.z = dirZ * dist + g_Minigame.wallBallBeams[i].start.z;
            if (dist < 0.0f) {
                g_Minigame.objects[objectIdx].active = 0;
            } else {
                dist -= step;
                if (g_Minigame.objects[objectIdx].active != 0) {
                    /* FAKEMATCH (prototype): rep_3880's stub still declares fn_3_156548(void); it takes the same arguments as fn_3_15730C. */
                    ((void (*)(u32, f32, f32, f32))fn_3_156548)(objectIdx, g_Minigame.objects[objectIdx].pos.x, -g_Minigame.objects[objectIdx].pos.y, g_Minigame.objects[objectIdx].pos.z);
                } else {
                    fn_3_15730C(objectIdx, g_Minigame.objects[objectIdx].pos.x, -g_Minigame.objects[objectIdx].pos.y, g_Minigame.objects[objectIdx].pos.z);
                    g_Minigame.objects[objectIdx].active = 1;
                }
            }
        }
    }
}

// .text:0x00135E38 size:0x60 mapped:0x80774ECC
void fn_3_135E38(void) {
    s32 t;
    fn_3_135C18();
    t = lbl_3_data_21A3C[g_Minigame._1D73 - 1]._2 * 0x3c;
    if ((u32)t == g_Minigame._17C0) {
        g_Minigame._1D72 = 3;
        g_Minigame._1D62 = 0;
    }
}

// .text:0x00135E98 size:0xB4 mapped:0x80774F2C
void fn_3_135E98(void) {
    g_Minigame._1D62++;
    g_Minigame._1D48 = 1.0f - (f32)g_Minigame._1D62 / (f32)lbl_3_data_21A60.sweepFrames;
    fn_3_135C18();
    if (g_Minigame._1D62 >= lbl_3_data_21A60.sweepFrames) {
        g_Minigame._1D72 = 0;
    }
}

// .text:0x00135F4C size:0xA8 mapped:0x80774FE0
void fn_3_135F4C(void) {
    g_Minigame._1D62++;
    g_Minigame._1D48 = (f32)g_Minigame._1D62 / (f32)lbl_3_data_21A60.sweepFrames;
    fn_3_135C18();
    if (g_Minigame._1D62 >= lbl_3_data_21A60.sweepFrames) {
        g_Minigame._1D72 = 2;
    }
}

// .text:0x00135FF4 size:0x54 mapped:0x80775088
void fn_3_135FF4(void) {
    u32 t = lbl_3_data_21A3C[g_Minigame._1D73].val * 0x3C;
    if (t == g_Minigame._17C0) {
        g_Minigame._1D72 = 1;
        g_Minigame._1D62 = 0;
        g_Minigame._1D48 = lbl_3_rodata_35D0;
        g_Minigame._1D73 += 1;
    }
}

// .text:0x00136048 size:0x74 mapped:0x807750DC
/* Advances the four beam angles by the per-frame turn rate. */
static inline void rotateWallBallBeams(void) {
    s32 i;

    i = 0;
    do {
        g_Minigame.starDashAngles[i] += lbl_3_data_21A44;
        g_Minigame.starDashAngles[i] = fn_3_9FE6C_normalizeAngle(g_Minigame.starDashAngles[i ]);
        i++;
    } while (i < 4);
}

// Standalone copy of rotateWallBallBeams.
/* FAKEMATCH: duplicated body; wrapping the inline changes this function's code. */
void fn_3_136048(void) {
    s32 i;

    i = 0;
    do {
        g_Minigame.starDashAngles[i] += lbl_3_data_21A44;
        g_Minigame.starDashAngles[i] = fn_3_9FE6C_normalizeAngle(g_Minigame.starDashAngles[i ]);
        i++;
    } while (i < 4);
}

// .text:0x001360BC size:0x164 mapped:0x80775150
typedef struct {
    u8 _pad0[0x40];
    f32 minSpeed, maxSpeed, lift;
} Rep3520CoinLaunch;

extern s16 lbl_3_data_21B20[];

void fn_3_1360BC(s32 player) {
    Fielder* fielder = &g_Fielders[g_Minigame.minigameFielderIndex[player]];
    s32 requested;
    s32 i, emitted;
    ((u8*)g_Minigame.targetPointsArray)[player] = 1;
    requested = lbl_3_data_21B20[3];
    if (g_Minigame.miniGameCurrentPoints[player] < requested) {
        requested = g_Minigame.miniGameCurrentPoints[player];
    }
    if (requested != 0) {
        i = 0;
        emitted = 0;
        for (; i < 50; i++) {
            if (!g_Minigame.wallBall_coinsVisibleInd[i]) {
                f32 speed;
                g_Minigame.wallBall_coinCoordinates[i].x = fielder->pos[0];
                g_Minigame.wallBall_coinCoordinates[i].y = fielder->pos[1];
                g_Minigame.wallBall_coinCoordinates[i].z = fielder->pos[2];
                g_Minigame.wallBall_coinCoordinates[i].y = *(f32*)fielder->_pad16C;
                g_Minigame.wallBall_coinVelocity[i].y = ((Rep3520CoinLaunch*)&lbl_3_data_219B8)->lift;
                fn_3_9F9C8(fn_3_9EE24(0x1000), &g_Minigame.wallBall_coinVelocity[i].x, &g_Minigame.wallBall_coinVelocity[i].z);
                speed = RandomF32_Game_Range(((Rep3520CoinLaunch*)&lbl_3_data_219B8)->minSpeed, ((Rep3520CoinLaunch*)&lbl_3_data_219B8)->maxSpeed);
                g_Minigame.wallBall_coinVelocity[i].x *= speed;
                g_Minigame.wallBall_coinVelocity[i].z *= speed;
                g_Minigame.wallBall_coinsVisibleInd[i] = 1;
                g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
                g_Minigame._1D6C++;
                if (++emitted >= requested) {
                    break;
                }
            }
        }
        fn_3_90064(0x2E8);
        g_Minigame.miniGameCurrentPoints[player] -= requested;
    }
}

// .text:0x00136220 size:0x66C mapped:0x807752B4
extern void fn_800115C8(s8 id);
extern UnknownStructB7 lbl_3_data_2198C[4]; /* per-player respawn XZ */
extern f32 lbl_3_data_21B18[2];             /* knockback: launch speed, per-frame friction */

/* Surface type bits of a checkCollision result. */
#define COLLISION_SURFACE(result) ((result) & 0x7F)

// Per-player stun handling (knocked back by a ball, sliding, getting up) and keeping players out of walls.
void fn_3_136220(void) {
    VecSrcDst segment;
    CollisionStruct hit;
    Fielder* fielder;
    s32 i;
    s8 id;
    u32 surface;
    f32 dist;
    f32 dx;
    f32 dz;

    for (i = 0; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        if (fielder->unk20F == 0) {
            if (g_Minigame.starDashStunType[i] == 1) {
                dist = dolsqrtf2(g_Minigame.wallBallKnockback[i].x * g_Minigame.wallBallKnockback[i].x +
                                 g_Minigame.wallBallKnockback[i].z * g_Minigame.wallBallKnockback[i].z);
                g_Minigame.wallBallKnockback[i].x *= lbl_3_data_21B18[0] / dist;
                g_Minigame.wallBallKnockback[i].z *= lbl_3_data_21B18[0] / dist;
                g_Minigame.wallBallKnockback[i].y = 0.0f;
                g_Minigame.wallBallStunFrames[i] = 0;
                g_Minigame.starDashStunType[i] = 2;
                id = g_Minigame.playerIDWithPowerup[0];
                if (id == i) {
                    fn_800115C8(id);
                    g_Minigame.playerIDWithPowerup[0] = -1;
                }
                fn_3_1360BC(i);
                fn_3_90064(0x2E7);
                fn_3_90220(fielder->unk_0x17A, 10);
                fn_3_6C854(g_Minigame.players.characterIndex[i], 2);
            } else if (g_Minigame.starDashStunType[i] == 2) {
                g_Minigame.wallBallStunFrames[i]++;
                if (dolsqrtf2(g_Minigame.wallBallKnockback[i].x * g_Minigame.wallBallKnockback[i].x +
                              g_Minigame.wallBallKnockback[i].z * g_Minigame.wallBallKnockback[i].z) > 0.0f) {
                    segment.src.x = fielder->pos[0];
                    segment.src.y = -1.0f;
                    segment.src.z = fielder->pos[2];
                    segment.dst.x = 2.0f * g_Minigame.wallBallKnockback[i].x + fielder->pos[0];
                    segment.dst.y = -1.0f;
                    segment.dst.z = 2.0f * g_Minigame.wallBallKnockback[i].z + fielder->pos[2];
                    surface = checkCollision(&segment, &hit, 0, FALSE);
                    if (surface != 0) {
                        g_Minigame.wallBallKnockback[i].x = 0.0f;
                        g_Minigame.wallBallKnockback[i].z = 0.0f;
                    }
                    fielder->pos[0] += g_Minigame.wallBallKnockback[i].x;
                    fielder->pos[1] += g_Minigame.wallBallKnockback[i].y;
                    fielder->pos[2] += g_Minigame.wallBallKnockback[i].z;
                    g_Minigame.wallBallKnockback[i].x *= lbl_3_data_21B18[1];
                    g_Minigame.wallBallKnockback[i].z *= lbl_3_data_21B18[1];
                }
                if (g_Minigame.wallBallStunFrames[i] > lbl_3_data_21B20[1]) {
                    g_Minigame.starDashStunType[i] = 3;
                    fielder->unk30 = 0.0f;
                    fielder->unk34 = 0.0f;
                    g_Minigame.wallBallStunFrames[i] = 0;
                    fielder->unk50 = 0.0f;
                }
            } else if (g_Minigame.starDashStunType[i] == 3) {
                g_Minigame.wallBallStunFrames[i]++;
                if (g_Minigame.wallBallStunFrames[i] > lbl_3_data_21B20[2]) {
                    g_Minigame.starDashStunType[i] = 0;
                }
            }
        }
        segment.src.x = fielder->pos[0];
        segment.src.y = -1.0f;
        segment.src.z = fielder->pos[2];
        segment.dst.x = fielder->pos[0];
        segment.dst.y = 1.0f;
        segment.dst.z = fielder->pos[2];
        surface = checkCollision(&segment, &hit, 0, FALSE);
        /* FAKEMATCH: the mask is repeated per test; through one masked temp MWCC also merges the 2/3 pair. */
        if (COLLISION_SURFACE(surface) == 2 || COLLISION_SURFACE(surface) == 3 || COLLISION_SURFACE(surface) == 7 ||
            COLLISION_SURFACE(surface) == 8 || COLLISION_SURFACE(surface) == 5) {
            dz = lbl_3_data_4444[4].x - fielder->pos[2];
            dx = lbl_3_data_4444[4].x - fielder->pos[0];
            dist = dolsqrtf2(dx * dx + dz * dz);
            if (0.0f == dist) {
                fielder->pos[0] = lbl_3_data_2198C[i].x;
                fielder->pos[2] = lbl_3_data_2198C[i].z;
            } else {
                dx /= dist;
                dz /= dist;
                if (dist < 7.0f) {
                    fielder->pos[0] -= 0.2f * dx;
                    fielder->pos[2] -= 0.2f * dz;
                } else {
                    fielder->pos[0] += 0.2f * dx;
                    fielder->pos[2] += 0.2f * dz;
                }
            }
        }
    }
}

// .text:0x0013688C size:0x468 mapped:0x80775920
extern f32 lbl_3_data_21AF8[6];
extern s16 lbl_3_data_21B10[];
extern f32 lbl_3_data_47BC[];
void fn_3_1695A4(s8 arg1, u8 arg2);
void fn_3_16C394(s8 arg0);

/* dst = a mirrored about the plane with normal b (same maths as fn_3_13ADC0). */
static inline void reflectAboutNormal(Vec* dst, Vec* a, Vec* b) {
    f32 scale = (a->x * b->x) + (a->y * b->y) + (a->z * b->z);
    scale *= 2.0f;
    dst->x = a->x - (scale * b->x);
    dst->y = a->y - (scale * b->y);
    dst->z = a->z - (scale * b->z);
}

/* Traces the power-up's move against the stage walls and bounces it off a wall hit. */
static inline void bouncePowerupOffWalls(Rep3520Obj136CF4* obj, VecSrcDst* segment, CollisionStruct* hit) {
    segment->dst.x = obj->pos.x;
    segment->dst.y = -obj->pos.y;
    segment->dst.z = obj->pos.z;
    if ((u32)checkCollision(segment, hit, 0, FALSE) == 5) {
        hit->normal.y *= -1.0f;
        reflectAboutNormal(&obj->vel, &obj->vel, &hit->normal);
        obj->pos.x = hit->position.x;
        obj->pos.y = -hit->position.y;
        obj->pos.z = hit->position.z;
    }
}

// Flying power-up: gravity, wall and beam bounces, pickup by the nearest free player, and its lifetime (frames).
void fn_3_13688C(Rep3520Obj136CF4* obj) {
    VecSrcDst segment;
    CollisionStruct hit;
    Fielder* fielder;
    s32 i;
    s32 taker;
    f32 best;
    f32 distSq;
    f32 reach;
    f32 dx;
    f32 dz;

    segment.src.x = obj->pos.x;
    segment.src.y = -obj->pos.y;
    segment.src.z = obj->pos.z;
    obj->vel.y += lbl_3_data_21AF8[2];
    obj->pos.x = obj->vel.x + obj->pos.x;
    obj->pos.y = obj->vel.y + obj->pos.y;
    obj->pos.z = obj->vel.z + obj->pos.z;
    if (obj->pos.y < 0.0f) {
        obj->pos.y = 0.0f;
        obj->vel.y = 0.0f;
    }
    bouncePowerupOffWalls(obj, &segment, &hit);
    segment.dst.x = obj->pos.x;
    segment.dst.y = -obj->pos.y;
    segment.dst.z = obj->pos.z;
    if (fn_3_1373E0(&segment, &obj->vel, &hit, lbl_3_data_21AF8[3])) {
        obj->pos.x = hit.position.x;
        obj->pos.y = hit.position.y;
        obj->pos.z = hit.position.z;
        memcpy(&obj->vel, &hit.normal, sizeof(obj->vel));
        bouncePowerupOffWalls(obj, &segment, &hit);
    }
    best = 99999.9f;
    for (i = 0, taker = -1; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        if (g_Minigame.starDashStunType[i] != 0 && g_Minigame.starDashStunType[i] != 3) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        if (fielder->unk203 != 0 && fielder->unk204 > 3) {
            continue;
        }
        if (fielder->unk16C + fielder->unk_0xC < obj->pos.y) {
            continue;
        }
        reach = lbl_3_data_21AF8[3] + lbl_3_data_47BC[fielder->unk1C9];
        dz = fielder->pos[2] - obj->pos.z;
        dx = fielder->pos[0] - obj->pos.x;
        reach *= reach;
        distSq = dx * dx + dz * dz;
        if (distSq < reach && distSq < best) {
            best = distSq;
            taker = i;
        }
    }
    if (taker >= 0) {
        g_Minigame.playerIDWithPowerup[0] = taker;
        g_Minigame._1D58 = lbl_3_data_21B10[2];
        if (g_Minigame._CCE[0] == 2) {
            if ((s8)g_Minigame._1D6D == taker) {
                /* FAKEMATCH: the id is passed without sign extension although fn_3_14E988 is declared (s8). */
                ((void (*)(u8))fn_3_14E988)(g_Minigame._1D6D);
                fn_800115C8(taker);
                /* FAKEMATCH: the s8 store gives `li -1`; the shared field is declared u8. */
                *(s8*)&g_Minigame._1D6D = -1;
            }
            g_Minigame.starDashRelated_0_5Or1_5 = &lbl_3_data_21AF8[5];
            fn_3_90064(0x2F5);
            fn_3_1695A4(taker, 0);
        } else {
            g_Minigame.starDashRelated_0_5Or1_5 = &lbl_3_data_21AF8[4];
            fn_3_90064(0x2F6);
            fn_3_16C394(taker);
        }
        obj->state = 0;
        obj->timer = lbl_3_data_21B10[0];
    } else {
        obj->timer--;
        if (obj->timer <= 0) {
            obj->state = 0;
            obj->timer = lbl_3_data_21B10[0];
        }
    }
}

extern void fn_800115C8(s8 id);
extern f32 lbl_3_data_21AF8[6];
extern s16 lbl_3_data_21B10[];
extern u8 lbl_3_data_21B16;

// .text:0x00136CF4 size:0x1B0 mapped:0x80775D88
void fn_3_136CF4(Rep3520Obj136CF4* obj) {
    s8 id;
    f32 angle;

    id = g_Minigame.playerIDWithPowerup[0];
    if (id != -1) {
        if (--g_Minigame._1D58 <= 0) {
            if ((s8)g_Minigame._1D6D != id) {
                fn_800115C8(id);
            }
            g_Minigame.playerIDWithPowerup[0] = -1;
        }
        return;
    }
    obj->timer--;
    if (obj->timer <= 0) {
        if ((s8)(rand() % 100 - lbl_3_data_21B16) < 0) {
            obj->state = 1;
        } else {
            obj->state = 2;
        }
        obj->pos.x = lbl_3_data_219AC.x;
        obj->pos.y = lbl_3_data_219AC.y;
        obj->pos.z = lbl_3_data_219AC.z;
        obj->vel.y = lbl_3_data_21AF8[0];
        angle = 0.017453292f * (360.0f * ((f32)rand() / 32767.0f));
        obj->vel.x = lbl_3_data_21AF8[1] * (f32)cos(angle);
        obj->vel.z = lbl_3_data_21AF8[1] * (f32)sin(angle);
        obj->timer = lbl_3_data_21B10[1];
    }
}

// .text:0x00136EA4 size:0x1FC mapped:0x80775F38
/* Power-up item: runs its flight, expires the holder's effect, or launches a new one in a random direction. */
static inline void updateWallBallPowerup(void) {
    s8 id;
    f32 angle;

    if (g_Minigame.turnOverStatus != 0) {
        g_Minigame.playerIDWithPowerup[0] = -1;
        g_Minigame._CCE[0] = 0;
        return;
    }
    if (g_Minigame._CCE[0] != 0) {
        /* The power-up block at 0xCB0 is still declared as loose fields; Rep3520Obj136CF4 is its layout. */
        fn_3_13688C((Rep3520Obj136CF4*)&g_Minigame._CB0);
        return;
    }
    id = g_Minigame.playerIDWithPowerup[0];
    if (id != -1) {
        if (--g_Minigame._1D58 <= 0) {
            if ((s8)g_Minigame._1D6D != id) {
                fn_800115C8(id);
            }
            g_Minigame.playerIDWithPowerup[0] = -1;
        }
        return;
    }
    if (--g_Minigame._CCC <= 0) {
        if ((s8)(rand() % 100 - lbl_3_data_21B16) < 0) {
            g_Minigame._CCE[0] = 1;
        } else {
            g_Minigame._CCE[0] = 2;
        }
        g_Minigame._CB0 = lbl_3_data_219AC.x;
        g_Minigame._CB4 = lbl_3_data_219AC.y;
        g_Minigame._CB8 = lbl_3_data_219AC.z;
        g_Minigame._CC0 = lbl_3_data_21AF8[0];
        angle = 0.017453292f * (360.0f * ((f32)rand() / 32767.0f));
        g_Minigame._CBC = lbl_3_data_21AF8[1] * (f32)cos(angle);
        g_Minigame._CC4 = lbl_3_data_21AF8[1] * (f32)sin(angle);
        g_Minigame._CCC = lbl_3_data_21B10[1];
    }
}

void fn_3_136EA4(void) {
    updateWallBallPowerup();
}

// .text:0x001370A0 size:0x148 mapped:0x80776134
void fn_800528B4(void);
extern f32 lbl_3_data_21AF4;
extern s16 lbl_3_bss_B702;
void fn_3_1370A0(CameraView* camera) {
    Mtx inverse;
    Vec offset;
    s32 frames;
    memset(&offset, 0, sizeof(offset));
    offset.y = (f64)lbl_3_data_21AF4 * (2.0 * ((f64)((f32)rand() / 32767.0f) - 0.5));
    PSMTXInverse(camera->viewMtx, inverse);
    PSMTXMultVecSR(inverse, &offset, &offset);
    camera->pos.x += offset.x;
    camera->pos.y += offset.y;
    camera->pos.z += offset.z;
    camera->target.x += offset.x;
    camera->target.y += offset.y;
    camera->target.z += offset.z;
    frames = lbl_3_bss_B702 - 1;
    lbl_3_bss_B702 = frames;
    if ((s16)frames <= 0) {
        lbl_3_bss_B702 = 0;
        fn_800528B4();
    }
}

/* Starts the camera shake: arms its frame counter and installs the shake callback. */
static inline void startWallBallCameraShake(s16* shakeFrames) {
    *shakeFrames = lbl_3_data_21AF0;
    fn_800528AC((void (*)(void))fn_3_1370A0);
}

// .text:0x001371E8 size:0x3C mapped:0x8077627C
// Starts the wall-ball camera shake.
void fn_3_1371E8(void) {
    startWallBallCameraShake(&lbl_3_bss_B702);
}

// .text:0x00137224 size:0x1BC mapped:0x807762B8
/* Kicks every resting coin upward, harder the closer it is to the impact point (falls off over 36 units). */
static inline void scatterWallBallCoins(Vec* center) {
    Vec pos;
    Vec diff;
    Vec kick;
    u32 i;
    f32 scale;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 1 && !(g_Minigame.wallBall_coinCoordinates[i].y > lbl_3_data_219B8.unk38) &&
            !(g_Minigame.wallBall_coinVelocity[i].y > 0.05)) {
            pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
            pos.y = g_Minigame.wallBall_coinCoordinates[i].y;
            pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
            PSVECSubtract(&pos, center, &diff);
            scale = (36.0f - PSVECMag(&diff)) / 36.0f;
            diff.y = 0.0f;
            if (!PSVECMag(&diff)) {
                diff.z = -1.0f;
            }
            PSVECNormalize(&diff, &diff);
            kick.x = 0.0f;
            kick.z = 0.0f;
            kick.y = 0.05f * (2.0 * ((f32)rand() / 32767.0f - 0.5)) + 0.3f;
            PSVECScale(&kick, scale, &kick);
            PSVECAdd(&kick, (Vec*)&g_Minigame.wallBall_coinVelocity[i], (Vec*)&g_Minigame.wallBall_coinVelocity[i]);
        }
    }
}

// Standalone copy of scatterWallBallCoins.
/* FAKEMATCH: duplicated body; wrapping the inline changes the float constant scheduling here. */
void fn_3_137224(Vec* center) {
    Vec pos;
    Vec diff;
    Vec kick;
    u32 i;
    f32 scale;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 1 && !(g_Minigame.wallBall_coinCoordinates[i].y > lbl_3_data_219B8.unk38) &&
            !(g_Minigame.wallBall_coinVelocity[i].y > 0.05)) {
            pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
            pos.y = g_Minigame.wallBall_coinCoordinates[i].y;
            pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
            PSVECSubtract(&pos, center, &diff);
            scale = (36.0f - PSVECMag(&diff)) / 36.0f;
            diff.y = 0.0f;
            if (!PSVECMag(&diff)) {
                diff.z = -1.0f;
            }
            PSVECNormalize(&diff, &diff);
            kick.x = 0.0f;
            kick.z = 0.0f;
            kick.y = 0.05f * (2.0 * ((f32)rand() / 32767.0f - 0.5)) + 0.3f;
            PSVECScale(&kick, scale, &kick);
            PSVECAdd(&kick, (Vec*)&g_Minigame.wallBall_coinVelocity[i], (Vec*)&g_Minigame.wallBall_coinVelocity[i]);
        }
    }
}

// .text:0x001373E0 size:0x5C0 mapped:0x80776474
u8 fn_3_1373E0(VecSrcDst* segment, Vec* velocity, CollisionStruct* hit, f32 radius) {
    return 0;
}

// .text:0x001379A0 size:0x170 mapped:0x80776A34
extern u8 lbl_3_bss_B780;

// TRUE when a fielder other than the ball owner overlaps a resting or rising ball (so it must not move there).
/* Non-matching: 14 lines. Logic complete; the target converts both |dx| and |dz| to float before the first
 * compare, this build delays the second frsp until after it. */
BOOL fn_3_1379A0(s32 fielderIndex) {
    Fielder* fielder = &g_Fielders[fielderIndex];
    Rep3520Ball* ball;
    u32 player;
    u32 i;
    f32 height;
    f32 tolerance;
    f32 dx;
    f32 dz;

    for (player = 0; player < 4; player++) {
        if (g_Minigame.minigameFielderIndex[player] == fielderIndex) {
            break;
        }
    }
    if (player == (u32)(s8)g_Minigame._1D6D) {
        return FALSE;
    }
    for (i = 0; i < lbl_3_bss_B780; i++) {
        ball = &g_Minigame.wallBallBalls[i];
        if (ball->state3D == 3 || ball->state3D == 5) {
            height = fielder->unk15C + (fielder->unk_0xC + fielder->pos[1]);
            if (height < ball->pos.y) {
                tolerance = fielder->unk16C;
            } else {
                tolerance = 12.0f;
            }
            if (!(tolerance < fabsInline(height - ball->pos.y))) {
                dx = fabsInline(ball->pos.x - (fielder->pos[0] + fielder->unk30));
                dz = fabsInline(ball->pos.z - (fielder->pos[2] + fielder->unk34));
                if (dx < 3.5f) {
                    if (dz < 3.125f) {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// .text:0x00137B10 size:0x1E8 mapped:0x80776BA4
// Tests a ball against the four players: the ball's owner bats it away (once per frame), anyone else is knocked
// down. Returns 1 when the owner hit it.
u8 fn_3_137B10(Rep3520Ball* ball) {
    Vec launch;
    s32 i;
    u8 batted;
    Fielder* fielder;
    f32 height;
    f32 tolerance;
    f32 dx;
    f32 dz;

    batted = 0;
    for (i = 0; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        if (g_Minigame.starDashStunType[i] != 0 && g_Minigame.starDashStunType[i] != 3) {
            continue;
        }
        if (ball->state3D != 2 && i != (s8)g_Minigame._1D6D) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        height = fielder->unk15C + (fielder->unk_0xC + fielder->pos[1]);
        if (height < ball->pos.y) {
            tolerance = fielder->unk16C;
        } else {
            tolerance = 12.0f;
        }
        if (tolerance < fabsInline(height - ball->pos.y)) {
            continue;
        }
        dx = fabsInline(ball->pos.x - fielder->pos[0]);
        dz = fabsInline(ball->pos.z - fielder->pos[2]);
        if (dx <= 3.5f) {
            if (dz <= 3.125f) {
                if (i == (s8)g_Minigame._1D6D) {
                    if (batted == 0) {
                        launch.x = fielder->unk38;
                        launch.z = fielder->unk3C;
                        launch.y = 0.0f;
                        batted = 1;
                        PSVECScale(&launch, lbl_3_data_21A64[2], &launch);
                        launch.y = lbl_3_data_21A64[3];
                        memcpy(&ball->vel, &launch, sizeof(launch));
                        ball->rotVel.x = lbl_3_data_21A64[4];
                        ball->frames3A = 0;
                        ball->state3D = 4;
                    }
                } else {
                    g_Minigame.starDashStunType[i] = 1;
                    g_Minigame.wallBallKnockback[i].x = fielder->pos[0] - ball->pos.x;
                    g_Minigame.wallBallKnockback[i].z = fielder->pos[2] - ball->pos.z;
                    ball->flag3E = 1;
                    ball->count3F = 0;
                }
            }
        }
    }
    return batted;
}

// .text:0x00137CF8 size:0xEC mapped:0x80776D8C
/* Rising ball: moves it and, once above the ceiling height without being caught, re-arms its drop timer. */
static inline void updateBallRising(Rep3520Ball* ball) {
    u32 idx;
    s32 base;
    s32 r;

    PSVECAdd(&ball->pos, &ball->vel, &ball->pos);
    if (fn_3_137B10(ball) == 0 && ball->pos.y >= lbl_3_data_21A64[0]) {
        idx = (u32)g_Minigame._17C0 / 60 / 20;
        if (idx > 3) {
            idx = 3;
        }
        ball->state3D = 0;
        ball->frames3A = 0;
        base = lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][idx][0];
        r = fn_3_9EE24((lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][idx][1] - base) * 60);
        ball->timer38 = base * 60 + r;
    }
}

void fn_3_137CF8(Rep3520Ball* ball) {
    updateBallRising(ball);
}

// .text:0x00137DE4 size:0x130 mapped:0x80776E78
/* Knocked-away ball: moves and spins it, then re-arms its drop timer after the fly-off time (frames). */
static inline void updateBallKnockedAway(Rep3520Ball* ball) {
    u32 idx;
    s32 base;
    s32 r;

    PSVECAdd(&ball->pos, &ball->vel, &ball->pos);
    PSVECAdd(&ball->rot, &ball->rotVel, &ball->rot);
    if (ball->frames3A < 0x7FFE) {
        ball->frames3A++;
    } else {
        ball->frames3A = 0x7FFF;
    }
    if (ball->frames3A >= lbl_3_data_21A64[7]) {
        idx = (u32)g_Minigame._17C0 / 60 / 20;
        if (idx > 3) {
            idx = 3;
        }
        ball->state3D = 0;
        ball->frames3A = 0;
        base = lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][idx][0];
        r = fn_3_9EE24((lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][idx][1] - base) * 60);
        ball->timer38 = base * 60 + r;
    }
}

void fn_3_137DE4(Rep3520Ball* ball) {
    updateBallKnockedAway(ball);
}

// .text:0x00137F14 size:0x118 mapped:0x80776FA8
/* Resting ball: waits on the ground until its rest time (frames) runs out or a player takes it, then lifts off. */
static inline void updateBallResting(Rep3520Ball* ball) {
    if (g_Minigame._72A != 0) {
        ball->vel.y = lbl_3_data_21A64[5];
        ball->state3D = 5;
        ball->frames3A = 0;
        return;
    }
    if (ball->flag3E != 0) {
        ball->count3F++;
        if (ball->count3F >= 10) {
            fn_3_90064(0x303);
            ball->flag3E = 0;
        }
    }
    if (ball->frames3A < 0x7FFE) {
        ball->frames3A++;
    } else {
        ball->frames3A = 0x7FFF;
    }
    if (fn_3_137B10(ball) == 0 && ball->frames3A >= lbl_3_data_21A64[6]) {
        ball->vel.y = lbl_3_data_21A64[5];
        ball->state3D = 5;
        ball->frames3A = 0;
    }
}

void fn_3_137F14(Rep3520Ball* ball) {
    updateBallResting(ball);
}

// .text:0x0013802C size:0x2B4 mapped:0x807770C0
// Falling-ball state: moves the ball, and on landing shakes the camera, scatters nearby coins and plays the impact sound.
/* Falling ball: moves it; on landing shakes the camera, scatters nearby coins and plays the impact sound. */
static inline void updateBallFalling(Rep3520Ball* ball, s16* shakeFrames) {
    if (g_Minigame._72A != 0) {
        ball->vel.y = lbl_3_data_21A64[5];
        ball->state3D = 5;
        ball->frames3A = 0;
        return;
    }
    PSVECAdd(&ball->pos, &ball->vel, &ball->pos);
    if (fn_3_137B10(ball) != 0) {
        g_Minigame._1D78[ball->slot3C] = 0;
        fn_3_90064(0x30D);
        return;
    }
    if (ball->pos.y <= 0.0f) {
        ball->pos.y = 0.0f;
        memset(&ball->vel, 0, sizeof(ball->vel));
        ball->frames3A = 0;
        ball->state3D = 3;
        startWallBallCameraShake(shakeFrames);
        scatterWallBallCoins(&ball->pos);
        g_Minigame._1D78[ball->slot3C] = 0;
        fn_3_90064(0x2F7);
    }
}

void fn_3_13802C(Rep3520Ball* ball) {
    updateBallFalling(ball, &lbl_3_bss_B702);
}

extern s16 lbl_3_data_21AD0[][4];
extern u8 lbl_3_bss_B781;

// .text:0x001382E0 size:0x168 mapped:0x80777374
static inline void resetBall1382E0(Rep3520Ball* ball) {
    u32 idx = (u32)g_Minigame._17C0 / 60 / 20;
    s32 base;
    s32 r;

    ball->state3D = 0;
    ball->frames3A = 0;
    base = lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][idx][0];
    r = fn_3_9EE24((lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][idx][1] - base) * 60);
    ball->timer38 = base * 60 + r;
}

/* Hovering ball: waits the difficulty-based hover time (seconds table), then starts the drop. */
static inline void updateBallHovering(Rep3520Ball* ball, u8* tableRow) {
    u32 idx;

    idx = (u32)g_Minigame._17C0 / 60 / 20;
    if (g_Minigame._72A != 0) {
        resetBall1382E0(ball);
        return;
    }
    if (ball->frames3A < 0x7FFE) {
        ball->frames3A++;
    } else {
        ball->frames3A = 0x7FFF;
    }
    if (idx > 3) {
        idx = 3;
    }
    if (ball->frames3A / 60 >= lbl_3_data_21AD0[*tableRow][idx]) {
        ball->vel.z = 0.0f;
        ball->vel.x = 0.0f;
        ball->vel.y = -lbl_3_data_21A64[1];
        ball->state3D = 2;
        ball->frames3A = 0;
    }
}

// Standalone copy of updateBallHovering.
/* FAKEMATCH: duplicated body; wrapping the inline drops the `mr` copy of the table column index. */
void fn_3_1382E0(Rep3520Ball* ball) {
    u32 idx;

    idx = (u32)g_Minigame._17C0 / 60 / 20;
    if (g_Minigame._72A != 0) {
        resetBall1382E0(ball);
        return;
    }
    if (ball->frames3A < 0x7FFE) {
        ball->frames3A++;
    } else {
        ball->frames3A = 0x7FFF;
    }
    if (idx > 3) {
        idx = 3;
    }
    if (ball->frames3A / 60 >= lbl_3_data_21AD0[lbl_3_bss_B781][idx]) {
        ball->vel.z = 0.0f;
        ball->vel.x = 0.0f;
        ball->vel.y = -lbl_3_data_21A64[1];
        ball->state3D = 2;
        ball->frames3A = 0;
    }
}

// .text:0x00138448 size:0x6C mapped:0x807774DC
/* Idle ball: counts frames up to its drop timer, then picks where to appear. */
static inline void updateBallIdle(Rep3520Ball* ball) {
    if (g_Minigame._72A == 0) {
        if (ball->frames3A < 0x7FFE) {
            ball->frames3A = ball->frames3A + 1;
        } else {
            ball->frames3A = 0x7FFF;
        }
        if (ball->frames3A >= ball->timer38) {
            ball->flag3E = 0;
            fn_3_1384B4(ball);
        }
    }
}

void fn_3_138448(Rep3520Ball* ball) {
    updateBallIdle(ball);
}

// .text:0x001384B4 size:0x5F0 mapped:0x80777548
void fn_3_1384B4(Rep3520Ball* ball) {
    return;
}

// .text:0x00138AA4 size:0x71C mapped:0x80777B38
// Runs the state machine of every active wall-ball ball for one frame.
void fn_3_138AA4(void) {
    u32 i;
    Rep3520Bss_B700* bss = &lbl_3_bss_B700;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    for (i = 0; i < bss->ballCount; i++) {
        if (i >= 4) {
            return;
        }
        switch (g_Minigame.wallBallBalls[i].state3D) {
        case 0:
            updateBallIdle(&g_Minigame.wallBallBalls[i]);
            break;
        case 1:
            updateBallHovering(&g_Minigame.wallBallBalls[i], &bss->unk_0x81);
            break;
        case 2:
            updateBallFalling(&g_Minigame.wallBallBalls[i], &bss->shakeFrames);
            break;
        case 3:
            updateBallResting(&g_Minigame.wallBallBalls[i]);
            break;
        case 4:
            updateBallKnockedAway(&g_Minigame.wallBallBalls[i]);
            break;
        case 5:
            updateBallRising(&g_Minigame.wallBallBalls[i]);
            break;
        }
    }
}

// .text:0x001391C0 size:0x540 mapped:0x80778254
extern u8 lbl_3_data_88DC[];

/* dst = a mirrored about the plane with normal b (VecXYZ flavour of reflectAboutNormal). */
static inline void reflectXYZAboutNormal(VecXYZ* dst, VecXYZ* a, Vec* b) {
    f32 scale = (a->x * b->x) + (a->y * b->y) + (a->z * b->z);
    scale *= 2.0f;
    dst->x = a->x - (scale * b->x);
    dst->y = a->y - (scale * b->y);
    dst->z = a->z - (scale * b->z);
}

/* Traces the bonus object's move against the stage walls and bounces it off a wall hit. */
static inline void bounceBonusOffWalls(UnkStructMinigame* bonus, VecSrcDst* segment, CollisionStruct* hit) {
    segment->dst.x = bonus->_0.x;
    segment->dst.y = -bonus->_0.y;
    segment->dst.z = bonus->_0.z;
    if ((u32)checkCollision(segment, hit, 0, FALSE) == 5) {
        hit->normal.y *= -1.0f;
        reflectXYZAboutNormal(&bonus->_C, &bonus->_C, &hit->normal);
        bonus->_0.x = hit->position.x;
        bonus->_0.y = -hit->position.y;
        bonus->_0.z = hit->position.z;
    }
}

// Bonus object: flies and bounces; on landing it scatters its ten reserved coins, and a player who catches it first
// gets the bonus points while the coins fly up and vanish.
/* Non-matching: 89 register-only lines. The target keeps `bonus` in r31 and each loop's `i` / `angle` above the
 * hoisted table addresses and the slot pointer; this build colours the hoisted temporaries first (bonus r28). */
void fn_3_1391C0(void) {
    VecSrcDst segment;
    CollisionStruct hit;
    UnkStructMinigame* bonus;
    Fielder* fielder;
    s32 i;
    s32 taker;
    s32 slot;
    s32 angle;
    f32 speed;
    f32 best;
    f32 distSq;
    f32 reach;
    f32 dx;
    f32 dz;
    f32 scale;

    bonus = &g_Minigame._B6C;
    segment.src.x = bonus->_0.x;
    segment.src.y = -bonus->_0.y;
    segment.src.z = bonus->_0.z;
    bonus->_C.y += lbl_3_data_219B8.coinGravity;
    bonus->_0.x = bonus->_C.x + bonus->_0.x;
    bonus->_0.y = bonus->_C.y + bonus->_0.y;
    bonus->_0.z = bonus->_C.z + bonus->_0.z;
    bounceBonusOffWalls(bonus, &segment, &hit);
    segment.dst.x = bonus->_0.x;
    segment.dst.y = -bonus->_0.y;
    segment.dst.z = bonus->_0.z;
    if (fn_3_1373E0(&segment, (Vec*)&bonus->_C, &hit, lbl_3_data_219B8.bonusRadius)) {
        bonus->_0.x = hit.position.x;
        bonus->_0.y = hit.position.y;
        bonus->_0.z = hit.position.z;
        memcpy(&bonus->_C, &hit.normal, sizeof(bonus->_C));
        bounceBonusOffWalls(bonus, &segment, &hit);
    }
    if (bonus->_0.y < lbl_3_data_219B8.unk38) {
        for (i = 0; i < 10; i++) {
            slot = bonus->coinSlots[i];
            g_Minigame.wallBall_coinCoordinates[slot].x = bonus->_0.x;
            g_Minigame.wallBall_coinCoordinates[slot].y = bonus->_0.y;
            g_Minigame.wallBall_coinCoordinates[slot].z = bonus->_0.z;
            angle = fn_3_9EE24(0x1000);
            fn_3_9F9C8(angle + (fn_3_9EE24(lbl_3_data_21A04.spawnAngleSpread * 2) - lbl_3_data_21A04.spawnAngleSpread),
                       &g_Minigame.wallBall_coinVelocity[slot].x, &g_Minigame.wallBall_coinVelocity[slot].z);
            scale = RandomF32_Game_Range(-lbl_3_data_219B8.burstSpeedMin, lbl_3_data_219B8.burstSpeedMax);
            g_Minigame.wallBall_coinVelocity[slot].x *= scale;
            g_Minigame.wallBall_coinVelocity[slot].z *= scale;
            g_Minigame.wallBall_coinVelocity[slot].y =
                RandomF32_Game_Range(lbl_3_data_219B8.burstLiftMin, lbl_3_data_219B8.burstLiftMax);
            g_Minigame.wallBall_coinsVisibleInd[slot] = 1;
            g_Minigame.wallBall_coinsVisibleFrameCounter[slot] = 0;
        }
        bonus->_40[0] = 0;
        return;
    }
    best = 99999.9f;
    for (i = 0, taker = -1; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        if (g_Minigame.starDashStunType[i] != 0 && g_Minigame.starDashStunType[i] != 3) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        if (fielder->unk203 != 0 && fielder->unk204 > 3) {
            continue;
        }
        if (fielder->unk16C + fielder->unk_0xC < bonus->_0.y) {
            continue;
        }
        reach = lbl_3_data_219B8.bonusRadius + lbl_3_data_47BC[fielder->unk1C9];
        dz = fielder->pos[2] - bonus->_0.z;
        dx = fielder->pos[0] - bonus->_0.x;
        reach *= reach;
        distSq = dx * dx + dz * dz;
        if (distSq < reach && distSq < best) {
            best = distSq;
            taker = i;
        }
    }
    if (taker >= 0) {
        g_Minigame.miniGameCurrentPoints[taker] += lbl_3_data_21A04.unk_0x0A * 10;
        for (i = 0; i < 10; i++) {
            slot = bonus->coinSlots[i];
            g_Minigame.wallBall_coinCoordinates[slot].x = bonus->_0.x;
            g_Minigame.wallBall_coinCoordinates[slot].y = bonus->_0.y;
            g_Minigame.wallBall_coinCoordinates[slot].z = bonus->_0.z;
            angle = fn_3_9EE24(0x1000);
            speed = RandomF32_Game_Range(lbl_3_data_219B8.coinSpeedMin, lbl_3_data_219B8.coinSpeedMax);
            g_Minigame.wallBall_coinsVisibleInd[slot] = 3;
            fn_3_9F9C8(angle, &g_Minigame.wallBall_coinVelocity[slot].x, &g_Minigame.wallBall_coinVelocity[slot].z);
            scale = speed + RandomF32_Game_Range(-lbl_3_data_219B8.coinSpeedJitter, lbl_3_data_219B8.coinSpeedJitter);
            g_Minigame.wallBall_coinVelocity[slot].x *= scale;
            g_Minigame.wallBall_coinVelocity[slot].z *= scale;
            g_Minigame.wallBall_coinVelocity[slot].y =
                RandomF32_Game_Range(lbl_3_data_219B8.coinLiftMin, lbl_3_data_219B8.coinLiftMax);
            g_Minigame.wallBall_coinsVisibleFrameCounter[slot] = 0;
        }
        fn_3_90064(0x30A);
        bonus->_40[0] = 0;
        lbl_3_common_bss_34C58._30 = lbl_3_data_88DC[1];
    }
}

// .text:0x00139700 size:0x4C mapped:0x80778794



/* Runs the bonus object while it is active; a finished turn switches it off. */
static inline void updateWallBallBonusObject(void) {
    if ((u8) g_Minigame._B6C._40[0] != 0) {
        if ((u8) g_Minigame.turnOverStatus != 0) {
            g_Minigame._B6C._40[0] = 0;
            return;
        }
        fn_3_1391C0();
    }
}

void fn_3_139700(void) {
    updateWallBallBonusObject();
}

static inline void updateWallBallCoins(void) {
    u32 i;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 3) {
            g_Minigame.wallBall_coinsVisibleFrameCounter[i]++;
            PSVECAdd((Vec*)&g_Minigame.wallBall_coinCoordinates[i], (Vec*)&g_Minigame.wallBall_coinVelocity[i],
                     (Vec*)&g_Minigame.wallBall_coinCoordinates[i]);
            g_Minigame.wallBall_coinVelocity[i].y += lbl_3_data_219B8.coinGravity;
            if (g_Minigame.wallBall_coinVelocity[i].y < 0.0f) {
                g_Minigame.wallBall_coinsVisibleInd[i] = 0;
                g_Minigame._1D6C--;
            }
        }
    }
}

// .text:0x0013974C size:0xBC mapped:0x807787E0
void fn_3_13974C(void) {
    u32 i;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 3) {
            g_Minigame.wallBall_coinsVisibleFrameCounter[i]++;
            PSVECAdd((Vec*)&g_Minigame.wallBall_coinCoordinates[i], (Vec*)&g_Minigame.wallBall_coinVelocity[i],
                     (Vec*)&g_Minigame.wallBall_coinCoordinates[i]);
            g_Minigame.wallBall_coinVelocity[i].y += lbl_3_data_219B8.coinGravity;
            if (g_Minigame.wallBall_coinVelocity[i].y < 0.0f) {
                g_Minigame.wallBall_coinsVisibleInd[i] = 0;
                g_Minigame._1D6C--;
            }
        }
    }
}

// .text:0x00139808 size:0x498 mapped:0x8077889C
void fn_3_139808(void) {
    return;
}

// .text:0x00139CA0 size:0x2E4 mapped:0x80778D34
// Coin spawner: when the spawn delay (frames) runs out, launches a batch of coins from the arena centre, or every
// Nth time reserves ten coin slots and launches the bonus object instead.
/* Non-matching: 23 lines. The target strength-reduces `count * 4` into its own register (r18, stepped at both
 * `count--` sites), keeps the bonus flag in r20 (shared with `i`) and masks it into r31 before the loop; this
 * computes the slot offset in place and keeps the flag in r31. */
void fn_3_139CA0(void) {
    UnkStructMinigame* bonus = NULL;
    u8 isBonus = FALSE;
    s32 count;
    s32 angle;
    f32 speed;
    f32 scale;
    s32 i;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    if (--g_Minigame._1D50 > 0) {
        return;
    }
    count = lbl_3_data_21A04.coinsPerSpawn;
    if (g_Minigame._1D54 % lbl_3_data_21A04.bonusEvery == 0 && 100 - g_Minigame._1D6C >= 10 &&
        g_Minigame._B6C._40[0] == 0) {
        bonus = &g_Minigame._B6C;
        bonus->_40[0] = 1;
        count = 10;
        isBonus = TRUE;
    }
    angle = fn_3_9EE24(0x1000);
    speed = RandomF32_Game_Range(lbl_3_data_219B8.coinSpeedMin, lbl_3_data_219B8.coinSpeedMax);
    for (i = 0; i < 100; i++) {
        if (isBonus) {
            if (count != 0) {
                if (g_Minigame.wallBall_coinsVisibleInd[i] == 0) {
                    g_Minigame.wallBall_coinsVisibleInd[i] = 2;
                    g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
                    g_Minigame._1D6C++;
                    bonus->coinSlots[count - 1] = i;
                    count--;
                }
            } else {
                bonus->_0.x = lbl_3_data_219AC.x;
                bonus->_0.y = lbl_3_data_219AC.y;
                bonus->_0.z = lbl_3_data_219AC.z;
                fn_3_9F9C8(angle + (fn_3_9EE24(lbl_3_data_21A04.spawnAngleSpread * 2) - lbl_3_data_21A04.spawnAngleSpread),
                           &bonus->_C.x, &bonus->_C.z);
                scale = speed + RandomF32_Game_Range(-lbl_3_data_219B8.coinSpeedJitter, lbl_3_data_219B8.coinSpeedJitter);
                bonus->_C.x *= scale;
                bonus->_C.z *= scale;
                bonus->_C.y = RandomF32_Game_Range(lbl_3_data_219B8.bonusLiftMin, lbl_3_data_219B8.bonusLiftMax);
                break;
            }
        } else if (g_Minigame.wallBall_coinsVisibleInd[i] == 0) {
            g_Minigame.wallBall_coinCoordinates[i].x = lbl_3_data_219AC.x;
            g_Minigame.wallBall_coinCoordinates[i].y = lbl_3_data_219AC.y;
            g_Minigame.wallBall_coinCoordinates[i].z = lbl_3_data_219AC.z;
            fn_3_9F9C8(angle + (fn_3_9EE24(lbl_3_data_21A04.spawnAngleSpread * 2) - lbl_3_data_21A04.spawnAngleSpread),
                       &g_Minigame.wallBall_coinVelocity[i].x, &g_Minigame.wallBall_coinVelocity[i].z);
            scale = speed + RandomF32_Game_Range(-lbl_3_data_219B8.coinSpeedJitter, lbl_3_data_219B8.coinSpeedJitter);
            g_Minigame.wallBall_coinVelocity[i].x *= scale;
            g_Minigame.wallBall_coinVelocity[i].z *= scale;
            g_Minigame.wallBall_coinVelocity[i].y =
                RandomF32_Game_Range(lbl_3_data_219B8.coinLiftMin, lbl_3_data_219B8.coinLiftMax);
            g_Minigame.wallBall_coinsVisibleInd[i] = 1;
            g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
            g_Minigame._1D6C++;
            g_Minigame._1D54++;
            count--;
            if (count <= 0) {
                fn_3_90064(0x2E8);
                break;
            }
        }
    }
    g_Minigame._1D50 = RandomInt_Game_Range(lbl_3_data_21A04.spawnDelayMin, lbl_3_data_21A04.spawnDelayMax);
}

// .text:0x00139F84 size:0xC4 mapped:0x80779018
void fn_3_139F84(void) {
    fn_3_139CA0();
    fn_3_139808();
    updateWallBallCoins();
}

// .text:0x0013A048 size:0x64 mapped:0x807790DC
void fn_3_13A048(s32 destIdx, s32 srcIdx) {
    s16 srcPts = g_Minigame.miniGameCurrentPoints[srcIdx];
    if (srcPts < lbl_3_data_21A04.unkE) {
        g_Minigame.miniGameCurrentPoints[destIdx] += srcPts;
        g_Minigame.miniGameCurrentPoints[srcIdx] = 0;
        return;
    }
    g_Minigame.miniGameCurrentPoints[destIdx] += lbl_3_data_21A04.unkE;
    g_Minigame.miniGameCurrentPoints[srcIdx] -= lbl_3_data_21A04.unkE;
}

// .text:0x0013A0AC size:0x678 mapped:0x80779140
void fn_3_13A0AC(void) {
    return;
}

/* Tuning for the wall-ball arc shot (lbl_3_data_21A14): launch distance and apex height ranges. */
typedef struct {
    /* 0x00 */ f32 minRange;
    /* 0x04 */ f32 maxRange;
    /* 0x08 */ f32 minHeight;
    /* 0x0C */ f32 maxHeight;
    /* 0x10 */ f32 landingHeight;
} Rep3520ArcParameters;

/* Arc shot timing in frames (lbl_3_data_21A30). */
typedef struct {
    /* 0x00 */ s16 _pad0[2];
    /* 0x04 */ s16 cooldown;
    /* 0x06 */ s16 minFrames;
    /* 0x08 */ s16 maxFrames;
} Rep3520ArcTiming;

extern Rep3520ArcParameters lbl_3_data_21A14;
extern Rep3520ArcTiming lbl_3_data_21A30;

/* Picks a random direction, range, apex height and flight time for the next arc from its start point. */
static inline void initializeWallBallArc(void) {
    Vec delta;
    f32 radius;
    g_Minigame._6F4 = g_Minigame._6E8;
    g_Minigame._6F8 = g_Minigame._6EC;
    g_Minigame._6FC = g_Minigame._6F0;
    g_Minigame._728 = RandomInt_Game_Range(lbl_3_data_21A30.minFrames, lbl_3_data_21A30.maxFrames);
    radius = RandomF32_Game_Range(lbl_3_data_21A14.minRange, lbl_3_data_21A14.maxRange);
    delta.x = lbl_3_data_219AC.x - g_Minigame._6E8;
    delta.y = lbl_3_data_219AC.y - g_Minigame._6EC;
    delta.z = lbl_3_data_219AC.z - g_Minigame._6F0;
    {
        s16 angle;
        /* The XZ distance is computed and discarded; only its compare survives in the binary. */
        dolsqrtf2(delta.x * delta.x + delta.z * delta.z);
        angle = fn_3_9EE24(0x1000);
        fn_3_9F9C8(angle, &delta.x, &delta.z);
    }
    g_Minigame._70C = delta.x * radius + g_Minigame._6F4;
    g_Minigame._714 = delta.z * radius + g_Minigame._6FC;
    g_Minigame._710 = lbl_3_data_21A14.landingHeight;
    g_Minigame._700 = 0.5f * (g_Minigame._6F4 + g_Minigame._70C);
    g_Minigame._708 = 0.5f * (g_Minigame._6FC + g_Minigame._714);
    g_Minigame._704 = g_Minigame._6F8 + RandomF32_Game_Range(lbl_3_data_21A14.minHeight, lbl_3_data_21A14.maxHeight);
    g_Minigame._726 = 0;
}

// .text:0x0013A724 size:0x178 mapped:0x807797B8
// Re-aims the wall-ball arc shot from its current start point.
void fn_3_13A724(void) {
    initializeWallBallArc();
}

/* Counts the cooldown down (frames) and launches a new arc from the arena centre when it expires. */
static inline void startWallBallArc(void) {
    if (g_Minigame.turnOverStatus == 0 && --g_Minigame._1D52 <= 0) {
        g_Minigame._6E8 = lbl_3_data_219AC.x;
        g_Minigame._6EC = lbl_3_data_219AC.y;
        g_Minigame._6F0 = lbl_3_data_219AC.z;
        g_Minigame._72B = 0;
        initializeWallBallArc();
        g_Minigame._72A = 1;
        g_Minigame._724 = 0;
        g_Minigame._1D52 = lbl_3_data_21A30.cooldown;
        fn_3_150010(4);
        fn_3_106EB0();
    }
}

// .text:0x0013A89C size:0x1DC mapped:0x80779930
// Launches the wall-ball arc shot once its cooldown has run out.
void fn_3_13A89C(void) {
    startWallBallArc();
}

// .text:0x0013AA78 size:0x23C mapped:0x80779B0C
// Per-frame arc shot update: flies the active arc or starts a new one, and expires the stunned player's effect.
void fn_3_13AA78(void) {
    if (g_Minigame._72A != 0) {
        fn_3_13A0AC();
    } else {
        startWallBallArc();
    }
    if ((s8)g_Minigame._1D6D >= 0 && (--g_Minigame._1D56 < 0 || g_Minigame.turnOverStatus != 0)) {
        /* FAKEMATCH: the id is passed without sign extension although both callees are declared (s8). */
        ((void (*)(u8))fn_3_14E988)(g_Minigame._1D6D);
        ((void (*)(u8))fn_800115C8)(g_Minigame._1D6D);
        /* FAKEMATCH: the s8 store gives `li -1`; the shared field is declared u8. */
        *(s8*)&g_Minigame._1D6D = -1;
    }
}

// .text:0x0013ACB4 size:0x10C mapped:0x80779D48
void fn_3_13ACB4(WallBallMovingWall* wall) {
    return;
}

// .text:0x0013ADC0 size:0x5C mapped:0x80779E54
void fn_3_13ADC0(VecXYZ* dst, VecXYZ* a, VecXYZ* b) {
    f32 scale = (a->x * b->x) + (a->y * b->y) + (a->z * b->z);
    scale = scale * lbl_3_rodata_3638;
    dst->x = a->x - (scale * b->x);
    dst->y = a->y - (scale * b->y);
    dst->z = a->z - (scale * b->z);
}

// .text:0x0013AE1C size:0x1C8 mapped:0x80779EB0
extern void fn_3_157570(void);
extern void fn_3_DE4FC(void);
extern void fn_80011578(void);

static inline void recordWallBallOutcome(void) {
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
    fn_80011578();
}

/* The reset loops are inlined at this call depth in the turn countdown. */
static inline void finishWallBallTurn(void) {
    u32 i;
    recordWallBallOutcome();
    for (i = 0; i < 100; i++) {
        g_Minigame.wallBall_coinsVisibleInd[i] = 0;
    }
    g_Minigame._1D50 = 30;
    g_Minigame._1D6C = 0;
    for (i = 0; i < 4; i++) {
        g_Minigame.unkBB0[i].unk3D = 0;
    }
    g_Minigame._CCE[0] = 0;
}

void fn_3_13AE1C(void) {
    u32 i;
    recordWallBallOutcome();
    for (i = 0; i < 100; i++) {
        g_Minigame.wallBall_coinsVisibleInd[i] = 0;
    }
    g_Minigame._1D50 = 30;
    g_Minigame._1D6C = 0;
    for (i = 0; i < 4; i++) {
        g_Minigame.unkBB0[i].unk3D = 0;
    }
    g_Minigame._CCE[0] = 0;
}

// .text:0x0013AFE4 size:0x2A0 mapped:0x8077A078
void fn_3_14E894(void);
/* Turn end: starts the finish banner when time runs out, then fades out and records the result. */
static inline void updateWallBallTurnEnd(void) {
    if (g_Minigame.turnOverStatus == 0) {
        if (g_Minigame._17C4 == 0) {
            g_Minigame.turnOverStatus = 1;
            fn_3_10F550(3, 0);
            sndFXStartEx(0x1BE, lbl_800EFBA4.unk7, 0x3F, 0);
        }
    } else {
        if (g_Minigame.turnOverStatus == 1) {
            g_Minigame.turnOverStatus = 2;
            g_GameLogic.CountdownUntilFade = lbl_3_data_21B20[0];
            fn_3_14E894();
        }
        if (--g_GameLogic.CountdownUntilFade == 7) {
            changeScene(3, 6);
        }
        if (g_GameLogic.CountdownUntilFade <= 0) {
            finishWallBallTurn();
        }
    }
}

void fn_3_13AFE4(void) {
    updateWallBallTurnEnd();
}

// .text:0x0013B284 size:0x740 mapped:0x8077A318
extern u16 lbl_3_data_81FC[57];

/* Counts the round timer down (frames) and beeps once a second during the last ten seconds. */
static inline void tickWallBallRoundTimer(void) {
    if (g_Minigame._17C4 != 0) {
        g_Minigame._17C4--;
        if (g_Minigame._17C4 < 600 && g_Minigame._17C4 != 0 && g_Minigame._17C4 % 60 == 0) {
            fn_3_90064(lbl_3_data_81FC[40]);
        }
    }
}

// Wall-ball in-play frame update: timers, players, coins, beams, balls, the power-up and the turn end.
void fn_3_13B284(void) {
    /* FAKEMATCH (prototype): gap_106DFC.h declares fn_3_108854(void) returning void; its result is tested here. */
    if (((s32 (*)(void))fn_3_108854)() != 0) {
        return;
    }
    if (g_Minigame.turnOverStatus == 0) {
        g_Minigame._17C0++;
    }
    tickWallBallRoundTimer();
    fn_3_13334C();
    fn_3_2F484();
    clearWallBallPlayerStates();
    fn_3_136220();
    fn_3_139CA0();
    fn_3_139808();
    updateWallBallCoins();
    updateWallBallBonusObject();
    fn_3_13AA78();
    rotateWallBallBeams();
    fn_3_138AA4();
    updateWallBallPowerup();
    keepWallBallCoinsOffCentre();
    updateWallBallTurnEnd();
}

/* Ends the wall-ball round: records the result and clears coins, targets and the round countdown.
 * FAKEMATCH: duplicated from fn_3_13B9C4; calling the inline from there changes how its clear loops unroll. */
static inline void endWallBallRound(void) {
    u32 i;
    fn_3_157570();
    fn_3_DE4FC();
    fn_3_5A6D4(14);
    fn_80011578();
    for (i = 0; i < 100; i++) {
        g_Minigame.wallBall_coinsVisibleInd[i] = 0;
    }
    g_Minigame._1D50 = 30;
    g_Minigame._1D6C = 0;
    for (i = 0; i < 4; i++) {
        g_Minigame.unkBB0[i].unk3D = 0;
    }
    g_Minigame._CCE[0] = 0;
}

// .text:0x0013B9C4 size:0x16C mapped:0x8077AA58
// Ends the wall-ball round (standalone copy of endWallBallRound).
void fn_3_13B9C4(void) {
    u32 i;
    fn_3_157570();
    fn_3_DE4FC();
    fn_3_5A6D4(14);
    fn_80011578();
    for (i = 0; i < 100; i++) {
        g_Minigame.wallBall_coinsVisibleInd[i] = 0;
    }
    g_Minigame._1D50 = 30;
    g_Minigame._1D6C = 0;
    for (i = 0; i < 4; i++) {
        g_Minigame.unkBB0[i].unk3D = 0;
    }
    g_Minigame._CCE[0] = 0;
}

// .text:0x0013BB30 size:0xC4 mapped:0x8077ABC4
static inline void initMinigameTargetSpeeds(void) {
    MinigameTargetSpeed* t = g_Minigame.targetSpeeds;
    u8 strength;
    u32 i;
    f32 speed;

    memset(g_Minigame._1D7C, 0, 0x78);
    for (i = 0; i < 4; i++) {
        strength = g_Minigame.players.aIStrength[i];
        t->unk4 = -1;
        if (RandomInt_Game(100) < lbl_3_data_21B88[strength]) {
            speed = 3.0f;
        } else {
            speed = 1.5f;
        }
        t->speed = speed;
        t++;
    }
}

/* Sets the wall-ball round up and fades the scene in. */
static inline void startWallBallRound(void) {
    fn_3_F1DC();
    initMinigameTargetSpeeds();
    changeScene(1, 6);
    fn_3_5A6D4(2);
}

void fn_3_13BB30(void) {
    startWallBallRound();
}

// .text:0x0013BBF4 size:0xC4 mapped:0x8077AC88
/* Intro sequence: shows the start banner, waits its duration (frames), then starts the round. */
static inline void updateWallBallIntro(void) {
    GameControlsStruct* gl = &g_GameLogic;

    switch (gl->_125) {
    case 0:
        fn_3_10F550(2, lbl_3_data_21278.unk0);
        changeScene(1, 6);
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        gl->_125 = 1;
        break;
    case 1:
        if (gl->FrameCountOfCurrentAtBat_Copy > lbl_3_data_21278.unk0 + lbl_3_data_21278.unk1) {
            gl->_125 = 2;
        }
        break;
    case 2:
        fn_3_5A6D4(0);
        break;
    }
}

void fn_3_13BBF4(void) {
    updateWallBallIntro();
}

// .text:0x0013BCB8 size:0x7AC mapped:0x8077AD4C
extern u8 lbl_3_data_21984[8];      /* round length in seconds, by difficulty; [4] = multiplayer */
extern u8 lbl_3_data_2127C[8][5];   /* CPU strength by minigame and difficulty */
extern s16 lbl_3_data_21A88[4];     /* number of balls by difficulty */
void fn_3_59A90(void);
void fn_3_58870(void);
void setFielderValues(s32 rosterID, s32 fielderIndex);
void fn_3_169600(void);
void fn_3_C39C8(void);
void minigamesSetSomePointers(void);
void minigamesSetSomePointers2(void);

/* Clears the per-round scores and player slots shared by every minigame. */
static inline void resetMinigameRound(void) {
    s32 i;

    g_GameLogic.secondaryGameMode = 8;
    g_Minigame._17C0 = 0;
    g_Minigame.turnOverStatus = 0;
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
    g_Minigame.pointsReqToWin_challenge = 0;
    g_Minigame.minigamePlayerSelectedOrder = -1;
    g_Minigame.rosterID = -1;
    lbl_3_common_bss_34C58._30 = 0;
}

/* Non-matching: 15 lines, all register choice. In the player loop the target steps the two derived pointers
 * before `slot`; in the ball-clear loop it keeps the counter in r24 and reuses the loop's zero register (r26) as
 * the next loop's `ballIdx`, where this build uses r26/r24/r23 and reloads zero. */
// Wall-ball setup (game status 4): resets the round, places the players, clears coins, beams and balls, builds the
// beam texture and moves on to the intro.
void fn_3_13BCB8(void) {
    Rep3520Bss_B700* bss = &lbl_3_bss_B700;
    Fielder* fielder;
    s32 ballIdx;
    s32 i;
    s32 slot;
    u8 strength;
    s32 difficulty;

    if (g_GameLogic._125 == 0) {
        fn_3_59A90();
        resetMinigameRound();
        if (g_Minigame.multiPlayerInd == 0) {
            g_Minigame._17C4 = lbl_3_data_21984[g_Minigame.soloMinigameDifficulty] * 60;
            strength = lbl_3_data_2127C[g_Minigame.GameMode_MiniGame][g_Minigame.soloMinigameDifficulty];
            g_Minigame.players.aIStrength[0] = strength;
            g_Minigame.players.aIStrength[1] = strength;
            g_Minigame.players.aIStrength[2] = strength;
            g_Minigame.players.aIStrength[3] = strength;
        } else {
            if (g_Minigame._1A3C != 0) {
                strength = lbl_3_data_2127C[7][0];
                g_Minigame.players.aIStrength[0] = strength;
                g_Minigame.players.aIStrength[1] = strength;
                g_Minigame.players.aIStrength[2] = strength;
                g_Minigame.players.aIStrength[3] = strength;
            }
            g_Minigame._17C4 = lbl_3_data_21984[4] * 60;
        }
        fn_3_58870();
        for (i = 0, slot = 0; i < 4; i++) {
            if (g_Minigame.players.characterIndex[i] < 0) {
                continue;
            }
            g_Minigame.players.fielderRosterIDs[slot] = i;
            g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[slot]] = slot + 2;
            setFielderValues(i, g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[slot]]);
            fielder = &g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[slot]]];
            g_Minigame.starDashStunType[i] = 0;
            fielder->unk20D = i;
            fielder->pos[0] = lbl_3_data_2198C[slot].x;
            fielder->pos[2] = lbl_3_data_2198C[slot].z;
            fielder->pos[1] = 0.0f;
            fielder->unk_0xC = 0.0f;
            fielder->unk1D2 = 0;
            fielder->unk48 = -1.5707964f;
            slot++;
        }
        for (i = 0; i < 100; i++) {
            g_Minigame.wallBall_coinsVisibleInd[i] = 0;
        }
        g_Minigame._1D50 = 30;
        g_Minigame._1D6C = 0;
        g_Minigame._1D54 = 0;
        g_Minigame._B6C._40[0] = 0;
        g_Minigame._72A = 0;
        g_Minigame._1D52 = 600;
        /* FAKEMATCH: the s8 store gives `li -1`; the shared field is declared u8. */
        *(s8*)&g_Minigame._1D6D = -1;
        g_Minigame._1D72 = 0;
        g_Minigame._1D73 = 0;
        for (i = 0; i < 4; i++) {
            g_Minigame.wallBallBeams[i].start.y = lbl_3_data_21A48.y;
            g_Minigame.wallBallBeams[i].end.y = lbl_3_data_21A48.y;
            g_Minigame.starDashAngles[i] = i * 0x400;
        }
        for (i = 0; i < 40; i++) {
            g_Minigame.objects[i].active = 0;
            g_Minigame.objects[i].pos.y = lbl_3_data_21A48.y;
            g_Minigame.objects[i].unk_0x22 = 0;
        }
        if (g_Minigame.multiPlayerInd == 0 && g_Minigame._1A3C == 0) {
            difficulty = g_Minigame.soloMinigameDifficulty;
            bss->unk_0x81 = difficulty;
            bss->ballCount = lbl_3_data_21A88[(u8)difficulty];
        } else {
            bss->unk_0x81 = 3;
            bss->ballCount = 4;
        }
        for (i = 0; i < 4; i++) {
            memset(&g_Minigame.wallBallBalls[i].pos, 0, sizeof(Vec));
            memset(&g_Minigame.wallBallBalls[i].vel, 0, sizeof(Vec));
            memset(&g_Minigame.wallBallBalls[i].rot, 0, sizeof(Vec));
            memset(&g_Minigame.wallBallBalls[i].rotVel, 0, sizeof(Vec));
            g_Minigame.wallBallBalls[i].state3D = 0;
        }
        for (ballIdx = 0; ballIdx < bss->ballCount; ballIdx++) {
            g_Minigame.wallBallBalls[ballIdx].timer38 =
                lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][0][0] * 60 +
                fn_3_9EE24((lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][0][1] -
                            lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][0][0]) * 60);
            g_Minigame.wallBallBalls[ballIdx].unk_0x30 = 360 / bss->ballCount * ballIdx;
            g_Minigame.wallBallBalls[ballIdx].unk_0x34 =
                g_Minigame.wallBallBalls[ballIdx].unk_0x30 + 360 / lbl_3_data_21A88[bss->unk_0x81];
        }
        for (i = 0; i < 4; i++) {
            g_Minigame._1D78[i] = 0;
        }
        g_Minigame._1D76 = 0;
        g_Minigame._CCC = lbl_3_data_21B10[0];
        g_Minigame._CCE[0] = 0;
        g_Minigame.playerIDWithPowerup[0] = -1;
        initWallBallBeamTexture(bss);
        fn_3_169600();
        minigamesSetSomePointers();
        minigamesGXStuff();
        minigamesSetSomePointers2();
        fn_3_C39C8();
        g_GameLogic._125++;
    } else {
        fn_3_5A6D4(5);
    }
}

// .text:0x0013C464 size:0x4 mapped:0x8077B4F8
void fn_3_13C464(void) {
    return;
}

// .text:0x0013C468 size:0x328 mapped:0x8077B4FC
// Wall-ball per-frame state machine, dispatched on the game status; also counts the shared HUD timer down.
void fn_3_13C468(void) {
    switch (g_GameLogic.gameStatus) {
    case 4:
        fn_3_13BCB8();
        break;
    case 26:
        updateWallBallIntro();
        break;
    case 0:
        startWallBallRound();
        break;
    case 2:
        fn_3_13B284();
        break;
    case 15:
        endWallBallRound();
        break;
    }
    if (lbl_3_common_bss_34C58._30 != 0) {
        lbl_3_common_bss_34C58._30--;
    }
}
