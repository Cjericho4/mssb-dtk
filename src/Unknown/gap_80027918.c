#include "Unknown/gap_80027918.h"

// .text:0x80027918 size:0x50
void fn_80027918(void) {
    return;
}

// .text:0x80027968 size:0xBC4
void fn_80027968(void) {
    return;
}

// .text:0x8002852C size:0xFC
// Task: one frame of a coloured light flash. Sets the first light to the flash colour and the
// screen overlay to it at a strength that falls with the frames left; when they run out it
// restores the stage's light set and removes itself.
void fn_8002852C(void) {
    Gap80027918FlashTask* task = lbl_803CC1B8;

    if (--task->framesLeft == 0) {
        lbl_803CBC70 = 0;
        fn_80023B90(lbl_800F7478[g_d_GameSettings.lightSet].lights, lbl_80367318);
        fn_800B0A14_removeQueue();
    } else {
        task->spec.r = task->r;
        task->spec.g = task->g;
        task->spec.b = task->b;
        fn_80023B90(&task->spec, lbl_80367318);
        lbl_803C5090.unk1D = 9;
        lbl_803C5090.unk0 = 1.0f;
        lbl_803C5090.unk14 = 0x1C0;
        lbl_803C5090.unk19 = task->unk_0x22;
        lbl_803C5090.unk18 = 1;
        lbl_803C5090.r = task->r;
        lbl_803C5090.g = task->g;
        lbl_803C5090.b = task->b;
        lbl_803C5090.unk17 = task->unk_0x21 * task->framesLeft / task->total;
    }
}

// .text:0x80028628 size:0x920
void fn_80028628(void) {
    return;
}

// .text:0x80028F48 size:0x614
void fn_80028F48(void) {
    return;
}

// .text:0x8002955C size:0x294
void fn_8002955C(Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918EffectParams* params) {
    Gap80032038PoolSlot temporary;
    Gap80032038Obj* existing;
    Gap80032038Obj* obj;

    existing = findParticleObject(12);
    if (existing != NULL) {
        obj = takeParticleChain((Gap80032038Obj*)&temporary, params->count, TRUE);
        if (obj != NULL) {
            fn_800297F0(obj, position, axis, params);
            appendParticleChain(existing, obj);
        }
    } else {
        obj = createParticleObject(fn_80028F48, 128, 0, params->count, TRUE, 12);
        if (obj != NULL) {
            fn_800297F0(obj, position, axis, params);
        }
    }
}

// .text:0x800297F0 size:0x4D8
void fn_800297F0(Gap80032038Obj* obj, Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918EffectParams* params) {
    return;
}

// .text:0x80029CC8 size:0x504
void fn_80029CC8(void) {
    return;
}

// .text:0x8002A1CC size:0x690
void fn_8002A1CC(void) {
    return;
}

// .text:0x8002A85C size:0x40C
void fn_8002A85C(void) {
    return;
}

// .text:0x8002AC68 size:0x3AC
void fn_8002AC68(void) {
    return;
}

// .text:0x8002B014 size:0x3EC
void fn_8002B014(void) {
    return;
}

// .text:0x8002B400 size:0x3F8
/* The original ring initializer stays out of line at this call site. */
#pragma dont_inline on
void fn_8002B400(Gap80027918DoubleEmitter* emitter, Gap80027918RingParams* params, Gap80027918Vec* position) {
    return;
}
#pragma dont_inline reset

// .text:0x8002B7F8 size:0x48C
void fn_8002B7F8(Gap80027918Vec* position, Gap80027918RingParams* params, u8 useBillboards) {
    Gap80032038PoolSlot floorStorage;
    Gap80032038PoolSlot billboardStorage;
    Gap80027918DoubleEmitter* existing;
    Gap80027918DoubleEmitter* batch;
    Gap80032038Obj* added;
    Gap80032038Chain* tail;

    if (g_d_GameSettings.disableEffects) return;
    existing = (Gap80027918DoubleEmitter*)findParticleObject(14);
    if (existing != NULL) {
        added = takeParticleChain((Gap80032038Obj*)&floorStorage, params->floorCount, TRUE);
        if (added == NULL) return;
        batch = (Gap80027918DoubleEmitter*)added;
        if (useBillboards && params->count != 0) {
            added = takeParticleChain((Gap80032038Obj*)&billboardStorage, params->count, TRUE);
            if (added == NULL) {
                batch->billboards = NULL;
                batch->billboardCount = 0;
            } else {
                batch->billboards = added->chain;
                batch->billboardCount = added->count;
            }
        } else {
            batch->billboards = NULL;
            batch->billboardCount = 0;
        }
        fn_8002B400(batch, params, position);
        tail = existing->obj.chain;
        while (tail->next != NULL) tail = tail->next;
        tail->next = batch->obj.chain;
        existing->obj.count += params->floorCount;
        tail = existing->billboards;
        if (tail != NULL) {
            while (tail->next != NULL) tail = tail->next;
            tail->next = batch->billboards;
        } else {
            existing->billboards = batch->billboards;
        }
        existing->billboardCount += batch->billboardCount;
    } else {
        batch = (Gap80027918DoubleEmitter*)createParticleObject(fn_8002B014, 128, 0, params->floorCount, TRUE, 14);
        if (batch == NULL) return;
        batch->obj.resource = params->resource;
        if (useBillboards) {
            added = takeParticleChain((Gap80032038Obj*)&floorStorage, params->count, TRUE);
            if (added == NULL) return;
            batch->billboards = added->chain;
            batch->billboardCount = params->count;
        } else {
            batch->billboards = NULL;
            batch->billboardCount = 0;
        }
        fn_8002B400(batch, params, position);
    }
}

// .text:0x8002BC84 size:0x64C
/* Keep this call out of line while the original emitter initializer is a stub. */
#pragma dont_inline on
void fn_8002BC84(Gap80032038Obj* obj, Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918EffectParams* params) {
    return;
}
#pragma dont_inline reset

// .text:0x8002C2D0 size:0x29C
void fn_8002C2D0(Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918EffectParams* params) {
    Gap80032038PoolSlot temporary;
    Gap80032038Obj* existing;
    Gap80032038Obj* obj;

    existing = findParticleObject(5);
    if (existing != NULL) {
        obj = takeParticleChain((Gap80032038Obj*)&temporary, params->count, TRUE);
        if (obj != NULL) {
            fn_8002BC84(obj, position, axis, params);
            appendParticleChain(existing, obj);
        }
    } else {
        obj = createParticleObject(fn_80031034, 17, 0, params->count, TRUE, 5);
        if (obj != NULL) {
            ((Gap80032038PoolSlot*)obj)->mode = 0;
            fn_8002BC84(obj, position, axis, params);
        }
    }
}

// .text:0x8002C56C size:0x864
void fn_8002C56C(void) {
    return;
}

// .text:0x8002CDD0 size:0x7C
void fn_8002CDD0(Gap80027918Vec* v) {
    Gap80027918Node* node = (Gap80027918Node*)&lbl_803CBC84;

    while ((node = node->next) != NULL) {
        if (node->type == 10) {
            break;
        }
    }
    if (node != NULL && node->unk40 != 0) {
        node->prevPos.x = v->x;
        node->prevPos.y = v->y;
        node->prevPos.z = v->z;
        PSVECSubtract(&node->prevPos, &node->pos, &node->delta);
    }
}

// .text:0x8002CE4C size:0x9E0
void fn_8002CE4C(void) {
    return;
}

// .text:0x8002D82C size:0x43C
void fn_8002D82C(void) {
    return;
}

// .text:0x8002DC68 size:0x7C
void fn_8002DC68(Gap80027918Vec* v) {
    Gap80027918Node* node = (Gap80027918Node*)&lbl_803CBC84;

    while ((node = node->next) != NULL) {
        if (node->type == 9) {
            break;
        }
    }
    if (node != NULL) {
        memcpy(&node->prevPos, &node->pos, sizeof(Gap80027918Vec));
        memcpy(&node->pos, v, sizeof(Gap80027918Vec));
    }
}

// .text:0x8002DCE4 size:0x6F8
void fn_8002DCE4(void) {
    return;
}

// .text:0x8002E3DC size:0x44C
BOOL fn_8002E3DC(Gap80032038Obj* obj) {
    Gap80032038Chain* particle = obj->chain;
    s32 alive = 0;

    GXSetZMode(TRUE, 7, FALSE);
    GXSetBlendMode(1, 4, 5, 0);
    do {
        if (lbl_80366158.mode == 0) {
            particle->unk4A -= (particle->unk4A > 0) & (lbl_80366158.mode == 0);
            ((u8*)&particle->color)[3] -= particle->initialAlpha / particle->lifetime;
            particle->width = particle->height = particle->size +
                (particle->sizeStep - particle->size) * ((f32)(particle->lifetime - particle->unk4A) / particle->lifetime);
        }
        buildParticleQuad(particle->width, particle->height);
        drawParticleQuad(particle, (Gap80032038Textures*)obj->resource);
        alive += particle->unk4A > 0;
        particle = particle->next;
    } while (particle != NULL);
    return alive == 0;
}

// .text:0x8002E828 size:0x478
BOOL fn_8002E828(Gap80032038Obj* obj) {
    Gap80032038Chain* particle = obj->chain;
    s32 alive = 0;

    GXSetZMode(TRUE, 7, FALSE);
    GXSetBlendMode(1, 4, 5, 0);
    do {
        particle->unk4A -= (particle->unk4A > 0) & (lbl_80366158.mode == 0);
        if (particle->unk4A > particle->halfLife) {
            ((u8*)&particle->color)[3] = particle->initialAlpha * (particle->lifetime - particle->unk4A) / particle->halfLife;
        } else {
            ((u8*)&particle->color)[3] = particle->initialAlpha * particle->unk4A / particle->halfLife;
        }
        particle->width = particle->height = particle->size +
            (particle->sizeStep - particle->size) * (particle->lifetime - particle->unk4A) / particle->lifetime;
        buildParticleQuad(particle->width, particle->height);
        drawParticleQuad(particle, (Gap80032038Textures*)obj->resource);
        alive += particle->unk4A > 0;
        particle = particle->next;
    } while (particle != NULL);
    return alive == 0;
}

// .text:0x8002ECA0 size:0x50C
void fn_8002ECA0(void) {
    return;
}

// .text:0x8002F1AC size:0xAC
BOOL fn_8002F1AC(Gap80027918Vec* v, s32 id) {
    Gap80027918Node* node = (Gap80027918Node*)&lbl_803CBC84;
    Gap80027918Item* item;

    while ((node = node->next) != NULL) {
        if (node->type == 6) {
            break;
        }
    }
    if (node != NULL && lbl_80366158.mode == 0) {
        for (item = node->items; item != NULL; item = item->next) {
            if (item->id == id) {
                memcpy(&item->pos, v, sizeof(Gap80027918Vec));
                item->count++;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// .text:0x8002F258 size:0x39C
static inline void initTrailPoint(Gap80032038Obj* obj, Gap80027918Vec* position, s32 id, Gap80027918TrailParams* params) {
    Gap80032038Chain* point;
    Gap80027918TrailState* state;
    u8* rgba;

    obj->resource = params->resource;
    point = obj->chain;
    state = (Gap80027918TrailState*)&point->size;
    point->pos.x = position->x;
    point->pos.y = position->y;
    point->pos.z = position->z;
    state->previous.x = position->x;
    state->previous.y = position->y;
    state->previous.z = position->z;
    state->width = params->width / 100000.0f;
    state->alpha = params->alpha;
    state->id = id;
    rgba = (u8*)&point->color;
    rgba[0] = rgba[1] = rgba[2] = rgba[3] = 255;
    point->unk48 = 1;
    state->lifetime = point->unk4A = params->lifetime;
    point->visible = 1;
    point->texture = params->texture;
}

void fn_8002F258(Gap80027918Vec* position, s32 id, Gap80027918TrailParams* params) {
    Gap80032038PoolSlot temp;
    Gap80032038Obj* existing = findParticleObject(6);
    Gap80032038Obj* obj;
    Gap80032038Chain* tail;

    if (existing != NULL) {
        obj = takeParticleChain((Gap80032038Obj*)&temp, 1, TRUE);
        if (obj != NULL) {
            initTrailPoint(obj, position, id, params);
            tail = existing->chain;
            while (tail->next != NULL) tail = tail->next;
            tail->next = obj->chain;
            existing->count++;
        }
    } else {
        obj = createParticleObject(fn_8002ECA0, 16, 0, 1, TRUE, 6);
        if (obj != NULL) initTrailPoint(obj, position, id, params);
    }
}

// .text:0x8002F5F4 size:0x408
void fn_8002F5F4(void) {
    return;
}

// .text:0x8002F9FC size:0x3BC
BOOL fn_8002F9FC(Gap80032038Obj* obj) {
    Gap80032038Chain* particle = obj->chain;

    GXSetZMode(TRUE, 3, FALSE);
    do {
        buildParticleQuad(particle->width, particle->height);
        if (particle->subtractive) {
            GXSetBlendMode(3, 1, 1, 0);
        } else {
            GXSetBlendMode(1, 4, 1, 0);
        }
        drawParticleQuad(particle, (Gap80032038Textures*)obj->resource);
        particle = particle->next;
    } while (particle != NULL);
    GXSetZMode(TRUE, 3, TRUE);
    return TRUE;
}

// .text:0x8002FDB8 size:0x6B8
/* Keep this call out of line while the original emitter initializer is a stub. */
#pragma dont_inline on
void fn_8002FDB8(Gap80032038Obj* obj, Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918Vec* target, Gap80027918EffectParams* params) {
    return;
}
#pragma dont_inline reset

// .text:0x80030470 size:0x2B0
void fn_80030470(Gap80027918Vec* position, Gap80027918Vec* axis, Gap80027918Vec* target, Gap80027918EffectParams* params, s32 id) {
    Gap80032038PoolSlot temporary;
    Gap80032038Obj* existing;
    Gap80032038Obj* obj;

    existing = findParticleObject((u8)id);
    if (existing != NULL) {
        obj = takeParticleChain((Gap80032038Obj*)&temporary, params->count, TRUE);
        if (obj != NULL) {
            fn_8002FDB8(obj, position, axis, target, params);
            appendParticleChain(existing, obj);
        }
    } else {
        obj = createParticleObject(fn_80031034, 17, 0, params->count, TRUE, id);
        if (obj != NULL) {
            ((Gap80032038PoolSlot*)obj)->mode = 0;
            fn_8002FDB8(obj, position, axis, target, params);
        }
    }
}

// .text:0x80030720 size:0x668
void fn_80030720(void) {
    return;
}

// .text:0x80030D88 size:0x2AC
void fn_80030D88(void) {
    return;
}

// .text:0x80031034 size:0x790
void fn_80031034(void) {
    return;
}

// .text:0x800317C4 size:0x4E0
/* Keep this call out of line while the original emitter initializer is a stub. */
#pragma dont_inline on
void fn_800317C4(Gap80032038Obj* obj, Gap80027918Vec* position, Gap80027918EffectParams* params) {
    return;
}
#pragma dont_inline reset

// .text:0x80031CA4 size:0x290
void fn_80031CA4(Gap80027918Vec* position, Gap80027918EffectParams* params) {
    Gap80032038PoolSlot temporary;
    Gap80032038Obj* existing;
    Gap80032038Obj* obj;

    existing = findParticleObject(5);
    if (existing != NULL) {
        obj = takeParticleChain((Gap80032038Obj*)&temporary, params->count, TRUE);
        if (obj != NULL) {
            fn_800317C4(obj, position, params);
            appendParticleChain(existing, obj);
        }
    } else {
        obj = createParticleObject(fn_80031034, 17, 0, params->count, TRUE, 5);
        if (obj != NULL) {
            ((Gap80032038PoolSlot*)obj)->mode = 0;
            fn_800317C4(obj, position, params);
        }
    }
}

// .text:0x80031F34 size:0x104
// Depth-sorts a chain of `count` items by view-space z (through lbl_8017FFE0, comparator
// fn_80032038): builds a table of the items, sorts it, relinks the chain in table order and
// returns the new head. The chain is left alone when count is 0.
Gap80027918Item* fn_80031F34(Gap80027918Item* head, s32 count) {
    /* Non-matching: registers only. The target keeps `count` (r25) and the countdown copy (r26)
       in separate registers and reuses head's register for the table cursor; here the copies
       are coalesced (one register fewer, smaller frame). A result variable, a counted-down
       parameter, other declaration orders and an inline body do not change that. */
    Gap80027918Vec viewPos;
    Gap80027918SortEntry* entries;
    Gap80027918SortEntry* entry;
    Gap80027918Item* item;
    s32 used = 0;
    s32 left = count;

    if (count != 0) {
        /* twice the table: the second half is the sort's work space */
        entries = _OSAllocFromHeap(0x20, count * (2 * sizeof(Gap80027918SortEntry)));
        entry = entries;
        for (item = head; item != NULL; item = item->next) {
            if (used >= count) {
                OSReport("zsort particle err.\n");
                break;
            }
            entry->item = item;
            PSMTXMultVec(lbl_8017FFE0, &item->pos, &viewPos);
            used++;
            entry->key = viewPos.z;
            entry++;
        }
        fn_800C07BC(entries, entries + count, count, sizeof(Gap80027918SortEntry), fn_80032038);
        head = entries[0].item;
        entry = entries;
        while (--left != 0) {
            entry->item->next = entry[1].item;
            entry++;
        }
        entry->item->next = NULL;
        fn_800ACFB0(entries);
    }
    return head;
}
