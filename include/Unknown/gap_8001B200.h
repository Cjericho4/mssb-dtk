#ifndef __UNKNOWN_gap_8001B200_H_
#define __UNKNOWN_gap_8001B200_H_

#include "mssbTypes.h"
#include "stl/stdarg.h"

struct Vec;
void fn_8001B200(void);
void fn_8001B214(void* value);
void fn_8001B224(void);
void fn_8001B2D0(void);
void fn_8001B308(s32 slot, BOOL mirrored);
s32 fn_8001B35C(s32 slot, s32 part);
void fn_8001B4D8(s32 slot, s32 apply);
void fn_8001B5EC(s32 slot, s32 rootOnly);
BOOL fn_8001B728(s32 slot, s32 bone, struct Vec* out);
BOOL getAnimRelatedCoordinates(s32 slot, s32 bone, struct Vec* out);
void QueueCharacterAnimation(s32 slot, s32 animation, u8 flags261, u8 flags264, s16 frames, u8 flags267, s32 flags26B);
void AnimateCharacter(s32 slot, s32 animation, u8 flags260, u8 switchMode, u8 flags263, s16 frames, u8 flags266,
                      s32 flags26A);
void fn_8001BA44(s32 slot, s32 animation, s32 flags260, s32 flags263, s32 frames, s32 flags266, s32 flags26A);
void fn_8001BE50(s32 slot, s32 animation, s32 flags260, s32 flags263, s32 frames, s32 flags266, s32 flags26A);
void fn_8001C234(u32* changedSlots);
void fn_8001C528(void);
s32 fn_8001C588(s16 characterId);
void fn_8001C67C_animation(void);
s32 fn_8001C920(s32 charID);
typedef struct Gap8001B200LightSpec {
    u8 data[0xA];
} Gap8001B200LightSpec;
typedef struct Gap8001B200Color { u8 r, g, b, a; } Gap8001B200Color; /* GXColor */
typedef struct Gap8001B200LightSet {
    /* 0x00 */ Gap8001B200LightSpec lights[4];
    /* 0x28 */ Gap8001B200Color ambient; /* used when its alpha is not 0 */
} Gap8001B200LightSet; /* 0x2C */
typedef struct Gap8001B200Light {
    /* 0x00 */ f32 x; /* direction; the first entry's is normalised and passed to fn_800BEBCC */
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ Gap8001B200Color color;
} Gap8001B200Light; /* 0x10 */
extern Gap8001B200LightSet lbl_800F7478[];
extern Gap8001B200Light lbl_80367318[4]; /* start of a larger block */
/* gap_8002244C.h declares this as a (void) stub; arguments from fn_8001CA40's loop. */
void fn_80023B90(Gap8001B200LightSpec* spec, Gap8001B200Light* light);
void fn_8001CA40(u8 lightSet);
void fn_8001CB10(Gap8001B200LightSpec* specs, s32 count);
void fn_8001CBD4(void);
/* The colour is passed by value here (the callers copy it to the stack); gap_800B993C.h and
   gap_800BD3A0.h declare fn_800BD2CC / LITInitColor with a pointer. Not reconciled yet. */
void fn_800BD2DC(void);
void fn_800BD2CC(u8 enable, Gap8001B200Color color);
void LITAlloc(void** light);
void LITInitAttn(void* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void LITInitPos(void* light, f32 x, f32 y, f32 z);
void LITInitColor(void* light, Gap8001B200Color color);
void fn_8001CCC8(void);
void fn_8001CE74(void);
void fn_8001D074(s32 slot, BOOL set);
void fn_8001D0D0(s32 index, f32 scale);
void fn_8001D110(s32 index, f32 x, f32 y, f32 z);
void fn_8001D148(s32 index, f32 x, f32 y, f32 z);
void fn_8001D180(s32 slotKind, s32 item, s32 attach);
void fn_8001D2D4(void);
void fn_8001DB74(void);
/* Views of the actor and its bone list for drawing (the Gap8001196CActor / Gap8001196CBone
   records; the display object is a C3 DODisplayObj). */
typedef struct Gap8001B200DrawBone Gap8001B200DrawBone;
struct Gap8001B200DrawBone {
    u8 _pad0[0x14];
    /* 0x014 */ void* dispObj;
    u8 _pad18[0xEC - 0x18];
    /* 0x0EC */ void* worldMtx;
    u8 _padF0[0x10];
    /* 0x100 */ Gap8001B200DrawBone* next;
};
typedef struct Gap8001B200DrawActor {
    u8 _pad0[0x14];
    /* 0x14 */ void* dispObj; /* the skinned mesh, NULL when the bones carry the geometry */
    u8 _pad18[0x64 - 0x18];
    /* 0x64 */ void* skinMtxArray;
    /* 0x68 */ void* skinInvMtxArray;
    u8 _pad6C[0x8];
    /* 0x74 */ Gap8001B200DrawBone* drawList;
    u8 _pad78[0x4];
    /* 0x7C */ void* unk7C; /* not NULL: the mesh is drawn unskinned */
    u8 _pad80[0x18];
    /* 0x98 */ u8 visible; /* three bits per view */
} Gap8001B200DrawActor;
void GXInvalidateVtxCache(void);
void DOVARender(void* dispObj, void* camera, u8 numLights, va_list* list);
void DOVARenderSkin(void* dispObj, void* camera, void* mtxArray, void* invMtxArray, u8 numLights, va_list* list);
void DOSetWorldMatrix(void* dispObj, void* matrix);
void fn_8001DD58(Gap8001B200DrawActor* actor, s32 view, void* camera, u8 numLights, ...);
struct Gap8001196CActorRecord;
void fn_8001DEA4(struct Gap8001196CActorRecord* record, s32 view, void* camera);
struct Gap8001196CActorEntry;
struct Gap8001196CAnim;
extern struct Gap8001196CAnim* lbl_803CBC18; /* the slot being drawn */
void fn_800B993C(void);
void fn_800B9948(s32 value);
void fn_8001E0D8(struct Gap8001196CActorEntry* entries, s32 view, f32 camera[3][4]);

#endif // !__UNKNOWN_gap_8001B200_H_
