#ifndef MSSB_UNKNOWN_PARTICLEPOOL_H
#define MSSB_UNKNOWN_PARTICLEPOOL_H

#include "mssbTypes.h"

typedef struct Gap80032038Vec { f32 x, y, z; } Gap80032038Vec;
/* One element of an object's chain (a particle / sprite record). */
typedef struct Gap80032038Chain {
    /* 0x00 */ struct Gap80032038Chain* next;
    /* 0x04 */ Gap80032038Vec pos;
    /* 0x10 */ f32 size;
    /* 0x14 */ f32 sizeStep;
    /* 0x18 */ s32 initialAlpha;
    /* 0x1C */ s32 lifetime;
    /* 0x20 */ s32 halfLife;
    u8 _pad24[0x14];
    /* 0x38 */ f32 width;
    /* 0x3C */ f32 height;
    /* 0x40 */ u32 color; /* RGBA */
    u8 _pad44[0x4];
    /* 0x48 */ s16 unk48; /* depth-sorted only while <= 0 */
    /* 0x4A */ s16 unk4A; /* depth-sorted only while non-zero */
    /* 0x4C */ u8 visible;
    /* 0x4D */ u8 texture; /* index in the object's texture archive */
    /* 0x4E */ u8 uvBase;  /* first of its four corners in lbl_800F7860 */
    /* 0x4F */ u8 subtractive;
    u8 _pad50[0x10];
} Gap80032038Chain;
STATIC_ASSERT(sizeof(Gap80032038Chain) == 0x60);
extern Gap80032038Chain* lbl_803CBC74;
typedef struct Gap80032038Obj {
    /* 0x00 */ struct Gap80032038Obj* prev;
    /* 0x04 */ struct Gap80032038Obj* next;
    /* 0x08 */ u32 active;
    /* 0x0C */ Gap80032038Chain* chain;
    /* 0x10 */ s32 resource;
    /* 0x14 */ u16 unk14 : 4;
    /* 0x14 */ u16 count : 12;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 flag : 1;
    /* 0x17 */ u8 id : 7;
} Gap80032038Obj;
/* Extra fields of an emitter running fn_800328E0. */
typedef struct Gap80032038Emitter {
    Gap80032038Obj obj;
    Gap80032038Vec position;
    Gap80032038Vec direction;
    f32 speed;
    s32 frames;
    f32 gravity;
    f32 drag;
    u32 color;
    f32 size;
} Gap80032038Emitter;
typedef struct Gap80032038ObjList {
    /* 0x0 */ u32 unk0;
    /* 0x4 */ Gap80032038Obj* next;
} Gap80032038ObjList;
extern Gap80032038ObjList lbl_803CBC84;
extern Gap80032038Obj* lbl_803CBC80;
typedef struct Gap80032038PoolSlot {
    Gap80032038Obj obj;
    u8 mode; /* effect-specific data begins here */
    u8 _pad19[0x47];
} Gap80032038PoolSlot;
STATIC_ASSERT(sizeof(Gap80032038PoolSlot) == 0x60);

static inline Gap80032038Obj* takeParticleChain(Gap80032038Obj* obj, s32 count, BOOL exact) {
#include "Unknown/takeParticleChain.inc"
}

static inline Gap80032038Obj* createParticleObject(void (*callback)(void), u8 priority, s32 unk14, s32 count, BOOL exact, u8 id) {
    Gap80032038Obj* obj = takeParticleChain(lbl_803CBC80, count, exact);
#include "Unknown/createParticleObject.inc"
}

static inline Gap80032038Obj* findParticleObject(u8 id) {
    Gap80032038Obj* obj = (Gap80032038Obj*)&lbl_803CBC84;
    while ((obj = obj->next) != NULL) {
        if (obj->id == id) break;
    }
    return obj;
}

static inline void appendParticleChain(Gap80032038Obj* obj, Gap80032038Obj* add) {
    Gap80032038Chain* tail = obj->chain;
    while (tail->next != NULL) tail = tail->next;
    tail->next = add->chain;
    obj->count += add->count;
}

#endif
