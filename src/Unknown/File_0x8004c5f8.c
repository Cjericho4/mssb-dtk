#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "Unknown/File_0x8004c094.h"
#include "Unknown/File_0x8001b80c.h"

// 0x8004C5F8-0x8004C9FC: one translation unit by its literal pool and .data (docs/splits.md,
// 2026-11-21): the stadium-coloured landing/slide effect spawner for one actor.

typedef struct SlideEffectData {
    /* 0x000 */ ParticleBurstParams burst[3];
    /* 0x0F0 */ struct {
        u32 texture;
        u8 _04[0x50];
    } aux[3];
} SlideEffectData;

extern SlideEffectData lbl_800FC890;
extern u8 lbl_800FC0FC[][3];
extern u8 drawStadiumRelated;
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;

extern f32 fn_800335BC(s32 angle);
extern f32 fn_800335EC(s32 angle);
extern void fn_8002955C(Vec* pos, Vec* dir, void* params);
extern void fn_80030D88(Vec* pos, Vec* vec, void* params, s32 count);

#define SLIDE_COLOR(idx) \
    (((u8)lbl_800FC0FC[idx][0] << 24) | ((u8)lbl_800FC0FC[idx][1] << 16) | ((u8)lbl_800FC0FC[idx][2] << 8))

#define SLIDE_ANGLE(obj) ((s32)(0.5f + (1024.0f * *(f32*)((obj) + 0x44)) / 3.1415927f))

void fn_8004C5F8(u8* obj, int unused, u32 colorIndex) {
    Vec dir;
    Vec pos;
    int side;
    SlideEffectData* d = &lbl_800FC890;
    ParticleBurstParams* burst;
    u32* aux;

    if (lbl_80366158._28 == 1) {
        return;
    }

    dir.x = fn_800335EC(SLIDE_ANGLE(obj));
    dir.z = fn_800335BC(SLIDE_ANGLE(obj));
    dir.y = 0.0f;
    side = obj[0x276] & 1;

    switch (colorIndex) {
    case 1:
    case 3:
    case 7:
        if (side) {
            aux = &d->aux[1].texture;
            burst = &d->burst[1];
            if (obj[0x27A] != 0) {
                burst = &d->burst[2];
            }
            burst->texture = lbl_803CBD0C;
            burst->color = SLIDE_COLOR(colorIndex);
        } else {
            aux = &d->aux[0].texture;
        }
        *aux = (u32)lbl_803CBD0C;
        if (side && obj[0x27A] != 0) {
            obj[0x27A] = 0;
            if (drawStadiumRelated != 0) {
                getAnimRelatedCoordinates((s8)obj[0x254], 0x1E, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            } else {
                getAnimRelatedCoordinates((s8)obj[0x254], 0x22, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            }
        }
        if ((obj[0x276] & 0xA) == 2) {
            getAnimRelatedCoordinates((s8)obj[0x254], 0x1E, (struct _VecXYZ*)&pos);
            pos.y = 0.0f;
            if (side && obj[0x27A] == 0) {
                fn_80030D88(&pos, &dir, burst, 5);
            }
            fn_8002955C(&pos, &dir, aux);
        }
        if ((obj[0x276] & 0x14) == 4) {
            getAnimRelatedCoordinates((s8)obj[0x254], 0x22, (struct _VecXYZ*)&pos);
            pos.y = 0.0f;
            if (side && obj[0x27A] == 0) {
                fn_80030D88(&pos, &dir, burst, 5);
            }
            fn_8002955C(&pos, &dir, aux);
        }
        break;
    case 4:
    case 9:
        break;
    case 0:
    case 2:
    case 5:
    case 6:
    case 8:
    case 10:
    case 11:
    case 12:
        if (!side) {
            burst = &d->burst[0];
        } else if (obj[0x27A] != 0) {
            burst = &d->burst[2];
        } else {
            burst = &d->burst[1];
        }
        burst->texture = lbl_803CBD0C;
        burst->color = SLIDE_COLOR(colorIndex);
        if (side && obj[0x27A] != 0) {
            obj[0x27A] = 0;
            if (drawStadiumRelated != 0) {
                getAnimRelatedCoordinates((s8)obj[0x254], 0x1E, (struct _VecXYZ*)&pos);
            } else {
                getAnimRelatedCoordinates((s8)obj[0x254], 0x22, (struct _VecXYZ*)&pos);
            }
            pos.y = 0.0f;
            fn_80030D88(&pos, &dir, burst, 5);
        } else {
            if ((obj[0x276] & 0xA) == 2) {
                getAnimRelatedCoordinates((s8)obj[0x254], 0x1E, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            }
            if ((obj[0x276] & 0x14) == 4) {
                getAnimRelatedCoordinates((s8)obj[0x254], 0x22, (struct _VecXYZ*)&pos);
                pos.y = 0.0f;
                fn_80030D88(&pos, &dir, burst, 5);
            }
        }
        break;
    }
}
