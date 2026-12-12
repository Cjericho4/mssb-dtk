#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "HugeAnimStruct.h"
#include "Unknown/File_0x8004c094.h"
#include "C3/actor.h"
#include "C3/skinning.h"

// 0x80062BE4-0x80062F38: one translation unit by its .data run (docs/splits.md,
// 2026-11-21): small particle-effect front ends that skip when the stadium flag is set.
// 0x80062F38-0x80063028 joined by default rule (docs/splits.md, 2026-12-10): an actor
// bone callback and its installer, next to the bone-flip setup in fn_80062ED4.

ParticleBurstParams lbl_80108B90 = {
    NULL, 24, 30, 25, 1,
    {8, 10, 4000, 5000, 10000, 12000, 30000, 40000, 50000, 60000, 100},
    100,
    {50000, 50000, -1},
};

u16 lbl_80108BE0[8] = {7, 8, 4, 5, 6, 0xFFFF};

s8 lbl_80108BF0[5][0x36] = {
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
    {0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB,
     0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB, 0xB},
};
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;

// The callee (particle_effects.c) reads only `pos`; this caller passes the burst record too.
extern void fn_80032064(Vec* pos, ParticleBurstParams* params);
extern void fn_80032284(Vec* pos);
extern void fn_800324EC(u16 id, s32 kind, s32 kind2, void* params);
extern void fn_8004B1C0(s32 type, void* obj, s32 a, s32 b);
extern void fn_8006C3F8(u8* obj, s32 a, s32 b, f32 frame);
extern void CTRLBuildMatrix_Flip(Control* control, Mtx m, u32 r5);

void fn_80062BE4(Vec* pos) {
    if (lbl_80366158._28 != 1) {
        lbl_80108B90.texture = lbl_803CBD0C;
        fn_80032064(pos, &lbl_80108B90);
    }
}

void fn_80062C24(Vec* pos) {
    if (lbl_80366158._28 != 1 && pos != NULL) {
        fn_80032284(pos);
    }
}

/* ModelObject in model.c. Bone IDs index the per-actor slot table. */
typedef struct {
    /* 0x000 */ u8 _000[0x162];
    /* 0x162 */ u16 partBones[(0x252 - 0x162) / 2];
    /* 0x252 */ E(s8, CHAR_ID) charId;
    /* 0x253 */ u8 _253;
    /* 0x254 */ s8 slot;
} BurstActor;

static inline int boneSlot(s8 index, u16 id) {
    if (hugeAnimStruct.objects[index] != NULL) {
        return ((BurstActor*)hugeAnimStruct.objects[index])->partBones[id];
    }
    return 0xFFFF;
}

static inline void playBurst(BurstActor* obj, u16 id) {
    if (id != 0xFFFF) {
        lbl_80108B90.texture = lbl_803CBD0C;
        fn_800324EC(id, obj->slot, -1, &lbl_80108B90);
    }
}

static inline void spawnSlotBurst(BurstActor* obj) {
    s32 i;
    u16* id;

    i = 0;
    while (*(id = &lbl_80108BE0[i]) != 0xFFFF && boneSlot(obj->slot, *id) == 0xFFFF) {
        i++;
    }
    playBurst(obj, lbl_80108BE0[i]);
}

void fn_80062C60(u8* obj, s32 a, s32 b, f32 frame) {
    if (lbl_80366158._28 != 1) {
        if (frame == 0.5f && lbl_80366158._28 != 1) {
            spawnSlotBurst((BurstActor*)obj);
        }
        fn_8006C3F8(obj, a, b, frame);
    }
}

void fn_80062D94(u8* obj) {
    s32 i;

    if (lbl_80366158._28 != 1) {
        u16* id;

        i = 0;
        while (*(id = &lbl_80108BE0[i]) != 0xFFFF && boneSlot(((BurstActor*)obj)->slot, *id) == 0xFFFF) {
            i++;
        }
        playBurst((BurstActor*)obj, lbl_80108BE0[i]);
    }
}

void fn_80062E6C(u8* obj, s32 a, s32 b) {
    s32 row = a - 0x28;

    if (lbl_80366158._28 != 1) {
        s8* base = lbl_80108BF0[row];

        fn_8004B1C0(base[((BurstActor*)obj)->charId], obj, a, b);
    }
}

int fn_80062ED4(void* obj, Actor** actor) {
    sBone* bone;
    Actor* a = *actor;
    int i;

    for (i = 0; i < a->totalBones; i++) {
        bone = a->boneArray[i];

        switch (bone->boneID) {
        case 'A':
        case 'C':
        case 'E':
        case 'G':
        case 'I':
        case 'K':
            bone->unk137 = 2;
            break;
        }
    }
    return 0;
}

s32 fn_80062F38(sBone* bone, sBone* parentBone, MtxPtr local, f32 weight) {
    switch (bone->boneID) {
    case 'F':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 0);
        return TRUE;
    case 'J':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 0);
        return TRUE;
    case 'L':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 0);
        return TRUE;
    }
    return FALSE;
}

int fn_80063010(void* obj, Actor** actor) {
    (*actor)->unk94 = fn_80062F38;
    return 0;
}
