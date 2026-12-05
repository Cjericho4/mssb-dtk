#ifndef __GAME_rep_1FD8_H_
#define __GAME_rep_1FD8_H_

#include "mssbTypes.h"
#include "UnknownHeaders.h"
#include "game/sta_c2.h"

extern s32 lbl_3_bss_9D9C;
extern u8 lbl_3_bss_9DE7;
extern u8 lbl_3_bss_9D82;
struct TextureHeader;
extern struct TextureHeader* lbl_3_bss_9D98; /* the three lightning textures */

void fn_3_C1964(void);
void fn_3_C1974(u8 *arg0);
void fn_3_C19C8(void);
struct CameraSlot_17804;
void fn_3_C1C18(struct CameraSlot_17804* slot);
void fn_3_C2244(void);
struct C2310Holder;
void fn_3_C2310(struct C2310Holder* holder, MtxPtr camera);
void fn_3_C23E0(void);
void fn_3_C24A0(void);
void fn_3_C2644(void);
void fn_3_C2974(void);
void fn_3_C298C(void);
u8 fn_3_C2AA0(Vec pos, f32 width, f32 height);
struct DustEmitter;
void fn_3_C2C80(StaC2Particle* p, struct DustEmitter* emitter);
void fn_3_C2EDC(StaC2Particle* p);
BOOL fn_3_C30F0(struct DustEmitter* emitter);
void fn_3_C366C(struct DustEmitter* emitter, u8 idx);
void fn_3_C39C8(void);
void fn_3_C3A38(CameraView* cam);
void fn_3_C3C2C(void);
void fn_3_C3E94(Vec* pos, s32 idx);
void fn_3_C3F70(ActorObject* arg0);
void fn_3_C4068(ActorObject* arg0);
void fn_3_C40EC(ActorObject* arg0);
void fn_3_C414C(s32 idx);
void fn_3_C42A4(s32* count, s32* drawn);
struct C5CE0Arg;
void fn_3_C444C(struct Struct_800339F0_Result* obj, struct C5CE0Arg* src);
struct Struct_800339F0_Result;
BOOL fn_3_C4724(struct Struct_800339F0_Result* obj);
void fn_3_C48D0(struct Struct_800339F0_Result* obj, Vec origin);
void fn_3_C4B80(void);
void fn_3_C4CF4(struct Struct_800339F0_Result* obj, u8 id);
BOOL fn_3_C4F00(struct Struct_800339F0_Result* obj);
void fn_3_C5304(struct Struct_800339F0_Result* obj, struct C5CE0Arg* src);
void fn_3_C54D0(StadiumObjectElem* elem);
void fn_3_C56E8(StadiumObjectElem* elem);
void fn_3_C597C(s32 idx);
struct C5CE0Arg;
BOOL fn_3_C5CE0(struct C5CE0Arg* arg0);
void fn_3_C5DDC(void);
BOOL fn_3_C625C(struct C5CE0Arg* arg0);
void fn_3_C63D0(struct C5CE0Arg* obj);
void fn_3_C71CC(s32* count, s32* idx);
void fn_3_C7444(ActorObject* arg0);
void fn_3_C749C(void);
BOOL fn_3_C75B8(struct Struct_800339F0_Result* obj);
void fn_3_C77AC(struct Struct_800339F0_Result* obj, struct C5CE0Arg* src);
void fn_3_C7A0C(struct C5CE0Arg* obj);
void fn_3_C805C(s32* count, s32* drawn);
struct StadiumModel* fn_3_C823C(s32 arg0, Mtx m);
void fn_3_C82B4(void);
void fn_3_C8650(void);

#endif // !__GAME_rep_1FD8_H_
