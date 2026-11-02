#include "Unknown/File_0x80011ca8.h"
#include "Unknown/File_0x80025ddc.h"
#include "string.h"

#define MODEL_ENTRY_SIZE 0x90
#define NO_BONE          0xFFFF
#define SNAP_COUNT       6

typedef struct ModelSnap {
    /* 0x00 */ u32 w00;
    /* 0x04 */ u32 w04;
    /* 0x08 */ u32 w08;
    /* 0x0C */ u32 w0C;
    /* 0x10 */ u8 data10[0x20];
    /* 0x30 */ u32 w30;
    /* 0x34 */ u8 data34[0x28];
    /* 0x5C */ u8 b5C;
    /* 0x5D */ u8 _5D[3];
    /* 0x60 */ u8 slot;
    /* 0x61 */ u8 _61[3];
} ModelSnap; // size: 0x64

typedef struct ModelSnapEntry {
    ModelSnap a;
    ModelSnap b;
    u8 _C8[0xC];
} ModelSnapEntry; // size: 0xD4

typedef struct ModelSnapGroup {
    ModelSnapEntry e[3];
} ModelSnapGroup; // size: 0x27C

typedef struct ModelPartNode {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ void* link;
} ModelPartNode;

typedef struct ModelPartTable {
    /* 0x00 */ u8 _00[0x06];
    /* 0x06 */ u16 count;
    /* 0x08 */ u8 _08[0x18 - 0x08];
    /* 0x18 */ ModelPartNode** nodes;
} ModelPartTable;

typedef struct ModelEntry {
    /* 0x00 */ u8 _00[0x34];
    /* 0x34 */ ModelPartTable* parts;
    /* 0x38 */ u8 _38[MODEL_ENTRY_SIZE - 0x38];
} ModelEntry;

typedef struct ModelActor {
    /* 0x00 */ u8 _00[0x18];
    /* 0x18 */ ModelPartNode** nodes;
} ModelActor;

typedef struct ModelPair {
    ModelSnap s[2];
} ModelPair;

typedef struct ModelObject {
    /* 0x000 */ void* actors[1];
    /* 0x004 */ u8 _004[0x30 - 0x04];
    /* 0x030 */ ModelPair* pair;
    /* 0x034 */ u8 _034[0x162 - 0x34];
    /* 0x162 */ u16 partBones[(0x252 - 0x162) / 2];
    /* 0x252 */ E(s8, CHAR_ID) charId;
    /* 0x253 */ u8 _253[0x254 - 0x253];
    /* 0x254 */ s8 slot;
    /* 0x255 */ u8 _255[0x25A - 0x255];
    /* 0x25A */ u8 flag25A;
    /* 0x25B */ u8 flag25B;
} ModelObject;

extern struct {
    /* 0x0000 */ u8 _0000[0x13C];
    /* 0x013C */ ModelEntry* entries;
    /* 0x0140 */ ModelSnapGroup groups[17];
    /* 0x2B7C */ u8 _2B7C[0x2C50 - 0x2B7C];
    /* 0x2C50 */ ModelObject* objects[(0x3154 - 0x2C50) / 4];
} hugeAnimStruct;

extern u16 lbl_800EEAAC[];
extern u8 handAttachBoneIDs[8];

static inline void copySnap(ModelSnap* dst, ModelSnap* src) {
    dst->w00 = src->w00;
    dst->slot = src->slot;
    dst->w04 = src->w04;
    dst->w08 = src->w08;
    dst->w0C = src->w0C;
    dst->w30 = src->w30;
    dst->b5C = src->b5C;
    memcpy(dst->data10, src->data10, sizeof(dst->data10));
    memcpy(dst->data34, src->data34, sizeof(dst->data34));
}

static inline void attachHandNode(ModelObject* obj, int flag) {
    ModelObject* hugeObj;
    ModelPair* owner;
    ModelPartNode* node;
    ModelPartTable* parts;
    u16 bone;
    s32 n;
    s32 i;

    hugeObj = hugeAnimStruct.objects[obj->slot];
    if (hugeObj != NULL) {
        bone = hugeObj->partBones[handAttachBoneIDs[flag]];
    } else {
        bone = NO_BONE;
    }

    if (bone != NO_BONE) {
        owner = hugeObj->pair;
        n = (s16)lbl_800EEAAC[hugeObj->charId];
        if (n >= 0 && owner != NULL) {
            node = ((ModelActor*)hugeObj->actors[0])->nodes[bone];
            if (flag & 1) {
                parts = hugeAnimStruct.entries[owner->s[1].slot].parts;
            } else {
                parts = hugeAnimStruct.entries[owner->s[0].slot].parts;
            }
            if (parts != NULL) {
                i = parts->count;
                do {
                    ModelPartNode* cand = parts->nodes[--i];
                    if (cand->link != NULL) {
                        node->link = cand->link;
                        break;
                    }
                } while (i != 0);
            }
        }
    }
}

BOOL fn_80011CA8(void* objPtr, s32 arg1, s32 arg2) {
    ModelObject* obj = objPtr;
    ModelSnap tmp[SNAP_COUNT];
    u8 used[SNAP_COUNT] = { 0, 0, 0, 0, 0, 0 };
    ModelSnapGroup* grp;
    int i;
    int k;
    int selA;
    int selB;

    grp = &hugeAnimStruct.groups[obj->slot];
    copySnap(&tmp[grp->e[0].a.slot % SNAP_COUNT], &grp->e[0].a);
    copySnap(&tmp[grp->e[0].b.slot % SNAP_COUNT], &grp->e[0].b);
    copySnap(&tmp[grp->e[1].a.slot % SNAP_COUNT], &grp->e[1].a);
    copySnap(&tmp[grp->e[1].b.slot % SNAP_COUNT], &grp->e[1].b);
    copySnap(&tmp[grp->e[2].a.slot % SNAP_COUNT], &grp->e[2].a);
    copySnap(&tmp[grp->e[2].b.slot % SNAP_COUNT], &grp->e[2].b);

    if ((u32)(arg1 - 2) > 2) {
        if (obj->flag25B != 0) {
            selA = 2;
            selB = 3;
        } else {
            selA = 4;
            selB = 5;
        }
    } else {
        if (obj->flag25A != 0) {
            selA = 4;
            selB = 1;
        } else {
            selA = 0;
            selB = 3;
        }
    }

    copySnap(&obj->pair->s[0], &tmp[selA]);
    copySnap(&obj->pair->s[1], &tmp[selB]);
    used[selA] = 1;
    used[selB] = 1;

    k = 0;
    for (i = 0; i < SNAP_COUNT; i++) {
        if (used[i] == 0) {
            switch (k) {
            case 0:
                copySnap(&grp->e[1].a, &tmp[i]);
                break;
            case 1:
                copySnap(&grp->e[1].b, &tmp[i]);
                break;
            case 2:
                copySnap(&grp->e[2].a, &tmp[i]);
                break;
            case 3:
                copySnap(&grp->e[2].b, &tmp[i]);
                break;
            }
            k++;
        }
    }

    attachHandNode(obj, 0);
    attachHandNode(obj, 1);

    actorRelated(&obj->pair->s[0].w04, arg1, arg2);
    actorRelated(&obj->pair->s[1].w04, arg1, arg2);
    return TRUE;
}
