#ifndef __UNKNOWN_gap_80027918_H_
#define __UNKNOWN_gap_80027918_H_

#include "mssbTypes.h"
#include "Unknown/particleDraw.h"
typedef Gap80032038Vec Gap80027918Vec;
typedef struct Gap80027918Item {
    /* 0x00 */ struct Gap80027918Item* next;
    /* 0x04 */ Gap80027918Vec pos;
    u8 _pad10[0x10];
    /* 0x20 */ s32 id;
    u8 _pad24[0x26];
    /* 0x4A */ s16 count;
} Gap80027918Item;
typedef struct Gap80027918GameState {
    u8 _pad0[0x28];
    /* 0x28 */ u8 mode;
    u8 _pad29[0x7];
} Gap80027918GameState;
extern Gap80027918GameState lbl_80366158;
typedef struct Gap80027918Node {
    /* 0x00 */ struct Gap80027918Node* prev;
    /* 0x04 */ struct Gap80027918Node* next;
    u8 _pad8[0x4];
    /* 0x0C */ Gap80027918Item* items;
    u8 _pad10[0x7];
    /* 0x17 */ u8 flag : 1;
    /* 0x17 */ u8 type : 7;
    /* 0x18 */ Gap80027918Vec pos;
    /* 0x24 */ Gap80027918Vec prevPos;
    /* 0x30 */ Gap80027918Vec delta;
    u8 _pad3C[0x4];
    /* 0x40 */ u16 unk40;
} Gap80027918Node;
typedef struct Gap80027918List {
    Gap80027918Node* prev;
    Gap80027918Node* next;
} Gap80027918List;
#include "Unknown/particlePool.h"
void memcpy(Gap80027918Vec* dst, Gap80027918Vec* src, u32 size);
void PSVECSubtract(Gap80027918Vec* a, Gap80027918Vec* b, Gap80027918Vec* out);

void fn_80027918(void);
void fn_80027968(void);
/* Local views: light types are owned by gap_8001B200.h, the screen state by gap_80039AA8.h
   (Gap80039AA8Screen) and the settings by gap_8001196C.h (Gap8001196CGameSettings). */
typedef struct Gap80027918LightSpec {
    u8 _pad0[0x6];
    /* 0x06 */ u8 r;
    /* 0x07 */ u8 g;
    /* 0x08 */ u8 b;
    u8 _pad9;
} Gap80027918LightSpec;
STATIC_ASSERT(sizeof(Gap80027918LightSpec) == 0xA);
typedef struct Gap80027918LightSet {
    /* 0x00 */ Gap80027918LightSpec lights[4];
    u8 _pad28[4];
} Gap80027918LightSet;
STATIC_ASSERT(sizeof(Gap80027918LightSet) == 0x2C);
typedef struct Gap80027918Light { u8 _pad0[0x10]; } Gap80027918Light;
extern Gap80027918LightSet lbl_800F7478[];
extern Gap80027918Light lbl_80367318[4];
void fn_80023B90(Gap80027918LightSpec* spec, Gap80027918Light* light);
typedef struct Gap80027918Screen {
    /* 0x00 */ f32 unk0;
    u8 _pad4[0x10];
    /* 0x14 */ u16 unk14;
    u8 _pad16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 r;
    /* 0x1B */ u8 g;
    /* 0x1C */ u8 b;
    /* 0x1D */ u8 unk1D;
    u8 _pad1E[2];
} Gap80027918Screen;
extern Gap80027918Screen lbl_803C5090;
typedef struct Gap80027918GameSettings {
    u8 _pad0[0x54];
    /* 0x54 */ u8 lightSet; /* row of lbl_800F7478 in use */
    u8 disableEffects;
    u8 _pad56[2];
} Gap80027918GameSettings;
extern Gap80027918GameSettings g_d_GameSettings;
/* Task of fn_8002852C: a coloured light flash that fades over `total` frames. */
typedef struct Gap80027918FlashTask {
    u8 _pad0[0x14];
    /* 0x14 */ Gap80027918LightSpec spec;
    /* 0x1E */ u8 r;
    /* 0x1F */ u8 g;
    /* 0x20 */ u8 b;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 framesLeft;
    /* 0x24 */ u8 total;
} Gap80027918FlashTask;
extern Gap80027918FlashTask* lbl_803CC1B8;
extern s32 lbl_803CBC70;
void fn_800B0A14_removeQueue(void);
void fn_8002852C(void);
void fn_80028628(void);
void fn_80028F48(void);
/* Shared prefix of the particle-generator parameter records. */
typedef struct Gap80027918EffectParams {
    s32 resource;
    s32 texture;
    s32 count;
} Gap80027918EffectParams;
void fn_8002955C(Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918EffectParams* params);
void fn_800297F0(Gap80032038Obj* obj, Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918EffectParams* params);
void fn_80029CC8(void);
void fn_8002A1CC(void);
void fn_8002A85C(void);
void fn_8002AC68(void);
void fn_8002B014(void);
typedef struct Gap80027918DoubleEmitter {
    Gap80032038Obj obj;
    Gap80032038Chain* billboards;
    u16 billboardCount;
} Gap80027918DoubleEmitter;
typedef struct Gap80027918RingParams {
    s32 resource, texture, count, lifetime, transition;
    f32 height[3], width[3];
    s32 alpha[3];
    f32 radius, startDegrees, sweepDegrees;
    s32 floorTexture, floorCount, floorLifetime, floorTransition;
    f32 floorSize[3];
    s32 floorAlpha[3];
} Gap80027918RingParams;
void fn_8002B400(Gap80027918DoubleEmitter* emitter, Gap80027918RingParams* params, Gap80027918Vec* position);
void fn_8002B7F8(Gap80027918Vec* position, Gap80027918RingParams* params, u8 useBillboards);
void fn_8002BC84(Gap80032038Obj* obj, Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918EffectParams* params);
void fn_8002C2D0(Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918EffectParams* params);
void fn_8002C56C(void);
void fn_8002CDD0(Gap80027918Vec* v);
void fn_8002CE4C(void);
void fn_8002D82C(void);
void fn_8002DC68(Gap80027918Vec* v);
void fn_8002DCE4(void);
BOOL fn_8002E3DC(Gap80032038Obj* obj);
BOOL fn_8002E828(Gap80032038Obj* obj);
void fn_8002ECA0(void);
BOOL fn_8002F1AC(Gap80027918Vec* v, s32 id);
typedef struct Gap80027918TrailParams {
    s32 resource, texture, width, alpha, lifetime;
} Gap80027918TrailParams;
typedef struct Gap80027918TrailState {
    Gap80027918Vec previous;
    f32 width;
    s32 id, alpha, lifetime;
} Gap80027918TrailState;
void fn_8002F258(Gap80027918Vec* position, s32 id, Gap80027918TrailParams* params);
void fn_8002F5F4(void);
BOOL fn_8002F9FC(Gap80032038Obj* obj);
void fn_8002FDB8(Gap80032038Obj* obj, Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918Vec* target, Gap80027918EffectParams* params);
void fn_80030470(Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918Vec* target, Gap80027918EffectParams* params, s32 id);
void fn_80030720(void);
void fn_80030D88(void);
void fn_80031034(void);
void fn_800317C4(Gap80032038Obj* obj, Gap80027918Vec* position, Gap80027918EffectParams* params);
void fn_80031CA4(Gap80027918Vec* position, Gap80027918EffectParams* params);
/* Depth-sort record (Gap80032038SortEntry in gap_80032038.h, which owns the comparator). */
typedef struct Gap80027918SortEntry {
    /* 0x0 */ Gap80027918Item* item;
    /* 0x4 */ f32 key; /* view-space z */
} Gap80027918SortEntry;
extern f32 lbl_8017FFE0[3][4];
void PSMTXMultVec(f32 m[3][4], Gap80027918Vec* src, Gap80027918Vec* dst);
Gap80027918SortEntry* _OSAllocFromHeap(s32 alignment, u32 size);
void fn_800ACFB0(Gap80027918SortEntry* block); /* frees a heap block */
void OSReport(const char* message, ...);
s32 fn_80032038(Gap80027918SortEntry* a, Gap80027918SortEntry* b);
/* Sorts `count` records of `size` bytes with `compare`, using `work` as scratch space
   (gap_800BD3A0.h still declares it as a (void) stub). */
void fn_800C07BC(Gap80027918SortEntry* base, Gap80027918SortEntry* work, s32 count, s32 size,
                 s32 (*compare)(Gap80027918SortEntry* a, Gap80027918SortEntry* b));
Gap80027918Item* fn_80031F34(Gap80027918Item* head, s32 count);

#endif // !__UNKNOWN_gap_80027918_H_
