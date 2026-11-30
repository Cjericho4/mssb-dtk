#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "stl/math.h"
#include "Unknown/File_0x8004c094.h"
#include "Unknown/mb_subfunc.h"
#include "Unknown/File_0x8001b80c.h"
#include "static/UnknownHomes_Static.h"

// 0x8004B284-0x8004B6EC: one translation unit by its literal pool and .data (docs/splits.md,
// 2026-11-21): the stadium-coloured foot/impact effect spawner for one actor.

typedef struct ImpactEffectData {
    /* 0x000 */ ParticleBurstParams burst[3];
    /* 0x0F0 */ struct {
        u32 texture;
        u8 _04[0x50];
    } aux[3];
    /* 0x1EC */ u8 colors[13][3];
    /* 0x213 */ u8 _213;
    /* 0x214 */ u16 nodes[]; // [character][7]
} ImpactEffectData;

extern ImpactEffectData lbl_800FBF10;
extern s16 lbl_800FB798[];
extern s16 lbl_800FB804[];
extern s16 lbl_800FB870[];
extern s16 lbl_800FB8DC[];
extern s16 lbl_800FB948[];
extern s16 lbl_800FB9B4[];
extern s16 lbl_800FBA20[];
extern s16 lbl_800FBA8C[];
extern s16 lbl_800FBAF8[];
extern s16 lbl_800FBB64[];
extern s16 lbl_800FBBD0[];
extern s16 lbl_800FBC3C[];
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;
extern void fn_8002955C(Vec* pos, Vec* dir);
extern void fn_80030D88(Vec* pos, Vec* vec, void* params, s32 count);

void fn_8004B284(u8* obj, int kind, int colorIndex, f32 frame) {
    Vec pos;
    Vec dir;
    f32 lo;
    f32 hi;
    s32 idx;
    ParticleBurstParams* burst;
    u32* aux;
    ImpactEffectData* d = &lbl_800FBF10;

    if (lbl_80366158._28 == 1) {
        return;
    }

    lo = frame;
    switch (kind) {
    case 0x32:
        idx = 0;
        hi = (f32)lbl_800FB804[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FB798[(s8)obj[0x252]];
        break;
    case 0x33:
        idx = 1;
        hi = (f32)lbl_800FB8DC[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FB870[(s8)obj[0x252]];
        break;
    case 0x34:
        idx = 2;
        hi = (f32)lbl_800FB9B4[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FB948[(s8)obj[0x252]];
        break;
    case 0x1A:
        idx = 4;
        hi = (f32)lbl_800FBA8C[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FBA20[(s8)obj[0x252]];
        break;
    case 0x1B:
        idx = 5;
        hi = (f32)lbl_800FBB64[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FBAF8[(s8)obj[0x252]];
        break;
    case 0x30:
        idx = 6;
        hi = (f32)lbl_800FBC3C[(s8)obj[0x252]] - frame;
        lo = frame - (f32)lbl_800FBBD0[(s8)obj[0x252]];
        break;
    }

    if (lo < 0.0f) {
        return;
    }
    if (hi < 0.0f) {
        return;
    }
    dir.x = (f32)-sin(*(f32*)(obj + 0x44));
    dir.y = 0.0f;
    dir.z = (f32)-cos(*(f32*)(obj + 0x44));
    if (!getAnimRelatedCoordinates((s8)obj[0x254], d->nodes[findCharacterID((s8)obj[0x252]) * 7 + idx], (struct _VecXYZ*)&pos)) {
        memcpy(&pos, obj + 0x34, sizeof(Vec));
    }

    burst = NULL;
    switch (kind) {
    case 0x30:
        burst = &d->burst[2];
        break;
    case 0x32:
    case 0x33:
    case 0x34:
        burst = &d->burst[0];
        break;
    case 0x1A:
    case 0x1B:
        burst = &d->burst[1];
        break;
    }
    aux = NULL;
    switch (kind) {
    case 0x30:
        aux = &d->aux[2].texture;
        break;
    case 0x32:
    case 0x33:
    case 0x34:
        aux = &d->aux[0].texture;
        break;
    case 0x1A:
    case 0x1B:
        aux = &d->aux[1].texture;
        break;
    }

    burst->texture = lbl_803CBD0C;
    burst->color = ((u8)d->colors[colorIndex][0] << 24) | ((u8)d->colors[colorIndex][1] << 16) |
                   ((u8)d->colors[colorIndex][2] << 8);
    *aux = (u32)lbl_803CBD0C;
    if (colorIndex <= 12) {
        switch (colorIndex) {
        case 1:
        case 3:
        case 7:
            fn_8002955C(&pos, &dir);
            /* fall through */
        case 0:
        case 2:
        case 5:
        case 6:
        case 8:
        case 10:
        case 11:
        case 12:
            fn_80030D88(&pos, &dir, burst, 5);
            break;
        }
    }
}
