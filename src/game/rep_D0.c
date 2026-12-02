#include "game/rep_D0.h"
#include <math.h>
#include "header_rep_data.h"
#include "Dolphin/stl.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/rep_1D58.h"

// .text:0x000008D4 size:0x40 mapped:0x8063F968
BALL_COLLISION_TYPE fn_3_8D4(VecSrcDst* inVec, CollisionStruct* outCollision) {
    if (g_UNK_StadiumDetails.pCollisionBoxes != NULL) {
        return didCollideWithBoundingBoxes(inVec, outCollision, g_UNK_StadiumDetails.pCollisionBoxes,
                                           g_UNK_StadiumDetails.numCollisionBoxes);
    }
    return 0;
}

// .text:0x00000914 size:0x158 mapped:0x8063F9A8
BALL_COLLISION_TYPE checkCollision(VecSrcDst* inVec, CollisionStruct* outCollision, int collisionCheckType,
                                   BOOL useBallCoords) {
    VecSrcDst p;
    u32 v;
    BALL_COLLISION_TYPE ret = 0;
    if (collisionCheckType) {
        if (useBallCoords && (g_d_GameSettings.StadiumID == STADIUM_ID_WARIO_PALACE ||
                              g_d_GameSettings.StadiumID == STADIUM_ID_YOHSI_PARK ||
                              g_d_GameSettings.StadiumID == STADIUM_ID_DK_JUNGLE)) {
            memcpy(&p.dst, &g_Ball.AtBat_Contact_BallPos, sizeof(p.dst));
            memcpy(&p.src, &g_Ball.pastCoordinates[4], sizeof(p.src));
            p.src.y *= -1.f;
            p.dst.y *= -1.f;
        } else {
            memcpy(&p, inVec, sizeof(p));
        }
        ret = checkStatiumHazardCollisions(&p, outCollision, &v);
        if (ret) {
            if (collisionCheckType == 2 && (ret & BALL_COLLISION_TYPE_FOUL)) {
                ret = BALL_COLLISION_TYPE_NONE;
            } else {
                processStadiumObjectFunction(g_d_GameSettings.StadiumID, v, ret, outCollision);
                goto done;
            }
        }
    }
    if (collisionCheckType != 3) {
        ret = didCollideWithBoundingBoxes(inVec, outCollision, g_UNK_StadiumDetails.pCollisionBoxes2,
                                          g_UNK_StadiumDetails.numCollisionBoxes2);
    }
done:
    return ret;
}

// .text:0x00000A6C size:0x384 mapped:0x8063FB00
BALL_COLLISION_TYPE checkStatiumHazardCollisions(VecSrcDst* inVec, CollisionStruct* outCollision, u32* v) {
    return;
}

extern Vec lbl_3_data_1F8;
extern Vec lbl_3_data_204;
void makeLookAtMatrix(Mtx view, Vec* eye, Vec* up, Vec* target);

typedef union CollisionAxisBits {
    Vec vector;
    u32 bits[3];
} CollisionAxisBits;

// .text:0x00000DF0 size:0x2F0 mapped:0x8063FE84
BALL_COLLISION_TYPE didCollideWithBoundingBoxes(VecSrcDst* inVec, CollisionStruct* outCollision, CollisionBox* boxes,
                                                s16 boxCount) {
    u8 rejected[256];
    TriangleCollisionStruct query;
    CollisionAxisBits delta[4];
    Mtx inverse;
    s32 meshCount = boxCount;
    s32 count;
    u32 noCandidates;
    AABB_Box* bounds = boxes->boundingBox;
    u8* flag;

    memset(rejected, 1, meshCount);
    count = meshCount;
    flag = rejected;
    noCandidates = 1;
    do {
        PSVECSubtract(&inVec->src, &bounds->a, &delta[0].vector);
        PSVECSubtract(&bounds->b, &inVec->src, &delta[1].vector);
        PSVECSubtract(&inVec->dst, &bounds->a, &delta[2].vector);
        PSVECSubtract(&bounds->b, &inVec->dst, &delta[3].vector);
        if (!(((delta[0].bits[0] & delta[2].bits[0]) | (delta[1].bits[0] & delta[3].bits[0])) & 0x80000000) &&
            !(((delta[0].bits[1] & delta[2].bits[1]) | (delta[1].bits[1] & delta[3].bits[1])) & 0x80000000) &&
            !(((delta[0].bits[2] & delta[2].bits[2]) | (delta[1].bits[2] & delta[3].bits[2])) & 0x80000000)) {
            *flag = 0;
            noCandidates = 0;
        }
        bounds++;
        flag++;
    } while (--count);
    if (noCandidates) return BALL_COLLISION_TYPE_NONE;

    makeLookAtMatrix(query.mtx1, &inVec->src, &lbl_3_data_1F8, &inVec->dst);
    query.collisionDistance = query.distance = dolsqrtf2(PSVECSquareDistance(&inVec->dst, &inVec->src));
    query.collisionType = BALL_COLLISION_TYPE_NONE;
    {
        u8* meshFlag = rejected;
        TriangleGroup** mesh = boxes->meshes;
        do {
            if (*meshFlag++ == 0) checkTriangleCollisions(&query, *mesh);
            mesh++;
        } while (--meshCount);
    }
    if (query.collisionType) {
        PSMTXInverse(query.mtx1, inverse);
        lbl_3_data_204.z = -query.collisionDistance;
        PSMTXMultVec(inverse, &lbl_3_data_204, &outCollision->position);
        PSMTXTranspose(query.mtx1, inverse);
        PSMTXMultVec(inverse, &query.normal, &outCollision->normal);
        PSVECNormalize(&outCollision->normal, &outCollision->normal);
        return query.collisionType;
    }
    return BALL_COLLISION_TYPE_NONE;
}

// .text:0x000010E0 size:0x3C4 mapped:0x80640174
bool checkTriangleCollisions(TriangleCollisionStruct* collisionData, TriangleGroup* _triangleGroup) {
#define O_GROUP ((TriangleGroup*)_triangleGroup)
#define O_TRI ((CollisionTriangle*)_triangleGroup)

    Vec tri[3];
    Vec dist[3];
    u32 remainingTriangles;
    u32 didVecPassTriangle;
    u32 isBackwardsTriangle;

    bool ret = false;
    f32 d;
    while (true) {
        bool isList;
        remainingTriangles = O_GROUP->count;
        if (remainingTriangles == 0)
            break;

        isList = O_GROUP->isTriangleList;
        // this should be reassigned to r24? but they're different types?
        // i hope it's not a union
        O_TRI = O_GROUP->tris;
        if (!isList) {
            // grou of 3 verts to make up a triangle
            do {
                MTXMultVec(collisionData->mtx1, &O_TRI[0].trianglePoint, &tri[00]);
                MTXMultVec(collisionData->mtx1, &O_TRI[1].trianglePoint, &tri[01]);
                MTXMultVec(collisionData->mtx1, &O_TRI[2].trianglePoint, &tri[02]);
                didVecPassTriangle = tri[00].x * tri[01].y - tri[01].x * tri[00].y >= 0;
                didVecPassTriangle &= tri[01].x * tri[02].y - tri[02].x * tri[01].y >= 0;
                didVecPassTriangle &= tri[02].x * tri[00].y - tri[00].x * tri[02].y >= 0;
                if (didVecPassTriangle) {
                    VECSubtract(&tri[01], &tri[00], &dist[0]);
                    VECSubtract(&tri[02], &tri[01], &dist[1]);
                    VECCrossProduct(&dist[0], &dist[1], &dist[2]);
                    d = -VECDotProduct(&dist[2], &tri[00]) / dist[2].z;
                    if (d >= 0.f && collisionData->collisionDistance > d) {
                        collisionData->collisionDistance = d;
                        ret = true;
                        collisionData->collisionType = O_TRI[2].collisionType;
                        collisionData->normal = dist[2];
                    }
                }
                O_TRI += 3;
            } while (--remainingTriangles);
        } else {
            // the first 3 verts describe a triangle, after that each new vert replaces the oldest vert to make a
            // triangle fan
            isBackwardsTriangle = false;
            MTXMultVec(collisionData->mtx1, &O_TRI[0].trianglePoint, &tri[00]);
            MTXMultVec(collisionData->mtx1, &O_TRI[1].trianglePoint, &tri[01]);
            O_TRI += 2;
            do {
                MTXMultVec(collisionData->mtx1, &O_TRI->trianglePoint, &tri[02]);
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
                    if (d >= 0.f && collisionData->collisionDistance > d) {
                        collisionData->collisionDistance = d;
                        collisionData->collisionType = O_TRI[0].collisionType;
                        if (!isBackwardsTriangle) {
                            collisionData->normal = dist[2];
                        } else {
                            collisionData->normal.x = -dist[2].x;
                            collisionData->normal.y = -dist[2].y;
                            collisionData->normal.z = -dist[2].z;
                        }
                        ret = true;
                    }
                }
                tri[00] = tri[01];
                tri[01] = *&tri[02];
                isBackwardsTriangle ^= 1;
                O_TRI++;
            } while (--remainingTriangles);
        }
    }

    return ret;
}
