#ifndef __CHALLENGE_rep_0010_H_
#define __CHALLENGE_rep_0010_H_

#include "mssbTypes.h"
#include "UnknownHeaders.h"
#include "Dolphin/GX/GXFrameBuffer.h"

typedef struct Rep0010Globals80366158 {
    /* 0x0 */ u8 _pad0[4];
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
} Rep0010Globals80366158;
extern Rep0010Globals80366158 lbl_80366158;
extern GXColor lbl_1_data_A8;
void resetAllDrawingStructs(void);
void fn_80009144(void);
void fn_800AD054(s32 arg0, s32 arg1);
void fn_1_16A0(void);

void fn_1_5EC(void);
void fn_1_AF4(s32 arg0, s32 arg1, f32 arg2);
void fn_1_F2C(s32 mode, s32 texFraction, s32 normals);
void _epilog(void);
void _unresolved(void);
void _prolog(void);
void fn_1_1148(void);
void fn_1_11D0(void);
#include "game/sta_c4.h"
typedef struct ChallengeQuadTexture { StaC4TexDesc desc; u8 _pad1C[4]; } ChallengeQuadTexture;
typedef struct ChallengeQuadArchive { u32 count; ChallengeQuadTexture entries[1]; } ChallengeQuadArchive;
struct ChallengeTextureQuad;
typedef struct Gap1538Entry {
    u32 next;
    void (*draw)(struct ChallengeTextureQuad*);
} Gap1538Entry;
typedef struct ChallengeTextureQuad {
    Gap1538Entry node;
    ChallengeQuadArchive* archive;
    u32 texture, mode;
    GXColor color;
} ChallengeTextureQuad;
void fn_1_1240(ChallengeTextureQuad* quad);

#endif // !__CHALLENGE_rep_0010_H_
