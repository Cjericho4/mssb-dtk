#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "C3/control.h"
#include "Unknown/File_0x8004c094.h"
#include "Unknown/File_0x8001b728.h"

// 0x8004BEB0-0x8004C094: one translation unit by its literal pool and .data (docs/splits.md,
// 2026-11-21): the stadium dust/impact effect fired in a per-character frame window; sibling of
// File_0x8004b284.

typedef struct EffectOffset {
    s32 x;
    s32 y;
    s32 z;
} EffectOffset; // fixed point, divided by 100000

extern ParticleBurstParams lbl_800FC398;
extern ParticleBurstParams lbl_800FC3E8;
extern ParticleBurstParams lbl_800FC438;
extern s16 lbl_800FBCA8[];
extern s16 lbl_800FBD14[];
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;
extern void fn_80030D88(Vec* pos, Vec* vec, void* params, s32 count);

ParticleBurstParams* lbl_800FC488[3] = { &lbl_800FC398, &lbl_800FC3E8, &lbl_800FC438 };

__declspec(section ".data") struct {
    EffectOffset offset[54];
    s32 _pad;
} lbl_800FC494 = { 0 };

void fn_8004BEB0(u8* obj, f32 frame) {
    Control ctrl;
    Mtx m;
    Vec offset;
    Vec dir;
    s32 character;
    EffectOffset* entry;
    void* texture;

    if (lbl_80366158._28 == 1) {
        return;
    }
    character = (s8)obj[0x252];
    if (frame < (f32)lbl_800FBCA8[character]) {
        return;
    }
    if (frame > (f32)lbl_800FBD14[character]) {
        return;
    }
    offset.x = (f32)lbl_800FC494.offset[character].x / 100000.0f;
    entry = &lbl_800FC494.offset[(s8)obj[0x252]];
    offset.y = (f32)entry->y / 100000.0f;
    offset.z = (f32)entry->z / 100000.0f;
    getAnimationCollisionOffset((s8)obj[0x254], 4, &offset);
    ctrl.type = 0;
    CTRLSetRotation(&ctrl, *(f32*)(obj + 0x40), *(f32*)(obj + 0x44), *(f32*)(obj + 0x48));
    CTRLBuildMatrix(&ctrl, m);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVec(m, &dir, &dir);
    texture = lbl_803CBD0C;
    lbl_800FC488[2]->texture = texture;
    lbl_800FC488[1]->texture = texture;
    lbl_800FC488[0]->texture = texture;
    fn_80030D88(&offset, &dir, lbl_800FC488[0], 5);
    fn_80030D88(&offset, &dir, lbl_800FC488[1], 5);
    fn_80030D88(&offset, &dir, lbl_800FC488[2], 5);
}
