#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/stl.h"
#include "C3/actor.h"
#include "C3/skinning.h"
#include "main/effects/fielder_terrain.h"

// 0x80063718-0x80063958: two actor bone callbacks with their installers, and the
// reset of the per-fielder terrain state, with the .sdata word that only
// fn_80063718 reads (docs/splits.md, round 4).

// model/bone_matrix.c; Control has the same layout as the BoneXform it takes there.
extern void buildBoneMtxSeparateTrans(Control* bone, Mtx out, u32 flipAxes);
extern void buildBoneMtx(Control* bone, Mtx out, u32 flipAxes);
extern void CTRLBuildMatrix_Flip(Control* control, Mtx m, u32 r5);

// Flip axes for fn_80063718's bones: bit 0 = X, bit 1 = Y, bit 2 = Z.
u32 lbl_803CB890 = 1;

s32 fn_80063718(sBone* bone, sBone* parentBone, MtxPtr local, f32 weight) {
    switch (bone->boneID) {
    case 'J':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        buildBoneMtx(&parentBone->animationCtrl, local, lbl_803CB890);
        return TRUE;
    case 'K':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        buildBoneMtx(&parentBone->animationCtrl, local, lbl_803CB890);
        return TRUE;
    }
    return FALSE;
}

int fn_800637BC(void* obj, Actor** actor) {
    (*actor)->unk94 = fn_80063718;
    return 0;
}

int fn_800637D4(void) {
    return 0;
}

s32 fn_800637DC(sBone* bone, sBone* parentBone, MtxPtr local, f32 weight) {
    switch (bone->boneID) {
    case 'G':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 0);
        return TRUE;
    case '@':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        buildBoneMtxSeparateTrans(&parentBone->animationCtrl, local, 4);
        return TRUE;
    case 'A':
        fn_800B84AC(&parentBone->animationCtrl, &parentBone->unkA4, &parentBone->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&parentBone->animationCtrl, local, 1);
        return TRUE;
    }
    return FALSE;
}

int fn_800638B4(void* obj, Actor** actor) {
    (*actor)->unk94 = fn_800637DC;
    return 0;
}

// Same body as maybeUpdateFielderTerrainStatus (effects/fielder_terrain.c).
static inline void resetFielderTerrainState(s8 fielderIndex) {
    FielderTerrainState* state = &lbl_802E4BC0[fielderIndex];

    memset(&state->pos0, 0, sizeof(Vec));
    memset(&state->pos1, 0, sizeof(Vec));
    state->unk18 = 0;
    state->unk1C = 0;
}

void fn_800638CC(void) {
    u32 i;

    for (i = 0; i < ARRAY_COUNT(lbl_802E4BC0); i++) {
        resetFielderTerrainState(i);
    }
}
