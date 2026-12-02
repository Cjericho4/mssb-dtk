#include "game/rep_1E08.h"
#include "game/rep_21F8.h"
#include "Dolphin/GX/GXFifo.h"
#include "Dolphin/GX/GXGeometry.h"
#include <math.h>
#include "game/rep_2390.h"
#include "game/rep_3C28.h"
// Forward declaration for fn_3_160814 (not found in headers)
void fn_3_160814(void);
#include <string.h>
#include "game/rep_2390.h"
// Forward declaration for fn_3_160814 (not found in headers)
void fn_3_160814(void);
#include <string.h>
#include "game/rep_2390.h"
#include <string.h>
#include <string.h>
#include "UnknownHeaders.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/rep_1FD8.h"
#include "game/sta_c2.h"
#include "game/sta_c4.h"
#include "game/rep_1F58.h"
#include "game/rep_F80.h"
#include "game/rep_3AE8.h"

// .text:0x000BA538 size:0x2BC mapped:0x806F95CC
/* Used by the following quad routine as its up vector. */
#pragma force_active on
static const Vec quadUp = { 0.0f, 1.0f, 0.0f };
#pragma force_active reset
static inline void emitPreviewQuad(Vec* vertices, u32* color) {
    s32 i;
    for (i = 0; i < 4; i++) {
        GXPosition3f32(vertices[i].x, vertices[i].y, vertices[i].z);
        GXColor1u32(*color);
    }
}
void fn_3_BA538(Rep1E08QuadPreview* preview) {
    ControlExt control;
    Vec vertices[4];
    Mtx transform;
    Mtx44 projection;
    f32 halfWidth = preview->width / 2.0f;
    f32 halfHeight = preview->height / 2.0f;
    control.control.type = 0;
    vertices[0].x = -halfWidth;
    vertices[0].y = -halfHeight;
    vertices[1].x = halfWidth;
    vertices[1].y = -halfHeight;
    vertices[2].x = halfWidth;
    vertices[2].y = halfHeight;
    vertices[3].x = -halfWidth;
    vertices[3].y = halfHeight;
    vertices[0].z = vertices[1].z = vertices[2].z = vertices[3].z = 0;
    CTRLSetRotation(&control.control, preview->rotation.x, preview->rotation.y, preview->rotation.z);
    CTRLSetTranslation(&control.control, (0.5f * preview->x) / 2.0f * preview->scale,
                       (0.35f * preview->y) / 2.0f * preview->scale, -1.5f);
    CTRLBuildMatrix(&control.control, transform);
    GXLoadPosMtxImm(transform, 0);
    GXSetCurrentMtx(0);
    C_MTXOrtho(projection, -0.175f * preview->scale, 0.175f * preview->scale,
               0.25f * preview->scale, -0.25f * preview->scale, 1.0f, 512.0f);
    GXSetProjection(projection, GX_ORTHOGRAPHIC);
    GXSetCullMode(GX_CULL_BACK);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    emitPreviewQuad(vertices, &preview->frontColor);
    GXSetCullMode(GX_CULL_FRONT);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    emitPreviewQuad(vertices, &preview->backColor);
}

// .text:0x000BA7F4 size:0x888 mapped:0x806F9888
void fn_3_BA7F4(void) {
    return;
}

// .text:0x000BB07C size:0xE0 mapped:0x806FA110
void fn_3_BB07C(BssTransRotData* arg0, f32 f1) {
    f32 sinVal;
    f32 cosVal;
    f32 angle = 0.017453292f * f1;
    sinVal = (f32)sin((f64)angle);
    cosVal = (f32)cos((f64)angle);
    arg0->rotX = sinVal * (f32)lbl_3_data_170D8.unk4 / 100000.0f;
    arg0->rotY = cosVal * (f32)lbl_3_data_170D8.unk4 / 100000.0f;
    arg0->rotZ = 0.0f;
}

// .text:0x000BB15C size:0x2F8 mapped:0x806FA1F0
typedef struct Rep1E08QuadParticle {
    struct Rep1E08QuadParticle* next;
    Vec position;
    Vec velocity;
    Vec rotation;
    Vec spin;
    u8 _pad34[4];
    f32 width, height;
    GXColor front, back;
    s16 delay, index;
} Rep1E08QuadParticle;

typedef struct Rep1E08QuadEffect {
    u8 _pad0[0xC];
    Rep1E08QuadParticle* head;
} Rep1E08QuadEffect;

static inline void resetQuadParticle(Rep1E08QuadParticle* node) {
    u8 base = lbl_3_data_170D8.minColor;
    u8 range = 255 - lbl_3_data_170D8.minColor;
    f32 sinAngle, cosAngle, spin;
    node->position.x = (f32)(node->index * 2) / lbl_3_data_170D8.count - lbl_3_rodata_1E84;
    node->position.y = -1.0f;
    node->position.z = 50.0f * ((f32)rand() / 32767.0f) + 50.0f;
    sinAngle = sin(lbl_3_rodata_1E68);
    cosAngle = cos(lbl_3_rodata_1E68);
    node->velocity.x = sinAngle * (f32)lbl_3_data_170D8.unk4 / 100000.0f;
    node->velocity.y = cosAngle * (f32)lbl_3_data_170D8.unk4 / 100000.0f;
    node->velocity.z = lbl_3_rodata_1E68;
    node->rotation.x = node->rotation.y = node->rotation.z = lbl_3_rodata_1E68;
    spin = (f32)lbl_3_data_170D8.spin / 100000.0f;
    node->spin.x = spin * ((f32)rand() / 32767.0f);
    node->spin.y = spin * ((f32)rand() / 32767.0f);
    node->spin.z = spin * ((f32)rand() / 32767.0f);
    node->front.a = node->back.a = 255;
    node->front.g = base + rand() % range;
    node->front.b = base + rand() % range;
    node->back.r = base + rand() % range;
    node->back.g = base + rand() % range;
    node->back.b = base + rand() % range;
}

void fn_3_BB15C(Rep1E08QuadParticle* node) {
    resetQuadParticle(node);
}

// .text:0x000BB454 size:0x3A0 mapped:0x806FA4E8
static inline void initQuadEffect(Rep1E08QuadEffect* effect) {
    Rep1E08QuadParticle* node = effect->head;
    u32 i = 0;
    do {
        s32 groupSize;
        node->index = i;
        node->width = (f32)lbl_3_data_170D8.width / 100000.0f;
        node->height = (f32)lbl_3_data_170D8.height / 100000.0f;
        resetQuadParticle(node);
        groupSize = lbl_3_data_170D8.count / 5;
        node->delay = ((i % 5) * groupSize + rand() % groupSize) * 2;
        i++;
        node = node->next;
    } while (node != NULL);
}

void fn_3_BB454(Rep1E08QuadEffect* effect) {
    Rep1E08QuadParticle* node = effect->head;
    u32 i = 0;
    do {
        s32 groupSize;
        node->index = i;
        node->width = (f32)lbl_3_data_170D8.width / 100000.0f;
        node->height = (f32)lbl_3_data_170D8.height / 100000.0f;
        resetQuadParticle(node);
        groupSize = lbl_3_data_170D8.count / 5;
        node->delay = ((i % 5) * groupSize + rand() % groupSize) * 2;
        i++;
        node = node->next;
    } while (node != NULL);
}

// .text:0x000BB7F4 size:0x3D0 mapped:0x806FA888
static inline void spawnQuadEffect(void) {
    Rep1E08QuadEffect* effect = (Rep1E08QuadEffect*)fn_80033A24(fn_3_BA7F4, 0x80, 0, lbl_3_data_170D8.count, 1, 0x19);
    if (effect != NULL) {
        initQuadEffect(effect);
    }
}

void fn_3_BB7F4(void) {
    spawnQuadEffect();
}

// .text:0x000BBBC4 size:0x3D0 mapped:0x806FAC58
void fn_3_BBBC4(void) {
    spawnQuadEffect();
}

// .text:0x000BBF94 size:0x290 mapped:0x806FB028
void fn_3_BBF94(void) {
    return;
}

// .text:0x000BC224 size:0x38 mapped:0x806FB2B8


void fn_3_BC224(void) {
    /* Target: 
     * addi r3, r3, lbl@l  -> r3 points to start of struct
     * lwz r3, 0x0(r3)     -> loads 4 bytes from offset 0
     */
    fn_80034CEC(lbl_3_common_bss_35154.firstMember);

    /* Target:
     * stw r0, lbl@l(r3)   -> stores 0 into offset 0 of the struct
     */
    lbl_3_common_bss_35154.firstMember = 0;
}
// .text:0x000BC25C size:0x18 mapped:0x806FB2F0
void fn_3_BC25C(void) {
    lbl_3_common_bss_35154.bitfield |= 0x40;
}

// .text:0x000BC274 size:0x68 mapped:0x806FB308
s32 fn_3_BC274(Rep1E08Obj* arg0, VecXZ* arg1, VecXZ* arg2) {
    return (arg1->z - arg2->z) < (f32)lbl_3_data_17000[(s8)arg0->field_0x252] / lbl_3_rodata_1EC4;
}

// .text:0x000BC2DC size:0x3FC mapped:0x806FB370
void fn_3_BC2DC(void) {
    return;
}

// .text:0x000BC6D8 size:0x178 mapped:0x806FB76C
void fn_3_BC6D8(void) {
    return;
}

// .text:0x000BC850 size:0x38 mapped:0x806FB8E4

/**
 * @address 000BC850
 */

void fn_3_BC850(s32 dummy, s32 index) {
    fn_8003A688(dummy, lbl_3_data_111C8[index].x, lbl_3_data_111C8[index].z);

}

// .text:0x000BC888 size:0x198 mapped:0x806FB91C
void fn_8003A550(s32 idx, VecXYZ* pos, Vec* dir, s32 flag);
extern f32 lbl_3_bss_9964;
extern f32 lbl_3_data_12CB4;

void fn_3_BC888(void) {
    Mtx m;
    VecXYZ pos;
    Vec dir;
    AnimationStruct* anim;
    s32 i;
    s32 bits;

    for (i = 0; i < 13; i++) {
        anim = g_hugeAnimStruct.AnimationStructPtrs[i];
        if (anim == NULL) {
            continue;
        }
        if (anim->unk_25D == 0) {
            anim->unk279 = 0;
            continue;
        }
        PSMTXRotRad(m, 'Y', anim->unk40.y);
        dir.x = lbl_3_bss_9964;
        dir.y = 0.0f;
        dir.z = lbl_3_data_12CB4;
        PSMTXMultVec(m, &dir, &dir);
        bits = anim->unk276 & 0x14;
        if (bits == 0x10 && (anim->unk275 & 0x7F) == 6) {
            getAnimRelatedCoordinates(i, 0x22, &pos);
            pos.y = 0.0f;
            fn_8003A550(i, &pos, &dir, !anim->unk25A);
        }
        anim->unk279 = (bits == 4);
        bits = anim->unk276 & 0xA;
        if (bits == 8 && (anim->unk275 & 0x7F) == 6) {
            getAnimRelatedCoordinates(i, 0x1E, &pos);
            pos.y = 0.0f;
            fn_8003A550(i, &pos, &dir, anim->unk25A);
        }
        anim->unk279 |= (bits == 2) << 1;
    }
}

// .text:0x000BCA20 size:0x7B4 mapped:0x806FBAB4
void fn_3_BCA20(void) {
    return;
}

// .text:0x000BD1D4 size:0x4 mapped:0x806FC268
void fn_3_BD1D4(void) {
    return;
}

// .text:0x000BD1D8 size:0x25C mapped:0x806FC26C
void fn_3_BD1D8(void) {
    return;
}

// .text:0x000BD434 size:0xBC mapped:0x806FC4C8
void fn_3_BD434(s32 arg0, s32 arg1) {
    DataArrayElement* arr;
    s32 i;

    arr = lbl_3_data_12354[arg0 + arg1 * 7].elements;
    lbl_3_common_bss_35154.unk_3b8 = arr;
    i = 0;
    lbl_3_common_bss_35154.unk_3cc = 0x1518;
    lbl_3_common_bss_35154.unk_3c8 = 0;
    lbl_3_common_bss_35154.unk_3d0 = lbl_3_rodata_1F18;
    lbl_3_common_bss_35154.unk_3d4 = lbl_3_rodata_1F1C;
    lbl_3_common_bss_35154.unk_3d8 = lbl_3_rodata_1E64;

    while (arr->flag < 4) {
        arr++;
        i++;
    }

    lbl_3_common_bss_35154.unk_3e0 = 1;
    lbl_3_common_bss_35154.unk_3bc = lbl_3_common_bss_35154.unk_3b8[i].x;
    lbl_3_common_bss_35154.unk_3c0 = lbl_3_common_bss_35154.unk_3b8[i].y;
    lbl_3_common_bss_35154.unk_3c4 = lbl_3_common_bss_35154.unk_3b8[i].z;
    lbl_3_common_bss_35154.unk_3dc = lbl_3_rodata_1F20;
}

// .text:0x000BD4F0 size:0x14 mapped:0x806FC584
void fn_3_BD4F0(void) {
    lbl_3_common_bss_35154.someFlag = FALSE;
}

// .text:0x000BD504 size:0x1A8 mapped:0x806FC598
void fn_3_BD504(f32 f1, f32 f2, f32 f3, s32 flag) {
    // Check if lbl_80366158.unk28 == 0 (byte at offset 0x28)
    if (lbl_80366158._28 == 0) {
        // Copy 3 floats (12 bytes) from unk_440 to unk_464 area
        memcpy(&lbl_3_common_bss_35154.unk_464, &lbl_3_common_bss_35154.unk_440, 0xC);

        // Store the input parameters to unk_440, unk_444, unk_448
        lbl_3_common_bss_35154.unk_440 = f1;
        lbl_3_common_bss_35154.unk_444 = f2;
        lbl_3_common_bss_35154.unk_448 = f3;
    }

    // Check someFlag
    if (lbl_3_common_bss_35154.someFlag != 0) {
        // flag parameter determines ball vs pitcher:
        // flag == 0 -> use g_Ball.currentStarSwing
        // flag != 0 -> use g_Pitcher.starPitchType
        s32 starType;
        if (flag == 0) {
            starType = g_Ball.currentStarSwing;
        } else {
            starType = g_Pitcher.starPitchType;
        }

        if (starType >= 0x0D) {
            return;
        }
        if (starType >= 0x0B) {
            fn_3_15BAA0(starType == 0xC);
            return;
        }

        // Implement the exact branching structure from the assembly
        // Based on the assembly analysis, this is the decision tree:

        if (starType < 5) {           // 0-4 range: 000BD54C-000BD5B8
            if (starType < 1) {       // 0: 000BD594-000BD5B8 (fall through to end)
                // Do nothing, fall through to end
            } else if (starType < 3) { // 1-2: 000BD5AC-000BD5B0
                fn_3_CB538();          // 000BD5B4-000BD5B8
            } else {                   // 3-4: 000BD5B0-000BD5B8
                fn_3_160814();         // 000BD5B8-000BD5BC (actually goes to 0xBD5F4 then 0xBD620)
            }
        } else if (starType < 9) {    // 5-8 range: 000BD5C0-000BD5F8
            if (starType < 7) {       // 5-6: 000BD5C8-000BD5F8
                fn_3_160814();         // 000BD5F8-000BD5FC
            } else {                   // 7-8: 000BD5FC-000BD604
                fn_3_15F574();         // 000BD604-000BD608
            }
        } else {                      // 9-C range: 000BD610-000BD664
            if (starType < 0xB) {     // 9-A: 000BD618-000BD664
                fn_3_15F574();         // 000BD620-000BD624
            } else {                   // B-C: 000BD624-000BD664
                // 0xBD654: subfic r0, r3, 0xc / cntlzw / srwi r3, r0, 5
                // This maps:
                // starType 0xB (11) -> 0xFFFFFFF5 -> cntlzw -> 0 -> srwi 5 -> 0
                // starType 0xC (12) -> 0xFFFFFFF4 -> cntlzw -> 1 -> srwi 5 -> 0
                // Both result in 0 being passed to fn_3_15B79C
                fn_3_15B79C();         // 000BD660-000BD664
            }
        }
    }
    // else: someFlag is 0, do nothing else

    // If we took the first branch (lbl_80366158.unk28 == 0), increment unk_464
    if (lbl_80366158._28 == 0) {
        lbl_3_common_bss_35154.unk_464 += 1;
    }
}

// .text:0x000BD6AC size:0xAC mapped:0x806FC740
void fn_3_BD6AC(s32 arg0, f32 f1, f32 f2, f32 f3) {
    s32 starType;
    lbl_3_common_bss_35154.someFlag = 1;
    lbl_3_common_bss_35154.unk_440 = f1;
    lbl_3_common_bss_35154.unk_444 = f2;
    lbl_3_common_bss_35154.unk_448 = f3;
    lbl_3_common_bss_35154.unk_464 = 0;
    if (arg0 != 0) {
        starType = g_Ball.currentStarSwing;
        switch (starType) {
        case 0xB:
        case 0xC:
            fn_3_15BAA0(starType == 0xc);
            break;
        }
        return;
    }
    starType = g_Pitcher.starPitchType;
    switch (starType) {
    case 0xB:
    case 0xC:
        fn_3_15BAA0(starType == 0xc);
        break;
    }
}

// .text:0x000BD758 size:0x78 mapped:0x806FC7EC
void fn_3_BD758(void) {
    UnknownBss_803C6CF8* bss = &lbl_803C6CF8;
    DrawingSceneStruct* current = lbl_803CC1B8;
    
    if (bss->allowLoad == 1) {
        lbl_3_common_bss_35154.someFlag_418 = 0;
        lbl_3_data_11390[current->unkIndex](lbl_3_common_bss_35154.array_40c[current->unkIndex2]);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x000BD7D0 size:0x8 mapped:0x806FC864
BOOL fn_3_BD7D0(void) {
    return TRUE;
}

// .text:0x000BD7D8 size:0x4 mapped:0x806FC86C
void fn_3_BD7D8(void) {
    return;
}

// .text:0x000BD7DC size:0x30 mapped:0x806FC870
// Register Mismatch.
void fn_3_BD7DC(s32 arg1) {
    // We pass the global address directly as the 3rd param to keep r5 active.
    // For the 1st param, we access the field in a way that forces the 
    // compiler to anchor the base address into the now-free r3 register.
    fn_800BD670(g_hugeAnimStruct.field28_0x70, arg1);
}
// .text:0x000BD80C size:0xCC mapped:0x806FC8A0
void fn_3_BD80C(s32 arg0) {
    // Almost matches - CW collapses bss/transRot into one base register (r30=&bss)
    // instead of splitting into r5=&bss + r30=&bss.transRot with small offsets
    CommonBss_35154* bss = &lbl_3_common_bss_35154;
    BssTransRotData* transRot = &bss->transRot;
    hugeAnimStruct* has = &g_hugeAnimStruct;

    if (bss->unk_40a != 0) {
        CTRLSetTranslation(&has->field28_0x70->ctrl,
            transRot->transX, transRot->transY, transRot->transZ);
        CTRLSetRotation(&has->field28_0x70->ctrl,
            57.295776f * transRot->rotX,
            57.295776f * transRot->rotY,
            57.295776f * transRot->rotZ);
        fn_800BD548(&has->field28_0x70->sub34, 4,
            has->field30_0xac,
            has->field31_0xb0,
            has->field32_0xb4,
            has->field33_0xb8);
    }
    fn_800BD8C4(has->field28_0x70, arg0);
}

// .text:0x000BD8D8 size:0x24 mapped:0x806FC96C
void fn_3_BD8D8(void) {
    // Directly access the global to ensure the ha/l (lis/addi) pattern
    g_hugeAnimStruct.funcPtr = fn_3_BD80C;
    g_hugeAnimStruct.funcPtr2 = fn_3_BD7DC;
}

// .text:0x000BD8FC size:0x3A8 mapped:0x806FC990
void fn_3_BD8FC(void) {
    return;
}

// .text:0x000BDCA4 size:0x170 mapped:0x806FCD38
void fn_3_BDCA4(void) {
    QueueEntry* qEntry = (QueueEntry*)lbl_803CC1B8;
    u32 val28;

    if (g_d_GameSettings._55 != 0 || lbl_3_common_bss_35154.unk_479 != 0) {
        fn_800B0A14_removeQueue();
        return;
    }

    val28 = lbl_80366158._28;
    qEntry->unk20 -= (s32)(((u32)(2 - val28) | (u32)(val28 - 2)) >> 31);

    qEntry->unk24[lbl_803CBBC0].unk48 = lbl_3_rodata_1E84 / fn_80052768(0)->unkA4;
    qEntry->unk24[lbl_803CBBC0].unk38 = qEntry->vec.x;
    qEntry->unk24[lbl_803CBBC0].unk3C = qEntry->vec.y;
    qEntry->unk24[lbl_803CBBC0].unk40 = qEntry->vec.z;
    qEntry->unk24[lbl_803CBBC0].unk44 = qEntry->unk20;

    PSMTXCopy(fn_80052768(0)->mtx, qEntry->unk24[lbl_803CBBC0].mtx);

    fn_800A7D4C(0, &qEntry->unk24[lbl_803CBBC0]);

    if (qEntry->unk20 == 0) {
        fn_800B0A14_removeQueue();
    }
}

// .text:0x000BDE14 size:0x160 mapped:0x806FCEA8
void fn_3_BDE14(void) {
    QueueEntry* qEntry;
    s32 i;

    qEntry = fn_800B0A5C_insertQueue(fn_3_BDCA4, 3);
    getAnimRelatedCoordinates(0, 7, &qEntry->vec);
    qEntry->unk20 = lbl_3_data_A3C[1] - 2;
    qEntry->unk24 = (BdcArrayElement*)&lbl_3_data_11620;

    for (i = 0; i < 0x60; i++) {
        f32 angle = 6.2831855f * (f32)rand() / 32767.0f;
        lbl_3_data_11620.a[i].x = (f32)(400.0 * cos((f64)angle));
        lbl_3_data_11620.a[i].z = (f32)(400.0 * sin((f64)angle));
    }

    memcpy(lbl_3_data_11620.b, lbl_3_data_11620.a, 0x300);
}

// .text:0x000BDF74 size:0x1CC mapped:0x806FD008
void fn_3_BDF74(void) {
    QueueEntry* qEntry = (QueueEntry*)lbl_803CC1B8;
    s32 i;
    f32 angle;

    if (g_d_GameSettings._55 != 0 || lbl_3_common_bss_35154.unk_479 != 0) {
        fn_800B0A14_removeQueue();
        return;
    }
    if (qEntry->unk10 != 0) {
        qEntry->unk10--;
        return;
    }
    qEntry->vec.x = g_Ball.physicsSubstruct.futureCoordsAndDist[0].pos.x;
    qEntry->vec.y = -g_Ball.physicsSubstruct.futureCoordsAndDist[0].pos.y;
    qEntry->vec.z = g_Ball.physicsSubstruct.futureCoordsAndDist[0].pos.z;
    qEntry->unk20 = lbl_3_data_A3C[1] - 2;
    qEntry->unk24 = (BdcArrayElement*)lbl_3_data_11620.hdr2;
    for (i = 0; i < 0x60; i++) {
        angle = 6.2831855f * (f32)rand() / 32767.0f;
        lbl_3_data_11620.c[i].x = (f32)(400.0 * cos((f64)angle));
        lbl_3_data_11620.c[i].z = (f32)(400.0 * sin((f64)angle));
    }
    memcpy(lbl_3_data_11620.d, lbl_3_data_11620.c, 0x300);
    lbl_803CC1B8->aFunctionPointer = fn_3_BDCA4;
}

// .text:0x000BE140 size:0x34 mapped:0x806FD1D4

/**
 * @address 000BE140
 */

/**
 * @address 000BE140
 */

/**
 * @address 000BE140
 */
void fn_3_BE140(void) {
    QueueEntry* entry;

    /* * lis r3, fn_3_BDF74@ha
     * li r4, 0x3
     * addi r3, r3, fn_3_BDF74@l
     * bl fn_800B0A5C_insertQueue
     */
    entry = fn_800B0A5C_insertQueue(fn_3_BDF74, 3);

    /* * li r0, 0x2
     * sth r0, 0x10(r3)
     */
    entry->unk10 = 2;
}

// .text:0x000BE174 size:0x60 mapped:0x806FD208
void fn_3_BE174(s32 arg, f32 v1, f32 v2, f32 v3) {
    QueueEntry* entry;
    lbl_3_common_bss_35154.bitfield |= 1;
    lbl_3_common_bss_35154.unk_41C = v1;
    lbl_3_common_bss_35154.unk_420 = v2;
    lbl_3_common_bss_35154.unk_424 = v3;
    lbl_3_common_bss_35154.unk_419 = (u8)arg;
    if (arg == 4) {
        entry = fn_800B0A5C_insertQueue(fn_3_BDF74, 3);
        entry->unk10 = 2;
    }
}

// .text:0x000BE1D4 size:0xE24 mapped:0x806FD268
void fn_3_BE1D4(void) {
    return;
}

// .text:0x000BEFF8 size:0x78 mapped:0x806FE08C
void fn_3_BEFF8(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    lbl_3_common_bss_35154.firstMember = (u32)scene;
    fn_80034E20((void(*)(void))scene, (int*)lbl_3_data_1146C, (void**)&lbl_3_common_bss_35154);
    scene->unk18 = 0;
    lbl_803CC1B8->aFunctionPointer = (void*)fn_3_BE1D4;
    lbl_3_common_bss_35154.bitfield = 0;
}

// .text:0x000BF070 size:0xE8 mapped:0x806FE104
void fn_3_BF070(void) {
    TexDataInfo* texData;
    VecXZ* defaultCoord;
    s32 i;

    fn_8003A85C(lbl_3_data_111A8.arr0[g_d_GameSettings.StadiumID]);
    fn_8003A848(lbl_3_data_111A8.arr8[g_d_GameSettings.StadiumID * 3],
                lbl_3_data_111A8.arr8[g_d_GameSettings.StadiumID * 3 + 1],
                lbl_3_data_111A8.arr8[g_d_GameSettings.StadiumID * 3 + 2]);

    texData = ((TexBundleHeader*)lbl_3_common_bss_35154.field_0x8)->texData;
    defaultCoord = lbl_3_data_111C8;
    lbl_3_common_bss_35154._pad3b1[0] = 1;

    i = 0;
    do {
        AnimationStruct* animPtr = g_hugeAnimStruct.AnimationStructPtrs[i];
        if (animPtr != NULL) {
            VecXZ* texCoord = &lbl_3_data_111C8[animPtr->unk252];
            fn_8003A6B0(i, &texData[1], texCoord->x, texCoord->z);
        } else {
            fn_8003A6B0(i, &texData[1], lbl_3_data_111C8[0].x, defaultCoord->z);
        }
        i++;
    } while (i < 13);
}

// .text:0x000BF158 size:0x54 mapped:0x806FE1EC
void fn_3_BF158(void) {
    if (g_d_GameSettings.StadiumID == STADIUM_ID_BOWSERS_CASTLE) {
        fn_3_C39C8();
    } else if (g_d_GameSettings.StadiumID == STADIUM_ID_WARIO_PALACE) {
        fn_3_CE8E4();
    } else if (g_d_GameSettings.StadiumID == STADIUM_ID_PEACH_GARDEN) {
        fn_3_F8ABC();
    }
}

// .text:0x000BF1AC size:0x60 mapped:0x806FE240
void fn_3_BF1AC(void) {
    int i;
    minigamesSetSomePointers();
    fn_3_C0854();
    fn_3_CABB4();
    i = 0xc;
    do {
        g_hugeAnimStruct.fielderStructs[i].funcPtr_0x5c = NULL;
    } while (i--);
    lbl_3_common_bss_35154.unk_479 = 1;
}

// .text:0x000BF20C size:0x2C mapped:0x806FE2A0
void fn_3_BF20C(void) {
    fn_8006C43C(0);
    fn_8006C3F0(0);
}

// .text:0x000BF238 size:0x488 mapped:0x806FE2CC
void fn_3_BF238(void) {
    return;
}

// .text:0x000BF6C0 size:0x1B8 mapped:0x806FE754
void fn_3_BF6C0(void) {
    return;
}

// .text:0x000BF878 size:0x80 mapped:0x806FE90C
s32 fn_3_BF878(void) {
    if (lbl_803C6CF8.allowLoad == 1) {
        lbl_3_common_bss_35154.field_0x8 = ARAMTransfer(&lbl_3_data_11380, 0, 0, 0);
        fn_800B0A5C_insertQueue(fn_3_BF6C0, 0);
        lbl_3_common_bss_35154.unk_3b0 = 1;
        return 1;
    }
    return 0;
}

// .text:0x000BF8F8 size:0x244 mapped:0x806FE98C
struct Gap80032038Textures;
void fn_80033B58(struct Gap80032038Textures* textures, s32 index, s32 wrapS, s32 wrapT);
typedef struct Rep1E08TexCoord {
    u16 s, t;
} Rep1E08TexCoord;
extern Rep1E08TexCoord lbl_800F7860[];

typedef union Rep1E08Sprite {
    Rep21F8Anim animation;
    struct {
        f32 x, y, width, height;
        u16 archiveIndex, textureIndex;
    } quad;
} Rep1E08Sprite;

struct Rep1E08SpriteGroup {
    Rep1E08Sprite* sprites;
    struct Gap80032038Textures** textures;
    s32 count;
    u8 _padC[4];
    f32 duration;
    f32 time;
};

void fn_3_BF8F8(struct Rep1E08SpriteGroup* group, Mtx view, Vec* position, Rep1E08SpriteEvaluator evaluate) {
    Mtx transform;
    Mtx inverse;
    Vec corners[4];
    Vec point;
    u8 opacity;
    s32 i;
    s32 j;

    if (evaluate == NULL) {
        evaluate = fn_3_BFB3C;
    }
    PSMTXInverse(view, inverse);
    inverse[0][3] = 0.0f;
    inverse[1][3] = 0.0f;
    inverse[2][3] = 0.0f;
    memset(corners, 0, sizeof(corners));
    for (i = 0; i < group->count; i++) {
        opacity = 255.0f * evaluate(&group->sprites[i].animation, group->duration, transform, group->time);
        if (opacity != 0) {
            corners[0].x = group->sprites[i].quad.x;
            corners[0].y = group->sprites[i].quad.y;
            corners[1].x = group->sprites[i].quad.x + group->sprites[i].quad.width;
            corners[1].y = corners[0].y;
            corners[2].x = corners[1].x;
            corners[2].y = group->sprites[i].quad.y + group->sprites[i].quad.height;
            corners[3].x = corners[0].x;
            corners[3].y = corners[2].y;
            PSMTXConcat(inverse, transform, transform);
            fn_80033B58(group->textures[group->sprites[i].quad.archiveIndex], group->sprites[i].quad.textureIndex, 0, 0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (j = 0; j < 4; j++) {
                PSMTXMultVec(transform, &corners[j], &point);
                GXPosition3f32(position->x + point.x, position->y + point.y, position->z + point.z);
                GXColor1u32(0xFFFFFF00 | opacity);
                GXTexCoord2f32(lbl_800F7860[j].s, lbl_800F7860[j].t);
            }
        }
    }
}

// .text:0x000BFB3C size:0x268 mapped:0x806FEBD0
static inline f32 sampleSpriteTrack(Rep21F8Anim* animation, s32 track, s32 frame, f32 time, f32 fallback) {
    if (animation->tracks[track] != NULL) {
        return fn_3_BFDA4(animation->tracks[track], animation->counts[track], frame,
                          animation->cur[track], &animation->cur[track], time);
    }
    return fallback;
}

f32 fn_3_BFB3C(Rep21F8Anim* animation, s32 frame, Mtx transform, f32 time) {
    Mtx local;
    f32 angle;
    PSMTXIdentity(transform);
    PSMTXIdentity(local);
    transform[0][0] = sampleSpriteTrack(animation, 0, frame, time, 1.0f);
    transform[1][1] = sampleSpriteTrack(animation, 1, frame, time, 1.0f);
    angle = sampleSpriteTrack(animation, 6, frame, time, 0.0f);
    if (angle != lbl_3_rodata_1E68) {
        PSMTXRotRad(local, 'Z', angle);
        PSMTXConcat(local, transform, transform);
    }
    angle = sampleSpriteTrack(animation, 5, frame, time, 0.0f);
    if (angle != lbl_3_rodata_1E68) {
        PSMTXRotRad(local, 'Y', angle);
        PSMTXConcat(local, transform, transform);
    }
    PSMTXIdentity(local);
    local[0][3] = sampleSpriteTrack(animation, 2, frame, time, 0.0f);
    local[1][3] = sampleSpriteTrack(animation, 3, frame, time, 0.0f);
    local[2][3] = sampleSpriteTrack(animation, 4, frame, time, 0.0f);
    PSMTXConcat(local, transform, transform);
    return sampleSpriteTrack(animation, 7, frame, time, 1.0f);
}

// .text:0x000BFDA4 size:0x390 mapped:0x806FEE38
f32 fn_3_BFDA4(struct Rep21F8Key* keys, u8 count, s32 arg2, u8 cur, u8* curOut, f32 t) {
    return 0.0f;
}

// .text:0x000C0134 size:0x63C mapped:0x806FF1C8
void fn_3_C0134(void) {
    return;
}

// .text:0x000C0770 size:0x2C mapped:0x806FF804
void fn_3_C0770(void) {
    pitchingMachinePitching(0x10);
    lbl_3_bss_9952 = 0;
}

// .text:0x000C07A0 size:0x10 mapped:0x806FF834
void fn_3_C07A0(void) {
    lbl_3_bss_995C = 3;
}

// .text:0x000C07B0 size:0x60 mapped:0x806FF844
void fn_3_C07B0(void) {
    if (fn_80033928(0x10) != 0 || fn_80033A24(fn_3_C0134, 0x80, 0, 0, 0, 0x10) != 0) {
        lbl_3_bss_995C = 0;
    }
}
