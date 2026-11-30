#include "Unknown/File_0x80021ca4.h"
#include "Unknown/dvdsys.h"
#include "Unknown/File_0x800a7568.h"
#include "Unknown/File_0x800acf14.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x80022634.h"
#include "game/match_setup/match_loading.h"
#include <string.h>

// 0x80021AC8-0x80022DAC: the character / stadium file-loading translation unit,
// one unit by its .data order (docs/splits.md, 2026-11-21): the former
// File_0x80021ca4.c and File_0x80022634.c plus unowned functions that have no
// C yet.

typedef void (*HandItemCallback)(void* src, void* dest, u32 key);

typedef struct HandItemLoad {
    /* 0x00 */ void* src;
    /* 0x04 */ void* dest;
    /* 0x08 */ s32 kind;
    /* 0x0C */ u32 param;
    /* 0x10 */ HandItemCallback callback;
    /* 0x14 */ u32 key;
} HandItemLoad;

typedef struct HandItemQueue {
    /* 0x000 */ HandItemLoad current;
    /* 0x018 */ HandItemLoad ring[18];
    /* 0x1C8 */ s8 head;
    /* 0x1C9 */ s8 tail;
    /* 0x1CA */ s8 busy;
    /* 0x1CB */ u8 _1CB;
    /* 0x1CC */ void* spare;
    /* 0x1D0 */ void* active;
    /* 0x1D4 */ u8* base;
    /* 0x1D8 */ u32* tables[4];
    /* 0x1E8 */ u8 unk1E8;
    /* 0x1E9 */ u8 unk1E9;
    /* 0x1EA */ u8 flags1EA;
    /* 0x1EB */ u8 _1EB[0x55C - 0x1EB];
    /* 0x55C */ u32 unk55C;
} HandItemQueue;

extern u8 StadiumFiles[];
extern HandItemQueue lbl_803716B8;
extern MatchFileDescriptor AramCharacterFiles[];
extern MatchFileDescriptor HandPoseEventSetFiles[];
extern MatchFileDescriptor CharacterFiles[];
extern u8 lbl_800F1D68[];
extern void fn_800A6304(void);
extern u32 fn_800A6354(u32 size);
extern void* fn_800A6418(u32 size);

void fn_8002244C(void* src, void* dest, u32 key);
void fn_8002254C(void* src, void* dest, u32 key);
void fn_80022620(void* src, void* dest, u32 key);
void fn_800227A0(void* src, void* dest, u32 key);

static inline u32 alignedSize(u32 word) {
    return ((word & 0x0FFFFFFF) + 0x1F) & ~0x1F;
}

u16 lbl_803CB7E0[4] = {0x36, 0x17A, 0x36, 0x1D};
u8 lbl_8017E320[0x820];

#define QUEUE_LEN 18

/* Appends a load request to the ring; callback and dest may not both be NULL. */
static inline BOOL queueHandItemLoad(void* src, void* dest, s32 kind, u32 param,
                                     HandItemCallback callback, u32 key) {
    HandItemLoad* slot;
    s8 next = (lbl_803716B8.head + 1) % QUEUE_LEN;

    if (next != lbl_803716B8.tail && (dest != NULL || callback != NULL)) {
        lbl_803716B8.busy = 1;
        slot = &lbl_803716B8.ring[lbl_803716B8.head];
        slot->src = src;
        slot->dest = dest;
        slot->kind = kind;
        slot->param = param;
        slot->callback = callback;
        slot->key = key;
        lbl_803716B8.head = next;
        return TRUE;
    }
    return FALSE;
}

void fn_80021AC8(void) {
    lbl_803716B8.unk55C = 0;
}

void* fn_80021ADC(s32 slot, void* dest) {
    if (slot < 0 || slot >= 0x1D) {
        return NULL;
    }
    if (dest == NULL) {
        dest = _OSAllocFromHeap(0x20, AramCharacterFiles[slot + 0x1E6]._4 & 0x0FFFFFFF);
    }
    if (lbl_803716B8.flags1EA & 8) {
        ARAMTransfer(&AramCharacterFiles[slot + 0x1E6], (s32)dest, 3, lbl_803716B8.tables[3][slot]);
    } else {
        ARAMTransfer(&HandPoseEventSetFiles[slot], (s32)dest, 0, 0);
    }
    return dest;
}

void* fn_80021BBC(s32 slot, void* dest) {
    if (slot < 0 || slot >= 0x36) {
        return NULL;
    }
    if (dest == NULL) {
        dest = _OSAllocFromHeap(0x20, AramCharacterFiles[slot + 0x1E6]._4 & 0x0FFFFFFF);
    }
    if (lbl_803716B8.flags1EA & 2) {
        ARAMTransfer(&AramCharacterFiles[slot + 0x1E6], (s32)dest, 3, lbl_803716B8.tables[2][slot]);
    } else {
        ARAMTransfer(&CharacterFiles[slot * 0x13 + 0xF], (s32)dest, 0, 0);
    }
    return dest;
}

void* loadCharacterHandItem(s32 charSlot, s32 part, void* dest) {
    MatchFileDescriptor* aramFiles = (MatchFileDescriptor*)(StadiumFiles + 0x150);
    MatchFileDescriptor* discFiles = (MatchFileDescriptor*)(StadiumFiles + 0x61B0);
    s8 handIdx;
    s32 aramA;
    s32 aramB;
    HandItemQueue* q;
    HandItemLoad* slot;
    s8 head;
    s8 next;

    if (charSlot < 0 || charSlot >= 0x36) {
        return NULL;
    }
    if (part < 0 || part >= 6) {
        return NULL;
    }

    handIdx = (s8)StadiumFiles[0x7854 + charSlot];
    aramA = charSlot * 7 + (s8)StadiumFiles[0x783C + handIdx * 12 + part * 2];
    aramB = charSlot * 7 + (s8)StadiumFiles[0x783C + handIdx * 12 + part * 2 + 1];

    if (dest == NULL) {
        dest = _OSAllocFromHeap(0x20, alignedSize(aramFiles[aramA + 0x36]._4) + alignedSize(aramFiles[aramB + 0x36]._4));
    }

    q = &lbl_803716B8;
    if (q->flags1EA & 2) {
        head = q->head;
        next = (head + 1) % 18;
        if (next != q->tail && (dest != NULL || fn_8002244C != NULL)) {
            q->busy = 1;
            slot = &q->ring[head];
            slot->src = &aramFiles[aramA + 0x36];
            slot->dest = dest;
            slot->kind = 3;
            slot->param = q->tables[1][aramA];
            slot->callback = fn_8002244C;
            slot->key = (aramA << 16) | aramB;
            q->head = next;
        }
    } else {
        head = q->head;
        next = (head + 1) % 18;
        if (next != q->tail && (dest != NULL || fn_80022620 != NULL)) {
            q->busy = 1;
            slot = &q->ring[head];
            slot->src = &discFiles[charSlot * 6 + part];
            slot->dest = dest;
            slot->kind = 0;
            slot->param = 0;
            slot->callback = fn_80022620;
            slot->key = 0;
            q->head = next;
        }
    }

    q->unk1E8 = 1;
    insertGraphicDrawingFunction(maybe_somethingAnimRelated, 0);

    if (q->busy != 0 && lbl_803C6CF8.cancel.bytes[1] == 1) {
        if (q->current.callback != NULL) {
            q->current.callback(q->current.src, q->current.dest, q->current.key);
        }
        if (q->tail != q->head) {
            slot = &q->ring[q->tail];
            slot->dest = ARAMTransfer(slot->src, (s32)slot->dest, slot->kind, slot->param);
            q->current = *slot;
            q->tail = (q->tail + 1) % 18;
        } else {
            q->current.callback = NULL;
            q->busy = 0;
        }
    }

    return dest;
}

void* fn_8002204C(s32 index, void* dest) {
    MatchFileDescriptor* files = (MatchFileDescriptor*)(StadiumFiles + 0x150);
    HandItemQueue* q;
    s8 a;
    s8 b;

    if (index < 0 || index >= 0x36) {
        return NULL;
    }
    if (dest == NULL) {
        dest = _OSAllocFromHeap(0x20, files[index]._4 & 0x0FFFFFFF);
    }

    q = &lbl_803716B8;
    if (q->flags1EA & 1) {
        a = (s8)StadiumFiles[0x77D0 + index * 2];
        b = (s8)StadiumFiles[0x77D0 + index * 2 + 1];
        if (b == -1) {
            queueHandItemLoad(&files[a], dest, 3, q->tables[0][a], fn_80022620, 0);
        } else {
            queueHandItemLoad(&files[a], dest, 3, q->tables[0][a], fn_8002254C, b);
        }
    } else {
        queueHandItemLoad((u8*)StadiumFiles + 0x2190 + index * 0x130, dest, 0, 0, fn_80022620, 0);
    }

    q->unk1E8 = 1;
    insertGraphicDrawingFunction(maybe_somethingAnimRelated, 0);

    q = &lbl_803716B8;
    if (q->busy != 0 && lbl_803C6CF8.cancel.bytes[1] == 1) {
        if (q->current.callback != NULL) {
            q->current.callback(q->current.src, q->current.dest, q->current.key);
        }
        q = &lbl_803716B8;
        if (q->tail != q->head) {
            HandItemLoad* slot = &q->ring[q->tail];
            slot->dest = ARAMTransfer(slot->src, (s32)slot->dest, slot->kind, slot->param);
            q->current = *slot;
            q->tail = (q->tail + 1) % QUEUE_LEN;
        } else {
            q->current.callback = NULL;
            q->busy = 0;
        }
    }
    return dest;
}

void fn_8002244C(void* src, void* dest, u32 key) {
    MatchFileDescriptor* files = AramCharacterFiles;
    u32 size = alignedSize(files[((s32)key >> 16) + 0x36]._4);
    u32 idx = key & 0xFFFF;

    ((u32*)dest)[3] = size;
    dest = (u8*)dest + size;
    queueHandItemLoad(&files[idx + 0x36], dest, 3, lbl_803716B8.tables[1][idx], fn_80022620, 0);
}

void fn_8002254C(void* src, void* dest, u32 key) {
    HandItemQueue* q = &lbl_803716B8;
    void* second = (u8*)dest + *(u32*)dest;

    queueHandItemLoad(&((MatchFileDescriptor*)AramCharacterFiles)[key], second, 3, q->tables[0][key],
                      fn_80022620, 0);
}

void fn_80022620(void* src, void* dest, u32 key) {
    lbl_803716B8.unk1E8 = 0;
}

#define ARAM_QUEUE_LEN 18

typedef void (*AramTransferCallback)(void* file, s32 dest, s32 userData);

typedef struct AramTransferRequest {
    /*0x00*/ void* file;
    /*0x04*/ s32 dest;
    /*0x08*/ s32 arg2;
    /*0x0C*/ s32 arg3;
    /*0x10*/ AramTransferCallback callback;
    /*0x14*/ s32 userData;
} AramTransferRequest;

/* File_0x80022634.c viewed lbl_803716B8 (declared above as HandItemQueue) as
 * its ARAM transfer queue. */
typedef struct {
    /*0x000*/ AramTransferRequest current;
    /*0x018*/ AramTransferRequest queue[ARAM_QUEUE_LEN];
    /*0x1C8*/ s8 tail;
    /*0x1C9*/ s8 head;
    /*0x1CA*/ s8 active;
    /*0x1CB*/ u8 _1CB[0x1E8 - 0x1CB];
    /*0x1E8*/ u8 unk1E8;
    /*0x1E9*/ u8 _1E9[0x578 - 0x1E9];
} AramQueue_80022634;
#define lbl_803716B8 (*(AramQueue_80022634*)&lbl_803716B8)

static inline BOOL advanceAramQueue(void) {
    AramTransferRequest* req;

    if (!lbl_803716B8.active) {
        return TRUE;
    }
    if (lbl_803C6CF8.cancel.bytes[1] != 1) {
        return FALSE;
    }
    if (lbl_803716B8.current.callback != NULL) {
        lbl_803716B8.current.callback(lbl_803716B8.current.file, lbl_803716B8.current.dest,
                                      lbl_803716B8.current.userData);
    }
    if (lbl_803716B8.head != lbl_803716B8.tail) {
        req = &lbl_803716B8.queue[lbl_803716B8.head];
        req->dest = (s32)ARAMTransfer(req->file, req->dest, req->arg2, req->arg3);
        lbl_803716B8.current = *req;
        lbl_803716B8.head = (lbl_803716B8.head + 1) % ARAM_QUEUE_LEN;
    } else {
        lbl_803716B8.current.callback = NULL;
        lbl_803716B8.active = FALSE;
        return TRUE;
    }
    return FALSE;
}

void maybe_somethingAnimRelated(void) {
    if (advanceAramQueue() && lbl_803716B8.unk1E8 == 0) {
        removeCurrentDrawingItem();
    }
}

#undef lbl_803716B8

void fn_800227A0(void* src, void* dest, u32 key) {
    HandItemQueue* q = &lbl_803716B8;

    q->unk1E9 = 0;
    q->flags1EA |= 1;
    q->flags1EA |= 2;
    q->flags1EA |= 4;
    q->flags1EA |= 8;
}

void fn_800227E4(void) {
    HandItemQueue* q = &lbl_803716B8;
    u8* cursor;
    MatchFileDescriptor* file;
    s32 k;
    s32 j;

    q->base = fn_800A6418(0x4D6600);
    cursor = lbl_8017E320;
    file = AramCharacterFiles;
    q->unk1E9 = 1;
    for (k = 0; k < 4; k++) {
        q->tables[k] = (u32*)cursor;
        cursor += lbl_803CB7E0[k] * 4;
        for (j = 0; j < lbl_803CB7E0[k]; j++) {
            q->tables[k][j] = (u32)q->base + file->_8;
            file++;
        }
    }
    queueHandItemLoad(lbl_800F1D68, q->base, 2, 0, fn_800227A0, 0);
}

void fn_800229CC(void) {
    HandItemQueue* q = &lbl_803716B8;

    if (q->active != NULL) {
        handleDVDCancelAndARQRemoval();
    } else if (q->spare != NULL) {
        q->spare = NULL;
    } else {
        return;
    }
    fn_800A6304();
}

void fn_80022B14(void) {
    HandItemQueue* q;

    if (lbl_803C6CF8.cancel.bytes[1] == 1) {
        q = &lbl_803716B8;
        if (q->active != NULL) {
            q->spare = q->active;
            q->active = NULL;
        }
        removeCurrentDrawingItem();
    }
}

s32 fn_80022A24(s32 file, s32 variant) {
    HandItemQueue* q = &lbl_803716B8;

    if (q->active != NULL) {
        handleDVDCancelAndARQRemoval();
    } else {
        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            return 0;
        }
        if (q->spare != NULL) {
            q->active = q->spare;
        } else {
            q->active = (void*)fn_800A6354(0xF0000 - 0x2BC0);
        }
    }
    q->spare = NULL;
    ARAMTransfer(&((MatchFileDescriptor*)StadiumFiles)[file * 3 + variant], (s32)q->active, 2, 0);
    insertGraphicDrawingFunction(fn_80022B14, (u16)(currentDrawingItem->priority + 1));
    return 1;
}

BOOL fn_80022B68(void) {
    return advanceAramQueue();
}

BOOL fn_80022CB4(void* src, void* dest, s32 kind, u32 param, HandItemCallback callback, u32 key) {
    HandItemLoad* slot;
    s8 next = (lbl_803716B8.head + 1) % QUEUE_LEN;

    if (next == lbl_803716B8.tail) {
        return FALSE;
    }
    if (dest == NULL && callback == NULL) {
        return FALSE;
    }
    lbl_803716B8.busy = 1;
    slot = &lbl_803716B8.ring[lbl_803716B8.head];
    slot->src = src;
    slot->dest = dest;
    slot->kind = kind;
    slot->param = param;
    slot->callback = callback;
    slot->key = key;
    lbl_803716B8.head = next;
    return TRUE;
}

void fn_80022D58(void) {
    HandItemQueue* q = &lbl_803716B8;

    q->tail = 0;
    q->head = 0;
    memset(q, 0, 0x18);
    memset(q->ring, 0, 0x1B0);
}
