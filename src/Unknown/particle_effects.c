#include "Unknown/particle_effects.h"
#include "Dolphin/mtx.h"
#include <string.h>
#include "Dolphin/GX/GXTexture.h"
#include "Dolphin/GX/GXTev.h"
#include "Dolphin/GX/GXPixel.h"
#include <math.h>
#include "Unknown/File_0x800b0a14.h"

extern struct {
    /*0x00*/ Mtx mtx;
    /*0x30*/ u8 _30[0x38];
} graphicRelatedStructMaybe;

extern Vec lbl_80180010[4];

extern f32 maybeCosineArray[];
extern Mtx lbl_8017FFE0;
extern Vec lbl_80180010[4];
extern u8 lbl_803CBC84[8];
extern void* lbl_803CBC74;
extern u8 lbl_8017EC00[];
extern u8 lbl_80366158[];
extern char lbl_800E688C[];
extern f32 lbl_803CC5F0;
extern f32 lbl_803CC5F4;
extern f32 lbl_803CC650;
extern s32 lbl_803CB800;
extern s32 lbl_803CB808;
extern f32 lbl_803CB7FC;
extern s32 lbl_803CB7F8;
extern f32 lbl_803CB804;
extern f32 lbl_803CB80C;
f32 fn_800335BC(s32 angle);
f32 fn_800335EC(s32 angle);
void* fn_80031F34(void* head, s32 count);
void fn_80030D88(s32 arg0, s32 arg1, u8* arg2, u8 id);
void fn_800332B8(Vec* in, Vec* out, f32 lo1, f32 hi1, f32 lo2, f32 hi2);
void fn_800118AC(void* a, void* b);
void fn_800C07BC(void* base, void* scratch, int count, int size, s32 (*cmp)(const f32*, const f32*));
void* _OSAllocFromHeap(s32 alignment, s32 size);
void fn_800ACFB0(void* block);
void OSReport(const char* message, ...);
s32 fn_80032038(const f32* a, const f32* b);
BOOL fn_8002AC68(u8* group, u8* item);
BOOL fn_8002A85C(u8* group, u8* item);
BOOL fn_8002F9FC(u8* group);
BOOL fn_8002E828(u8* group);
BOOL fn_80027968(u8* group);
BOOL maybeTexOrSpriteRelated(u8* group);
extern u8 g_d_GameSettings[];
extern f32 lbl_803CC658;
extern f32 lbl_803CC628;
extern f64 lbl_803CC660;
extern f32 lbl_800F78C0[];
extern u32 lbl_800E685C[];
extern u8 lbl_800E67C0[];
extern u8 lbl_800E67F0[];
extern f32 lbl_803CC624;
extern f32 lbl_803CC608;
extern u8 inputParams[];
extern u8 lbl_80367318[];
extern u8 lbl_803C5090[0x20];
extern s32 lbl_803CBC70;
extern f32 lbl_803CC608;
void characterLightingRelated(void* input, void* output);
extern void* lbl_803CBC80;
extern u8 startOfMinigamePtrStruct[];
extern u8 lbl_801F8040[];
extern u8 lbl_803CBC78;
extern u32 lbl_803CBC7C;
extern u8 lbl_800F7840[];
extern f64 lbl_803CC6E0;
extern f64 pi;
void SetFogNone(void);
u32 returnsCurrentMode(void);
void* returnFloatFromModeIndex(int mode);
extern f32 lbl_803CC6D0;
extern f32 lbl_803CC6D4;
BOOL fn_800328E0(u8* group);
extern u32 lbl_800F787C[];
extern u32 lbl_803CBD0C;
extern f32 lbl_803CC614;
void fn_8002A1CC();
BOOL fn_8002E3DC(u8* group);
void fn_800317C4(void* group, Vec* pos, u8* cfg);
BOOL fn_80031034(u8* group);
void fn_800297F0();
void fn_8002BC84(void* group, Vec* pos, Vec* dir, u8* cfg);
BOOL fn_80028F48(u8* group);
extern u8 lbl_800F7860[];
#include "Dolphin/GX/GXFifo.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXLight.h"
#include "Dolphin/GX/GXTransform.h"
#include "HugeAnimStruct.h"
void fn_80027300(u8* group, s32 a0, s32 a1, u8* cfg, f32 scale);
BOOL fn_80026E58(u8* group);
extern u8 lbl_800E6778[];
extern f32 lbl_803CC654;
extern f32 lbl_803CC60C;
extern f32 lbl_803CC618;
extern f32 lbl_803CC61C;
extern f32 lbl_803CC600;
void fn_80030720(void* group, s32 a0, s32 a1, u8* cfg);
void fn_8002FDB8(void* group, Vec* pos, Vec* dir, Vec* vel, u8* cfg);
BOOL fn_8002ECA0(u8* group);

typedef union FireworkWord {
    u16 raw;
    struct {
        u16 half : 15;
        u16 low : 1;
    } b;
} FireworkWord;

typedef union FireworkHeader {
    u16 raw;
    struct {
        u16 hasZ : 1;
        u16 count : 15;
    } b;
} FireworkHeader;

typedef struct FireworkPoint {
    FireworkWord color;
    FireworkWord x;
    FireworkWord y;
    FireworkWord z;
} FireworkPoint;

#define NIBBLES_TO_BYTES(c) \
    (((c) & 0xF) | (((c) & 0xF) << 4) | (((c) & 0xF0) << 4) | (((c) & 0xF0) << 8) | (((c) & 0xF00) << 8) | \
     (((c) & 0xF00) << 12) | (((c) & 0xF000) << 12) | (((c) & 0xF000) << 16))

typedef struct ParticleGfx {
    /*0x0000*/ f32 widths[18];
    /*0x0048*/ u32 colors[18];
    /*0x0090*/ Vec pts[16];
    /*0x0150*/ u8 _0150[0x18];
    /*0x0168*/ f32 cosTable[0x401];
    /*0x116C*/ u8 _116C[0x1378 - 0x116C];
    /*0x1378*/ Mtx viewA;
    /*0x13A8*/ u8 _13A8[0x38];
    /*0x13E0*/ Mtx viewB;
    /*0x1410*/ Vec quad[4];
} ParticleGfx;

typedef struct ParticleBox {
    Vec min;
    Vec max;
} ParticleBox;

typedef struct ParticleSortEntry {
    u8* node;
    f32 z;
} ParticleSortEntry;

BOOL maybeTexOrSpriteRelated(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    ParticleGfx* gfx = (ParticleGfx*)lbl_8017EC00;
    Vec* quad;
    u8* node;
    u8** link;
    u8* removedHead;
    u8* removedTail;
    u8* base;
    u8* tex;
    u8* tail;
    s32 alive = 0;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    s32 idx;
    s32 c;

    count = *(u16*)(group + 0x14) & 0xFFF;
    node = *(u8**)(group + 0xC);
    i = 0;
    if (count != 0) {
        u8* buf = _OSAllocFromHeap(0x20, count * 16);
        u8* cursor = buf;
        u8* p;
        Vec tmp;

        while (node != NULL) {
            if (i >= count) {
                OSReport(lbl_800E688C);
                break;
            }
            *(u8**)cursor = node;
            PSMTXMultVec(gfx->viewB, (Vec*)(node + 0x4), &tmp);
            *(f32*)(cursor + 0x4) = tmp.z;
            cursor += 0x8;
            i++;
            node = *(u8**)node;
        }
        fn_800C07BC(buf, buf + count * 8, count, 8, fn_80032038);
        node = *(u8**)buf;

        p = buf;
        while (--count != 0) {
            *(u8**)(*(u8**)p) = *(u8**)(p + 0x8);
            p += 0x8;
        }
        *(u8**)(*(u8**)p) = NULL;
        fn_800ACFB0(buf);
    }
    *(u8**)(group + 0xC) = node;
    link = (u8**)(group + 0xC);
    removedTail = NULL;
    removedHead = NULL;
    GXSetZMode(1, 3, 0);
    GXSetBlendMode(1, 4, 6, 0);
    quad = gfx->quad;

    do {
        if (*(s16*)(node + 0x4A) != 0) {
            quad[0].z = 0.0f;
            quad[1].z = 0.0f;
            quad[2].z = 0.0f;
            quad[0].x = 0.5f * -*(f32*)(node + 0x38);
            quad[0].y = 0.5f * -*(f32*)(node + 0x3C);
            quad[1].x = 0.5f * *(f32*)(node + 0x38);
            quad[1].y = 0.5f * -*(f32*)(node + 0x3C);
            quad[2].x = 0.5f * *(f32*)(node + 0x38);
            quad[2].y = 0.5f * *(f32*)(node + 0x3C);
            quad[3].x = 0.5f * -*(f32*)(node + 0x38);
            quad[3].y = 0.5f * *(f32*)(node + 0x3C);
            quad[3].z = 0.0f;
            for (i = 0; i < 4; i++) {
                PSMTXMultVec(gfx->viewA, &quad[i], &quad[i]);
            }

            base = *(u8**)(group + 0x10);
            idx = node[0x4D];
            if (base == NULL) {
                GXSetTevOrder(0, 0, 0, 4);
            } else {
                GXSetTevOrder(0, 0, 1, 4);
                tex = base + (*(u16*)((u8*)(base + idx * 0x20) + 0x20)) * 0x20 + 0x4;
                if (*(void**)(tex + 0x4) != NULL) {
                    GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                    GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                    GXLoadTlut(&tlutObj, 0);
                } else {
                    GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
                }
                GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
                GXLoadTexObj(&texObj, 1);
            }

            GXBegin(0x80, 0, 4);
            for (k = 0; k < 4; k++) {
                u16* uv = (u16*)(lbl_800F7860 + (node[0x4E] + k) * 4);

                GXWGFifo.f32 = *(f32*)(node + 0x4) + quad[k].x;
                GXWGFifo.f32 = *(f32*)(node + 0x8) + quad[k].y;
                GXWGFifo.f32 = *(f32*)(node + 0xC) + quad[k].z;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = (f32)uv[0];
                GXWGFifo.f32 = (f32)uv[1];
            }

            *(f32*)(node + 0x38) = *(f32*)(node + 0x38) + *(f32*)(node + 0x50);
            *(f32*)(node + 0x3C) = *(f32*)(node + 0x38);
            c = node[0x43] + *(s32*)(node + 0x54);
            if (c > 0xFF) {
                c = 0xFF;
            } else if (c < 0) {
                c = 0;
            }
            node[0x43] = c;
            *(f32*)(node + 0x4) = *(f32*)(node + 0x4) + *(f32*)(node + 0x10);
            *(f32*)(node + 0x8) = *(f32*)(node + 0x8) - *(f32*)(node + 0x14);
            *(f32*)(node + 0xC) = *(f32*)(node + 0xC) + *(f32*)(node + 0x18);
            *(f32*)(node + 0x10) = *(f32*)(node + 0x10) + *(f32*)(node + 0x1C);
            *(f32*)(node + 0x14) = *(f32*)(node + 0x14) + *(f32*)(node + 0x20);
            *(f32*)(node + 0x18) = *(f32*)(node + 0x18) + *(f32*)(node + 0x24);
            *(s16*)(node + 0x4A) -= 1;
            if (*(s16*)(node + 0x4A) == 0) {
                *link = *(u8**)node;
                if (removedTail != NULL) {
                    *(u8**)removedTail = node;
                } else {
                    removedHead = node;
                }
                removedTail = node;
                *(u8**)node = NULL;
                ((ParticleGroup*)group)->count -= 1;
            } else {
                link = (u8**)node;
                alive++;
            }
        }
    } while ((node = *link) != NULL);

    if (removedHead != NULL) {
        node = removedHead;
        do {
            node[0x4C] = 0;
            *(s16*)(node + 0x48) = 0;
            node = *(u8**)node;
        } while (node != NULL);
        tail = removedHead;
        while (tail != NULL && *(u8**)tail != NULL) {
            tail = *(u8**)tail;
        }
        if (tail != NULL) {
            *(void**)tail = lbl_803CBC74;
            lbl_803CBC74 = removedHead;
        }
    }
    return alive == 0;
}


static inline ParticleGroup* findGroupAfter(ParticleGroup* g, u8 id) {
    if (g == NULL) {
        g = (ParticleGroup*)lbl_803CBC84;
    }
    while ((g = g->next) != NULL) {
        if (g->type == id) {
            break;
        }
    }
    return g;
}

static inline ParticleGroup* linkNewGroup(ParticleGroup* g, BOOL (*update)(u8*), u8 type, u8 priority) {
    ParticleGroup* prev;
    ParticleGroup* succ;

    if (g == NULL) {
        return NULL;
    }
    lbl_803CBC80 = ((ParticleGroup*)lbl_803CBC80)->next;
    g->update = update;
    g->priority = priority;
    g->type = type;
    g->active = TRUE;
    g->kind = 0;
    g->next = NULL;
    g->prev = NULL;

    prev = (ParticleGroup*)lbl_803CBC84;
    while ((succ = prev->next) != NULL && succ->priority < g->priority) {
        prev = succ;
    }
    g->next = succ;
    if (g->next != NULL) {
        g->next->prev = g;
    }
    g->prev = prev;
    prev->next = g;
    return g;
}

static inline void initSparkNodes(ParticleGroup* g, ParticleSpawnParams* src) {
    ParticleNode* node;

    g->texture = src->texture;
    node = g->nodes;
    do {
        node->texIndex = src->texIndex;
        node->life = src->life;
        node->delay = 0;
        node->vel.x = src->vel.x * src->velScale;
        node->vel.y = src->vel.y * src->velScale;
        node->vel.z = src->vel.z * src->velScale;
        node->acc.x = src->acc.x * src->accScale;
        node->acc.y = src->acc.y * src->accScale;
        node->acc.z = src->acc.z * src->accScale;
        node->sizeX = node->sizeY = src->sizeStart;
        node->colorR = src->color[0];
        node->colorG = src->color[1];
        node->colorB = src->color[2];
        node->alpha = src->alphaStart;
        memcpy(&node->pos, &src->pos, sizeof(Vec));
        node->sizeStep = (src->sizeEnd - src->sizeStart) / (f32)src->life;
        node->alphaStep = (src->alphaEnd - src->alphaStart) / src->life;
    } while ((node = node->next) != NULL);
}

void fn_80026998(ParticleSpawnParams* src) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    if (src != NULL) {
        found = findGroupAfter(NULL, 0xF);
        if (found != NULL) {
            g = fn_800337CC(&tmp, src->count, TRUE);
            if (g != NULL) {
                initSparkNodes(g, src);
                tail = found->nodes;
                if (tail != NULL) {
                    while (tail->next != NULL) {
                        tail = tail->next;
                    }
                    tail->next = g->nodes;
                } else {
                    found->nodes = g->nodes;
                }
                found->count += g->count;
            }
        } else {
            g = fn_800337CC(lbl_803CBC80, src->count, TRUE);
            g = linkNewGroup(g, maybeTexOrSpriteRelated, 0xF, 0x80);
            if (g != NULL) {
                initSparkNodes(g, src);
            }
        }
    }
}

BOOL fn_80026E58(u8* group) {
    Mtx ident = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};
    GXTexObj texObj;
    Vec eye;
    Vec tgt;
    GXTlutObj tlutObj;
    u8* node;
    u8* base;
    u8* tex;
    u8* paused;
    s32 dead = 0;
    s32 idx;
    s32 alpha;
    f32 size;

    node = *(u8**)(group + 0xC);
    if (*(f32*)(group + 0x1C) > 0.0f) {
        GXLoadPosMtxImm(ident, 0);
        GXSetZMode(1, 7, 0);
        GXSetBlendMode(1, 4, 1, 0);
        base = *(u8**)(group + 0x10);
        idx = *(s16*)(group + 0x20);
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + (*(u16*)((u8*)(base + idx * 0x20) + 0x20)) * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }

        tgt.x = (*(Vec**)(group + 0x18))->x;
        tgt.y = (*(Vec**)(group + 0x18))->y;
        tgt.z = (*(Vec**)(group + 0x18))->z;
        paused = lbl_80366158;
        do {
            if (*(s16*)(node + 0x24) > 0) {
                *(s16*)(node + 0x24) -= (paused[0x28] == 0);
                continue;
            }
            if (*(s16*)(node + 0x20) > 0) {
                if (paused[0x28] == 0) {
                    *(f32*)(node + 0x10) = *(f32*)(node + 0x10) + *(f32*)(node + 0x14);
                    PSVECSubtract((Vec*)(node + 0x4), &tgt, &eye);
                    PSVECScale(&eye, *(f32*)(node + 0x10), &eye);
                    PSVECAdd(&tgt, &eye, (Vec*)(node + 0x4));
                }
                PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &eye);
                if (*(s16*)(node + 0x20) > *(s16*)(node + 0x22) - *(s16*)(node + 0x26)) {
                    alpha = node[0x2A] * (*(s16*)(node + 0x22) - *(s16*)(node + 0x20)) / *(s16*)(node + 0x26);
                } else if (*(s16*)(node + 0x28) != 0) {
                    alpha = node[0x2A] * *(s16*)(node + 0x20) / *(s16*)(node + 0x28);
                } else {
                    alpha = node[0x2A];
                }
                if (alpha > node[0x2A]) {
                    alpha = node[0x2A];
                }
                node[0x1F] = (s32)((f32)alpha * *(f32*)(group + 0x1C));
                GXBegin(0x80, 0, 4);
                size = *(f32*)(node + 0x18);
                GXWGFifo.f32 = eye.x - size;
                GXWGFifo.f32 = eye.y - size;
                GXWGFifo.f32 = eye.z;
                GXWGFifo.u32 = *(u32*)(node + 0x1C);
                GXWGFifo.f32 = 0.0f;
                GXWGFifo.f32 = 0.0f;
                size = *(f32*)(node + 0x18);
                GXWGFifo.f32 = eye.x - size;
                GXWGFifo.f32 = eye.y + size;
                GXWGFifo.f32 = eye.z;
                GXWGFifo.u32 = *(u32*)(node + 0x1C);
                GXWGFifo.f32 = 0.0f;
                GXWGFifo.f32 = 1.0f;
                size = *(f32*)(node + 0x18);
                GXWGFifo.f32 = eye.x + size;
                GXWGFifo.f32 = eye.y + size;
                GXWGFifo.f32 = eye.z;
                GXWGFifo.u32 = *(u32*)(node + 0x1C);
                GXWGFifo.f32 = 1.0f;
                GXWGFifo.f32 = 1.0f;
                size = *(f32*)(node + 0x18);
                GXWGFifo.f32 = eye.x + size;
                GXWGFifo.f32 = eye.y - size;
                GXWGFifo.f32 = eye.z;
                GXWGFifo.u32 = *(u32*)(node + 0x1C);
                GXWGFifo.f32 = 1.0f;
                GXWGFifo.f32 = 0.0f;
                *(s16*)(node + 0x20) -= (paused[0x28] == 0);
            } else {
                dead++;
            }
        } while ((node = *(u8**)node) != NULL);
        GXLoadPosMtxImm(lbl_8017FFE0, 0);
    }
    return dead == (*(u16*)(group + 0x14) & 0xFFF) || *(f32*)(group + 0x1C) == 0.0f;
}

#pragma dont_inline on
void fn_80027300(u8* group, s32 a0, s32 a1, u8* cfg, f32 scale) {
    Vec* origin = (Vec*)a0;
    u8* node;
    f32 radius = (f32)*(u32*)(cfg + 0x8);
    f32 spread = (f32)*(u32*)(cfg + 0xC);
    s32 randomA;
    s32 randomB;
    s32 randomC;

    *(u32*)(group + 0x10) = *(u32*)cfg;
    *(f32*)(group + 0x1C) = lbl_803CC608;
    *(s16*)(group + 0x20) = (s16)*(u32*)(cfg + 0x4);
    *(s32*)(group + 0x18) = a1;

    node = *(u8**)(group + 0xC);
    while (node != NULL) {
        Vec* vel = (Vec*)(node + 0x4);

        PSVECScale(vel, scale, vel);
        PSVECAdd(origin, vel, vel);
        randomA = rand();
        *(f32*)(node + 0x10) = (f32)(randomA - 0x3FFF) * radius / lbl_803CC614;
        randomB = rand();
        *(f32*)(node + 0x14) = (f32)(randomB - 0x3FFF) * spread / lbl_803CC614;
        *(f32*)(node + 0x18) = lbl_803CC650;
        *(s32*)(node + 0x1C) = *(s32*)(cfg + 0x3C);
        randomC = rand();
        *(s16*)(node + 0x20) = (s16)(*(s32*)(cfg + 0x10) + (randomC % 0x7FFF));
        *(s16*)(node + 0x22) = *(s16*)(node + 0x20);
        node[0x2A] = (u8)*(u32*)(cfg + 0x30);
        *(s16*)(node + 0x26) = (s16)*(u32*)(cfg + 0x34);
        *(s16*)(node + 0x28) = (s16)*(u32*)(cfg + 0x38);
        *(s32*)(node + 0x1C) = *(s32*)(cfg + 0x3C);
        node = *(u8**)node;
    }
}
#pragma dont_inline reset

void fn_80027674(f32 scale, s32 arg0, s32 arg1, u8* arg2, u8 id) {
    u8* node = (u8*)lbl_803CBC84;
    u8* temp = NULL;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* tail;
    s32 taken = 0;
    s32 remaining;
    u8 tempHeader[0x60];

    node = *(u8**)(node + 0x4);
    while (node != NULL && (node[0x17] & 0x7F) != id) {
        node = *(u8**)(node + 0x4);
    }

    remaining = *(s32*)(arg2 + 0x8);
    list = (u8*)lbl_803CBC74;
    if (node != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining == 0) {
            temp = tempHeader;
            *(u16*)(temp + 0x14) = taken & 0xFFF;
            if (taken != 0) {
                *(void**)(temp + 0xC) = lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(temp + 0xC) = NULL;
            }
            fn_80027300(temp, arg0, arg1, arg2, scale);
            tail = *(u8**)(node + 0xC);
            while (*(void**)tail != NULL) {
                tail = *(u8**)tail;
            }
            *(void**)tail = *(void**)(temp + 0xC);
            *(u16*)(node + 0x14) = (*(u16*)(node + 0x14) & 0xF000) |
                                   (((*(u16*)(node + 0x14) & 0xFFF) + (*(u16*)(temp + 0x14) & 0xFFF)) & 0xFFF);
        }
    } else {
        u8* group = (u8*)lbl_803CBC80;
        s32 i = 0;

        list = (u8*)lbl_803CBC74;
        lastTaken = NULL;
        remaining = *(s32*)(arg2 + 0x8);
        if (group != NULL) {
            while (list != NULL && remaining != 0) {
                lastTaken = list;
                list = *(u8**)list;
                i++;
                remaining--;
            }
            if (remaining == 0) {
                *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (i & 0xFFF);
                if (i != 0) {
                    *(void**)(group + 0xC) = lbl_803CBC74;
                    lbl_803CBC74 = list;
                    if (lastTaken != NULL) {
                        *(void**)lastTaken = NULL;
                    }
                } else {
                    *(void**)(group + 0xC) = NULL;
                }
            } else {
                group = NULL;
            }
        }
        if (group != NULL) {
            lbl_803CBC80 = *(void**)(group + 0x4);
            *(void**)(group + 0x8) = (void*)fn_80026E58;
            group[0x16] = 0x80;
            group[0x17] = (group[0x17] & ~0x7F) | id;
            group[0x17] |= 0x80;
            group[0x14] = (group[0x14] & ~0xF0) | (1 << 4);
            *(void**)(group + 0x4) = NULL;
            *(void**)(group + 0x0) = NULL;

            prev = (u8*)&lbl_803CBC84;
            while (1) {
                u8* succ = *(u8**)(prev + 0x4);

                if (succ == NULL || succ[0x16] >= group[0x16]) {
                    break;
                }
                prev = succ;
            }
            {
                u8* succ = *(u8**)(prev + 0x4);

                *(void**)(group + 0x4) = succ;
                if (succ != NULL) {
                    *(void**)succ = group;
                }
                *(void**)group = prev;
                *(void**)(prev + 0x4) = group;
            }
            fn_80027300(group, arg0, arg1, arg2, scale);
        }
    }
}

void* fn_80027918(u8 id, f32 value) {
    ParticleGroup* g = NULL;

    while ((g = findGroupAfter(g, id)) != NULL) {
        g->_1C = value;
    }
    return g;
}

BOOL fn_80027968(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    Mtx ident = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};
    ParticleGfx* gfx = (ParticleGfx*)lbl_8017EC00;
    u8* node;
    u8* base;
    u8* tex;
    u8* cur;
    u8* anim;
    Vec eye;
    Vec tmp;
    union {
        u32 word;
        u8 b[4];
    } color;
    s32 alive = 0;
    s32 i = 0;
    s32 step = 0;
    s32 idx;
    s32 n;
    s32 j;
    s32 k;
    s32 nBoxes;
    BOOL horizontal;
    f32 half;
    f32 hw;
    f32* widths;
    u32* colors;
    Vec* pts;
    Vec* dp;
    f32* dw;
    u32* dc;

    node = *(u8**)(group + 0xC);
    if (*(u32*)(group + 0x48) != 0) {
        if (group[0x4D]-- == 0) {
            group[0x4D] = group[0x4C];
            step = 1;
            group[0x4F] = (group[0x4F] + 1) % group[0x4E];
        }
    }
    GXSetCullMode(0);
    GXLoadPosMtxImm(ident, 0);
    GXSetCurrentMtx(0);
    GXSetZMode(1, 3, 0);
    GXSetBlendMode(1, 4, 1, 0);
    GXSetTevOrder(0, 0, 1, 4);

    base = *(u8**)(group + 0x10);
    if (base != NULL) {
        idx = *(u16*)(node + 0x54);
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + (*(u16*)((u8*)(base + idx * 0x20) + 0x20)) * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }
    }

    do {
        if (*(s16*)(node + 0x50) > 0) {
            if (lbl_80366158[0x28] == 0) {
                PSVECScale((Vec*)(node + 0x40), *(f32*)(node + 0x38), &tmp);
                PSVECAdd((Vec*)(node + 0x40), &tmp, (Vec*)(node + 0x40));
                *(f32*)(node + 0x44) = *(f32*)(node + 0x44) + *(f32*)(node + 0x4C);
            }
            PSMTXMultVec(gfx->viewB, (Vec*)(node + 0x40), &eye);
            eye.x -= gfx->viewB[0][3];
            eye.y -= gfx->viewB[1][3];
            eye.z -= gfx->viewB[2][3];
            horizontal = fabs(eye.x) < fabs(eye.y);
            half = (f32)*(s16*)(node + 0x52) / 100.0f * 0.5f;
            hw = half * (f32)group[0x54] / 100.0f;
            color.word = *(u32*)(node + 0x3C);
            n = node[0x5B];
            widths = gfx->widths;
            colors = gfx->colors;
            pts = gfx->pts;
            j = n;
            while (j-- != 0) {
                if (j < node[0x5B] && j >= 0) {
                    if (j < 4) {
                        memcpy(&tmp, node + 8 + ((node[0x58] - j + 4) % 4) * 12, 12);
                    } else {
                        s32 q = j - 4;
                        s32 hops = q / 7;
                        s32 m;

                        cur = *(u8**)node;
                        if (q >= 7) {
                            for (m = hops; m != 0; m--) {
                                cur = *(u8**)cur;
                            }
                            q -= hops * 7;
                        }
                        memcpy(&tmp, cur + 8 + ((node[0x59] - q + 7) % 7) * 12, 12);
                    }
                }
                PSMTXMultVec(gfx->viewB, &tmp, pts);
                pts++;
                color.b[3] = node[0x3F] * (node[0x5B] - 1 - j) / node[0x5B];
                *colors++ = color.word;
                *widths++ = hw * (f32)(node[0x5B] - 1 - j) / (f32)node[0x5B];
            }
            PSVECAdd(&tmp, (Vec*)(node + 0x40), &tmp);
            PSMTXMultVec(gfx->viewB, &tmp, &eye);
            dp = gfx->pts;
            dc = gfx->colors;
            dw = gfx->widths;
            GXBegin(0x98, 0, (u16)((node[0x5B] + 1) * 2));
            if (horizontal) {
                for (k = 0; k < node[0x5B]; k++) {
                    GXWGFifo.f32 = dp->x - *dw;
                    GXWGFifo.f32 = dp->y;
                    GXWGFifo.f32 = dp->z;
                    GXWGFifo.u32 = *dc;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = 0.5f;
                    GXWGFifo.f32 = dp->x + *dw;
                    GXWGFifo.f32 = dp->y;
                    GXWGFifo.f32 = dp->z;
                    GXWGFifo.u32 = *dc;
                    GXWGFifo.f32 = 1.0f;
                    GXWGFifo.f32 = 0.5f;
                    dp++;
                    dw++;
                    dc++;
                }
                GXWGFifo.f32 = eye.x - hw;
                GXWGFifo.f32 = eye.y;
                GXWGFifo.f32 = eye.z;
                GXWGFifo.u32 = *(u32*)(node + 0x3C);
                GXWGFifo.f32 = 0.0f;
                GXWGFifo.f32 = 0.5f;
                GXWGFifo.f32 = eye.x + hw;
                GXWGFifo.f32 = eye.y;
                GXWGFifo.f32 = eye.z;
                GXWGFifo.u32 = *(u32*)(node + 0x3C);
                GXWGFifo.f32 = 1.0f;
                GXWGFifo.f32 = 0.5f;
            } else {
                for (k = 0; k < node[0x5B]; k++) {
                    GXWGFifo.f32 = dp->x;
                    GXWGFifo.f32 = dp->y - *dw;
                    GXWGFifo.f32 = dp->z;
                    GXWGFifo.u32 = *dc;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = 0.5f;
                    GXWGFifo.f32 = dp->x;
                    GXWGFifo.f32 = dp->y + *dw;
                    GXWGFifo.f32 = dp->z;
                    GXWGFifo.u32 = *dc;
                    GXWGFifo.f32 = 1.0f;
                    GXWGFifo.f32 = 0.5f;
                    dp++;
                    dw++;
                    dc++;
                }
                GXWGFifo.f32 = eye.x;
                GXWGFifo.f32 = eye.y - hw;
                GXWGFifo.f32 = eye.z;
                GXWGFifo.u32 = *(u32*)(node + 0x3C);
                GXWGFifo.f32 = 0.0f;
                GXWGFifo.f32 = 0.5f;
                GXWGFifo.f32 = eye.x;
                GXWGFifo.f32 = eye.y + hw;
                GXWGFifo.f32 = eye.z;
                GXWGFifo.u32 = *(u32*)(node + 0x3C);
                GXWGFifo.f32 = 1.0f;
                GXWGFifo.f32 = 0.5f;
            }

            half = (f32)*(s16*)(node + 0x52) / 100.0f * 0.5f;
            GXBegin(0x80, 0, 4);
            GXWGFifo.f32 = eye.x - half;
            GXWGFifo.f32 = eye.y - half;
            GXWGFifo.f32 = eye.z;
            GXWGFifo.u32 = *(u32*)(node + 0x3C);
            GXWGFifo.f32 = 0.0f;
            GXWGFifo.f32 = 0.0f;
            GXWGFifo.f32 = eye.x - half;
            GXWGFifo.f32 = eye.y + half;
            GXWGFifo.f32 = eye.z;
            GXWGFifo.u32 = *(u32*)(node + 0x3C);
            GXWGFifo.f32 = 0.0f;
            GXWGFifo.f32 = 1.0f;
            GXWGFifo.f32 = eye.x + half;
            GXWGFifo.f32 = eye.y + half;
            GXWGFifo.f32 = eye.z;
            GXWGFifo.u32 = *(u32*)(node + 0x3C);
            GXWGFifo.f32 = 1.0f;
            GXWGFifo.f32 = 1.0f;
            GXWGFifo.f32 = eye.x + half;
            GXWGFifo.f32 = eye.y - half;
            GXWGFifo.f32 = eye.z;
            GXWGFifo.u32 = *(u32*)(node + 0x3C);
            GXWGFifo.f32 = 1.0f;
            GXWGFifo.f32 = 0.0f;

            if (step != 0 && i % group[0x4E] == group[0x4F] && lbl_80366158[0x28] == 0) {
                ParticleGroup* sub;

                PSVECScale((Vec*)(node + 0x40), -1.0f, &eye);
                color.b[3] = 0;
                color.b[0] = group[0x55] + group[0x56] * node[0x3C] / 255;
                color.b[1] = group[0x55] + group[0x56] * node[0x3D] / 255;
                color.b[2] = group[0x55] + group[0x56] * node[0x3E] / 255;
                anim = *(u8**)(group + 0x48);
                *(u32*)(anim + 0x40) = color.word;
                fn_80030D88((s32)&tmp, (s32)&eye, *(u8**)(group + 0x48), 5);
                sub = findGroupAfter(NULL, 5);
                if (sub != NULL) {
                    sub->_18 = 0;
                }
            }

            if (lbl_80366158[0x28] == 0) {
                nBoxes = *(s32*)(group + 0x50);
                cur = group;
                for (k = 0; k < nBoxes; k++, cur += 0x18) {
                    if (tmp.x >= *(f32*)(cur + 0x18) && tmp.y >= *(f32*)(cur + 0x1C) && tmp.z >= *(f32*)(cur + 0x20) &&
                        tmp.x <= *(f32*)(cur + 0x24) && tmp.y <= *(f32*)(cur + 0x28) && tmp.z <= *(f32*)(cur + 0x2C)) {
                        break;
                    }
                }
                if (k < nBoxes) {
                    *(s16*)(node + 0x50) = 0;
                    goto next;
                }
                node[0x58] = (node[0x58] + 1) % 4;
                if (node[0x57] != 0) {
                    node[0x59] = (node[0x59] + 1) % 7;
                    cur = *(u8**)(node + 4);
                    while (*(u8**)(cur + 4) != node) {
                        memcpy(cur + 8 + node[0x59] * 12, *(u8**)(cur + 4) + 8 + node[0x59] * 12, 12);
                        cur = *(u8**)(cur + 4);
                    }
                    memcpy(cur + 8 + node[0x59] * 12, node + 8 + node[0x58] * 12, 12);
                }
                memcpy(node + 8 + node[0x58] * 12, &tmp, 12);
                if (node[0x5B] < node[0x5A]) {
                    node[0x5B]++;
                }
                {
                    s32 fade = node[0x3F] - group[0x56];

                    if (fade < 0) {
                        fade = 0;
                    }
                    node[0x3F] = fade;
                }
                *(s16*)(node + 0x50) -= 1;
            }
        next:
            alive++;
        }
        i++;
    } while ((node = **(u8***)(node + 4)) != NULL);

    GXLoadPosMtxImm(gfx->viewB, 0);
    GXSetTevOrder(0, 0, 0, 4);
    return alive == 0;
}

void fn_8002852C(void) {
    u8* item = (u8*)currentDrawingItem;
    u8 remaining = item[0x23] - 1;
    u8* out;

    item[0x23] = remaining;
    if (remaining == 0) {
        u8 idx = ((u8*)&g_d_GameSettings)[0x54];

        lbl_803CBC70 = 0;
        characterLightingRelated(&inputParams[idx * 0x2C], lbl_80367318);
        removeCurrentDrawingItem();
    } else {
        item[0x1A] = item[0x1E];
        item[0x1B] = item[0x1F];
        item[0x1C] = item[0x20];
        characterLightingRelated(item + 0x14, lbl_80367318);

        out = lbl_803C5090;
        *(f32*)out = lbl_803CC608;
        *(u16*)(out + 0x14) = 0x1C0;
        out[0x18] = 1;
        out[0x19] = item[0x22];
        out[0x1A] = item[0x1E];
        out[0x1B] = item[0x1F];
        out[0x1C] = item[0x20];
        out[0x1D] = 9;
        out[0x17] = (item[0x21] * item[0x23]) / item[0x24];
    }
}

void fn_80028628(Vec* from, Vec* to, u8* desc, FireworkPoint* ids, u32* colors, u8* desc2, s32 flag) {
    ParticleGroup* g;
    FireworkPoint* rec;
    s32* c = (s32*)desc;
    u8* node;
    u8* cur;
    u8* item;
    Mtx rot;
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec side;
    Vec axis;
    Vec dir;
    Vec fromCopy;
    Quaternion quat;
    f32 speed;
    f32 spread;
    f32 height;
    f32 ratio;
    s32 n;
    s32 v;
    s32 cnt;
    s32 i;

    n = (c[0x24 / 4] + 2) / 7 + 1;
    if (n < 1) {
        n = 1;
    }
    g = fn_800337CC(lbl_803CBC80, ((FireworkHeader*)ids)->b.count * n, TRUE);
    g = linkNewGroup(g, fn_80027968, 4, 0x12);
    if (g != NULL) {
        PSVECSubtract(to, from, &dir);
        speed = (f32)c[2] / 100000.0f;
        spread = (f32)c[5] / 100000.0f;
        height = (f32)c[6] / 100000.0f;
        PSVECNormalize(&dir, &dir);
        memcpy(&side, &dir, sizeof(Vec));
        side.y = 0.0f;
        if (PSVECMag(&side) != 0.0f) {
            PSVECNormalize(&side, &side);
            PSVECCrossProduct(&up, &side, &axis);
            if (PSVECMag(&axis) == 0.0f || axis.y > 0.0f) {
                axis.x = 0.0f;
                axis.y = 1.0f;
                axis.z = 0.0f;
            } else {
                axis.x = 0.0f;
                axis.y = -1.0f;
                axis.z = 0.0f;
            }
            C_QUATRotAxisRad(&quat, &axis, (f32)acos(PSVECDotProduct(&up, &side)));
            PSMTXQuat(rot, &quat);
        } else {
            PSMTXRotRad(rot, 'x', 1.5707964f);
        }

        node = (u8*)g->nodes;
        axis.x = 0.0f;
        axis.y = -1.0f;
        axis.z = 0.0f;
        ratio = (f32)c[3] / 100000.0f / ((f32)c[4] / 100000.0f);
        rec = ids + 1;
        if (flag != 0) {
            if (lbl_803CBC70 != 0) {
                item = (u8*)lbl_803CBC70;
            } else {
                item = (u8*)insertGraphicDrawingFunction(fn_8002852C, 5);
                lbl_803CBC70 = (s32)item;
                *(u16*)(item + 0x14) = 0xC8;
                *(u16*)(item + 0x16) = 0x868;
                *(u16*)(item + 0x18) = 0x592;
                item[0x25] = 1;
            }
            if (colors != NULL) {
                *(u32*)(item + 0x1E) = colors[rec->color.raw];
            } else {
                *(u32*)(item + 0x1E) = NIBBLES_TO_BYTES(rec->color.raw);
            }
            v = item[0x1E] + c[0x44 / 4];
            if (v > 0xFF) {
                v = 0xFF;
            }
            item[0x1E] = v;
            v = item[0x1F] + c[0x44 / 4];
            if (v > 0xFF) {
                v = 0xFF;
            }
            item[0x1F] = v;
            v = item[0x20] + c[0x44 / 4];
            if (v > 0xFF) {
                v = 0xFF;
            }
            item[0x20] = v;
            item[0x21] = c[0x3C / 4];
            item[0x23] = item[0x24] = c[0x40 / 4];
            item[0x22] = 1;
            fn_8003A540(1);
        }
        *(u8*)((u8*)g + 0x54) = c[0x28 / 4];
        g->texture = c[0];
        *(u8**)((u8*)g + 0x48) = desc2;
        *(u8*)((u8*)g + 0x4D) = *(u8*)((u8*)g + 0x4C) = c[0x30 / 4];
        *(u8*)((u8*)g + 0x4E) = c[0x2C / 4];
        *(u8*)((u8*)g + 0x4F) = 0;
        *(u8*)((u8*)g + 0x55) = c[0x34 / 4];
        *(u8*)((u8*)g + 0x56) = c[0x38 / 4];
        spread = -spread;
        while (node != NULL) {
            side.x = ((f32)rec->x.raw - (f32)(s32)ids->x.b.half) / (f32)ids->x.raw;
            side.y = ((f32)rec->y.raw - (f32)(s32)ids->y.b.half) / (f32)ids->y.raw;
            if (((FireworkHeader*)ids)->b.hasZ) {
                side.z = ((f32)rec->z.raw - (f32)(s32)ids->z.b.half) / (f32)ids->z.raw;
            } else {
                side.z = 0.0f;
            }
            PSMTXMultVec(rot, &side, &side);
            *(f32*)(node + 0x40) = -side.x * ratio;
            *(f32*)(node + 0x44) = -side.y * ratio;
            *(f32*)(node + 0x48) = -side.z * ratio;
            fromCopy.x = from->x;
            fromCopy.y = from->y;
            fromCopy.z = from->z;
            *(f32*)(node + 0x38) = spread;
            *(f32*)(node + 0x4C) = height;
            *(s16*)(node + 0x52) = (s32)(100.0f * speed);
            if (colors != NULL) {
                *(u32*)(node + 0x3C) = colors[rec->color.raw];
            } else {
                *(u32*)(node + 0x3C) = NIBBLES_TO_BYTES(rec->color.raw);
            }
            node[0x3F] = c[0x1C / 4];
            node[0x56] = c[0x20 / 4];
            *(u16*)(node + 0x50) = (c[0x1C / 4] + (c[0x20 / 4] - 1)) / c[0x20 / 4];
            cnt = c[0x24 / 4];
            memset(node + 8, 0, 0x30);
            node[0x5A] = cnt;
            node[0x58] = 0;
            node[0x5B] = 0;
            cur = node;
            node[0x57] = (cnt + 2) / 7;
            node[0x59] = 0;
            i = node[0x57];
            while (i-- != 0) {
                *(u8**)(*(u8**)cur + 4) = cur;
                cur = *(u8**)cur;
                memset(cur + 8, 0, 0x54);
            }
            *(u8**)(node + 4) = cur;
            node[0x58] = (node[0x58] + 1) % 4;
            if (node[0x57] != 0) {
                node[0x59] = (node[0x59] + 1) % 7;
                cur = *(u8**)(node + 4);
                while (*(u8**)(cur + 4) != node) {
                    memcpy(cur + 8 + node[0x59] * 12, *(u8**)(cur + 4) + 8 + node[0x59] * 12, 12);
                    cur = *(u8**)(cur + 4);
                }
                memcpy(cur + 8 + node[0x59] * 12, node + 8 + node[0x58] * 12, 12);
            }
            memcpy(node + 8 + node[0x58] * 12, &fromCopy, 12);
            if (node[0x5B] < node[0x5A]) {
                node[0x5B]++;
            }
            *(u16*)(node + 0x54) = c[1];
            node = **(u8***)(node + 4);
            rec++;
        }
        *(s32*)((u8*)g + 0x50) = 2;
        ((f32*)((u8*)g + 0x18))[0] = -92.5f;
        ((f32*)((u8*)g + 0x18))[1] = -36.0f;
        ((f32*)((u8*)g + 0x18))[2] = 53.0f;
        ((f32*)((u8*)g + 0x18))[3] = -47.5f;
        ((f32*)((u8*)g + 0x18))[4] = 0.0f;
        ((f32*)((u8*)g + 0x18))[5] = 118.0f;
        ((f32*)((u8*)g + 0x18))[6] = 29.0f;
        ((f32*)((u8*)g + 0x18))[7] = -36.0f;
        ((f32*)((u8*)g + 0x18))[8] = 66.0f;
        ((f32*)((u8*)g + 0x18))[9] = 83.0f;
        ((f32*)((u8*)g + 0x18))[10] = 0.0f;
        ((f32*)((u8*)g + 0x18))[11] = 122.0f;
    }
}

BOOL fn_80028F48(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    Mtx mtx;
    u8* node;
    u8** link;
    u8* removedHead = NULL;
    u8* removedTail = NULL;
    u8* base = *(u8**)(group + 0x10);
    u8* tex;
    Vec pos;
    f32 angle;
    f32 c;
    f32 s;
    s32 alive = 0;
    s32 k;
    s32 n;
    s32 j;
    s32 prevTex = -1;
    s32 prevBlend = -1;
    s32 prevZ = -1;

    memcpy(mtx, lbl_800E67F0, sizeof(Mtx));
    GXLoadPosMtxImm(mtx, 0);
    GXSetZMode(1, 7, 1);

    link = (u8**)(group + 0xC);
    node = *link;
    while (node != NULL) {
        if (*(s16*)(node + 0x38) > 0) {
            if (lbl_80366158[0x28] == 0) {
                *(s16*)(node + 0x38) -= 1;
            }
        } else if (*(s16*)(node + 0x3A) > 0) {
            if (node[0x3C] != prevTex) {
                prevTex = node[0x3C];
                if (base == NULL) {
                    GXSetTevOrder(0, 0, 0, 4);
                } else {
                    GXSetTevOrder(0, 0, 1, 4);
                    tex = base + (*(u16*)(base + prevTex * 0x20 + 0x20)) * 0x20 + 0x4;
                    if (*(void**)(tex + 0x4) != NULL) {
                        GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                        GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                        GXLoadTlut(&tlutObj, 0);
                    } else {
                        GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
                    }
                    GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
                    GXLoadTexObj(&texObj, 1);
                }
            }
            if (node[0x41] != prevBlend) {
                prevBlend = node[0x41];
                if (prevBlend != 0) {
                    GXSetBlendMode(1, 4, 1, 0);
                } else {
                    GXSetBlendMode(1, 4, 5, 0);
                }
            }
            if (node[0x42] != prevZ) {
                prevZ = node[0x42];
                if (prevZ != 0) {
                    GXSetZMode(1, 3, 0);
                } else {
                    GXSetZMode(1, 7, 0);
                }
            }

            if (lbl_80366158[0x28] == 0) {
                PSVECAdd((Vec*)(node + 0x10), (Vec*)(node + 0x1C), (Vec*)(node + 0x10));
                PSVECAdd((Vec*)(node + 0x4), (Vec*)(node + 0x10), (Vec*)(node + 0x4));
                if (*(f32*)(node + 0x8) < -*(f32*)(node + 0x30)) {
                    *(f32*)(node + 0x8) = -*(f32*)(node + 0x30);
                    *(f32*)(node + 0x14) = *(f32*)(node + 0x14) * lbl_803CC650;
                }
                *(f32*)(node + 0x28) = *(f32*)(node + 0x28) + *(f32*)(node + 0x2C);
                if (*(f32*)(node + 0x28) > lbl_803CC654) {
                    *(f32*)(node + 0x28) = *(f32*)(node + 0x28) - lbl_803CC654;
                }
                if (*(s16*)(node + 0x3A) < node[0x3F]) {
                    node[0x37] = (u8)(node[0x37] + node[0x3E]);
                } else if (node[0x3D] != 0 && node[0x37] < node[0x40]) {
                    s32 a = node[0x37] + node[0x3D];
                    node[0x37] = (u8)(a > node[0x40] ? node[0x40] : a);
                }
            }

            PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &pos);
            angle = *(f32*)(node + 0x28) * lbl_803CC654;
            s = maybeCosineArray[((s32)angle) & 0x7FF];
            c = maybeCosineArray[((s32)angle + 0x600) & 0x7FF];

            GXBegin(0x80, 0, 4);
            GXWGFifo.f32 = pos.x - c * *(f32*)(node + 0x30);
            GXWGFifo.f32 = pos.y - s * *(f32*)(node + 0x30);
            GXWGFifo.f32 = pos.z;
            GXWGFifo.u32 = *(u32*)(node + 0x34);
            GXWGFifo.f32 = lbl_803CC5F4;
            GXWGFifo.f32 = lbl_803CC5F4;
            GXWGFifo.f32 = pos.x + s * *(f32*)(node + 0x30);
            GXWGFifo.f32 = pos.y - c * *(f32*)(node + 0x30);
            GXWGFifo.f32 = pos.z;
            GXWGFifo.u32 = *(u32*)(node + 0x34);
            GXWGFifo.f32 = lbl_803CC608;
            GXWGFifo.f32 = lbl_803CC5F4;
            GXWGFifo.f32 = pos.x + s * *(f32*)(node + 0x30);
            GXWGFifo.f32 = pos.y + c * *(f32*)(node + 0x30);
            GXWGFifo.f32 = pos.z;
            GXWGFifo.u32 = *(u32*)(node + 0x34);
            GXWGFifo.f32 = lbl_803CC608;
            GXWGFifo.f32 = lbl_803CC608;
            GXWGFifo.f32 = pos.x - c * *(f32*)(node + 0x30);
            GXWGFifo.f32 = pos.y + s * *(f32*)(node + 0x30);
            GXWGFifo.f32 = pos.z;
            GXWGFifo.u32 = *(u32*)(node + 0x34);
            GXWGFifo.f32 = lbl_803CC5F4;
            GXWGFifo.f32 = lbl_803CC608;

            if (lbl_80366158[0x28] == 0) {
                *(s16*)(node + 0x3A) -= 1;
            }
            if (*(s16*)(node + 0x3A) == 0) {
                *link = *(u8**)node;
                if (removedTail == NULL) {
                    removedHead = node;
                } else {
                    *(u8**)removedTail = node;
                }
                removedTail = node;
                *(u8**)node = NULL;
                *(u16*)(group + 0x14) -= 1;
            } else {
                link = (u8**)node;
                alive++;
            }
            node = *link;
            continue;
        }
        link = (u8**)node;
        node = *link;
    }

    if (removedHead != NULL) {
        u8* tail = removedHead;
        while (*(u8**)tail != NULL) {
            tail = *(u8**)tail;
        }
        *(void**)tail = lbl_803CBC74;
        lbl_803CBC74 = removedHead;
    }

    GXLoadPosMtxImm(lbl_8017FFE0, 0);
    return alive == 0;
}

void fn_8002955C(Vec* pos, s32 arg, u8* cfg) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, 0xC);
    if (found != NULL) {
        g = fn_800337CC(&tmp, *(s32*)(cfg + 0x8), TRUE);
        if (g != NULL) {
            fn_800297F0(g, pos, arg, cfg);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, *(s32*)(cfg + 0x8), TRUE);
        g = linkNewGroup(g, fn_80028F48, 0xC, 0x80);
        if (g != NULL) {
            fn_800297F0(g, pos, arg, cfg);
        }
    }
}

void fn_800297F0(void* group, Vec* origin, Vec* vel, u8* cfg) {
    u8* g = (u8*)group;
    u8* node;
    u32* c = (u32*)cfg;
    f32 invRange = lbl_803CC614;
    f32 lo1 = (f32)c[0x1C / 4] / invRange;
    f32 hi1 = (f32)c[0x20 / 4] / invRange;
    f32 lo2 = (f32)c[0x14 / 4] / invRange;
    f32 hi2 = (f32)c[0x18 / 4] / invRange;
    f32 lo3 = (f32)c[0x24 / 4] / invRange;
    f32 hi3 = (f32)c[0x28 / 4] / invRange;
    f32 spanA = hi1 - lo1;
    f32 spanB = hi2 - lo2;
    f32 spanC = hi3 - lo3;
    f32 spread = lbl_803CC60C;
    s32 countCfg = (s32)c[0x38 / 4];
    s32 idx = 0;
    s32 randRange;
    f32 r;

    *(u32*)(g + 0x10) = c[0];
    node = *(u8**)(g + 0xC);
    randRange = (s32)c[0x10 / 4] - (s32)c[0xC / 4];
    while (node != NULL) {
        node[0x3C] = (u8)c[0x4 / 4];
        *(s16*)(node + 0x38) = 0;
        *(s16*)(node + 0x3A) = (s16)(c[0xC / 4] + (u32)(rand() * randRange / 0x7FFF));
        r = (f32)rand() / lbl_803CC61C;
        *(f32*)(node + 0x30) = lo2 + spanB * r;
        *(f32*)(node + 0x4) = origin->x;
        *(f32*)(node + 0x8) = origin->y - *(f32*)(node + 0x30) * lbl_803CC5F0;
        *(f32*)(node + 0xC) = origin->z;
        r = (f32)rand() / lbl_803CC61C;
        *(f32*)(node + 0x10) = (lo1 + spanA * r) * lbl_803CC60C;
        *(s16*)(node + 0x1C) = 0;
        r = (f32)rand() / lbl_803CC61C;
        *(f32*)(node + 0x14) = lo3 + spanC * r;
        *(s32*)(node + 0x18) = 0;
        *(f32*)(node + 0x2C) = spread;
        *(f32*)(node + 0x28) = spread;
        node[0x40] = (u8)c[0x30 / 4];
        *(s32*)(node + 0x34) = (s32)c[0x30 / 4];
        node[0x41] = (u8)c[0x34 / 4];
        node[0x42] = (u8)c[0x38 / 4];
        node[0x43] = (u8)countCfg;
        idx++;
        node = *(u8**)node;
    }
    (void)vel;
}

BOOL fn_80029CC8(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    Mtx mtx;
    Vec origin;
    Vec vel;
    Vec corner[4];
    u8* node;
    u8* base = *(u8**)(group + 0x10);
    u8* tex;
    s32 remaining = *(u16*)(group + 0x14) & 0xFFF;
    s32 k;
    s32 n;
    s32 j;
    f32 w;
    f32 h;

    memcpy(mtx, lbl_800E67C0, sizeof(Mtx));
    GXLoadPosMtxImm(mtx, 0);
    GXSetZMode(1, 7, 1);
    GXSetBlendMode(1, 4, 1, 0);
    PSMTXMultVec(lbl_8017FFE0, (Vec*)(group + 0x18), &origin);

    node = *(u8**)(group + 0xC);
    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + (*(u16*)(base + node[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    while (node != NULL) {
        if (*(s16*)(node + 0x48) > 0) {
            *(s16*)(node + 0x48) -= 1;
        } else if (*(s16*)(node + 0x4A) != 0) {
            PSVECAdd((Vec*)(node + 0x10), (Vec*)(node + 0x1C), (Vec*)(node + 0x10));
            PSVECAdd((Vec*)(node + 0x4), (Vec*)(node + 0x10), (Vec*)(node + 0x4));
            node[0x43] = (u8)((s32)node[0x44] * *(s16*)(node + 0x4A) / *(s16*)(node + 0x46));

            if (*(f32*)(node + 0x30) > lbl_803CC624) {
                PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &vel);
                w = *(f32*)(node + 0x28) * *(f32*)(node + 0x30) / *(f32*)(node + 0x34);
                h = *(f32*)(node + 0x28) * *(f32*)(node + 0x2C) / *(f32*)(node + 0x34);
                corner[0].x = vel.x - w;
                corner[0].y = vel.y - h;
                corner[0].z = lbl_803CC5F4;
                corner[1].x = vel.x + w;
                corner[1].y = vel.y - h;
                corner[1].z = lbl_803CC5F4;
                corner[2].x = vel.x + w;
                corner[2].y = vel.y + h;
                corner[2].z = lbl_803CC5F4;
                corner[3].x = vel.x - w;
                corner[3].y = vel.y + h;
                corner[3].z = lbl_803CC5F4;

                GXBegin(0x80, 0, 4);
                k = 0;
                for (n = 0; n < 2; n++) {
                    for (j = 0; j < 2; j++) {
                        Vec* cc = &corner[n * 2 + j];
                        u16* uv = (u16*)(lbl_800F7860 + (node[0x4E] + k) * 4);

                        GXWGFifo.f32 = cc->x;
                        GXWGFifo.f32 = cc->y;
                        GXWGFifo.f32 = cc->z;
                        GXWGFifo.u32 = *(u32*)(node + 0x40);
                        GXWGFifo.f32 = (f32)uv[0];
                        GXWGFifo.f32 = (f32)uv[1];
                        k++;
                    }
                }
            }
            *(s16*)(node + 0x4A) -= 1;
        }
        remaining--;
        node = *(u8**)node;
    }

    GXLoadPosMtxImm(lbl_8017FFE0, 0);
    return remaining == 0;
}

void fn_8002A1CC(Vec* pos, u8* cfg) {
    u32* c = (u32*)cfg;
    u8* group;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* node;
    s32 taken = 0;
    s32 remaining = (s32)c[0x8 / 4];
    f32 scale = lbl_803CC5F0;
    f32 zero = lbl_803CC5F4;
    f32 rnd;
    f32 radius;
    f32 spread;
    f32 angle;
    f32 cosA;
    f32 sinA;
    f32 half;
    Vec dir;

    group = (u8*)lbl_803CBC80;
    list = (u8*)lbl_803CBC74;
    if (group != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining != 0) {
            group = NULL;
        } else {
            *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (taken & 0xFFF);
            if (taken != 0) {
                *(void**)(group + 0xC) = lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(group + 0xC) = NULL;
            }
        }
    }

    if (group != NULL) {
        lbl_803CBC80 = *(void**)(group + 0x4);
        *(void**)(group + 0x8) = (void*)fn_80029CC8;
        group[0x16] = 0x80;
        group[0x17] = (group[0x17] & ~0x7F) | 0xB;
        group[0x17] |= 0x80;
        group[0x14] &= ~0xF0;
        *(void**)(group + 0x4) = NULL;
        *(void**)(group + 0x0) = NULL;

        prev = (u8*)&lbl_803CBC84;
        while (1) {
            u8* succ = *(u8**)(prev + 0x4);

            if (succ == NULL || succ[0x16] >= group[0x16]) {
                break;
            }
            prev = succ;
        }
        {
            u8* succ = *(u8**)(prev + 0x4);

            *(void**)(group + 0x4) = succ;
            if (succ != NULL) {
                *(void**)succ = group;
            }
            *(void**)group = prev;
            *(void**)(prev + 0x4) = group;
        }

        *(u32*)(group + 0x10) = c[0];
        memcpy(group + 0x18, pos, 12);
        *(u16*)(group + 0x48) = (u16)(c[0x8 / 4]);
        *(u16*)(group + 0x4A) = (u16)(c[0x10 / 4]);
        *(u16*)(group + 0x46) = (u16)(c[0x14 / 4]);

        node = *(u8**)(group + 0xC);
        while (node != NULL) {
            rnd = (f32)rand() / lbl_803CC614;
            radius = (f32)c[0x30 / 4] / lbl_803CC614;
            spread = (f32)c[0x34 / 4] / lbl_803CC614;
            angle = rnd * spread;
            cosA = cos(angle);
            sinA = sin(angle);
            half = (f32)c[0x38 / 4] / lbl_803CC614;
            dir.x = cosA * radius * half;
            dir.y = sinA * radius * half;
            dir.z = zero;
            PSVECScale(&dir, scale, &dir);
            *(f32*)(node + 0x10) = dir.x;
            *(f32*)(node + 0x14) = dir.y;
            *(f32*)(node + 0x18) = dir.z;
            *(f32*)(node + 0x4) = pos->x;
            *(f32*)(node + 0x8) = pos->y;
            *(f32*)(node + 0xC) = pos->z;
            *(u32*)(node + 0x40) = c[0x4C / 4];
            node[0x44] = node[0x43];
            node = *(u8**)node;
        }
    }
}

BOOL fn_8002A85C(u8* group, u8* item) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    u8* base = *(u8**)(group + 0x10);
    u8* tex;
    f32 zOff = lbl_803CC5F4;
    f32 scale = lbl_803CC5F0;
    f32 w = *(f32*)(item + 0x38) * scale;
    f32 h = *(f32*)(item + 0x3C) * scale;
    s32 alpha;
    s32 k;
    s32 n;
    s32 j;

    GXSetZMode(1, 3, 0);
    GXSetBlendMode(1, 4, 6, 0);

    lbl_80180010[0].x = -w;
    lbl_80180010[0].y = -h;
    lbl_80180010[0].z = zOff;
    lbl_80180010[1].x = w;
    lbl_80180010[1].y = -h;
    lbl_80180010[1].z = zOff;
    lbl_80180010[2].x = w;
    lbl_80180010[2].y = h;
    lbl_80180010[2].z = zOff;
    lbl_80180010[3].x = -w;
    lbl_80180010[3].y = h;
    lbl_80180010[3].z = zOff;
    for (k = 0; k < 4; k++) {
        PSMTXMultVec(graphicRelatedStructMaybe.mtx, &lbl_80180010[k], &lbl_80180010[k]);
    }

    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + (*(u16*)(base + item[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    GXBegin(0x80, 0, 4);
    k = 0;
    for (n = 0; n < 2; n++) {
        for (j = 0; j < 2; j++) {
            Vec* corner = &lbl_80180010[n * 2 + j];
            u16* uv = (u16*)(lbl_800F7860 + (item[0x4E] + k) * 4);

            GXWGFifo.f32 = *(f32*)(item + 0x4) + corner->x;
            GXWGFifo.f32 = *(f32*)(item + 0x8) + corner->y;
            GXWGFifo.f32 = *(f32*)(item + 0xC) + corner->z;
            GXWGFifo.u32 = *(u32*)(item + 0x40);
            GXWGFifo.f32 = (f32)uv[0];
            GXWGFifo.f32 = (f32)uv[1];
            k++;
        }
    }

    alpha = item[0x43];
    if (*(s16*)(item + 0x26) - *(s16*)(item + 0x4A) < *(s16*)(item + 0x24)) {
        *(f32*)(item + 0x38) = *(f32*)(item + 0x38) + *(f32*)(item + 0x18);
        *(f32*)(item + 0x3C) = *(f32*)(item + 0x3C) + *(f32*)(item + 0x10);
        *(f32*)(item + 0x8) = *(f32*)(item + 0x8) - *(f32*)(item + 0x10) * scale;
        alpha += *(s16*)(item + 0x20);
    } else {
        *(f32*)(item + 0x38) = *(f32*)(item + 0x38) + *(f32*)(item + 0x1C);
        *(f32*)(item + 0x3C) = *(f32*)(item + 0x3C) + *(f32*)(item + 0x14);
        *(f32*)(item + 0x8) = *(f32*)(item + 0x8) - *(f32*)(item + 0x14) * scale;
        alpha += *(s16*)(item + 0x22);
    }
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha > 0xFF) {
        alpha = 0xFF;
    }
    item[0x43] = (u8)alpha;
    *(s16*)(item + 0x4A) -= 1;
    return *(s16*)(item + 0x4A) == 0;
}

BOOL fn_8002AC68(u8* group, u8* item) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    Vec corners[4];
    u8* base = *(u8**)(group + 0x10);
    u8* tex;
    f32 yOff = lbl_803CC5F4;
    f32 scale = lbl_803CC5F0;
    f32 hw = *(f32*)(item + 0x38) * scale;
    f32 hz = *(f32*)(item + 0x3C) * scale;
    s32 alpha;
    s32 k;
    s32 n;
    s32 j;

    corners[0].x = -hw;
    corners[0].y = yOff;
    corners[0].z = hz;
    corners[1].x = hw;
    corners[1].y = yOff;
    corners[1].z = hz;
    corners[2].x = hw;
    corners[2].y = yOff;
    corners[2].z = -hz;
    corners[3].x = -hw;
    corners[3].y = yOff;
    corners[3].z = -hz;

    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + (*(u16*)(base + item[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    GXSetZMode(1, 3, 0);
    GXSetBlendMode(1, 4, 6, 0);
    GXBegin(0x80, 0, 4);
    k = 0;
    for (n = 0; n < 2; n++) {
        for (j = 0; j < 2; j++) {
            Vec* corner = &corners[n * 2 + j];
            u16* uv = (u16*)(lbl_800F7860 + (item[0x4E] + k) * 4);

            GXWGFifo.f32 = *(f32*)(item + 0x4) + corner->x;
            GXWGFifo.f32 = *(f32*)(item + 0x8) + corner->y;
            GXWGFifo.f32 = *(f32*)(item + 0xC) + corner->z;
            GXWGFifo.u32 = *(u32*)(item + 0x40);
            GXWGFifo.f32 = (f32)uv[0];
            GXWGFifo.f32 = (f32)uv[1];
            k++;
        }
    }

    alpha = item[0x43];
    if (*(s16*)(item + 0x1E) - *(s16*)(item + 0x4A) < *(s16*)(item + 0x1C)) {
        *(f32*)(item + 0x38) = *(f32*)(item + 0x38) + *(f32*)(item + 0x10);
        *(f32*)(item + 0x3C) = *(f32*)(item + 0x38);
        alpha += *(s16*)(item + 0x18);
    } else {
        *(f32*)(item + 0x38) = *(f32*)(item + 0x38) + *(f32*)(item + 0x14);
        *(f32*)(item + 0x3C) = *(f32*)(item + 0x38);
        alpha += *(s16*)(item + 0x1A);
    }
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha > 0xFF) {
        alpha = 0xFF;
    }
    item[0x43] = (u8)alpha;
    *(s16*)(item + 0x4A) -= 1;
    return *(s16*)(item + 0x4A) == 0;
}

s32 fn_8002B014(u8* group) {
    ParticleSortEntry* buf;
    u8* node;
    u8** link;
    u8* removedHead;
    u8* removedTail;
    Vec tmp;
    s32 alive = 0;
    s32 count;
    s32 i;

    count = *(u16*)(group + 0x14) & 0xFFF;
    if (count != 0) {
        buf = _OSAllocFromHeap(0x20, count * 0x10);
        i = 0;
        node = *(u8**)(group + 0xC);
        while (node != NULL) {
            if (i >= count) {
                OSReport(lbl_800E688C);
                break;
            }
            buf[i].node = node;
            PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &tmp);
            buf[i].z = tmp.z;
            i++;
            node = *(u8**)node;
        }
        fn_800C07BC(buf, (u8*)buf + count * 8, count, 8, fn_80032038);
        for (i = 0; i < count - 1; i++) {
            *(u8**)buf[i].node = buf[i + 1].node;
        }
        *(u8**)buf[count - 1].node = NULL;
        *(u8**)(group + 0xC) = buf[0].node;
        fn_800ACFB0(buf);

        removedHead = NULL;
        removedTail = NULL;
        link = (u8**)(group + 0xC);
        node = *link;
        while (node != NULL) {
            if (*(s16*)(node + 0x4A) == 0) {
                link = (u8**)node;
            } else if (*(s16*)(node + 0x48) > 0) {
                *(s16*)(node + 0x48) -= 1;
                link = (u8**)node;
                alive++;
            } else if (!fn_8002AC68(group, node)) {
                link = (u8**)node;
                alive++;
            } else {
                *link = *(u8**)node;
                if (removedTail != NULL) {
                    *(u8**)removedTail = node;
                } else {
                    removedHead = node;
                }
                removedTail = node;
                *(u8**)node = NULL;
                *(u16*)(group + 0x14) -= 1;
            }
            node = *link;
        }

        if (removedHead != NULL) {
            for (node = removedHead; node != NULL; node = *(u8**)node) {
                node[0x4C] = 0;
                *(s16*)(node + 0x48) = 0;
            }
            removedTail = removedHead;
            while (*(u8**)removedTail != NULL) {
                removedTail = *(u8**)removedTail;
            }
            *(void**)removedTail = lbl_803CBC74;
            lbl_803CBC74 = removedHead;
        }
    }

    count = *(u16*)(group + 0x1C);
    if (count != 0) {
        buf = _OSAllocFromHeap(0x20, count * 0x10);
        i = 0;
        node = *(u8**)(group + 0x18);
        while (node != NULL) {
            if (i >= count) {
                OSReport(lbl_800E688C);
                break;
            }
            buf[i].node = node;
            PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &tmp);
            buf[i].z = tmp.z;
            i++;
            node = *(u8**)node;
        }
        fn_800C07BC(buf, (u8*)buf + count * 8, count, 8, fn_80032038);
        for (i = 0; i < count - 1; i++) {
            *(u8**)buf[i].node = buf[i + 1].node;
        }
        *(u8**)buf[count - 1].node = NULL;
        *(u8**)(group + 0x18) = buf[0].node;
        fn_800ACFB0(buf);

        removedHead = NULL;
        removedTail = NULL;
        link = (u8**)(group + 0x18);
        node = *link;
        while (node != NULL) {
            if (*(s16*)(node + 0x4A) == 0) {
                link = (u8**)node;
            } else if (*(s16*)(node + 0x48) > 0) {
                *(s16*)(node + 0x48) -= 1;
                link = (u8**)node;
                alive++;
            } else if (!fn_8002A85C(group, node)) {
                link = (u8**)node;
                alive++;
            } else {
                *link = *(u8**)node;
                if (removedTail != NULL) {
                    *(u8**)removedTail = node;
                } else {
                    removedHead = node;
                }
                removedTail = node;
                *(u8**)node = NULL;
                *(u16*)(group + 0x1C) -= 1;
            }
            node = *link;
        }

        if (removedHead != NULL) {
            for (node = removedHead; node != NULL; node = *(u8**)node) {
                node[0x4C] = 0;
                *(s16*)(node + 0x48) = 0;
            }
            removedTail = removedHead;
            while (*(u8**)removedTail != NULL) {
                removedTail = *(u8**)removedTail;
            }
            *(void**)removedTail = lbl_803CBC74;
            lbl_803CBC74 = removedHead;
        }
    }

    return alive == 0;
}

void fn_8002B400(u8* group, u8* desc, Vec* src) {
    u8* node;
    s32 i;
    f32 angle;
    f32 t;

    node = *(u8**)(group + 0xC);
    while (node != NULL) {
        node[0x4E] = 0;
        node[0x42] = 0xFF;
        node[0x41] = 0xFF;
        node[0x40] = 0xFF;
        node[0x43] = (u8)*(u32*)(desc + 0x60);
        node[0x4C] = 2;
        node[0x4D] = (u8)*(u32*)(desc + 0x44);
        *(s16*)(node + 0x4A) = (s16)*(u32*)(desc + 0x4C);
        *(f32*)(node + 0x38) = *(f32*)(desc + 0x54);
        *(f32*)(node + 0x3C) = *(f32*)(desc + 0x54);
        *(f32*)(node + 0x4) = src->x;
        *(f32*)(node + 0x8) = (f32)(lbl_803CC660 - src->y);
        *(f32*)(node + 0xC) = src->z;
        *(s16*)(node + 0x1C) = (s16)*(u32*)(desc + 0x50);
        *(s16*)(node + 0x1E) = (s16)*(u32*)(desc + 0x4C);
        *(f32*)(node + 0x10) = (*(f32*)(desc + 0x58) - *(f32*)(desc + 0x54)) / (f32)*(s16*)(node + 0x1C);
        *(s16*)(node + 0x18) = (s16)((*(u32*)(desc + 0x64) - *(u32*)(desc + 0x60)) / *(s16*)(node + 0x1C));
        *(f32*)(node + 0x14) = (*(f32*)(desc + 0x5C) - *(f32*)(desc + 0x58)) / (f32)(*(s16*)(node + 0x1E) - *(s16*)(node + 0x1C));
        *(s16*)(node + 0x1A) = (s16)((*(u32*)(desc + 0x68) - *(u32*)(desc + 0x64)) / (*(s16*)(node + 0x1E) - *(s16*)(node + 0x1C)));
        *(s16*)(node + 0x48) = 0;
        node = *(u8**)node;
    }

    i = 0;
    node = *(u8**)(group + 0x18);
    while (node != NULL) {
        t = *(f32*)(desc + 0x40) / (f32)*(u32*)(desc + 0x8);
        t = lbl_803CC658 * t;
        t = (f32)i * t;
        angle = lbl_803CC658 * *(f32*)(desc + 0x3C) + t;

        node[0x4E] = 0;
        node[0x42] = 0xFF;
        node[0x41] = 0xFF;
        node[0x40] = 0xFF;
        node[0x43] = (u8)*(u32*)(desc + 0x2C);
        node[0x4C] = 1;
        node[0x4D] = (u8)*(u32*)(desc + 0x4);
        *(s16*)(node + 0x4A) = (s16)*(u32*)(desc + 0xC);
        *(f32*)(node + 0x38) = *(f32*)(desc + 0x20);
        *(f32*)(node + 0x3C) = *(f32*)(desc + 0x14);
        *(f32*)(node + 0x4) = *(f32*)(desc + 0x38) * (f32)cos(angle) + src->x;
        *(f32*)(node + 0x8) = (f32)(lbl_803CC660 - src->y - *(f32*)(node + 0x3C) * lbl_803CC5F0);
        *(f32*)(node + 0xC) = *(f32*)(desc + 0x38) * (f32)sin(angle) + src->z;
        *(s16*)(node + 0x24) = (s16)*(u32*)(desc + 0x10);
        *(s16*)(node + 0x26) = (s16)*(u32*)(desc + 0xC);
        *(f32*)(node + 0x10) = (*(f32*)(desc + 0x18) - *(f32*)(desc + 0x14)) / (f32)*(s16*)(node + 0x24);
        *(f32*)(node + 0x18) = (*(f32*)(desc + 0x24) - *(f32*)(desc + 0x20)) / (f32)*(s16*)(node + 0x24);
        *(s16*)(node + 0x20) = (s16)((*(u32*)(desc + 0x30) - *(u32*)(desc + 0x2C)) / *(s16*)(node + 0x24));
        *(f32*)(node + 0x14) = (*(f32*)(desc + 0x1C) - *(f32*)(desc + 0x18)) / (f32)(*(s16*)(node + 0x26) - *(s16*)(node + 0x24));
        *(f32*)(node + 0x1C) = (*(f32*)(desc + 0x28) - *(f32*)(desc + 0x24)) / (f32)(*(s16*)(node + 0x26) - *(s16*)(node + 0x24));
        *(s16*)(node + 0x22) = (s16)((*(u32*)(desc + 0x34) - *(u32*)(desc + 0x30)) / (*(s16*)(node + 0x26) - *(s16*)(node + 0x24)));
        *(s16*)(node + 0x48) = 0;
        i += 2;
        node = *(u8**)node;
    }
}

void fn_8002B7F8(Vec* src, u8* desc, u8 flag) {
    u8* node;
    u8* temp = NULL;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* tail;
    s32 taken = 0;
    s32 remaining;
    u8 tempHeader[0x60];
    u8 tempHeader2[0x20];

    if (g_d_GameSettings[0x55] != 0) {
        return;
    }

    node = (u8*)lbl_803CBC84;
    while (node != NULL && (node[0x17] & 0x7F) != 0xE) {
        node = *(u8**)(node + 0x4);
    }

    remaining = *(s32*)(desc + 0x48);
    list = (u8*)lbl_803CBC74;
    if (node != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining == 0) {
            temp = tempHeader;
            *(u16*)(temp + 0x14) = taken & 0xFFF;
            if (taken != 0) {
                *(void**)(temp + 0xC) = lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(temp + 0xC) = NULL;
            }
            *(void**)(temp + 0x18) = NULL;
            *(u16*)(temp + 0x1C) = 0;
            if (flag != 0 && *(s32*)(desc + 0x8) != 0) {
                u8* list2 = (u8*)lbl_803CBC74;
                u8* lastTaken2 = NULL;
                s32 taken2 = 0;
                remaining = *(s32*)(desc + 0x8);
                while (list2 != NULL && remaining != 0) {
                    lastTaken2 = list2;
                    list2 = *(u8**)list2;
                    taken2++;
                    remaining--;
                }
                if (remaining == 0) {
                    *(u16*)(temp + 0x1C) = taken2 & 0xFFF;
                    if (taken2 != 0) {
                        *(void**)(temp + 0x18) = lbl_803CBC74;
                        lbl_803CBC74 = list2;
                        if (lastTaken2 != NULL) {
                            *(void**)lastTaken2 = NULL;
                        }
                    }
                }
            }
            fn_8002B400((u8*)temp, desc, src);
            tail = *(u8**)(node + 0xC);
            while (*(void**)tail != NULL) {
                tail = *(u8**)tail;
            }
            *(void**)tail = *(void**)(temp + 0xC);
            *(u16*)(node + 0x14) = (*(u16*)(node + 0x14) & 0xF000) |
                                   (((*(u16*)(node + 0x14) & 0xFFF) + (*(u16*)(temp + 0x14) & 0xFFF)) & 0xFFF);
        }
    } else {
        u8* group = (u8*)lbl_803CBC80;
        s32 i = 0;

        list = (u8*)lbl_803CBC74;
        lastTaken = NULL;
        remaining = *(s32*)(desc + 0x48);
        if (group != NULL) {
            while (list != NULL && remaining != 0) {
                lastTaken = list;
                list = *(u8**)list;
                i++;
                remaining--;
            }
            if (remaining == 0) {
                *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (i & 0xFFF);
                if (i != 0) {
                    *(void**)(group + 0xC) = lbl_803CBC74;
                    lbl_803CBC74 = list;
                    if (lastTaken != NULL) {
                        *(void**)lastTaken = NULL;
                    }
                } else {
                    *(void**)(group + 0xC) = NULL;
                }
            } else {
                group = NULL;
            }
        }
        if (group != NULL) {
            lbl_803CBC80 = *(void**)(group + 0x4);
            *(void**)(group + 0x8) = (void*)fn_8002B014;
            group[0x16] = 0x80;
            group[0x17] = (group[0x17] & ~0x7F) | 0xE;
            group[0x17] |= 0x80;
            group[0x14] &= ~0xF0;
            *(void**)(group + 0x4) = NULL;
            *(void**)(group + 0x0) = NULL;

            prev = (u8*)&lbl_803CBC84;
            while (1) {
                u8* succ = *(u8**)(prev + 0x4);

                if (succ == NULL || succ[0x16] >= group[0x16]) {
                    break;
                }
                prev = succ;
            }
            {
                u8* succ = *(u8**)(prev + 0x4);

                *(void**)(group + 0x4) = succ;
                if (succ != NULL) {
                    *(void**)succ = group;
                }
                *(void**)group = prev;
                *(void**)(prev + 0x4) = group;
            }

            *(void**)(group + 0x10) = *(void**)desc;
            if (flag != 0 && *(s32*)(desc + 0x8) != 0) {
                u8* list2 = (u8*)lbl_803CBC74;
                u8* lastTaken2 = NULL;
                s32 taken2 = 0;
                remaining = *(s32*)(desc + 0x8);
                while (list2 != NULL && remaining != 0) {
                    lastTaken2 = list2;
                    list2 = *(u8**)list2;
                    taken2++;
                    remaining--;
                }
                if (remaining == 0) {
                    *(void**)(group + 0x18) = lbl_803CBC74;
                    *(u16*)(group + 0x1C) = taken2 & 0xFFF;
                    lbl_803CBC74 = list2;
                    if (lastTaken2 != NULL) {
                        *(void**)lastTaken2 = NULL;
                    }
                }
            } else {
                *(void**)(group + 0x18) = NULL;
                *(u16*)(group + 0x1C) = 0;
            }
            fn_8002B400(group, desc, src);
        }
    }
}

void fn_8002C2D0(Vec* pos, Vec* dir, u8* cfg) {
    ParticleGroup tmp;
    ParticleGroup* found;
    ParticleGroup* g;
    ParticleNode* tail;

    found = findGroupAfter(NULL, 5);
    if (found != NULL) {
        g = fn_800337CC(&tmp, *(s32*)(cfg + 0x8), TRUE);
        if (g != NULL) {
            fn_8002BC84(g, pos, dir, cfg);
            tail = found->nodes;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = g->nodes;
            found->count += g->count;
        }
    } else {
        g = fn_800337CC(lbl_803CBC80, *(s32*)(cfg + 0x8), TRUE);
        g = linkNewGroup(g, fn_80031034, 5, 0x11);
        if (g != NULL) {
            g->_18 = 0;
            fn_8002BC84(g, pos, dir, cfg);
        }
    }
}

void fn_8002BC84(void* group, Vec* pos, Vec* dir, u8* cfg) {
    s32* c = (s32*)cfg;
    u8* node = *(u8**)((u8*)group + 0xC);
    Mtx rot;
    Vec vs[2] = {{0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};
    f32 angle;
    f32 base;
    f32 range;
    f32 theta;
    f32 spin;
    f32 half;
    f32 s;
    f32 co;

    *(s32*)((u8*)group + 0x10) = c[0];
    base = (f32)c[13] / 100000.0f;
    range = (f32)(c[14] - c[13]) / 100000.0f;
    PSVECNormalize(dir, &vs[1]);
    spin = (f32)acos(PSVECDotProduct(&vs[0], &vs[1]));
    PSVECCrossProduct(&vs[0], &vs[1], &vs[1]);
    PSMTXRotAxisRad(rot, &vs[1], spin);
    angle = 360.0f * (f32)rand() / (f32)c[2] / 32767.0f;
    half = (f32)c[3] / 100000.0f;
    do {
        if (c[2] == 1) {
            memcpy(node + 0x4, pos, sizeof(Vec));
            memcpy(node + 0x10, dir, sizeof(Vec));
            PSVECScale((Vec*)(node + 0x10), (f32)c[4] / 100000.0f * (0.95f + 0.1f * (f32)rand() / 32767.0f),
                       (Vec*)(node + 0x10));
        } else {
            vs[1].x = 0.0f;
            vs[1].y = (f32)cos(angle);
            vs[1].z = (f32)sin(angle);
            angle += 360.0f / (f32)c[2];
            PSMTXMultVec(rot, &vs[1], &vs[1]);
            PSVECScale(&vs[1], (f32)c[15] / 100000.0f, &vs[1]);
            PSVECAdd(pos, &vs[1], (Vec*)(node + 0x4));
            PSVECScale(&vs[1], base + range * (f32)rand() / 32767.0f, (Vec*)(node + 0x10));
            PSVECScale(dir, (f32)c[4] / 100000.0f * (0.95f + 0.1f * (f32)rand() / 32767.0f), &vs[1]);
            PSVECAdd((Vec*)(node + 0x10), &vs[1], (Vec*)(node + 0x10));
        }
        theta = 3.1415927f * ((f32)c[11] / 100000.0f) / 180.0f * (f32)(0x3FFF - rand()) / 32767.0f;
        s = sin(theta);
        co = cos(theta);
        *(f32*)(node + 0x38) = half * (s - co);
        *(f32*)(node + 0x3C) = half * (co + s);
        *(f32*)(node + 0x1C) = 0.01f * (f32)(8 - rand() % 16) + (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x20) = (f32)c[8] / 100000.0f;
        *(f32*)(node + 0x24) = (f32)c[9] / 100000.0f;
        *(s32*)(node + 0x2C) = c[6] - c[7];
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * lbl_803CB80C + 0.02 * lbl_803CB80C * (rand() % 256) / 256.0);
        *(s32*)(node + 0x40) = c[12];
        *(s32*)(node + 0x30) = c[10];
        *(f32*)(node + 0x34) = 0.0f;
        node[0x44] = 0;
        *(s16*)(node + 0x48) = *(s16*)(node + 0x4A) = c[6];
        node[0x4C] = 1;
        node[0x4E] = 0;
        node[0x4D] = c[1];
        node[0x4F] = 0;
    } while ((node = *(u8**)node) != NULL);
}

typedef struct ParticleUV {
    f32 u;
    f32 v;
} ParticleUV;

static inline f32 easeCos(f32 t) {
    f32 fr = t - (f32)(s32)t;
    f32 whole = t - fr;
    s32 n;

    if (fr > 1.0f) {
        fr -= (f32)(s32)fr;
    }
    for (n = lbl_803CB808; n != 0; n--) {
        fr = (1.0f - fn_800335BC((s32)(1024.0f * fr))) * 0.5f;
    }
    return whole + fr;
}

BOOL fn_8002C56C(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    Mtx ident;
    Mtx rot;
    u8* node;
    u8* base;
    u8* tex;
    u8* paused;
    ParticleUV* uvs = (ParticleUV*)lbl_800F78C0;
    ParticleUV* uv;
    Vec v1;
    Vec delta;
    Vec v2;
    s32 alive = 0;
    s32 idx;
    s32 rem;
    s32 total;
    u32 elapsed;
    s32 angle;
    f32 s;
    f32 e;

    base = *(u8**)(group + 0x10);
    node = *(u8**)(group + 0xC);
    idx = *(s32*)(group + 0x3C);
    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + (*(u16*)((u8*)(base + idx * 0x20) + 0x20)) * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    PSMTXIdentity(ident);
    GXLoadPosMtxImm(ident, 0);
    GXSetCullMode(0);
    GXSetZMode(1, 7, 0);
    GXSetBlendMode(1, 4, 1, 0);
    paused = lbl_80366158;
    if (paused[0x28] == 0 && *(u16*)(group + 0x40) != 0) {
        *(u16*)(group + 0x40) -= 1;
    }

    do {
        if (*(u16*)(node + 0x40) == 0) {
            continue;
        }
        alive++;
        rem = *(u16*)(node + 0x3C) + (*(u16*)(node + 0x3E) + *(u16*)(node + 0x40));
        total = *(u16*)(node + 0x42) + (*(u16*)(node + 0x44) + *(u16*)(node + 0x46));
        elapsed = total - rem;
        if (*(u16*)(node + 0x3A) != 0) {
            *(u16*)(node + 0x3A) -= (paused[0x28] == 0);
            continue;
        }
        if (*(u16*)(node + 0x3C) != 0) {
            s = 1.0f - easeCos((f32)*(u16*)(node + 0x3C) / (f32)*(u16*)(node + 0x42));
            PSVECAdd((Vec*)(group + 0x30), (Vec*)(node + 0x4), &v1);
            PSVECScale(&v1, *(f32*)(node + 0x2C) * s, &v2);
            PSVECScale((Vec*)(node + 0x10), *(f32*)(node + 0x24) * s, &delta);
            *(u16*)(node + 0x3C) -= (paused[0x28] == 0);
        } else if (*(u16*)(node + 0x3E) != 0) {
            e = easeCos((f32)*(u16*)(node + 0x3E) / (f32)*(u16*)(node + 0x44));
            PSVECAdd((Vec*)(group + 0x30), (Vec*)(node + 0x4), &v1);
            PSVECScale(&v1, 1.0 - e + *(f32*)(node + 0x2C) * e, &v2);
            PSVECScale((Vec*)(node + 0x10), *(f32*)(node + 0x24) * e, &delta);
            *(u16*)(node + 0x3E) -= (paused[0x28] == 0);
        } else {
            e = easeCos((f32)*(u16*)(node + 0x40) / (f32)*(u16*)(node + 0x46));
            PSVECAdd((Vec*)(group + 0x30), (Vec*)(node + 0x4), &v1);
            memcpy(&v2, &v1, sizeof(Vec));
            PSVECScale((Vec*)(node + 0x10), *(f32*)(node + 0x28) * (1.0f - e), &delta);
            *(u16*)(node + 0x40) -= (paused[0x28] == 0);
        }

        if ((u16)(total - elapsed) < *(u16*)(node + 0x48)) {
            node[0x33] = (u16)(total - elapsed) * 0xFF / *(u16*)(node + 0x48);
        }
        angle = (s32)(*(f32*)(node + 0x34) * (f32)elapsed) & 0xFFFF;
        if (angle != 0) {
            PSMTXRotAxisRad(rot, &v1, 0.017453292f * (f32)(u16)angle);
            PSMTXMultVec(rot, &delta, &delta);
        }
        PSVECAdd((Vec*)(group + 0x18), &v2, &v2);
        PSVECAdd(&v2, &delta, &v2);
        PSMTXMultVec(lbl_8017FFE0, &v2, &v2);

        GXBegin(0x80, 0, 4);
        GXWGFifo.f32 = v2.x - *(f32*)(node + 0x1C);
        GXWGFifo.f32 = v2.y - *(f32*)(node + 0x20);
        GXWGFifo.f32 = v2.z;
        GXWGFifo.u32 = *(u32*)(node + 0x30);
        uv = &uvs[(*(u16*)(node + 0x38) & 0xF)];
        GXWGFifo.f32 = uv->u;
        GXWGFifo.f32 = uv->v;
        GXWGFifo.f32 = v2.x + *(f32*)(node + 0x20);
        GXWGFifo.f32 = v2.y - *(f32*)(node + 0x1C);
        GXWGFifo.f32 = v2.z;
        GXWGFifo.u32 = *(u32*)(node + 0x30);
        uv = &uvs[((*(u16*)(node + 0x38) >> 4) & 0xF)];
        GXWGFifo.f32 = uv->u;
        GXWGFifo.f32 = uv->v;
        GXWGFifo.f32 = v2.x + *(f32*)(node + 0x1C);
        GXWGFifo.f32 = v2.y + *(f32*)(node + 0x20);
        GXWGFifo.f32 = v2.z;
        GXWGFifo.u32 = *(u32*)(node + 0x30);
        uv = &uvs[((*(u16*)(node + 0x38) >> 8) & 0xF)];
        GXWGFifo.f32 = uv->u;
        GXWGFifo.f32 = uv->v;
        GXWGFifo.f32 = v2.x - *(f32*)(node + 0x20);
        GXWGFifo.f32 = v2.y + *(f32*)(node + 0x1C);
        GXWGFifo.f32 = v2.z;
        GXWGFifo.u32 = *(u32*)(node + 0x30);
        uv = &uvs[((*(u16*)(node + 0x38) >> 12) & 0xF)];
        GXWGFifo.f32 = uv->u;
        GXWGFifo.f32 = uv->v;
    } while ((node = *(u8**)node) != NULL);

    GXLoadPosMtxImm(lbl_8017FFE0, 0);
    return alive == 0;
}

void setDaisyStarEffectTarget(Vec* target) {
    u8* effect = *(u8**)(lbl_803CBC84 + 0x4);

    while (effect != NULL) {
        if ((effect[0x17] & 0x7F) == 0xA) {
            break;
        }
        effect = *(u8**)(effect + 0x4);
    }
    if (effect != NULL && *(u16*)(effect + 0x40) != 0) {
        *(Vec*)(effect + 0x24) = *target;
        PSVECSubtract((Vec*)(effect + 0x24), (Vec*)(effect + 0x18), (Vec*)(effect + 0x30));
    }
}

void spawnDaisyStarEffect(Vec* from, Vec* to, u8* desc) {
    s32* c = (s32*)desc;
    ParticleGroup* g;
    u8* gb;
    u8* node;
    Vec unit;
    s32 sign = 1;
    s32 lo;
    s32 range;
    s32 lifeLo;
    s32 lifeRange;
    s32 delayLo;
    s32 delayRange;
    s32 angle;
    s32 v;
    f32 scaleLo;
    f32 scaleRange;
    f32 turnLo1;
    f32 turnHi1;
    f32 turnLo2;
    f32 turnHi2;
    f32 spinLo;
    f32 spinRange;
    f32 velLo;
    f32 velRange;
    f32 aLo;
    f32 aRange;
    f32 bLo;
    f32 bRange;
    f32 radLo;
    f32 radRange;
    f32 cLo;
    f32 cRange;
    f32 dLo;
    f32 dRange;
    f32 posLo;
    f32 posRange;
    f32 val;
    f32 radius;

    g = fn_800337CC(lbl_803CBC80, c[2], TRUE);
    g = linkNewGroup(g, fn_8002C56C, 0xA, 0x80);
    if (g != NULL) {
        gb = (u8*)g;
        lo = (s32)((f32)c[4] * ((f32)c[5] / 100000.0f));
        range = (s32)((f32)c[4] * ((f32)c[6] / 100000.0f) - (f32)lo);
        lifeLo = c[9];
        lifeRange = c[10] - c[9];
        delayLo = c[11];
        delayRange = c[12] - c[11];
        scaleLo = (f32)c[7] / 100000.0f;
        scaleRange = (f32)(c[8] - c[7]) / 100000.0f;
        turnLo1 = (f32)c[15] / 100000.0f;
        turnHi1 = (f32)c[16] / 100000.0f;
        turnLo2 = (f32)c[17] / 100000.0f;
        turnHi2 = (f32)c[18] / 100000.0f;
        spinLo = (f32)c[21] / 100000.0f;
        spinRange = (f32)(c[22] - c[21]) / 100000.0f;
        velLo = (f32)c[19] / 100000.0f;
        velRange = (f32)(c[20] - c[19]) / 100000.0f;
        aLo = (f32)c[25] / 100000.0f;
        aRange = (f32)(c[26] - c[25]) / 100000.0f;
        bLo = (f32)c[27] / 100000.0f;
        bRange = (f32)(c[28] - c[27]) / 100000.0f;
        radLo = (f32)c[13] / 100000.0f;
        radRange = (f32)(c[14] - c[13]) / 100000.0f;
        cLo = (f32)c[23] / 100000.0f;
        cRange = (f32)(c[24] - c[23]) / 100000.0f;
        dLo = (f32)c[29] / 100000.0f;
        dRange = (f32)(c[30] - c[29]) / 100000.0f;
        posLo = (f32)c[31] / 100000.0f;
        posRange = (f32)(c[32] - c[31]) / 100000.0f;
        g->texture = c[0];
        *(s32*)(gb + 0x3C) = c[1];
        *(s16*)(gb + 0x40) = c[4];
        *(f32*)(gb + 0x18) = from->x;
        *(f32*)(gb + 0x1C) = from->y;
        *(f32*)(gb + 0x20) = from->z;
        *(f32*)(gb + 0x24) = to->x;
        *(f32*)(gb + 0x28) = to->y;
        *(f32*)(gb + 0x2C) = to->z;
        PSVECSubtract(to, from, (Vec*)(gb + 0x30));
        node = (u8*)g->nodes;
        do {
            *(u16*)(node + 0x3A) = c[3] * rand() / 0x7FFF;
            angle = lo + range * rand() / 0x7FFF;
            v = (s32)((f32)angle * (scaleLo + scaleRange * (f32)rand() / 32767.0f));
            *(s16*)(node + 0x3C) = *(s16*)(node + 0x42) = v;
            *(s16*)(node + 0x3E) = *(s16*)(node + 0x44) = angle - *(u16*)(node + 0x42);
            *(s16*)(node + 0x40) = *(s16*)(node + 0x46) = lifeLo + lifeRange * rand() / 0x7FFF;
            *(f32*)(node + 0x10) = velLo + velRange * (f32)rand() / 32767.0f;
            *(f32*)(node + 0x14) = 0.0f;
            *(f32*)(node + 0x18) = 0.0f;
            fn_800332B8((Vec*)(node + 0x10), (Vec*)(node + 0x10), turnLo1, turnHi1, turnLo2, turnHi2);
            *(f32*)(node + 0x10) = *(f32*)(node + 0x10) * (f32)sign;
            sign *= -1;
            PSVECNormalize((Vec*)(node + 0x10), &unit);
            PSVECScale(&unit, posLo + posRange * (f32)rand() / 32767.0f, (Vec*)(node + 0x4));
            *(f32*)(node + 0x24) = aLo + aRange * (f32)rand() / 32767.0f;
            *(f32*)(node + 0x28) = (bLo + bRange * (f32)rand() / 32767.0f) - *(f32*)(node + 0x24);
            *(f32*)(node + 0x2C) = dLo + dRange * (f32)rand() / 32767.0f;
            *(f32*)(node + 0x34) = cLo + cRange * (f32)rand() / 32767.0f;
            val = spinLo + spinRange * (f32)rand() / 32767.0f;
            angle = (s32)(0.5f + 2048.0f * val / 360.0f);
            radius = 1.4142135f * (0.5f * (radLo + radRange * (f32)rand() / 32767.0f));
            *(f32*)(node + 0x1C) = radius * fn_800335EC(angle - 0x600);
            *(f32*)(node + 0x20) = radius * fn_800335EC(angle);
            *(s32*)(node + 0x30) = -1;
            *(s16*)(node + 0x38) = (rand() & 1) ? 0x123 : 0x321;
            *(s16*)(node + 0x48) = delayLo + delayRange * rand() / 0x7FFF;
        } while ((node = *(u8**)node) != NULL);
    }
}

BOOL fn_8002D82C(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    Mtx identity;
    u8* base = *(u8**)(group + 0x10);
    u8* node = *(u8**)(group + 0xC);
    u8* tex;
    s32 count = 0;
    s32 c;
    s32 n;
    s32 j;
    s32 idx;
    f32 w;
    f32 h;
    f32 tx;
    f32 ty;
    f32 tz;
    Vec view;

    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + (*(u16*)(base + node[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    PSMTXIdentity(identity);
    GXLoadPosMtxImm(identity, 0);
    GXSetCullMode(0);
    GXSetZMode(1, 7, 0);
    GXSetBlendMode(1, 4, 1, 0);

    node = *(u8**)(group + 0xC);
    while (node != NULL) {
        if (*(s16*)(node + 0x4A) != 0) {
            count++;
            if (*(s16*)(node + 0x48) != 0) {
                *(s16*)(node + 0x48) -= (lbl_80366158[0x28] == 0) ? 1 : 0;
            } else {
                PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &view);
                tx = view.x;
                ty = view.y;
                tz = view.z;
                w = *(f32*)(node + 0x38);
                h = *(f32*)(node + 0x3C);
                idx = node[0x4F];

                GXBegin(0x80, 0, 4);
                GXWGFifo.f32 = tx - w;
                GXWGFifo.f32 = ty - h;
                GXWGFifo.f32 = tz;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = lbl_800F78C0[(idx & 3) * 2];
                GXWGFifo.f32 = lbl_800F78C0[(idx & 3) * 2 + 1];

                GXWGFifo.f32 = tx + h;
                GXWGFifo.f32 = ty - w;
                GXWGFifo.f32 = tz;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = lbl_800F78C0[((idx * 2) & 3) * 2];
                GXWGFifo.f32 = lbl_800F78C0[((idx * 2) & 3) * 2 + 1];

                GXWGFifo.f32 = tx + w;
                GXWGFifo.f32 = ty + h;
                GXWGFifo.f32 = tz;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = lbl_800F78C0[((idx * 2 + 1) & 3) * 2];
                GXWGFifo.f32 = lbl_800F78C0[((idx * 2 + 1) & 3) * 2 + 1];

                GXWGFifo.f32 = tx - h;
                GXWGFifo.f32 = ty + w;
                GXWGFifo.f32 = tz;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = lbl_800F78C0[(idx & 3) * 2];
                GXWGFifo.f32 = lbl_800F78C0[(idx & 3) * 2 + 1];

                if (lbl_80366158[0x28] == 0) {
                    *(s16*)(node + 0x4A) -= 1;
                    for (c = 0; c < 4; c++) {
                        s32 v = (s8)node[0x44 + c] + node[0x40 + c];
                        if (v < 0) {
                            v = 0;
                        } else if (v > 0xFF) {
                            v = 0xFF;
                        }
                        node[0x40 + c] = (u8)v;
                    }
                    for (n = 0; n < 3; n++) {
                        *(f32*)(node + 0x1C + n * 4) = *(f32*)(node + 0x28 + n * 4) / *(f32*)(node + 0x34);
                        *(f32*)(node + 0x10 + n * 4) = *(f32*)(node + 0x10 + n * 4) + *(f32*)(node + 0x1C + n * 4);
                        *(f32*)(node + 0x4 + n * 4) = *(f32*)(node + 0x4 + n * 4) + *(f32*)(node + 0x10 + n * 4);
                    }
                }
            }
        }
        node = *(u8**)node;
    }

    GXLoadPosMtxImm(lbl_8017FFE0, 0);
    return count == 0;
}

void setPeachStarEffectTarget(Vec* target) {
    u8* effect = *(u8**)(lbl_803CBC84 + 0x4);

    while (effect != NULL) {
        if ((effect[0x17] & 0x7F) == 0x9) {
            break;
        }
        effect = *(u8**)(effect + 0x4);
    }
    if (effect != NULL) {
        memcpy(effect + 0x24, effect + 0x18, 0xC);
        memcpy(effect + 0x18, target, 0xC);
    }
}

void spawnPeachStarEffect(Vec* from, Vec* to, u8* desc) {
    s32* c = (s32*)desc;
    ParticleGroup* g;
    u8* gb;
    u8* node;
    Vec dir;
    s32 sign = 1;
    s32 angle;
    f32 sizeLo;
    f32 sizeRange;
    f32 angLo;
    f32 angRange;
    f32 turnLo1;
    f32 turnHi1;
    f32 turnLo2;
    f32 turnHi2;
    f32 spread;
    f32 radius;

    turnLo1 = (f32)c[9] / 100000.0f;
    turnHi1 = (f32)c[10] / 100000.0f;
    turnLo2 = (f32)c[11] / 100000.0f;
    turnHi2 = (f32)c[12] / 100000.0f;
    sizeLo = (f32)c[4] / 100000.0f;
    sizeRange = (f32)c[5] / 100000.0f - sizeLo;
    angLo = 45.0f + (f32)c[16] / 100000.0f;
    angRange = (f32)(c[17] - c[16]) / 100000.0f;
    PSVECSubtract(to, from, &dir);
    spread = (f32)c[6] / 100000.0f;
    g = fn_800337CC(lbl_803CBC80, c[2], TRUE);
    g = linkNewGroup(g, fn_8002D82C, 9, 0x80);
    if (g != NULL) {
        gb = (u8*)g;
        g->texture = c[0];
        *(s32*)(gb + 0x30) = c[13];
        memcpy(gb + 0x18, to, sizeof(Vec));
        memcpy(gb + 0x24, to, sizeof(Vec));
        node = (u8*)g->nodes;
        do {
            *(s16*)(node + 0x48) = rand() % c[7];
            *(s16*)(node + 0x4A) = c[3] - *(s16*)(node + 0x48) - rand() % c[8];
            *(f32*)(node + 0x4) = from->x;
            *(f32*)(node + 0x8) = from->y;
            *(f32*)(node + 0xC) = from->z;
            *(f32*)(node + 0x10) = dir.x / (f32)(*(s16*)(node + 0x4A) - 1);
            *(f32*)(node + 0x14) = dir.y / (f32)(*(s16*)(node + 0x4A) - 1);
            *(f32*)(node + 0x18) = dir.z / (f32)(*(s16*)(node + 0x4A) - 1);
            fn_800332B8(NULL, (Vec*)(node + 0x28), turnLo1, turnHi1, turnLo2, turnHi2);
            PSVECScale((Vec*)(node + 0x28), spread * (0.5f * (f32)(rand() % 256) + 0.75f), (Vec*)(node + 0x28));
            *(f32*)(node + 0x28) = *(f32*)(node + 0x28) * (f32)sign;
            sign = -sign;
            PSVECScale((Vec*)(node + 0x28), 0.5f * (f32)-*(s16*)(node + 0x4A), (Vec*)(node + 0x1C));
            PSVECAdd((Vec*)(node + 0x10), (Vec*)(node + 0x1C), (Vec*)(node + 0x10));
            *(f32*)(node + 0x34) = 1.0f;
            if (angRange != 0.0f) {
                angle = (s32)(0.5f + 2048.0f * (angLo + angRange * (f32)rand() / 32767.0f) / 360.0f);
                radius = 1.4142135f * (0.5f * (sizeLo + sizeRange * (f32)rand() / 32767.0f));
                *(f32*)(node + 0x38) = radius * fn_800335EC(angle - 0x600);
                *(f32*)(node + 0x3C) = radius * fn_800335EC(angle);
                node[0x4F] = (rand() & 1) ? 0x1B : 0xE4;
            } else {
                *(f32*)(node + 0x3C) = *(f32*)(node + 0x38) = 0.5f * (sizeLo + sizeRange * (f32)rand() / 32767.0f);
                node[0x4F] = 0xB1;
            }
            *(s32*)(node + 0x40) = -1;
            *(s32*)(node + 0x44) = 0;
            node[0x4D] = c[1];
        } while ((node = *(u8**)node) != NULL);
    }
}

BOOL fn_8002E3DC(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    u8* node = *(u8**)(group + 0xC);
    u8* base;
    u8* tex;
    s32 alive = 0;
    s32 k;
    s32 n;
    s32 j;
    f32 scale = lbl_803CC5F0;
    f32 zOff = lbl_803CC5F4;
    f32 w;
    f32 h;

    GXSetZMode(1, 7, 0);
    GXSetBlendMode(1, 4, 5, 0);

    while (node != NULL) {
        if (lbl_80366158[0x28] == 0) {
            s16 life = *(s16*)(node + 0x4A);
            if (life > 0) {
                life -= 1;
            }
            *(s16*)(node + 0x4A) = life;
            node[0x43] = (u8)(node[0x43] - *(s32*)(node + 0x18) / *(s32*)(node + 0x1C));
            {
                f32 t = (f32)(*(s32*)(node + 0x1C) - life) / (f32)*(s32*)(node + 0x1C);
                *(f32*)(node + 0x3C) = *(f32*)(node + 0x10) + (*(f32*)(node + 0x14) - *(f32*)(node + 0x10)) * t;
                *(f32*)(node + 0x38) = *(f32*)(node + 0x3C);
            }
        }

        w = *(f32*)(node + 0x38);
        h = *(f32*)(node + 0x3C);
        lbl_80180010[0].x = -w * scale;
        lbl_80180010[0].y = -h * scale;
        lbl_80180010[0].z = zOff;
        lbl_80180010[1].x = w * scale;
        lbl_80180010[1].y = -h * scale;
        lbl_80180010[1].z = zOff;
        lbl_80180010[2].x = w * scale;
        lbl_80180010[2].y = h * scale;
        lbl_80180010[2].z = zOff;
        lbl_80180010[3].x = -w * scale;
        lbl_80180010[3].y = h * scale;
        lbl_80180010[3].z = zOff;
        for (k = 0; k < 4; k++) {
            PSMTXMultVec(graphicRelatedStructMaybe.mtx, &lbl_80180010[k], &lbl_80180010[k]);
        }

        base = *(u8**)(group + 0x10);
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + (*(u16*)(base + node[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }

        GXBegin(0x80, 0, 4);
        k = 0;
        for (n = 0; n < 2; n++) {
            for (j = 0; j < 2; j++) {
                Vec* corner = &lbl_80180010[n * 2 + j];
                u16* uv = (u16*)(lbl_800F7860 + (node[0x4E] + k) * 4);

                GXWGFifo.f32 = *(f32*)(node + 0x4) + corner->x;
                GXWGFifo.f32 = *(f32*)(node + 0x8) + corner->y;
                GXWGFifo.f32 = *(f32*)(node + 0xC) + corner->z;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = (f32)uv[0];
                GXWGFifo.f32 = (f32)uv[1];
                k++;
            }
        }

        if (*(s16*)(node + 0x4A) > 0) {
            alive++;
        }
        node = *(u8**)node;
    }
    return alive == 0;
}

BOOL fn_8002E828(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    Mtx identity;
    u8* node = *(u8**)(group + 0xC);
    u8* base;
    u8* tex;
    s32 alive = 0;
    s32 k;
    s32 n;
    s32 j;
    f32 scale = lbl_803CC5F0;
    f32 zOff = lbl_803CC5F4;
    f32 w;
    f32 h;

    GXSetZMode(1, 7, 0);
    GXSetBlendMode(1, 4, 5, 0);

    while (node != NULL) {
        s16 life = *(s16*)(node + 0x4A);
        if (life > 0 && lbl_80366158[0x28] == 0) {
            life -= 1;
        }
        *(s16*)(node + 0x4A) = life;
        if (life > *(s32*)(node + 0x20)) {
            node[0x43] = (u8)((*(s32*)(node + 0x1C) - life) * *(s32*)(node + 0x18) / *(s32*)(node + 0x20));
        } else {
            node[0x43] = (u8)(*(s32*)(node + 0x18) * life / *(s32*)(node + 0x20));
        }
        {
            f32 t = (f32)(*(s32*)(node + 0x1C) - life) / (f32)*(s32*)(node + 0x1C);
            *(f32*)(node + 0x3C) = *(f32*)(node + 0x10) + (*(f32*)(node + 0x14) - *(f32*)(node + 0x10)) * t;
            *(f32*)(node + 0x38) = *(f32*)(node + 0x3C);
        }

        w = *(f32*)(node + 0x38);
        h = *(f32*)(node + 0x3C);
        lbl_80180010[0].x = -w * scale;
        lbl_80180010[0].y = -h * scale;
        lbl_80180010[0].z = zOff;
        lbl_80180010[1].x = w * scale;
        lbl_80180010[1].y = -h * scale;
        lbl_80180010[1].z = zOff;
        lbl_80180010[2].x = w * scale;
        lbl_80180010[2].y = h * scale;
        lbl_80180010[2].z = zOff;
        lbl_80180010[3].x = -w * scale;
        lbl_80180010[3].y = h * scale;
        lbl_80180010[3].z = zOff;
        for (k = 0; k < 4; k++) {
            PSMTXMultVec(graphicRelatedStructMaybe.mtx, &lbl_80180010[k], &lbl_80180010[k]);
        }

        base = *(u8**)(group + 0x10);
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + (*(u16*)(base + node[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }

        GXBegin(0x80, 0, 4);
        k = 0;
        for (n = 0; n < 2; n++) {
            for (j = 0; j < 2; j++) {
                Vec* corner = &lbl_80180010[n * 2 + j];
                u16* uv = (u16*)(lbl_800F7860 + (node[0x4E] + k) * 4);

                GXWGFifo.f32 = *(f32*)(node + 0x4) + corner->x;
                GXWGFifo.f32 = *(f32*)(node + 0x8) + corner->y;
                GXWGFifo.f32 = *(f32*)(node + 0xC) + corner->z;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = (f32)uv[0];
                GXWGFifo.f32 = (f32)uv[1];
                k++;
            }
        }

        if (*(s16*)(node + 0x4A) > 0) {
            alive++;
        }
        node = *(u8**)node;
    }
    return alive == 0;
}

BOOL fn_8002ECA0(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    u8* node;
    u8** link;
    u8* base = *(u8**)(group + 0x10);
    u8* tex;
    u8* removedHead = NULL;
    u8* removedTail = NULL;
    Vec dir;
    f32 mag;
    s32 alive = 0;
    s32 n;
    s32 j;
    s32 k;

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(1, 3, 0);

    node = *(u8**)(group + 0xC);
    if (node != NULL) {
        PSVECSubtract((Vec*)(node + 0x4), (Vec*)(node + 0x10), &dir);
    }
    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + (*(u16*)(base + node[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    link = (u8**)(group + 0xC);
    node = *link;
    while (node != NULL) {
        PSVECSubtract((Vec*)(node + 0x4), (Vec*)(node + 0x10), &dir);
        mag = PSVECMag(&dir);
        if (mag != lbl_803CC5F4) {
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, *(f32*)(node + 0x1C) * lbl_803CC5F0, &dir);
        } else {
            dir.x = lbl_803CC5F4;
            dir.y = lbl_803CC5F4;
            dir.z = -(*(f32*)(node + 0x1C)) * lbl_803CC5F0;
        }
        node[0x43] = (u8)((s32)node[0x24] * *(s16*)(node + 0x4A) / *(s32*)(node + 0x28));

        GXBegin(0x80, 0, 8);
        k = 0;
        for (n = 0; n < 2; n++) {
            for (j = 0; j < 4; j++) {
                u16* uv = (u16*)(lbl_800F7860 + (node[0x4E] + k) * 4);
                f32 sx = (j & 1) ? 1.0f : -1.0f;
                f32 sy = (j & 2) ? 1.0f : -1.0f;
                GXWGFifo.f32 = *(f32*)(node + 0x4) + sx * dir.x;
                GXWGFifo.f32 = *(f32*)(node + 0x8) + sy * dir.y;
                GXWGFifo.f32 = *(f32*)(node + 0xC) + dir.z;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = (f32)uv[0];
                GXWGFifo.f32 = (f32)uv[1];
                k++;
            }
        }

        *(s16*)(node + 0x4A) -= 1;
        if (*(s16*)(node + 0x4A) == 0) {
            *link = *(u8**)node;
            if (removedTail == NULL) {
                removedHead = node;
            } else {
                *(u8**)removedTail = node;
            }
            removedTail = node;
            *(u8**)node = NULL;
            *(u16*)(group + 0x14) -= 1;
        } else {
            link = (u8**)node;
            alive++;
        }
        node = *link;
    }

    if (removedHead != NULL) {
        u8* tail = removedHead;
        while (*(u8**)tail != NULL) {
            tail = *(u8**)tail;
        }
        *(void**)tail = lbl_803CBC74;
        lbl_803CBC74 = removedHead;
    }
    return alive == 0;
}

BOOL fn_8002F1AC(Vec* src, s32 key) {
    u8* effect = *(u8**)(lbl_803CBC84 + 0x4);
    u8* node;

    while (effect != NULL) {
        if ((effect[0x17] & 0x7F) == 0x6) {
            break;
        }
        effect = *(u8**)(effect + 0x4);
    }
    if (effect == NULL || lbl_80366158[0x28] != 0) {
        return FALSE;
    }
    node = *(u8**)(effect + 0xC);
    while (node != NULL) {
        if (*(s32*)(node + 0x20) == key) {
            memcpy(node + 0x4, src, 0xC);
            *(s16*)(node + 0x4A) += 1;
            return TRUE;
        }
        node = *(u8**)node;
    }
    return FALSE;
}

void fn_8002F258(s32 arg0, s32 arg1, u8* arg2) {
    u8* node = (u8*)lbl_803CBC84;
    u8* temp = NULL;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* tail;
    s32 taken = 0;
    s32 remaining;
    u8 tempHeader[0x60];

    node = *(u8**)(node + 0x4);
    while (node != NULL && (node[0x17] & 0x7F) != 6) {
        node = *(u8**)(node + 0x4);
    }

    remaining = *(s32*)(arg2 + 0x8);
    list = (u8*)lbl_803CBC74;
    if (node != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining == 0) {
            temp = tempHeader;
            *(u16*)(temp + 0x14) = taken & 0xFFF;
            if (taken != 0) {
                *(void**)(temp + 0xC) = lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(temp + 0xC) = NULL;
            }
            tail = *(u8**)(node + 0xC);
            while (*(void**)tail != NULL) {
                tail = *(u8**)tail;
            }
            *(void**)tail = *(void**)(temp + 0xC);
            *(u16*)(node + 0x14) = (*(u16*)(node + 0x14) & 0xF000) |
                                   (((*(u16*)(node + 0x14) & 0xFFF) + (*(u16*)(temp + 0x14) & 0xFFF)) & 0xFFF);
        }
    } else {
        u8* group = (u8*)lbl_803CBC80;
        s32 i = 0;

        list = (u8*)lbl_803CBC74;
        lastTaken = NULL;
        remaining = *(s32*)(arg2 + 0x8);
        if (group != NULL) {
            while (list != NULL && remaining != 0) {
                lastTaken = list;
                list = *(u8**)list;
                i++;
                remaining--;
            }
            if (remaining == 0) {
                *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (i & 0xFFF);
                if (i != 0) {
                    *(void**)(group + 0xC) = lbl_803CBC74;
                    lbl_803CBC74 = list;
                    if (lastTaken != NULL) {
                        *(void**)lastTaken = NULL;
                    }
                } else {
                    *(void**)(group + 0xC) = NULL;
                }
            } else {
                group = NULL;
            }
        }
        if (group != NULL) {
            lbl_803CBC80 = *(void**)(group + 0x4);
            *(void**)(group + 0x8) = (void*)fn_8002ECA0;
            group[0x16] = 0x10;
            group[0x17] = (group[0x17] & ~0x7F) | 6;
            group[0x17] |= 0x80;
            group[0x14] &= ~0xF0;
            *(void**)(group + 0x4) = NULL;
            *(void**)(group + 0x0) = NULL;

            prev = (u8*)&lbl_803CBC84;
            while (1) {
                u8* succ = *(u8**)(prev + 0x4);

                if (succ == NULL || succ[0x16] >= group[0x16]) {
                    break;
                }
                prev = succ;
            }
            {
                u8* succ = *(u8**)(prev + 0x4);

                *(void**)(group + 0x4) = succ;
                if (succ != NULL) {
                    *(void**)succ = group;
                }
                *(void**)group = prev;
                *(void**)(prev + 0x4) = group;
            }
        }
    }
}

void fn_8002F5F4(Vec* start, Vec* dir, u8* hdr) {
    ParticleGroup* g;
    u8* node;
    u8* next;
    s32* col;
    s32* c = (s32*)hdr;
    Vec p;
    f32 first;
    f32 sum;
    f32 span;
    f32 step;
    f32 size;
    s32 i;

    first = (f32)c[6] / 100000.0f;
    step = (f32)-c[7] * first / (f32)(c[2] - 1);
    sum = step + first;
    g = fn_800337CC(lbl_803CBC80, c[2] * 2, TRUE);
    g = linkNewGroup(g, fn_8002F9FC, 8, 0x80);
    if (g != NULL) {
        span = sum - step;
        g->texture = c[0];
        col = c;
        node = (u8*)g->nodes;
        i = 0;
        do {
            PSVECScale(dir, step + (f32)i * span / (f32)(c[2] - 1), &p);
            PSVECAdd(start, &p, &p);
            *(f32*)(node + 0x4) = p.x;
            *(f32*)(node + 0x8) = p.y;
            *(f32*)(node + 0xC) = p.z;
            if (i >= c[2] - c[3]) {
                size = (f32)c[5] / 100000.0f +
                       ((f32)c[4] / 100000.0f - (f32)c[5] / 100000.0f) * (f32)(c[2] - i - 1) / (f32)c[3];
            } else {
                size = (f32)c[4] / 100000.0f;
            }
            *(f32*)(node + 0x38) = *(f32*)(node + 0x3C) = size;
            i++;
            *(u32*)(node + 0x40) = (c[8] << 24) | ((c[8] << 8) | (c[8] << 16)) | 0xFF;
            node[0x4D] = c[1];
            node[0x4E] = 0;
            node[0x4F] = 1;
            next = *(u8**)node;
            *(f32*)(next + 0x4) = p.x;
            *(f32*)(next + 0x8) = p.y;
            *(f32*)(next + 0xC) = p.z;
            *(f32*)(next + 0x38) = *(f32*)(next + 0x3C) = size;
            *(u32*)(next + 0x40) = (c[8] << 24) | ((c[8] << 8) | (c[8] << 16)) | 0xFF;
            next[0x4D] = col[9];
            next[0x4E] = 0;
            next[0x4F] = 0;
            col++;
            node = *(u8**)next;
        } while (node != NULL);
    }
}

BOOL fn_8002F9FC(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    u8* node;
    u8* base;
    u8* tex;
    f32 zOff = lbl_803CC5F4;
    f32 scale = lbl_803CC5F0;
    s32 k;
    s32 n;
    s32 j;
    s32 i;

    GXSetZMode(1, 3, 0);
    node = *(u8**)(group + 0xC);
    while (node != NULL) {
        f32 w = *(f32*)(node + 0x38) * scale;
        f32 h = *(f32*)(node + 0x3C) * scale;

        lbl_80180010[0].x = -w;
        lbl_80180010[0].y = -h;
        lbl_80180010[0].z = zOff;
        lbl_80180010[1].x = w;
        lbl_80180010[1].y = -h;
        lbl_80180010[1].z = zOff;
        lbl_80180010[2].x = w;
        lbl_80180010[2].y = h;
        lbl_80180010[2].z = zOff;
        lbl_80180010[3].x = -w;
        lbl_80180010[3].y = h;
        lbl_80180010[3].z = zOff;
        for (i = 0; i < 4; i++) {
            PSMTXMultVec(graphicRelatedStructMaybe.mtx, &lbl_80180010[i], &lbl_80180010[i]);
        }

        if (node[0x4F] != 0) {
            GXSetBlendMode(3, 1, 1, 0);
        } else {
            GXSetBlendMode(1, 4, 1, 0);
        }

        base = *(u8**)(group + 0x10);
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + (*(u16*)(base + node[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }

        GXBegin(0x80, 0, 4);
        k = 0;
        for (n = 0; n < 2; n++) {
            for (j = 0; j < 2; j++) {
                Vec* corner = &lbl_80180010[n * 2 + j];
                u16* uv = (u16*)(lbl_800F7860 + (node[0x4E] + k) * 4);

                GXWGFifo.f32 = *(f32*)(node + 0x4) + corner->x;
                GXWGFifo.f32 = *(f32*)(node + 0x8) + corner->y;
                GXWGFifo.f32 = *(f32*)(node + 0xC) + corner->z;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = (f32)uv[0];
                GXWGFifo.f32 = (f32)uv[1];
                k++;
            }
        }

        node = *(u8**)node;
    }
    GXSetZMode(1, 3, 1);
    return TRUE;
}

void fn_8002FDB8(void* group, Vec* pos, Vec* dir, Vec* vel, u8* cfg) {
    u8* g = (u8*)group;
    s32* c = (s32*)cfg;
    u8* node;
    Mtx rot;
    Mtx xform;
    Vec side;
    Vec axis;
    Vec cross;
    Vec up = {0.0f, 1.0f, 0.0f};
    Quaternion quat;
    f32 mag;
    f32 spin;
    f32 half;
    f32 lo;
    f32 angle;
    f32 scale;
    f32 az;
    f32 sz;
    s32 i;

    *(s32*)(g + 0x10) = c[0];
    PSVECNormalize(dir, &axis);
    PSVECCrossProduct(&up, &axis, &cross);
    mag = PSVECMag(&cross);

    node = *(u8**)(g + 0xC);
    for (i = 0; i < (*(u16*)(g + 0x14) & 0xFFF); i++) {
        if (i & 1) {
            angle = -spin;
        } else {
            if (mag == 0.0f) {
                PSMTXIdentity(xform);
            } else {
                lo = (f32)c[0x38 / 4] / 100000.0f * 6.2831855f / 360.0f;
                half = ((f32)c[0x3C / 4] / 100000.0f * 6.2831855f / 360.0f - lo) / 2.0f;
                C_QUATRotAxisRad(&quat, &cross, -(half * (f32)(8 - rand() % 16) / 8.0f + (lo + half)));
                PSMTXQuat(xform, &quat);
            }
            angle = (f32)c[0x34 / 4] / 100000.0f * 6.2831855f / 360.0f * (f32)(8 - rand() % 16) / 8.0f;
        }
        PSMTXRotRad(rot, 'Y', angle);
        PSMTXConcat(rot, xform, rot);
        PSMTXMultVec(rot, dir, &axis);

        *(f32*)(node + 0x4) = pos->x;
        *(f32*)(node + 0x8) = pos->y;
        *(f32*)(node + 0xC) = pos->z;
        *(f32*)(node + 0x10) = vel->x * c[4];
        *(f32*)(node + 0x14) = vel->y * c[4];
        *(f32*)(node + 0x18) = vel->z * c[4];

        PSVECAdd(pos, &axis, &axis);
        PSMTXMultVec(lbl_8017FFE0, pos, &side);
        PSMTXMultVec(lbl_8017FFE0, &axis, &axis);
        sz = side.z;
        az = axis.z;
        if (sz != az) {
            if (az != 0.0f) {
                scale = sz / az;
                axis.z = sz;
                axis.x *= scale;
                axis.y *= scale;
            } else {
                scale = az / sz;
                side.z = az;
                side.x *= scale;
                side.y *= scale;
            }
        }
        PSVECSubtract(&side, &axis, &axis);
        if (0.0f != PSVECMag(&axis)) {
            PSVECNormalize(&axis, &axis);
        } else {
            axis.x = 0.0f;
            axis.y = 1.0f;
            axis.z = 0.0f;
        }
        side.x = -axis.y;
        side.y = axis.x;
        side.z = axis.z;
        PSVECAdd(&axis, &side, &axis);

        spin = (f32)c[0x30 / 4] / 100000.0f * 6.2831855f / 360.0f * (f32)(8 - rand() % 16) / 8.0f;
        PSMTXRotRad(rot, 'Y', spin);
        PSMTXMultVec(rot, &axis, &axis);
        *(f32*)(node + 0x38) = axis.x;
        *(f32*)(node + 0x3C) = axis.y;

        *(f32*)(node + 0x1C) = 0.01f * (f32)(8 - rand() % 16) + (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x20) = (f32)c[8] / 100000.0f;
        *(f32*)(node + 0x24) = (f32)c[9] / 100000.0f;
        *(s32*)(node + 0x2C) = c[6] - c[7];
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * lbl_803CB804 + 0.02 * lbl_803CB804 * (rand() % 256) / 256.0);
        *(s32*)(node + 0x40) = c[0x40 / 4];
        *(s32*)(node + 0x30) = c[0x2C / 4];
        *(f32*)(node + 0x34) = (f32)c[0x48 / 4] / 100000.0f;
        node[0x44] = c[0x4C / 4];
        *(s16*)(node + 0x48) = *(s16*)(node + 0x4A) = c[6];
        node[0x4C] = 1;
        node[0x4E] = 0;
        node[0x4D] = c[1];
        node[0x4F] = c[0x28 / 4];
        node = *(u8**)node;
    }
}

void fn_80030470(s32 arg0, s32 arg1, s32 arg2, u8* arg3, u8 id) {
    u8* node = (u8*)lbl_803CBC84;
    u8* temp = NULL;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* tail;
    s32 taken = 0;
    s32 remaining;
    u8 tempHeader[0x60];

    node = *(u8**)(node + 0x4);
    while (node != NULL && (node[0x17] & 0x7F) != id) {
        node = *(u8**)(node + 0x4);
    }

    remaining = *(s32*)(arg3 + 0x8);
    list = (u8*)lbl_803CBC74;
    if (node != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining == 0) {
            temp = tempHeader;
            *(u16*)(temp + 0x14) = taken & 0xFFF;
            if (taken != 0) {
                *(void**)(temp + 0xC) = lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(temp + 0xC) = NULL;
            }
            fn_8002FDB8(temp, (Vec*)arg0, (Vec*)arg1, (Vec*)arg2, arg3);
            tail = *(u8**)(node + 0xC);
            while (*(void**)tail != NULL) {
                tail = *(u8**)tail;
            }
            *(void**)tail = *(void**)(temp + 0xC);
            *(u16*)(node + 0x14) = (*(u16*)(node + 0x14) & 0xF000) |
                                   (((*(u16*)(node + 0x14) & 0xFFF) + (*(u16*)(temp + 0x14) & 0xFFF)) & 0xFFF);
        }
    } else {
        u8* group = (u8*)lbl_803CBC80;
        s32 i = 0;

        list = (u8*)lbl_803CBC74;
        lastTaken = NULL;
        remaining = *(s32*)(arg3 + 0x8);
        if (group != NULL) {
            while (list != NULL && remaining != 0) {
                lastTaken = list;
                list = *(u8**)list;
                i++;
                remaining--;
            }
            if (remaining == 0) {
                *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (i & 0xFFF);
                if (i != 0) {
                    *(void**)(group + 0xC) = lbl_803CBC74;
                    lbl_803CBC74 = list;
                    if (lastTaken != NULL) {
                        *(void**)lastTaken = NULL;
                    }
                } else {
                    *(void**)(group + 0xC) = NULL;
                }
            } else {
                group = NULL;
            }
        }
        if (group != NULL) {
            lbl_803CBC80 = *(void**)(group + 0x4);
            *(void**)(group + 0x8) = (void*)fn_80031034;
            group[0x16] = 0x11;
            group[0x17] = (group[0x17] & ~0x7F) | id;
            group[0x17] |= 0x80;
            group[0x14] &= ~0xF0;
            *(void**)(group + 0x4) = NULL;
            *(void**)(group + 0x0) = NULL;

            prev = (u8*)&lbl_803CBC84;
            while (1) {
                u8* succ = *(u8**)(prev + 0x4);

                if (succ == NULL || succ[0x16] >= group[0x16]) {
                    break;
                }
                prev = succ;
            }
            {
                u8* succ = *(u8**)(prev + 0x4);

                *(void**)(group + 0x4) = succ;
                if (succ != NULL) {
                    *(void**)succ = group;
                }
                *(void**)group = prev;
                *(void**)(prev + 0x4) = group;
            }
            group[0x18] = 0;
            fn_8002FDB8(group, (Vec*)arg0, (Vec*)arg1, (Vec*)arg2, arg3);
        }
    }
}

void fn_80030720(void* group, s32 a0, s32 a1, u8* cfg) {
    u8* g = (u8*)group;
    Vec* pos = (Vec*)a0;
    Vec* dir = (Vec*)a1;
    u8* node;
    u32* c = (u32*)cfg;
    Vec axis;
    Vec up;
    Vec cross;
    Mtx rot;
    Mtx xform;
    Quaternion quat;
    f32 mag;
    f32 radius;
    f32 spread;
    f32 angle;
    f32 cosA;
    f32 sinA;

    *(u32*)(g + 0x10) = c[0];
    PSVECNormalize(dir, &axis);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    PSVECCrossProduct(&axis, &up, &cross);
    mag = PSVECMag(&cross);

    node = *(u8**)(g + 0xC);
    while (node != NULL) {
        if (mag == 0.0f) {
            PSMTXIdentity(xform);
        } else {
            radius = (f32)c[0x38 / 4] / lbl_803CC614;
            angle = (f32)rand() / lbl_803CC614 * radius;
            C_QUATRotAxisRad(&quat, &cross, angle);
            PSMTXQuat(xform, &quat);
        }

        radius = (f32)c[0x34 / 4] / lbl_803CC614;
        angle = (f32)rand() / lbl_803CC614;
        PSMTXRotRad(rot, 'Y', angle * radius);
        PSMTXConcat(xform, rot, xform);
        PSMTXMultVec(xform, &axis, &axis);

        *(f32*)(node + 0x4) = pos->x;
        *(f32*)(node + 0x8) = pos->y;
        *(f32*)(node + 0xC) = pos->z;

        radius = (f32)c[0x10 / 4] / lbl_803CC614;
        spread = (f32)rand() / lbl_803CC614;
        *(f32*)(node + 0x10) = axis.x * radius * spread;
        *(f32*)(node + 0x14) = axis.y * radius * spread;
        *(f32*)(node + 0x18) = axis.z * radius * spread;
        *(f32*)(node + 0x34) = lbl_803CC5F4;

        angle = (f32)rand() / lbl_803CC614 * (f32)c[0x30 / 4];
        sinA = sin(angle);
        cosA = cos(angle);
        *(f32*)(node + 0x38) = (sinA - cosA) * radius;
        *(f32*)(node + 0x3C) = (sinA + cosA) * radius;
        *(f32*)(node + 0x1C) = (f32)rand() / lbl_803CC614;
        *(f32*)(node + 0x20) = (f32)c[0x20 / 4] / lbl_803CC614;
        *(f32*)(node + 0x24) = (f32)c[0x24 / 4] / lbl_803CC614;
        *(s32*)(node + 0x2C) = (s32)c[0x18 / 4] - (s32)c[0x1C / 4];
        *(f32*)(node + 0x28) = (f32)rand() / lbl_803CC614;
        *(u32*)(node + 0x40) = c[0x40 / 4];
        *(u32*)(node + 0x30) = c[0x2C / 4];
        *(f32*)(node + 0x34) = (f32)c[0x48 / 4] / lbl_803CC614;
        node[0x44] = (u8)c[0x4C / 4];
        *(s16*)(node + 0x4A) = (s16)c[0x18 / 4];
        *(s16*)(node + 0x48) = (s16)c[0x18 / 4];
        node[0x4C] = 1;
        node[0x4E] = 0;
        node[0x4D] = (u8)c[0x4 / 4];
        node[0x4F] = (u8)c[0x28 / 4];
        node = *(u8**)node;
    }
}

void fn_80030D88(s32 arg0, s32 arg1, u8* arg2, u8 id) {
    u8* node = (u8*)lbl_803CBC84;
    u8* temp = NULL;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* tail;
    s32 taken = 0;
    s32 remaining;
    u8 tempHeader[0x60];

    if (*(s32*)(arg2 + 0x8) <= 0) {
        return;
    }

    node = *(u8**)(node + 0x4);
    while (node != NULL && (node[0x17] & 0x7F) != id) {
        node = *(u8**)(node + 0x4);
    }

    remaining = *(s32*)(arg2 + 0x8);
    list = (u8*)lbl_803CBC74;
    if (node != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining == 0) {
            temp = tempHeader;
            *(u16*)(temp + 0x14) = taken & 0xFFF;
            if (taken != 0) {
                *(void**)(temp + 0xC) = lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(temp + 0xC) = NULL;
            }
            fn_80030720(temp, arg0, arg1, arg2);
            tail = *(u8**)(node + 0xC);
            while (*(void**)tail != NULL) {
                tail = *(u8**)tail;
            }
            *(void**)tail = *(void**)(temp + 0xC);
            *(u16*)(node + 0x14) = (*(u16*)(node + 0x14) & 0xF000) |
                                   (((*(u16*)(node + 0x14) & 0xFFF) + (*(u16*)(temp + 0x14) & 0xFFF)) & 0xFFF);
        }
    } else {
        u8* group = (u8*)lbl_803CBC80;
        s32 i = 0;

        list = (u8*)lbl_803CBC74;
        lastTaken = NULL;
        remaining = *(s32*)(arg2 + 0x8);
        if (group != NULL) {
            while (list != NULL && remaining != 0) {
                lastTaken = list;
                list = *(u8**)list;
                i++;
                remaining--;
            }
            if (remaining == 0) {
                *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (i & 0xFFF);
                if (i != 0) {
                    *(void**)(group + 0xC) = lbl_803CBC74;
                    lbl_803CBC74 = list;
                    if (lastTaken != NULL) {
                        *(void**)lastTaken = NULL;
                    }
                } else {
                    *(void**)(group + 0xC) = NULL;
                }
            } else {
                group = NULL;
            }
        }
        if (group != NULL) {
            lbl_803CBC80 = *(void**)(group + 0x4);
            *(void**)(group + 0x8) = (void*)fn_80031034;
            group[0x16] = 0x11;
            group[0x17] = (group[0x17] & ~0x7F) | id;
            group[0x17] |= 0x80;
            group[0x14] &= ~0xF0;
            *(void**)(group + 0x4) = NULL;
            *(void**)(group + 0x0) = NULL;

            prev = (u8*)&lbl_803CBC84;
            while (1) {
                u8* succ = *(u8**)(prev + 0x4);

                if (succ == NULL || succ[0x16] >= group[0x16]) {
                    break;
                }
                prev = succ;
            }
            {
                u8* succ = *(u8**)(prev + 0x4);

                *(void**)(group + 0x4) = succ;
                if (succ != NULL) {
                    *(void**)succ = group;
                }
                *(void**)group = prev;
                *(void**)(prev + 0x4) = group;
            }
            group[0x18] = 0;
            fn_80030720(group, arg0, arg1, arg2);
        }
    }
}

BOOL fn_80031034(u8* group) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    u8* node;
    u8* base;
    u8* tex;
    u8** link;
    u8* removedHead;
    u8* removedTail;
    u8* tail;
    ParticleGfx* gfx = (ParticleGfx*)lbl_8017EC00;
    Vec* quad;
    Vec shift;
    Vec half;
    s32 alive;
    s32 blend;
    s32 alpha;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    f32 off;

    alive = 0;
    GXLoadPosMtxImm(gfx->viewB, 0);
    GXSetZMode(1, 3, group[0x18]);
    blend = -1;

    count = *(u16*)(group + 0x14) & 0xFFF;
    node = *(u8**)(group + 0xC);
    i = 0;
    if (count != 0) {
        u8* buf = _OSAllocFromHeap(0x20, count * 16);
        u8* cursor = buf;
        u8* p;
        Vec tmp;

        while (node != NULL) {
            if (i >= count) {
                OSReport(lbl_800E688C);
                break;
            }
            *(u8**)cursor = node;
            PSMTXMultVec(gfx->viewB, (Vec*)(node + 0x4), &tmp);
            *(f32*)(cursor + 0x4) = tmp.z;
            cursor += 0x8;
            i++;
            node = *(u8**)node;
        }
        fn_800C07BC(buf, buf + count * 8, count, 8, fn_80032038);
        node = *(u8**)buf;

        p = buf;
        while (--count != 0) {
            *(u8**)(*(u8**)p) = *(u8**)(p + 0x8);
            p += 0x8;
        }
        *(u8**)(*(u8**)p) = NULL;
        fn_800ACFB0(buf);
    }
    *(u8**)(group + 0xC) = node;

    quad = gfx->quad;
    removedHead = NULL;
    removedTail = NULL;
    link = (u8**)(group + 0xC);
    do {
        if (blend != node[0x4F]) {
            blend = node[0x4F];
            if (node[0x4F] != 0) {
                GXSetBlendMode(1, 4, 1, 0);
            } else {
                GXSetBlendMode(1, 4, 5, 0);
            }
        }

        if (node[0x44] == 0) {
            if (*(f32*)(node + 0x38) * *(f32*)(node + 0x38) > *(f32*)(node + 0x3C) * *(f32*)(node + 0x3C)) {
                off = *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            } else {
                off = *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            }
            if (off > 0.0f) {
                off = -off;
            }
            off *= *(f32*)(node + 0x34);
            quad[0].x = -*(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[0].y = off - *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[0].z = 0.0f;
            quad[1].x = -*(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[1].y = *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f + off;
            quad[1].z = 0.0f;
            quad[2].x = *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[2].y = *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f + off;
            quad[2].z = 0.0f;
            quad[3].x = *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[3].y = off - *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[3].z = 0.0f;
        } else {
            half.x = *(f32*)(node + 0x38) / 2.0f;
            half.y = *(f32*)(node + 0x3C) / 2.0f;
            half.z = 0.0f;
            shift.x = *(f32*)(node + 0x3C) / 2.0f;
            shift.y = -*(f32*)(node + 0x38) / 2.0f;
            shift.z = 0.0f;
            PSVECAdd(&half, &shift, &shift);
            PSVECNormalize(&shift, &shift);
            PSVECScale(&shift, *(f32*)(node + 0x34), &shift);
            quad[0].x = shift.x - *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[0].y = shift.y - *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[0].z = 0.0f;
            quad[1].x = shift.x - *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f;
            quad[1].y = *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f + shift.y;
            quad[1].z = 0.0f;
            quad[2].x = *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f + shift.x;
            quad[2].y = *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f + shift.y;
            quad[2].z = 0.0f;
            quad[3].x = *(f32*)(node + 0x1C) * *(f32*)(node + 0x3C) / 2.0f + shift.x;
            quad[3].y = shift.y - *(f32*)(node + 0x1C) * *(f32*)(node + 0x38) / 2.0f;
            quad[3].z = 0.0f;
        }

        if (*(s32*)(node + 0x2C) <= *(s16*)(node + 0x4A)) {
            if (lbl_80366158[0x28] == 0) {
                *(f32*)(node + 0x1C) = *(f32*)(node + 0x1C) * *(f32*)(node + 0x20);
            }
            alpha = *(s32*)(node + 0x30) * (*(s16*)(node + 0x48) - *(s16*)(node + 0x4A)) /
                    (*(s16*)(node + 0x48) - *(s32*)(node + 0x2C));
        } else {
            if (lbl_80366158[0x28] == 0) {
                *(f32*)(node + 0x1C) = *(f32*)(node + 0x1C) * *(f32*)(node + 0x24);
            }
            alpha = *(s32*)(node + 0x30) * *(s16*)(node + 0x4A) / *(s32*)(node + 0x2C);
        }

        for (i = 0; i < 4; i++) {
            PSMTXMultVec(gfx->viewA, &quad[i], &quad[i]);
        }

        base = *(u8**)(group + 0x10);
        if (base == NULL) {
            GXSetTevOrder(0, 0, 0, 4);
        } else {
            GXSetTevOrder(0, 0, 1, 4);
            tex = base + (*(u16*)(base + node[0x4D] * 0x20 + 0x20)) * 0x20 + 0x4;
            if (*(void**)(tex + 0x4) != NULL) {
                GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                GXLoadTlut(&tlutObj, 0);
            } else {
                GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
            }
            GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
            GXLoadTexObj(&texObj, 1);
        }

        GXBegin(0x80, 0, 4);
        for (k = 0; k < 4; k++) {
            u16* uv = (u16*)(lbl_800F7860 + (node[0x4E] + k) * 4);

            GXWGFifo.f32 = *(f32*)(node + 0x4) + quad[k].x;
            GXWGFifo.f32 = *(f32*)(node + 0x8) + quad[k].y;
            GXWGFifo.f32 = *(f32*)(node + 0xC) + quad[k].z;
            GXWGFifo.u32 = *(u32*)(node + 0x40);
            GXWGFifo.f32 = (f32)uv[0];
            GXWGFifo.f32 = (f32)uv[1];
        }

        if (alpha < 0) {
            *(s16*)(node + 0x4A) = 0;
        } else if (lbl_80366158[0x28] == 0) {
            *(f32*)(node + 0x4) = *(f32*)(node + 0x4) + *(f32*)(node + 0x10);
            *(f32*)(node + 0x8) = *(f32*)(node + 0x8) + *(f32*)(node + 0x14);
            *(f32*)(node + 0xC) = *(f32*)(node + 0xC) + *(f32*)(node + 0x18);
            *(f32*)(node + 0x10) = *(f32*)(node + 0x10) * *(f32*)(node + 0x28);
            *(f32*)(node + 0x14) = *(f32*)(node + 0x14) * *(f32*)(node + 0x28);
            *(f32*)(node + 0x18) = *(f32*)(node + 0x18) * *(f32*)(node + 0x28);
            node[0x43] = alpha;
            *(s16*)(node + 0x4A) -= 1;
        }

        if (*(s16*)(node + 0x4A) == 0) {
            *link = *(u8**)node;
            if (removedTail != NULL) {
                *(u8**)removedTail = node;
            } else {
                removedHead = node;
            }
            removedTail = node;
            *(u8**)node = NULL;
            ((ParticleGroup*)group)->count -= 1;
        } else {
            link = (u8**)node;
            alive++;
        }
    } while ((node = *link) != NULL);

    if (removedHead != NULL) {
        tail = removedHead;
        while (tail != NULL && *(u8**)tail != NULL) {
            tail = *(u8**)tail;
        }
        if (tail != NULL) {
            *(void**)tail = lbl_803CBC74;
            lbl_803CBC74 = removedHead;
        }
    }
    return alive == 0;
}

void fn_800317C4(void* group, Vec* pos, u8* cfg) {
    u8* g = (u8*)group;
    s32* c = (s32*)cfg;
    u8* node = *(u8**)(g + 0xC);
    s32 i;
    s32 angle;
    f32 s;
    f32 co;
    f32 sinV;
    f32 cosV;
    f32 vel;
    f32 theta;
    f32 scale;

    *(s32*)(g + 0x10) = c[0];
    for (i = 0; i < (*(u16*)(g + 0x14) & 0xFFF); i++) {
        angle = (i * 0x5000 / (*(u16*)(g + 0x14) & 0xFFF) + 5) / 10;
        sinV = fn_800335EC(angle);
        cosV = fn_800335EC(angle - 0x600);
        *(f32*)(node + 0x4) = pos->x;
        *(f32*)(node + 0x8) = pos->y;
        *(f32*)(node + 0xC) = pos->z;

        vel = (f32)c[4] / 100000.0f * (1.0f - 0.01f * lbl_803CB800 + 0.02 * lbl_803CB800 * (rand() % 256) / 256.0);
        *(f32*)(node + 0x10) = sinV * vel;
        *(f32*)(node + 0x14) = 0.0f;
        *(f32*)(node + 0x18) = cosV * vel;
        *(f32*)(node + 0x34) = 0.0f;

        theta = (f32)c[0x30 / 4] / 100000.0f * 3.1415927f / 180.0f * (f32)(0x80 - rand() % 256) / 128.0f
                + (f32)c[0x44 / 4] / 100000.0f * 3.1415927f / 180.0f;
        s = sin(theta);
        co = cos(theta);
        scale = (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x38) = scale * (s - co);
        *(f32*)(node + 0x3C) = scale * (co + s);
        *(f32*)(node + 0x1C) = 0.01f * (f32)(8 - rand() % 16) + (f32)c[3] / 100000.0f;
        *(f32*)(node + 0x20) = (f32)c[8] / 100000.0f;
        *(f32*)(node + 0x24) = (f32)c[9] / 100000.0f;
        *(s32*)(node + 0x2C) = c[6] - c[7];
        *(f32*)(node + 0x28) = (f32)c[5] / 100000.0f * (1.0f - 0.01f * lbl_803CB800 + 0.02 * lbl_803CB800 * (rand() % 256) / 256.0);
        *(s32*)(node + 0x40) = c[0x40 / 4];
        *(s32*)(node + 0x30) = c[0x2C / 4];
        *(f32*)(node + 0x34) = (f32)c[0x48 / 4] / 100000.0f;
        node[0x44] = c[0x4C / 4];
        *(s16*)(node + 0x48) = *(s16*)(node + 0x4A) = c[6];
        node[0x4C] = 1;
        node[0x4E] = 0;
        node[0x4D] = c[1];
        node[0x4F] = c[0x28 / 4];
        node = *(u8**)node;
    }
}

void fn_80031CA4(s32 arg0, u8* arg1) {
    u8* node = (u8*)lbl_803CBC84;
    u8* temp = NULL;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* tail;
    s32 taken = 0;
    s32 remaining;
    u8 tempHeader[0x60];

    node = *(u8**)(node + 0x4);
    while (node != NULL && (node[0x17] & 0x7F) != 5) {
        node = *(u8**)(node + 0x4);
    }

    remaining = *(s32*)(arg1 + 0x8);
    list = (u8*)lbl_803CBC74;
    if (node != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining == 0) {
            temp = tempHeader;
            *(u16*)(temp + 0x14) = taken & 0xFFF;
            if (taken != 0) {
                *(void**)(temp + 0xC) = lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(temp + 0xC) = NULL;
            }
            fn_800317C4(temp, (Vec*)arg0, arg1);
            tail = *(u8**)(node + 0xC);
            while (*(void**)tail != NULL) {
                tail = *(u8**)tail;
            }
            *(void**)tail = *(void**)(temp + 0xC);
            *(u16*)(node + 0x14) = (*(u16*)(node + 0x14) & 0xF000) |
                                   (((*(u16*)(node + 0x14) & 0xFFF) + (*(u16*)(temp + 0x14) & 0xFFF)) & 0xFFF);
        }
    } else {
        u8* group = (u8*)lbl_803CBC80;
        s32 i = 0;

        list = (u8*)lbl_803CBC74;
        lastTaken = NULL;
        remaining = *(s32*)(arg1 + 0x8);
        if (group != NULL) {
            while (list != NULL && remaining != 0) {
                lastTaken = list;
                list = *(u8**)list;
                i++;
                remaining--;
            }
            if (remaining == 0) {
                *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (i & 0xFFF);
                if (i != 0) {
                    *(void**)(group + 0xC) = lbl_803CBC74;
                    lbl_803CBC74 = list;
                    if (lastTaken != NULL) {
                        *(void**)lastTaken = NULL;
                    }
                } else {
                    *(void**)(group + 0xC) = NULL;
                }
            } else {
                group = NULL;
            }
        }
        if (group != NULL) {
            lbl_803CBC80 = *(void**)(group + 0x4);
            *(void**)(group + 0x8) = (void*)fn_80031034;
            group[0x16] = 0x11;
            group[0x17] = (group[0x17] & ~0x7F) | 5;
            group[0x17] |= 0x80;
            group[0x14] &= ~0xF0;
            *(void**)(group + 0x4) = NULL;
            *(void**)(group + 0x0) = NULL;

            prev = (u8*)&lbl_803CBC84;
            while (1) {
                u8* succ = *(u8**)(prev + 0x4);

                if (succ == NULL || succ[0x16] >= group[0x16]) {
                    break;
                }
                prev = succ;
            }
            {
                u8* succ = *(u8**)(prev + 0x4);

                *(void**)(group + 0x4) = succ;
                if (succ != NULL) {
                    *(void**)succ = group;
                }
                *(void**)group = prev;
                *(void**)(prev + 0x4) = group;
            }
            group[0x18] = 0;
            fn_800317C4(group, (Vec*)arg0, arg1);
        }
    }
}

void* fn_80031F34(void* head, s32 count) {
    void* result = head;

    if (count != 0) {
        u8* buf = _OSAllocFromHeap(0x20, count * 16);
        u8* cursor = buf;
        u8* node = head;
        s32 i = 0;
        Vec tmp;
        u8* p;
        s32 k;

        while (node != NULL) {
            if (i < count) {
                *(u8**)cursor = node;
                PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &tmp);
                *(f32*)(cursor + 0x4) = tmp.z;
                cursor += 0x8;
                i++;
            } else {
                OSReport(lbl_800E688C);
                break;
            }
            node = *(u8**)node;
        }
        fn_800C07BC(buf, buf + count * 8, count, 8, fn_80032038);
        result = *(void**)buf;

        p = buf;
        k = count;
        while (--k != 0) {
            *(u8**)(*(u8**)p) = *(u8**)(p + 0x8);
            p += 0x8;
        }
        *(void**)(*(u8**)p) = NULL;
        fn_800ACFB0(buf);
    }
    return result;
}

s32 fn_80032038(const f32* a, const f32* b) {
    f32 fa = a[1];
    f32 fb = b[1];

    if (fa > fb) {
        return 1;
    }
    if (fa < fb) {
        return -1;
    }
    return 0;
}

void fn_80032064(Vec* pos) {
    u8* cfg = (u8*)lbl_800F787C;
    u8* group;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* node;
    s32 taken = 0;
    s32 remaining = 1;
    s32 cfgWord;

    lbl_800F787C[0] = lbl_803CBD0C;
    group = (u8*)lbl_803CBC80;
    list = (u8*)lbl_803CBC74;

    if (group != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining != 0) {
            group = NULL;
        } else {
            *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (taken & 0xFFF);
            if (taken != 0) {
                *(u8**)(group + 0xC) = (u8*)lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(group + 0xC) = NULL;
            }
        }
    }

    if (group != NULL) {
    lbl_803CBC80 = *(void**)(group + 0x4);
    *(void**)(group + 0x8) = (void*)fn_8002E828;
    group[0x16] = 0x80;
    group[0x17] = (group[0x17] & ~0x7F) | 6;
    group[0x17] |= 0x80;
    group[0x14] &= ~0xF0;
    *(void**)(group + 0x4) = NULL;
    *(void**)(group + 0x0) = NULL;

    prev = (u8*)&lbl_803CBC84;
    while (1) {
        u8* succ = *(u8**)(prev + 0x4);

        if (succ == NULL || succ[0x16] >= group[0x16]) {
            break;
        }
        prev = succ;
    }
    {
        u8* succ = *(u8**)(prev + 0x4);

        *(void**)(group + 0x4) = succ;
        if (succ != NULL) {
            *(void**)succ = group;
        }
        *(void**)group = prev;
        *(void**)(prev + 0x4) = group;
    }

    node = *(u8**)(group + 0xC);
    *(u32*)(group + 0x10) = *(u32*)cfg;
    ((f32*)node)[1] = pos->x;
    ((f32*)node)[2] = pos->y;
    ((f32*)node)[3] = pos->z;
    *(s32*)(node + 0x40) = -0x100;
    *(u32*)(node + 0x18) = *(u32*)(cfg + 0x10);
    cfgWord = *(s32*)(cfg + 0x14);
    *(s16*)(node + 0x4A) = (s16)cfgWord;
    *(s32*)(node + 0x1C) = (s16)cfgWord;
    *(s32*)(node + 0x20) = cfgWord / 2;
    *(f32*)(node + 0x10) = (f32)*(u32*)(cfg + 0x8) / lbl_803CC614;
    *(f32*)(node + 0x3C) = *(f32*)(node + 0x10);
    *(f32*)(node + 0x38) = *(f32*)(node + 0x10);
    *(f32*)(node + 0x14) = (f32)*(u32*)(cfg + 0xC) / lbl_803CC614;
    node[0x4D] = (u8)*(u32*)(cfg + 0x4);
    }

    fn_8002A1CC(pos, cfg);
}

void fn_80032284(Vec* pos) {
    u32 cfg[0x11];
    u8* group;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* node;
    s32 taken = 0;
    s32 remaining = 1;

    memcpy(cfg, lbl_800F787C, 0x44);
    cfg[0] = lbl_803CBD0C;
    cfg[2] = 500000;
    cfg[3] = 714720;
    cfg[4] = 0xFF;
    cfg[5] = 0x20;

    group = (u8*)lbl_803CBC80;
    list = (u8*)lbl_803CBC74;
    if (group != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining != 0) {
            group = NULL;
        } else {
            *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (taken & 0xFFF);
            if (taken != 0) {
                *(void**)(group + 0xC) = lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(group + 0xC) = NULL;
            }
        }
    }

    if (group != NULL) {
        lbl_803CBC80 = *(void**)(group + 0x4);
        *(void**)(group + 0x8) = (void*)fn_8002E3DC;
        group[0x16] = 0;
        group[0x17] = (group[0x17] & ~0x7F) | 7;
        group[0x17] |= 0x80;
        group[0x14] &= ~0xF0;
        *(void**)(group + 0x4) = NULL;
        *(void**)(group + 0x0) = NULL;

        prev = (u8*)&lbl_803CBC84;
        while (1) {
            u8* succ = *(u8**)(prev + 0x4);

            if (succ == NULL || succ[0x16] >= group[0x16]) {
                break;
            }
            prev = succ;
        }
        {
            u8* succ = *(u8**)(prev + 0x4);

            *(void**)(group + 0x4) = succ;
            if (succ != NULL) {
                *(void**)succ = group;
            }
            *(void**)group = prev;
            *(void**)(prev + 0x4) = group;
        }

        node = *(u8**)(group + 0xC);
        *(u32*)(group + 0x10) = cfg[0];
        ((f32*)node)[1] = pos->x;
        ((f32*)node)[2] = pos->y;
        ((f32*)node)[3] = pos->z;
        *(s32*)(node + 0x40) = -0x100;
        node[0x43] = (u8)cfg[4];
        *(u32*)(node + 0x18) = cfg[4];
        *(s16*)(node + 0x4A) = (s16)cfg[5];
        *(s32*)(node + 0x1C) = (s16)cfg[5];
        *(s32*)(node + 0x20) = (s32)cfg[5] / 2;
        *(f32*)(node + 0x10) = (f32)cfg[2] / lbl_803CC614;
        *(f32*)(node + 0x3C) = *(f32*)(node + 0x10);
        *(f32*)(node + 0x38) = *(f32*)(node + 0x10);
        *(f32*)(node + 0x14) = (f32)cfg[3] / lbl_803CC614;
        node[0x4D] = (u8)cfg[1];
    }
}

void fn_800324EC(u16 id, s32 kind, s32 kind2, Vec* extra) {
    Vec pos;
    Vec pos2;
    u8* group;
    u8* list;
    u8* lastTaken = NULL;
    u8* prev;
    u8* node;
    s32 taken = 0;
    s32 remaining = 1;

    if (kind < 0 || kind >= 13 || hugeAnimStruct.objects[kind] == NULL) {
        return;
    }
    getAnimRelatedCoordinates(kind, id, &pos);
    if (kind2 >= 0 && kind2 < 13 && hugeAnimStruct.objects[kind2] != NULL) {
        getAnimRelatedCoordinates(kind2, id, &pos2);
        PSVECSubtract(&pos2, &pos, &pos2);
        PSVECScale(&pos2, lbl_803CC5F0, &pos2);
        PSVECAdd(&pos, &pos2, &pos);
    }

    lbl_800F787C[0] = lbl_803CBD0C;

    group = (u8*)lbl_803CBC80;
    list = (u8*)lbl_803CBC74;
    if (group != NULL) {
        while (list != NULL && remaining != 0) {
            lastTaken = list;
            list = *(u8**)list;
            taken++;
            remaining--;
        }
        if (remaining != 0) {
            group = NULL;
        } else {
            *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (taken & 0xFFF);
            if (taken != 0) {
                *(void**)(group + 0xC) = lbl_803CBC74;
                lbl_803CBC74 = list;
                if (lastTaken != NULL) {
                    *(void**)lastTaken = NULL;
                }
            } else {
                *(void**)(group + 0xC) = NULL;
            }
        }
    }

    if (group != NULL) {
        lbl_803CBC80 = *(void**)(group + 0x4);
        *(void**)(group + 0x8) = (void*)fn_8002E828;
        group[0x16] = 0x80;
        group[0x17] = (group[0x17] & ~0x7F) | 6;
        group[0x17] |= 0x80;
        group[0x14] &= ~0xF0;
        *(void**)(group + 0x4) = NULL;
        *(void**)(group + 0x0) = NULL;

        prev = (u8*)lbl_803CBC84;
        while (1) {
            u8* succ = *(u8**)(prev + 0x4);

            if (succ == NULL || succ[0x16] >= group[0x16]) {
                break;
            }
            prev = succ;
        }
        {
            u8* succ = *(u8**)(prev + 0x4);

            *(void**)(group + 0x4) = succ;
            if (succ != NULL) {
                *(void**)succ = group;
            }
            *(void**)group = prev;
            *(void**)(prev + 0x4) = group;
        }

        node = *(u8**)(group + 0xC);
        *(u32*)(group + 0x10) = lbl_800F787C[0];
        ((f32*)node)[1] = pos.x;
        ((f32*)node)[2] = pos.y;
        ((f32*)node)[3] = pos.z;
        *(s32*)(node + 0x40) = -0x100;
        *(u32*)(node + 0x18) = lbl_800F787C[4];
        *(s16*)(node + 0x4A) = (s16)lbl_800F787C[5];
        *(s32*)(node + 0x1C) = (s16)lbl_800F787C[5];
        *(s32*)(node + 0x20) = (s32)lbl_800F787C[5] / 2;
        *(f32*)(node + 0x10) = (f32)lbl_800F787C[2] / lbl_803CC614;
        *(f32*)(node + 0x3C) = *(f32*)(node + 0x10);
        *(f32*)(node + 0x38) = *(f32*)(node + 0x10);
        *(f32*)(node + 0x14) = (f32)lbl_800F787C[3] / lbl_803CC614;
        node[0x4D] = (u8)lbl_800F787C[1];
    }

    if (extra != NULL) {
        fn_8002A1CC(&pos, (u8*)extra);
    }
}

BOOL fn_800328E0(u8* group) {
    Mtx rot;
    GXTexObj texObj;
    Quaternion q;
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec dirc;
    Vec axis;
    Vec v;
    GXTlutObj tlutObj;
    ParticleGfx* gfx = (ParticleGfx*)lbl_8017EC00;
    Vec* quad;
    Vec* qp;
    u8* node;
    u8* paused;
    u8* base;
    u8* tex;
    s32 alive = 0;
    s32 idx;
    s32 i;
    s32 c;
    s32 ang;
    s32 r1;
    s32 r2;
    f32 s;
    f32 co;
    f32 sa;
    f32 ca;
    f32 speed;
    f32 mix;

    node = *(u8**)(group + 0xC);
    quad = gfx->quad;
    quad[0].z = 0.0f;
    quad[1].z = 0.0f;
    quad[0].x = 0.5f * -*(f32*)(node + 0x38);
    quad[0].y = 0.5f * -*(f32*)(node + 0x3C);
    quad[1].x = 0.5f * *(f32*)(node + 0x38);
    quad[1].y = 0.5f * -*(f32*)(node + 0x3C);
    quad[2].x = 0.5f * *(f32*)(node + 0x38);
    quad[2].y = 0.5f * *(f32*)(node + 0x3C);
    quad[2].z = 0.0f;
    quad[3].x = 0.5f * -*(f32*)(node + 0x38);
    quad[3].y = 0.5f * *(f32*)(node + 0x3C);
    quad[3].z = 0.0f;
    for (i = 0, qp = quad; i < 4; i++, qp++) {
        PSMTXMultVec(gfx->viewA, qp, qp);
    }

    memcpy(&dirc, group + 0x24, sizeof(Vec));
    s = (f32)acos(PSVECDotProduct(&up, &dirc));
    PSVECCrossProduct(&up, &dirc, &axis);
    s *= 0.5f;
    sa = sin(s);
    ca = cos(s);
    q.x = axis.x * sa;
    q.y = axis.y * sa;
    q.z = axis.z * sa;
    q.w = ca;
    PSMTXQuat(rot, &q);

    paused = lbl_80366158;
    do {
        if (*(s16*)(node + 0x48) > 0) {
            *(s16*)(node + 0x48) -= (paused[0x28] == 0);
            alive++;
            continue;
        }
        if (*(s16*)(node + 0x4A) != 0) {
            if (paused[0x28] == 0) {
                *(f32*)(node + 0x30) = 0.0f;
                *(f32*)(node + 0x28) = 0.0f;
                *(f32*)(node + 0x2C) = 0.16344418f * *(f32*)(node + 0x34);
                *(f32*)(node + 0x28) = 0.001f * (-*(f32*)(node + 0x10) * *(f32*)(node + 0x34)) + *(f32*)(node + 0x28);
                *(f32*)(node + 0x2C) = 0.001f * (-*(f32*)(node + 0x14) * *(f32*)(node + 0x34)) + *(f32*)(node + 0x2C);
                *(f32*)(node + 0x30) = 0.001f * (-*(f32*)(node + 0x18) * *(f32*)(node + 0x34)) + *(f32*)(node + 0x30);
                for (i = 0; i < 3; i++) {
                    c = node[0x40 + i] + (s8)node[0x44 + i];
                    if (c < 0) {
                        c = 0;
                    } else if (c > 0xFF) {
                        c = 0xFF;
                    }
                    node[0x40 + i] = c;
                    *(f32*)(node + 0x1C + i * 4) = *(f32*)(node + 0x28 + i * 4) / *(f32*)(node + 0x34);
                    *(f32*)(node + 0x10 + i * 4) = *(f32*)(node + 0x10 + i * 4) + *(f32*)(node + 0x1C + i * 4);
                    *(f32*)(node + 0x4 + i * 4) = *(f32*)(node + 0x4 + i * 4) + *(f32*)(node + 0x10 + i * 4);
                }
                c = node[0x40 + i] + (s8)node[0x44 + i];
                if (c < 0) {
                    c = 0;
                } else if (c > 0xFF) {
                    c = 0xFF;
                }
                node[0x40 + i] = c;
                if (*(f32*)(node + 0x14) > 0.0f && *(f32*)(node + 0x8) >= *(f32*)(group + 0x3C)) {
                    *(f32*)(node + 0x14) = *(f32*)(node + 0x14) * *(f32*)(group + 0x38);
                    *(s16*)(node + 0x4A) -= 1;
                }
                if (fabs(*(f32*)(node + 0x4)) > 300.0 || fabs(*(f32*)(node + 0xC)) > 300.0) {
                    *(s16*)(node + 0x4A) = 0;
                }
            }
            base = *(u8**)(group + 0x10);
            idx = node[0x4D];
            if (base == NULL) {
                GXSetTevOrder(0, 0, 0, 4);
            } else {
                GXSetTevOrder(0, 0, 1, 4);
                tex = base + (*(u16*)((u8*)(base + idx * 0x20) + 0x20)) * 0x20 + 0x4;
                if (*(void**)(tex + 0x4) != NULL) {
                    GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
                    GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
                    GXLoadTlut(&tlutObj, 0);
                } else {
                    GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
                }
                GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
                GXLoadTexObj(&texObj, 1);
            }
            GXBegin(0x80, 0, 4);
            for (i = 0; i < 4; i++) {
                u16* uv = (u16*)(lbl_800F7860 + (node[0x4E] + i) * 4);

                GXWGFifo.f32 = *(f32*)(node + 0x4) + quad[i].x;
                GXWGFifo.f32 = *(f32*)(node + 0x8) + quad[i].y;
                GXWGFifo.f32 = *(f32*)(node + 0xC) + quad[i].z;
                GXWGFifo.u32 = *(u32*)(node + 0x40);
                GXWGFifo.f32 = (f32)uv[0];
                GXWGFifo.f32 = (f32)uv[1];
            }
            alive++;
            continue;
        }
        if (*(s32*)(group + 0x34) == 0) {
            continue;
        }
        mix = lbl_803CB7FC;
        ang = (s32)(512.0f * (1.0f - mix) + 512.0f * mix * (f32)rand() / 32767.0f);
        if (ang < 0) {
            c = -ang;
        } else {
            c = ang;
        }
        c &= 0x7FF;
        if (c >= 0x401) {
            c = 0x800 - c;
        }
        ca = gfx->cosTable[c];
        c = abs(ang + 0x600) & 0x7FF;
        if (c >= 0x401) {
            c = 0x800 - c;
        }
        sa = gfx->cosTable[c];
        r1 = rand();
        r2 = rand();
        speed = *(f32*)(group + 0x30) / 60.0f * (f32)(0x5A + (r2 & 0xF)) / 100.0f / 0.001f;
        *(f32*)(node + 0x34) = 0.001f;
        *(f32*)(node + 0x4) = *(f32*)(group + 0x18);
        *(f32*)(node + 0x8) = *(f32*)(group + 0x1C);
        *(f32*)(node + 0xC) = *(f32*)(group + 0x20);
        v.x = speed * ca * fn_800335EC(r1 - 0x600);
        v.y = -speed * sa;
        v.z = speed * ca * fn_800335EC(r1);
        v.y += 0.16344418f;
        PSMTXMultVec(rot, &v, &v);
        *(f32*)(node + 0x10) = v.x;
        *(f32*)(node + 0x14) = v.y;
        *(f32*)(node + 0x18) = v.z;
        *(f32*)(node + 0x38) = *(f32*)(group + 0x44);
        *(f32*)(node + 0x3C) = *(f32*)(group + 0x44);
        *(u32*)(node + 0x40) = *(u32*)(group + 0x40);
        *(s32*)(node + 0x44) = 0;
        *(s16*)(node + 0x4A) = 2;
        *(s16*)(node + 0x48) = r1 & lbl_803CB7F8;
        node[0x4D] = 0xFF;
        alive++;
    } while ((node = *(u8**)node) != NULL);

    if (*(s32*)(group + 0x34) > 0) {
        *(s32*)(group + 0x34) -= 1;
    }
    return alive == 0;
}

void* fn_800330CC(s32 count, void* owner, Vec* pos, Vec* vel, s32 a7, u32 a8, f32 f1, f32 f2) {
    u8* group = (u8*)lbl_803CBC80;
    u8* list = (u8*)lbl_803CBC74;
    u8* lastTaken = NULL;
    u8* prev;
    s32 taken = 0;
    s32 remaining = count;

    if (group == NULL) {
        return NULL;
    }
    while (list != NULL && remaining != 0) {
        lastTaken = list;
        list = *(u8**)list;
        taken++;
        remaining--;
    }
    if (remaining != 0) {
        return NULL;
    }
    *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (taken & 0xFFF);
    if (taken != 0) {
        *(u8**)(group + 0xC) = (u8*)lbl_803CBC74;
        lbl_803CBC74 = list;
        if (lastTaken != NULL) {
            *(void**)lastTaken = NULL;
        }
    } else {
        *(void**)(group + 0xC) = NULL;
    }

    lbl_803CBC80 = *(void**)(group + 0x4);
    *(void**)(group + 0x8) = (void*)fn_800328E0;
    group[0x16] = 0x80;
    group[0x17] = (group[0x17] & ~0x7F) | 1;
    group[0x17] |= 0x80;
    group[0x14] &= ~0xF0;
    *(void**)(group + 0x4) = NULL;
    *(void**)(group + 0x0) = NULL;

    prev = (u8*)&lbl_803CBC84;
    while (1) {
        u8* succ = *(u8**)(prev + 0x4);

        if (succ == NULL || succ[0x16] >= group[0x16]) {
            break;
        }
        prev = succ;
    }
    {
        u8* succ = *(u8**)(prev + 0x4);

        *(void**)(group + 0x4) = succ;
        if (succ != NULL) {
            *(void**)succ = group;
        }
        *(void**)group = prev;
        *(void**)(prev + 0x4) = group;
    }

    *(u32*)(group + 0x10) = a8;
    memcpy(group + 0x18, pos, 0xC);
    memcpy(group + 0x24, vel, 0xC);
    *(f32*)(group + 0x30) = f1;
    *(s32*)(group + 0x34) = a7;
    *(f32*)(group + 0x38) = lbl_803CC6D0;
    *(f32*)(group + 0x3C) = lbl_803CC6D4;
    *(void**)(group + 0x40) = owner;
    *(f32*)(group + 0x44) = f2;
    return group;
}

void fn_800332B8(Vec* in, Vec* out, f32 lo1, f32 hi1, f32 lo2, f32 hi2) {
    Vec axis;
    Vec cross;
    Quaternion quat;
    f32 angle;
    s32 a;
    s32 b;
    s32 idx;
    s32 span;

    if (in != NULL) {
        memcpy(&axis, in, 0xC);
    } else {
        memcpy(&axis, lbl_800E6778, 0xC);
    }

    a = (s32)(lbl_803CC654 * (lo1 / lbl_803CC60C) + lbl_803CC5F0);
    if (hi1 != lo1) {
        span = (s32)(lbl_803CC654 * ((hi1 - lo1) / lbl_803CC60C) + lbl_803CC5F0);
        a += rand() % span;
    }
    idx = a & 0x7FF;
    if (idx >= 0x401) {
        idx = 0x800 - idx;
    }
    out->x = maybeCosineArray[idx];
    idx = (a + 0x600) & 0x7FF;
    if (idx >= 0x401) {
        idx = 0x800 - idx;
    }
    out->y = maybeCosineArray[idx];

    b = (s32)(lbl_803CC654 * (lo2 / lbl_803CC60C) + lbl_803CC5F0);
    if (hi2 != lo2) {
        span = (s32)(lbl_803CC654 * ((hi2 - lo2) / lbl_803CC60C) + lbl_803CC5F0);
        b += rand() % span;
    }
    idx = b & 0x7FF;
    if (idx >= 0x401) {
        idx = 0x800 - idx;
    }
    angle = maybeCosineArray[idx];
    out->x *= angle;
    out->z = angle;

    if (in != NULL && PSVECMag(&axis) != lbl_803CC5F4) {
        PSVECCrossProduct(&axis, out, &cross);
        if (PSVECMag(&cross) != lbl_803CC5F4) {
            C_QUATRotAxisRad(&quat, &cross, angle);
        }
    }
}

f32 fn_800335BC(s32 angle) {
    s32 idx = angle;
    s32 sign = idx >> 31;

    idx = (idx ^ sign) - sign;
    idx &= 0x7FF;
    if (idx >= 0x401) {
        idx = 0x800 - idx;
    }
    return maybeCosineArray[idx];
}

f32 fn_800335EC(s32 angle) {
    s32 idx = angle + 0x600;

    if (idx < 0) {
        idx = -idx;
    }
    idx &= 0x7FF;
    if (idx >= 0x401) {
        idx = 0x800 - idx;
    }
    return maybeCosineArray[idx];
}

void fn_80033620(u8* base) {
    u8* node = *(u8**)(base + 0xC);
    s32 count = 0;

    while (node != NULL && (*(u16*)(base + 0x14) & 0xFFF) > count) {
        u8* next = *(u8**)node;

        if (*(s16*)(node + 0x48) <= 0 && *(s16*)(node + 0x4A) != 0) {
            Vec tmp;
            Vec cand;
            f32 bestZ;
            u8* best = NULL;
            u8* q;
            void* nodeNext;
            void* bestNext;
            u8 saved[0x60];

            PSMTXMultVec(lbl_8017FFE0, (Vec*)(node + 0x4), &tmp);
            bestZ = tmp.z;
            for (q = next; q != NULL; q = *(u8**)q) {
                if (*(s16*)(q + 0x48) <= 0 && *(s16*)(q + 0x4A) != 0) {
                    PSMTXMultVec(lbl_8017FFE0, (Vec*)(q + 0x4), &cand);
                    if (bestZ > cand.z) {
                        best = q;
                        bestZ = cand.z;
                    }
                }
            }
            if (best != NULL) {
                nodeNext = *(void**)node;
                bestNext = *(void**)best;
                memcpy(saved, node, 0x60);
                memcpy(node, best, 0x60);
                memcpy(best, saved, 0x60);
                *(void**)node = nodeNext;
                *(void**)best = bestNext;
            }
        }
        node = next;
        count++;
    }
}

void fn_80033794(void* particles) {
    void** node = particles;

    if (node == NULL) {
        return;
    }
    while (*node != NULL) {
        node = *node;
    }
    *node = lbl_803CBC74;
    lbl_803CBC74 = particles;
}

void* fn_800337CC(void* buf, int count, int requireAll) {
    s32 taken = 0;
    ParticleNode* cur = lbl_803CBC74;
    ParticleNode* last = NULL;

    if (buf != NULL) {
        while (cur != NULL && count != 0) {
            last = cur;
            cur = cur->next;
            taken++;
            count--;
        }
        if (requireAll != 0 && count != 0) {
            return NULL;
        }
        ((ParticleGroup*)buf)->count = taken;
        if (taken != 0) {
            ((ParticleGroup*)buf)->nodes = lbl_803CBC74;
            lbl_803CBC74 = cur;
            if (last != NULL) {
                last->next = NULL;
            }
        } else {
            ((ParticleGroup*)buf)->nodes = NULL;
        }
    }
    return buf;
}

void pitchingMachinePitching(u8 arg0) {
    u8* node = *(u8**)(lbl_803CBC84 + 0x4);
    u8* next;
    u8* prev;
    u8* succ;
    u8* tail;

    while (node != NULL) {
        next = *(u8**)(node + 0x4);
        if ((node[0x17] & 0x7F) == arg0 && *(void**)(node + 0x8) != NULL) {
            prev = *(u8**)node;
            succ = *(u8**)(node + 0x4);
            if (prev != NULL) {
                *(void**)(prev + 0x4) = succ;
            }
            if (succ != NULL) {
                *(void**)succ = prev;
            }
            *(void**)(node + 0x8) = NULL;

            tail = *(u8**)(node + 0xC);
            if (tail != NULL) {
                while (*(void**)tail != NULL) {
                    tail = *(u8**)tail;
                }
                *(void**)tail = lbl_803CBC74;
                lbl_803CBC74 = *(void**)(node + 0xC);
            }
            *(void**)node = NULL;
            *(void**)(node + 0x4) = lbl_803CBC80;
            lbl_803CBC80 = node;
        }
        node = next;
    }
}

BOOL fn_80033928(u8 id) {
    u8* node = *(u8**)(lbl_803CBC84 + 0x4);

    while (node != NULL) {
        if ((node[0x17] & 0x7F) == id) {
            return TRUE;
        }
        node = *(u8**)(node + 0x4);
    }
    return FALSE;
}

void fn_80033964(void* effect) {
    u8* node = effect;
    u8* prev;
    u8* succ;
    u8* sub;
    u8* tail;

    if (*(void**)(node + 0x8) == NULL) {
        return;
    }
    prev = *(u8**)node;
    succ = *(u8**)(node + 0x4);
    if (prev != NULL) {
        *(void**)(prev + 0x4) = succ;
    }
    if (succ != NULL) {
        *(void**)succ = prev;
    }
    *(void**)(node + 0x8) = NULL;

    sub = *(u8**)(node + 0xC);
    tail = sub;
    while (tail != NULL && *(void**)tail != NULL) {
        tail = *(u8**)tail;
    }
    if (tail != NULL) {
        *(void**)tail = lbl_803CBC74;
        lbl_803CBC74 = sub;
    }
    *(void**)node = NULL;
    *(void**)(node + 0x4) = lbl_803CBC80;
    lbl_803CBC80 = node;
}

void* fn_800339F0(int arg0, u8 arg1) {
    u8* node = (u8*)arg0;

    if (node == NULL) {
        node = lbl_803CBC84;
    }
    node = *(u8**)(node + 0x4);
    while (node != NULL) {
        if ((node[0x17] & 0x7F) == arg1) {
            return node;
        }
        node = *(u8**)(node + 0x4);
    }
    return NULL;
}

void* allocParticleEffect(void* func, int arg1, int arg2, int arg3, int arg4, u8 arg5) {
    u8* group = (u8*)lbl_803CBC80;
    u8* list = (u8*)lbl_803CBC74;
    u8* lastTaken = NULL;
    u8* prev;
    s32 taken = 0;
    s32 remaining = arg3;

    if (group == NULL) {
        return NULL;
    }
    while (list != NULL && remaining != 0) {
        lastTaken = list;
        list = *(u8**)list;
        taken++;
        remaining--;
    }
    if (arg4 != 0 && remaining != 0) {
        return NULL;
    }
    *(u16*)(group + 0x14) = (*(u16*)(group + 0x14) & 0xF000) | (taken & 0xFFF);
    if (taken != 0) {
        *(void**)(group + 0xC) = lbl_803CBC74;
        lbl_803CBC74 = list;
        if (lastTaken != NULL) {
            *(void**)lastTaken = NULL;
        }
    } else {
        *(void**)(group + 0xC) = NULL;
    }

    lbl_803CBC80 = *(void**)(group + 0x4);
    *(void**)(group + 0x8) = func;
    group[0x16] = arg1;
    group[0x17] = (group[0x17] & ~0x7F) | (arg5 & 0x7F);
    group[0x17] |= 0x80;
    group[0x14] = (group[0x14] & ~0xF0) | ((arg2 & 0xF) << 4);
    *(void**)(group + 0x4) = NULL;
    *(void**)(group + 0x0) = NULL;

    prev = (u8*)&lbl_803CBC84;
    while (1) {
        u8* succ = *(u8**)(prev + 0x4);

        if (succ == NULL || succ[0x16] >= group[0x16]) {
            break;
        }
        prev = succ;
    }
    {
        u8* succ = *(u8**)(prev + 0x4);

        *(void**)(group + 0x4) = succ;
        if (succ != NULL) {
            *(void**)succ = group;
        }
        *(void**)group = prev;
        *(void**)(prev + 0x4) = group;
    }
    return group;
}

void fn_80033B58(u8* base, s32 idx, s32 wrapS, s32 wrapT) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    u8* tex;

    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
        return;
    }
    GXSetTevOrder(0, 0, 1, 4);
    tex = base + (*(u16*)(base + idx * 0x20 + 0x20)) * 0x20 + 0x4;
    if (*(void**)(tex + 0x4) != NULL) {
        GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), wrapS, wrapT, 0, 0);
        GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
        GXLoadTlut(&tlutObj, 0);
    } else {
        GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), wrapS, wrapT, 0);
    }
    GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
    GXLoadTexObj(&texObj, 1);
}

void fn_80033CC8(u8* item, u8* base) {
    GXTexObj texObj;
    GXTlutObj tlutObj;
    u8 texIdx = item[0x4D];
    u8* tex;
    s32 k;
    s32 n;
    s32 j;

    if (base == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetTevOrder(0, 0, 1, 4);
        tex = base + (*(u16*)(base + texIdx * 0x20 + 0x20)) * 0x20 + 0x4;
        if (*(void**)(tex + 0x4) != NULL) {
            GXInitTexObjCI(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0, 0);
            GXInitTlutObj(&tlutObj, *(void**)(tex + 0x4), *(u8*)(tex + 0x1A), *(u16*)(tex + 0x18));
            GXLoadTlut(&tlutObj, 0);
        } else {
            GXInitTexObj(&texObj, *(void**)tex, *(u16*)(tex + 0xA), *(u16*)(tex + 0x8), *(u8*)(tex + 0x17), 0, 0, 0);
        }
        GXInitTexObjLOD(&texObj, 1, 1, (f32)tex[0x15], (f32)tex[0x16], *(f32*)(tex + 0x10), 0, 0, 0);
        GXLoadTexObj(&texObj, 1);
    }

    GXBegin(0x80, 0, 4);
    k = 0;
    for (n = 0; n < 2; n++) {
        for (j = 0; j < 2; j++) {
            f32* corner = &lbl_80180010[n * 2 + j].x;
            u16* uv = (u16*)(lbl_800F7860 + (item[0x4E] + k) * 4);

            GXWGFifo.f32 = *(f32*)(item + 0x4) + corner[0];
            GXWGFifo.f32 = *(f32*)(item + 0x8) + corner[1];
            GXWGFifo.f32 = *(f32*)(item + 0xC) + corner[2];
            GXWGFifo.u32 = *(u32*)(item + 0x40);
            GXWGFifo.f32 = (f32)uv[0];
            GXWGFifo.f32 = (f32)uv[1];
            k++;
        }
    }
}

void setParticleXform(f32 scaleX, f32 scaleY, f32 rot) {
    Mtx xform;
    Mtx rotMtx;
    int i;

    lbl_80180010[0].x = 0.5f * -scaleX;
    lbl_80180010[0].y = 0.5f * -scaleY;
    lbl_80180010[0].z = 0.0f;
    lbl_80180010[1].x = 0.5f * scaleX;
    lbl_80180010[1].y = 0.5f * -scaleY;
    lbl_80180010[1].z = 0.0f;
    lbl_80180010[2].x = 0.5f * scaleX;
    lbl_80180010[2].y = 0.5f * scaleY;
    lbl_80180010[2].z = 0.0f;
    lbl_80180010[3].x = 0.5f * -scaleX;
    lbl_80180010[3].y = 0.5f * scaleY;
    lbl_80180010[3].z = 0.0f;
    PSMTXRotRad(rotMtx, 'z', MTXDegToRad(rot));
    PSMTXConcat(graphicRelatedStructMaybe.mtx, rotMtx, xform);
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(xform, &lbl_80180010[i], &lbl_80180010[i]);
    }
}

void fn_8003403C(f32 x, f32 y) {
    f32 k = lbl_803CC5F0;
    s32 i;

    lbl_80180010[0].x = k * -x;
    lbl_80180010[0].y = k * -y;
    lbl_80180010[0].z = lbl_803CC5F4;
    lbl_80180010[1].x = k * x;
    lbl_80180010[1].y = k * -y;
    lbl_80180010[1].z = lbl_803CC5F4;
    lbl_80180010[2].x = k * x;
    lbl_80180010[2].y = k * y;
    lbl_80180010[2].z = lbl_803CC5F4;
    lbl_80180010[3].x = k * -x;
    lbl_80180010[3].y = k * y;
    lbl_80180010[3].z = lbl_803CC5F4;
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(graphicRelatedStructMaybe.mtx, &lbl_80180010[i], &lbl_80180010[i]);
    }
}

void fn_800340F4(Mtx dest) {
    PSMTXCopy(graphicRelatedStructMaybe.mtx, dest);
}

void fn_80034120(Mtx dest) {
    PSMTXCopy(lbl_8017FFE0, dest);
}

void fn_8003414C(Mtx src) {
    u8* base = lbl_8017EC00;
    f32* quad = (f32*)(base + 0x1410);
    s32 i;

    PSMTXCopy(src, (void*)(base + 0x13E0));
    fn_800118AC(src, base + 0x13A8);
    PSMTXCopy((void*)(base + 0x13A8), (void*)(base + 0x1378));
    ((f32*)(base + 0x1378))[3] = lbl_803CC5F4;
    ((f32*)(base + 0x1378))[7] = lbl_803CC5F4;
    ((f32*)(base + 0x1378))[11] = lbl_803CC5F4;

    quad[0] = lbl_803CC650;
    quad[1] = lbl_803CC650;
    quad[2] = lbl_803CC5F4;
    quad[3] = lbl_803CC5F0;
    quad[4] = lbl_803CC650;
    quad[5] = lbl_803CC5F4;
    quad[6] = lbl_803CC5F0;
    quad[7] = lbl_803CC5F0;
    quad[8] = lbl_803CC5F4;
    quad[9] = lbl_803CC650;
    quad[10] = lbl_803CC5F0;
    quad[11] = lbl_803CC5F4;

    for (i = 0; i < 4; i++) {
        PSMTXMultVec((void*)(base + 0x1378), (Vec*)&quad[i * 3], (Vec*)&quad[i * 3]);
    }
}

void minigamesSetSomePointers(void) {
    s32 i;

    lbl_803CBC78 = 1;
    memset(startOfMinigamePtrStruct, 0, 0x78000);
    for (i = 0; i < 0x13FF; i++) {
        *(u8**)(startOfMinigamePtrStruct + i * 0x60) = startOfMinigamePtrStruct + (i + 1) * 0x60;
    }
    lbl_803CBC74 = startOfMinigamePtrStruct;
    lbl_803CBC78 = 0;
    *(void**)lbl_803CBC84 = NULL;
    *(void**)(lbl_803CBC84 + 0x4) = NULL;
    memset(lbl_801F8040, 0, 0x600);
    for (i = 0; i < 0xF; i++) {
        *(u8**)(lbl_801F8040 + i * 0x60 + 0x4) = lbl_801F8040 + (i + 1) * 0x60;
    }
    lbl_803CBC80 = lbl_801F8040;
    for (i = 0; i <= 0x400; i++) {
        maybeCosineArray[i] = (f32)cos(pi * (double)i / lbl_803CC6E0);
    }
    lbl_803CBC7C = 0;
}

void minigamesGXStuff(void) {
    u8* node;
    u8* next;
    u8* prev;
    u8* sub;
    u8* tail;
    BOOL result;
    GXTexObj texObj;

    if (lbl_803CBC78 != 0) {
        lbl_803CBC78 = 0;
        node = *(u8**)(lbl_803CBC84 + 0x4);
        while (node != NULL) {
            next = *(u8**)(node + 0x4);
            if (*(void**)(node + 0x8) != NULL) {
                prev = *(u8**)(node + 0x0);
                if (prev != NULL) {
                    *(u8**)(prev + 0x4) = next;
                }
                if (next != NULL) {
                    *(u8**)(next + 0x0) = prev;
                }
                *(void**)(node + 0x8) = NULL;
                sub = *(u8**)(node + 0xC);
                tail = sub;
                if (tail != NULL) {
                    while (*(u8**)tail != NULL) {
                        tail = *(u8**)tail;
                    }
                    *(void**)tail = lbl_803CBC74;
                    lbl_803CBC74 = sub;
                }
                *(void**)(node + 0x0) = NULL;
                *(void**)(node + 0x4) = lbl_803CBC80;
                lbl_803CBC80 = node;
            }
            node = next;
        }
        *(void**)(lbl_803CBC84 + 0x4) = NULL;
        return;
    }

    node = *(u8**)(lbl_803CBC84 + 0x4);
    if (node == NULL) {
        return;
    }

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetCullMode(0);
    GXInitTexObj(&texObj, lbl_800F7840, 4, 4, 4, 0, 0, 0);
    GXInitTexObjLOD(&texObj, 1, 1, lbl_803CC5F4, lbl_803CC5F4, lbl_803CC5F4, 0, 0, 0);
    GXLoadTexObj(&texObj, 0);
    GXSetTevColorIn(0, 0xF, 0xA, 8, 0xF);
    GXSetTevAlphaIn(0, 7, 5, 4, 7);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 0, 0);
    GXSetProjection((void*)returnFloatFromModeIndex(returnsCurrentMode()), 0);
    GXLoadPosMtxImm(lbl_8017FFE0, 0);
    GXSetCurrentMtx(0);
    SetFogNone();

    node = *(u8**)(lbl_803CBC84 + 0x4);
    while (node != NULL) {
        result = FALSE;
        if (*(void**)(node + 0x8) != NULL) {
            result = ((BOOL (*)(u8*))*(void**)(node + 0x8))(node);
        }
        next = *(u8**)(node + 0x4);
        if (result != FALSE && *(void**)(node + 0x8) != NULL) {
            prev = *(u8**)(node + 0x0);
            if (prev != NULL) {
                *(u8**)(prev + 0x4) = next;
            }
            if (next != NULL) {
                *(u8**)(next + 0x0) = prev;
            }
            *(void**)(node + 0x8) = NULL;
            sub = *(u8**)(node + 0xC);
            tail = sub;
            if (tail != NULL) {
                while (*(u8**)tail != NULL) {
                    tail = *(u8**)tail;
                }
                *(void**)tail = lbl_803CBC74;
                lbl_803CBC74 = sub;
            }
            *(void**)(node + 0x0) = NULL;
            *(void**)(node + 0x4) = lbl_803CBC80;
            lbl_803CBC80 = node;
        }
        node = next;
    }
}

void minigamesSetSomePointers2(void) {
    s32 i;

    memset(startOfMinigamePtrStruct, 0, 0x78000);
    for (i = 0; i < 0x13FF; i++) {
        *(u8**)(startOfMinigamePtrStruct + i * 0x60) = startOfMinigamePtrStruct + (i + 1) * 0x60;
    }
    lbl_803CBC74 = startOfMinigamePtrStruct;
    lbl_803CBC78 = 0;
    *(void**)lbl_803CBC84 = NULL;
    *(void**)(lbl_803CBC84 + 0x4) = NULL;
    memset(lbl_801F8040, 0, 0x600);
    for (i = 0; i < 0xF; i++) {
        *(u8**)(lbl_801F8040 + i * 0x60 + 0x4) = lbl_801F8040 + (i + 1) * 0x60;
    }
    lbl_803CBC80 = lbl_801F8040;
    for (i = 0; i <= 0x400; i++) {
        maybeCosineArray[i] = (f32)cos(pi * (double)i / lbl_803CC6E0);
    }
    lbl_803CBC7C = 0;
}
