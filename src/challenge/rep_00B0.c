#include "header_rep_data.h"
#include "challenge/rep_00B0.h"
/* Bind the SDK display-list helpers to this game's unresolved symbol names. */
#define __GDCurrentDL lbl_803CC0F0
#define GDOverflowed fn_800A1B80
#define GDInitGDLObj fn_800A1A70
#define GDPadCurr32 fn_800A1A88
#include "Dolphin/gd.h"
#include "Dolphin/mtx.h"
#include "challenge/rep_0138.h"
#include "Dolphin/os.h"
#include "Dolphin/OS/OSCache.h"
extern Vec lbl_1_bss_60[8];

// .text:0x000019AC size:0x24C
typedef struct ChallengeCollisionArchive {
    union {
        ChallengeBounds* boxes;
        ChallengeSegment* bounds;
    };
    struct ChallengeCollisionMesh* meshes[1];
} ChallengeCollisionArchive;
ChallengeSegment lbl_1_data_200 = {{0.21f, -3.0f, 17.26f}, {0.21f, 3.0f, 17.26f}};
Vec lbl_1_data_218 = {0.0f, 1.0f, 0.0f};
Vec lbl_1_data_224 = {0.0f, 0.0f, 0.0f};
static u8 collisionDataPadding[0x10] = {0};
static GXColor collisionColors[21] = {
    {0x00, 0xC0, 0x00, 0xFF},
    {0x00, 0x70, 0x00, 0xFF},
    {0x00, 0x00, 0xC0, 0xFF},
    {0x00, 0x00, 0x70, 0xFF},
    {0xC0, 0x00, 0x00, 0xFF},
    {0x70, 0x00, 0x00, 0xFF},
    {0xC0, 0xC0, 0x00, 0xFF},
    {0x70, 0x70, 0x00, 0xFF},
    {0x00, 0xC0, 0xC0, 0xFF},
    {0x00, 0x70, 0x70, 0xFF},
    {0xC0, 0x00, 0xC0, 0xFF},
    {0x70, 0x00, 0x70, 0xFF},
    {0xFF, 0x00, 0x00, 0x40},
    {0x00, 0xFF, 0x00, 0x40},
    {0xFF, 0xFF, 0x00, 0x40},
    {0x00, 0x00, 0xFF, 0x40},
    {0xFF, 0x00, 0xFF, 0x40},
    {0x00, 0xFF, 0xFF, 0x40},
    {0xC0, 0xC0, 0x20, 0xFF},
    {0xFF, 0xFF, 0xFF, 0xFF},
    {0x3A, 0x6E, 0xA5, 0xFF},
};
static GXColor collisionClear = {0, 0, 0, 0};
/* Build and submit the selected preview meshes and their optional bounds. */
#pragma pool_data on
void fn_1_19AC(void) {
    union { ChallengeHit hit; ChallengeSegment segment; } result;
    ChallengePreviewState* state;
    GDCurrentDL* list;
    u32 size, i;
    struct ChallengeCollisionMesh** meshes;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCopyClear(collisionClear, 0xFFFFFF);
    GXSetCullMode(GX_CULL_FRONT);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX8);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetArray(GX_VA_CLR0, collisionColors, 4);
    GXSetLineWidth(18, GX_TO_ONE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm(lbl_1_common_bss_472B4.view, 0);
    state = &lbl_1_common_bss_472B4;
    meshes = state->collision->meshes;
    list = &state->displayList;
    GDInitGDLObj(list, (u8*)state->pixels, 0x80000);
    __GDCurrentDL = list;
    if (lbl_1_common_bss_472B4.selection < 0) {
        for (i = 0; i < lbl_1_common_bss_472B4.meshCount; i++) {
            fn_1_25BC(*meshes++);
        }
        fn_1_4290(&lbl_1_data_200);
    } else {
        fn_1_25BC(meshes[lbl_1_common_bss_472B4.selection]);
        fn_1_4290(&lbl_1_data_200);
        if (lbl_1_common_bss_472B4.showBounds) {
            fn_1_1BF8(state->collision->boxes, lbl_1_common_bss_472B4.selection);
        }
    }
    if (fn_1_4728(&lbl_1_data_200, &result.hit)) {
        PSVECAdd(&result.hit.position, &result.hit.normal, &result.hit.normal);
        fn_1_4290(&result.segment);
    }
    GDPadCurr32();
    size = lbl_1_common_bss_472B4.displayList.pDisplayListData - list->begin;
    DCFlushRangeNoSync(state->pixels, size);
    lbl_1_common_bss_472B4.displayListSize = size;
    if (size > 0x80000) {
        OSReport("Gd Buffer overflow:%d\n", size);
        for (;;) {}
    }
    GXCallDisplayList(state->pixels, size);
}
#pragma pool_data reset

// .text:0x00001BF8 size:0x1C4
/* Expand a bounding box into eight vertices and emit its six quad faces. */
void fn_1_1BF8(ChallengeBounds* bounds, s32 index) {
    ChallengeBounds* box = &bounds[index];
    lbl_1_bss_60[0].x = box->minX;
    lbl_1_bss_60[0].y = box->minY;
    lbl_1_bss_60[0].z = box->maxZ;
    lbl_1_bss_60[1].x = box->maxX;
    lbl_1_bss_60[1].y = box->minY;
    lbl_1_bss_60[1].z = box->maxZ;
    lbl_1_bss_60[2].x = box->maxX;
    lbl_1_bss_60[2].y = box->minY;
    lbl_1_bss_60[2].z = box->minZ;
    lbl_1_bss_60[3].x = box->minX;
    lbl_1_bss_60[3].y = box->minY;
    lbl_1_bss_60[3].z = box->minZ;
    lbl_1_bss_60[4].x = box->minX;
    lbl_1_bss_60[4].y = box->maxY;
    lbl_1_bss_60[4].z = box->maxZ;
    lbl_1_bss_60[5].x = box->maxX;
    lbl_1_bss_60[5].y = box->maxY;
    lbl_1_bss_60[5].z = box->maxZ;
    lbl_1_bss_60[6].x = box->maxX;
    lbl_1_bss_60[6].y = box->maxY;
    lbl_1_bss_60[6].z = box->minZ;
    lbl_1_bss_60[7].x = box->minX;
    lbl_1_bss_60[7].y = box->maxY;
    lbl_1_bss_60[7].z = box->minZ;
    __GDCheckOverflowed(1);
    __GDWriteU8(0x80);
    __GDCheckOverflowed(2);
    __GDWriteU16(24);
    fn_1_1DBC(7, 6, 2, 3, 12);
    fn_1_1DBC(5, 4, 0, 1, 13);
    fn_1_1DBC(3, 2, 1, 0, 14);
    fn_1_1DBC(4, 5, 6, 7, 15);
    fn_1_1DBC(4, 7, 3, 0, 16);
    fn_1_1DBC(6, 5, 1, 2, 17);
}

// .text:0x00001DBC size:0x800
static inline void writeChallengeFloat(f32 value) {
    union { f32 value; u32 bits; } encoded;
    encoded.value = value;
    __GDCheckOverflowed(4);
    __GDWriteU32(encoded.bits);
}
static inline void writeChallengePosition(f32 x, f32 y, f32 z) {
    writeChallengeFloat(x);
    writeChallengeFloat(y);
    writeChallengeFloat(z);
}
/* Emit the four bounding-box corners and their shared face color index. */
void fn_1_1DBC(s32 a, s32 b, s32 c, s32 d, u8 face) {
    writeChallengePosition(lbl_1_bss_60[a].x, lbl_1_bss_60[a].y, lbl_1_bss_60[a].z);
    __GDCheckOverflowed(1);
    __GDWriteU8(face);
    writeChallengePosition(lbl_1_bss_60[b].x, lbl_1_bss_60[b].y, lbl_1_bss_60[b].z);
    __GDCheckOverflowed(1);
    __GDWriteU8(face);
    writeChallengePosition(lbl_1_bss_60[c].x, lbl_1_bss_60[c].y, lbl_1_bss_60[c].z);
    __GDCheckOverflowed(1);
    __GDWriteU8(face);
    writeChallengePosition(lbl_1_bss_60[d].x, lbl_1_bss_60[d].y, lbl_1_bss_60[d].z);
    __GDCheckOverflowed(1);
    __GDWriteU8(face);
}

// .text:0x000025BC size:0x187C
void fn_1_25BC(struct ChallengeCollisionMesh* mesh) {
    return;
}

// .text:0x00003E38 size:0x23C
/* Emit a position and decode the packed display-list attribute index. */
void fn_1_3E38(Vec* position, u32 index) {
    writeChallengePosition(position->x, position->y, position->z);
    __GDCheckOverflowed(1);
    __GDWriteU8((index >> 7) + ((index & 0x7F) - 1) * 2);
}

// .text:0x00004074 size:0x21C
/* Emit a floating-point position and its display-list attribute index. */
void fn_1_4074(Vec* position) {
    writeChallengePosition(position->x, position->y, position->z);
    __GDCheckOverflowed(1);
    __GDWriteU8(18);
}

// .text:0x00004290 size:0x498
/* Emit a collision segment with distinct endpoint attribute indices. */
void fn_1_4290(ChallengeSegment* segment) {
    __GDCheckOverflowed(1);
    __GDWriteU8(0xA8);
    __GDCheckOverflowed(2);
    __GDWriteU16(2);
    writeChallengePosition(segment->start.x, segment->start.y, segment->start.z);
    __GDCheckOverflowed(1);
    __GDWriteU8(19);
    writeChallengePosition(segment->end.x, segment->end.y, segment->end.z);
    __GDCheckOverflowed(1);
    __GDWriteU8(20);
}

// .text:0x00004728 size:0x2FC
#include <string.h>
#include <math.h>
extern Vec lbl_1_data_218, lbl_1_data_224;
void makeLookAtMatrix(Mtx matrix, Vec* eye, Vec* up, Vec* target);
typedef union ChallengeVectorBits { Vec vector; u32 bits[3]; } ChallengeVectorBits;
u32 fn_1_4728(ChallengeSegment* segment, ChallengeHit* hit) {
    u8 rejected[256];
    ChallengeCollisionQuery query;
    ChallengeVectorBits delta[4];
    Mtx inverse;
    ChallengePreviewState* state = &lbl_1_common_bss_472B4;
    s32 count;
    u32 noCandidates;
    ChallengeSegment* bounds = state->collision->bounds;
    u8* flag;
    memset(rejected, 1, state->meshCount);
    count = state->meshCount;
    flag = rejected;
    noCandidates = 1;
    do {
        PSVECSubtract(&segment->start, &bounds->start, &delta[0].vector);
        PSVECSubtract(&bounds->end, &segment->start, &delta[1].vector);
        PSVECSubtract(&segment->end, &bounds->start, &delta[2].vector);
        PSVECSubtract(&bounds->end, &segment->end, &delta[3].vector);
        if (!(((delta[0].bits[0] & delta[2].bits[0]) | (delta[1].bits[0] & delta[3].bits[0])) & 0x80000000) &&
            !(((delta[0].bits[1] & delta[2].bits[1]) | (delta[1].bits[1] & delta[3].bits[1])) & 0x80000000) &&
            !(((delta[0].bits[2] & delta[2].bits[2]) | (delta[1].bits[2] & delta[3].bits[2])) & 0x80000000)) {
            *flag = 0;
            noCandidates = 0;
        }
        bounds++;
        flag++;
    } while (--count);
    if (noCandidates) return 0;
    makeLookAtMatrix(query.view, &segment->start, &lbl_1_data_218, &segment->end);
    query.nearest = query.length = dolsqrtf2(PSVECSquareDistance(&segment->end, &segment->start));
    query.hits = 0;
    {
        u8* meshFlag;
        s32 meshCount;
        struct ChallengeCollisionMesh** mesh;
        mesh = state->collision->meshes;
        meshCount = state->meshCount;
        meshFlag = rejected;
        do {
            if (*meshFlag++ == 0) fn_1_4A24(&query, *mesh);
            mesh++;
        } while (--meshCount);
    }
    if (query.hits) {
        PSMTXInverse(query.view, inverse);
        lbl_1_data_224.z = -query.nearest;
        PSMTXMultVec(inverse, &lbl_1_data_224, &hit->position);
        PSMTXTranspose(query.view, inverse);
        PSMTXMultVec(inverse, &query.normal, &hit->normal);
        PSVECNormalize(&hit->normal, &hit->normal);
        return query.hits;
    }
    return 0;
}

// .text:0x00004A24 size:0x3B4
typedef struct ChallengeCollisionVertex {
    Vec position;
    u16 id;
    u8 _padE[2];
} ChallengeCollisionVertex;
struct ChallengeCollisionMesh {
    u8 flags, strip;
    u16 count;
    ChallengeCollisionVertex vertices[1];
};
void fn_1_4A24(ChallengeCollisionQuery* query, struct ChallengeCollisionMesh* mesh) {
#define O_GROUP ((struct ChallengeCollisionMesh*)mesh)
#define O_TRI ((ChallengeCollisionVertex*)mesh)

    Vec tri[3];
    Vec dist[3];
    u32 remainingTriangles;
    u32 didVecPassTriangle;
    u32 isBackwardsTriangle;


    f32 d;
    while (true) {
        bool isList;
        remainingTriangles = O_GROUP->count;
        if (remainingTriangles == 0)
            break;

        isList = O_GROUP->strip;
        O_TRI = O_GROUP->vertices;
        if (!isList) {
            // Three vertices describe one triangle.
            do {
                MTXMultVec(query->view, &O_TRI[0].position, &tri[00]);
                MTXMultVec(query->view, &O_TRI[1].position, &tri[01]);
                MTXMultVec(query->view, &O_TRI[2].position, &tri[02]);
                didVecPassTriangle = tri[00].x * tri[01].y - tri[01].x * tri[00].y >= 0;
                didVecPassTriangle &= tri[01].x * tri[02].y - tri[02].x * tri[01].y >= 0;
                didVecPassTriangle &= tri[02].x * tri[00].y - tri[00].x * tri[02].y >= 0;
                if (didVecPassTriangle) {
                    VECSubtract(&tri[01], &tri[00], &dist[0]);
                    VECSubtract(&tri[02], &tri[01], &dist[1]);
                    VECCrossProduct(&dist[0], &dist[1], &dist[2]);
                    d = -VECDotProduct(&dist[2], &tri[00]) / dist[2].z;
                    if (d >= 0.f && query->nearest > d) {
                        query->nearest = d;

                        query->hits = O_TRI[2].id;
                        query->normal = dist[2];
                    }
                }
                O_TRI += 3;
            } while (--remainingTriangles);
        } else {
            // the first 3 verts describe a triangle, after that each new vert replaces the oldest vert to make a
            // triangle fan
            isBackwardsTriangle = false;
            MTXMultVec(query->view, &O_TRI[0].position, &tri[00]);
            MTXMultVec(query->view, &O_TRI[1].position, &tri[01]);
            O_TRI += 2;
            do {
                MTXMultVec(query->view, &O_TRI->position, &tri[02]);
                dist[0].x = tri[00].x * tri[01].y - tri[01].x * tri[00].y;
                dist[0].y = tri[01].x * tri[02].y - tri[02].x * tri[01].y;
                dist[0].z = tri[02].x * tri[00].y - tri[00].x * tri[02].y;

                if (isBackwardsTriangle) {
                    didVecPassTriangle = dist[0].x <= 0.f & dist[0].y <= 0.f & dist[0].z <= 0.f;
                } else {
                    didVecPassTriangle = dist[0].x >= 0.f & dist[0].y >= 0.f & dist[0].z >= 0.f;
                }

                if (didVecPassTriangle) {
                    VECSubtract(&tri[01], &tri[00], &dist[0]);
                    VECSubtract(&tri[02], &tri[01], &dist[1]);
                    VECCrossProduct(&dist[0], &dist[1], &dist[2]);
                    d = -VECDotProduct(&dist[2], &tri[00]) / dist[2].z;
                    if (d >= 0.f && query->nearest > d) {
                        query->nearest = d;
                        query->hits = O_TRI[0].id;
                        if (!isBackwardsTriangle) {
                            query->normal = dist[2];
                        } else {
                            query->normal.x = -dist[2].x;
                            query->normal.y = -dist[2].y;
                            query->normal.z = -dist[2].z;
                        }

                    }
                }
                tri[00] = tri[01];
                tri[01] = *&tri[02];
                isBackwardsTriangle ^= 1;
                O_TRI++;
            } while (--remainingTriangles);
        }
    }


}
