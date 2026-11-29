#include "Unknown/gap_80032038.h"
#include "stl/mem.h"
#include "stl/math.h"

static inline Gap80032038Obj* takeParticleChain(Gap80032038Obj* obj, s32 count, BOOL exact) {
#include "Unknown/takeParticleChain.inc"
}

static inline Gap80032038Obj* createParticleObject(void (*callback)(void), u8 priority, s32 unk14, s32 count, BOOL exact, u8 id) {
    Gap80032038Obj* obj = takeParticleChain(lbl_803CBC80, count, exact);
#include "Unknown/createParticleObject.inc"
}

// .text:0x80032038 size:0x2C
s32 fn_80032038(Gap80032038SortEntry* a, Gap80032038SortEntry* b) {
    if (a->key > b->key) return 1;
    if (a->key < b->key) return -1;
    return 0;
}

// .text:0x80032064 size:0x220
static inline void spawnWhiteSprite(Gap80032038Vec* position, Gap80032038Spawn* params) {
    Gap80032038Obj* obj;
    Gap80032038Chain* particle;

    obj = createParticleObject(fn_8002E828, 128, 0, 1, TRUE, 6);
    if (obj != NULL) {
        obj->resource = params->resource;
        particle = obj->chain;
        particle->pos.x = position->x;
        particle->pos.y = position->y;
        particle->pos.z = position->z;
        particle->color = 0xFFFFFF00;
        particle->initialAlpha = params->alpha;
        particle->lifetime = particle->unk4A = params->lifetime;
        particle->halfLife = params->lifetime / 2;
        particle->width = particle->height = particle->size = params->size / 100000.0f;
        particle->sizeStep = params->sizeStep / 100000.0f;
        particle->texture = params->texture;
    }
}

void fn_80032064(Gap80032038Vec* position, void* secondaryEffect) {
    Gap80032038Spawn* params = &lbl_800F787C;
    params->resource = lbl_803CBD0C;
    spawnWhiteSprite(position, params);
    fn_8002A1CC(position, secondaryEffect);
}

// .text:0x80032284 size:0x268
void fn_80032284(Gap80032038Vec* position) {
    Gap80032038Spawn params;
    Gap80032038Obj* obj;
    Gap80032038Chain* particle;

    memcpy(&params, &lbl_800F787C, sizeof(params));
    params.resource = lbl_803CBD0C;
    params.alpha = 255;
    params.size = 500000;
    params.sizeStep = 700000;
    params.lifetime = 32;
    obj = createParticleObject(fn_8002E3DC, 128, 0, 1, TRUE, 7);
    if (obj != NULL) {
        obj->resource = params.resource;
        particle = obj->chain;
        particle->pos.x = position->x;
        particle->pos.y = position->y;
        particle->pos.z = position->z;
        particle->color = 0xFFFFFF00;
        ((u8*)&particle->color)[3] = params.alpha;
        particle->initialAlpha = params.alpha;
        particle->lifetime = particle->unk4A = params.lifetime;
        particle->halfLife = params.lifetime / 2;
        particle->width = particle->height = particle->size = params.size / 100000.0f;
        particle->sizeStep = params.sizeStep / 100000.0f;
        particle->texture = params.texture;
    }
}

// .text:0x800324EC size:0x3F4
void fn_800324EC(u16 bone, s32 first, s32 second, void* secondaryEffect) {
    u32 colors[32];
    Gap80032038Vec position;
    Gap80032038Vec other;
    Gap80032038Spawn* params;
    u32 i;

    if (first < 0 || first >= 13 || g_hugeAnimStruct.slots[first] == NULL) {
        return;
    }
    getAnimRelatedCoordinates(first, bone, &position);
    if (second >= 0 && second < 13 && g_hugeAnimStruct.slots[second] != NULL) {
        getAnimRelatedCoordinates(second, bone, &other);
        PSVECSubtract(&other, &position, &other);
        PSVECScale(&other, 0.5f, &other);
        PSVECAdd(&position, &other, &position);
    }
    other.x = lbl_8017FFE0[0][3];
    other.y = lbl_8017FFE0[1][3];
    other.z = lbl_8017FFE0[2][3];
    colors[0] = (lbl_800F787C.red << 24) | (lbl_800F787C.green << 16) | (lbl_800F787C.blue << 8) | 255;
    for (i = 1; i < 32; i++) {
        colors[i] = colors[0];
    }
    params = &lbl_800F787C;
    params->resource = lbl_803CBD0C;
    spawnWhiteSprite(&position, params);
    if (secondaryEffect != NULL) {
        fn_8002A1CC(&position, secondaryEffect);
    }
}

// .text:0x800328E0 size:0x7EC
void fn_800328E0(void) {
    return;
}

// .text:0x800330CC size:0x1EC
void fn_800330CC(s32 count, u32 color, Gap80032038Vec* position, Gap80032038Vec* direction, s32 frames, s32 resource, f32 speed, f32 size) {
    Gap80032038Emitter* emitter = (Gap80032038Emitter*)createParticleObject(fn_800328E0, 128, 0, count, TRUE, 1);

    if (emitter != NULL) {
        emitter->obj.resource = resource;
        memcpy(&emitter->position, position, sizeof(emitter->position));
        memcpy(&emitter->direction, direction, sizeof(emitter->direction));
        emitter->speed = speed;
        emitter->frames = frames;
        emitter->gravity = -0.4f;
        emitter->drag = -0.0001f;
        emitter->color = color;
        emitter->size = size;
    }
}

// .text:0x800332B8 size:0x304
void fn_800332B8(void) {
    return;
}

// .text:0x800335BC size:0x30
f32 fn_800335BC(s32 angle) {
    s32 index = __abs(angle) & 0x7FF;
    if (index >= 0x401) index = 0x800 - index;
    return lbl_8017ED68[index];
}

// .text:0x800335EC size:0x34
f32 fn_800335EC(s32 angle) {
    s32 index = __abs(angle + 0x600) & 0x7FF;
    if (index >= 0x401) index = 0x800 - index;
    return lbl_8017ED68[index];
}

// .text:0x80033620 size:0x174
// Depth-sorts an object's chain (selection sort on view-space z through lbl_8017FFE0, nearest
// z last): the records swap contents while the links stay in place. Only records with
// unk48 <= 0 and unk4A != 0 take part.
void fn_80033620(Gap80032038Obj* obj) {
    Gap80032038Chain saved;
    Gap80032038Vec viewPos;
    Gap80032038Vec otherPos;
    Gap80032038Chain* node;
    Gap80032038Chain* other;
    Gap80032038Chain* lowest;
    Gap80032038Chain* nodeNext;
    Gap80032038Chain* lowestNext;
    u32 i;
    f32 z;

    for (i = 0, node = obj->chain; node != NULL && obj->count > i; node = node->next, i++) {
        other = node->next;
        if (node->unk48 <= 0 && node->unk4A != 0) {
            PSMTXMultVec(lbl_8017FFE0, &node->pos, &viewPos);
            z = viewPos.z;
            lowest = NULL;
            for (; other != NULL; other = other->next) {
                if (other->unk48 <= 0 && other->unk4A != 0) {
                    PSMTXMultVec(lbl_8017FFE0, &other->pos, &otherPos);
                    if (z > otherPos.z) {
                        lowest = other;
                        z = otherPos.z;
                    }
                }
            }
            if (lowest != NULL) {
                nodeNext = node->next;
                lowestNext = lowest->next;
                saved = *node;
                *node = *lowest;
                *lowest = saved;
                node->next = nodeNext;
                lowest->next = lowestNext;
            }
        }
    }
}

// .text:0x80033794 size:0x38
void fn_80033794(Gap80032038Chain* head) {
    Gap80032038Chain* tail = head;
    while (tail != NULL && tail->next != NULL) tail = tail->next;
    if (tail != NULL) {
        tail->next = lbl_803CBC74;
        lbl_803CBC74 = head;
    }
}

// .text:0x800337CC size:0x90
Gap80032038Obj* fn_800337CC(Gap80032038Obj* obj, s32 count, BOOL exact) {
#include "Unknown/takeParticleChain.inc"
}

/* Unlinks a live object, returns its chain to the free chain list (lbl_803CBC74) and the object
   to the free object list (lbl_803CBC80). */
static inline void releaseObj(Gap80032038Obj* obj) {
    Gap80032038Chain* chain;
    Gap80032038Chain* last;

    if (obj->active == 0) {
        return;
    }
    if (obj->prev != NULL) {
        obj->prev->next = obj->next;
    }
    if (obj->next != NULL) {
        obj->next->prev = obj->prev;
    }
    obj->active = 0;
    chain = obj->chain;
    last = chain;
    while (last != NULL && last->next != NULL) {
        last = last->next;
    }
    if (last != NULL) {
        last->next = lbl_803CBC74;
        lbl_803CBC74 = chain;
    }
    obj->prev = NULL;
    obj->next = lbl_803CBC80;
    lbl_803CBC80 = obj;
}

// .text:0x8003385C size:0xCC
// Releases every live object whose id is `id`.
void pitchingMachinePitching(u8 id) {
    Gap80032038Obj* obj = ((Gap80032038Obj*)&lbl_803CBC84)->next;
    Gap80032038Obj* found;

    while (obj != NULL) {
        if (obj->id == id) {
            found = obj;
        } else {
            found = NULL;
        }
        obj = obj->next;
        if (found != NULL) {
            releaseObj(found);
        }
    }
}

// .text:0x80033928 size:0x3C
BOOL fn_80033928(u8 id) {
    Gap80032038Obj* obj;
    for (obj = lbl_803CBC84.next; obj != NULL; obj = obj->next) {
        if (obj->id == id) {
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x80033964 size:0x8C
void fn_80033964(Gap80032038Obj* obj) {
    releaseObj(obj);
}

// .text:0x800339F0 size:0x34
Gap80032038Obj* fn_800339F0(Gap80032038Obj* obj, u8 id) {
    if (obj == NULL) {
        obj = (Gap80032038Obj*)&lbl_803CBC84;
    }
    while ((obj = obj->next) != NULL) {
        if (obj->id == id) {
            break;
        }
    }
    return obj;
}

// .text:0x80033A24 size:0x134
// Takes an object from the free list with a chain of `count` elements (when `exact`, only if
// that many are free) and links it into the live list, which is ordered by unk16. NULL when
// nothing is free.
Gap80032038Obj* fn_80033A24(void (*callback)(void), u8 priority, s32 unk14, s32 count, BOOL exact, u8 id) {
    Gap80032038Obj* obj = fn_800337CC(lbl_803CBC80, count, exact);
#include "Unknown/createParticleObject.inc"
}

// .text:0x80033B58 size:0x170
// Binds texture `index` of an archive to texture map 1 for TEV stage 0 (linear filtering, the
// entry's LOD range, the caller's wrap modes), loading its palette into TLUT 0 when it has one.
// With no archive the stage just uses texture map 0.
void fn_80033B58(Gap80032038Textures* textures, s32 index, s32 wrapS, s32 wrapT) {
    Gap80032038TexObj texObj;
    Gap80032038TlutObj tlutObj;
    Gap80032038TexEntry* entry;

    if (textures == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
        return;
    }
    GXSetTevOrder(0, 0, 1, 4);
    entry = &textures->entries[textures->entries[index].link];
    if (entry->tlut != NULL) {
        GXInitTexObjCI(&texObj, entry->image, entry->width, entry->height, entry->format, wrapS, wrapT, 0, 0);
        GXInitTlutObj(&tlutObj, entry->tlut, entry->tlutFormat, entry->tlutEntries);
        GXLoadTlut(&tlutObj, 0);
    } else {
        GXInitTexObj(&texObj, entry->image, entry->width, entry->height, entry->format, wrapS, wrapT, 0);
    }
    GXInitTexObjLOD(&texObj, 1, 1, entry->minLod, entry->maxLod, entry->lodBias, 0, 0, 0);
    GXLoadTexObj(&texObj, 1);
}

// .text:0x80033CC8 size:0x29C
/* GXPosition3f32 */
static inline void writePosition(f32 x, f32 y, f32 z) {
    GAP80032038_WGPIPE.f32 = x;
    GAP80032038_WGPIPE.f32 = y;
    GAP80032038_WGPIPE.f32 = z;
}

/* GXTexCoord2f32 */
static inline void writeTexCoord(f32 s, f32 t) {
    GAP80032038_WGPIPE.f32 = s;
    GAP80032038_WGPIPE.f32 = t;
}

// Draws one particle as a textured quad: binds its texture (fn_80033B58, clamped) and sends the
// four corners of lbl_80180010 offset by its position, each with the particle's colour and the
// texture coordinates lbl_800F7860 gives from its uvBase.
void fn_80033CC8(Gap80032038Chain* particle, Gap80032038Textures* textures) {
    s32 i;

    fn_80033B58(textures, particle->texture, 0, 0);
    GXBegin(0x80, 0, 4);
    for (i = 0; i < 4; i++) {
        writePosition(particle->pos.x + lbl_80180010[i].x, particle->pos.y + lbl_80180010[i].y,
                      particle->pos.z + lbl_80180010[i].z);
        GAP80032038_WGPIPE.u32 = particle->color;
        writeTexCoord(lbl_800F7860[particle->uvBase + i].s, lbl_800F7860[particle->uvBase + i].t);
    }
}

// .text:0x80033F64 size:0xD8
// Builds the four corners of a width x height quad (lbl_80180010), rotated `degrees` about Z
// and transformed by lbl_8017FF78.
void fn_80033F64(f32 width, f32 height, f32 degrees) {
    f32 matrix[3][4];
    f32 rotation[3][4];
    s32 i;

    lbl_80180010[0].x = 0.5f * -width;
    lbl_80180010[0].y = 0.5f * -height;
    lbl_80180010[0].z = 0.0f;
    lbl_80180010[1].x = 0.5f * width;
    lbl_80180010[1].y = 0.5f * -height;
    lbl_80180010[1].z = 0.0f;
    lbl_80180010[2].x = 0.5f * width;
    lbl_80180010[2].y = 0.5f * height;
    lbl_80180010[2].z = 0.0f;
    lbl_80180010[3].x = 0.5f * -width;
    lbl_80180010[3].y = 0.5f * height;
    lbl_80180010[3].z = 0.0f;
    PSMTXRotRad(rotation, 'z', 0.017453292f * degrees);
    PSMTXConcat(lbl_8017FF78, rotation, matrix);
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(matrix, &lbl_80180010[i], &lbl_80180010[i]);
    }
}

// .text:0x8003403C size:0xB8
void fn_8003403C(f32 width, f32 height) {
    s32 i;
    lbl_80180010[0].x = 0.5f * -width;
    lbl_80180010[0].y = 0.5f * -height;
    lbl_80180010[0].z = 0.0f;
    lbl_80180010[1].x = 0.5f * width;
    lbl_80180010[1].y = 0.5f * -height;
    lbl_80180010[1].z = 0.0f;
    lbl_80180010[2].x = 0.5f * width;
    lbl_80180010[2].y = 0.5f * height;
    lbl_80180010[2].z = 0.0f;
    lbl_80180010[3].x = 0.5f * -width;
    lbl_80180010[3].y = 0.5f * height;
    lbl_80180010[3].z = 0.0f;
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(lbl_8017FF78, &lbl_80180010[i], &lbl_80180010[i]);
    }
}

// .text:0x800340F4 size:0x2C
void fn_800340F4(f32 matrix[3][4]) {
    PSMTXCopy(lbl_8017FF78, matrix);
}

// .text:0x80034120 size:0x2C
void fn_80034120(f32 matrix[3][4]) {
    PSMTXCopy(lbl_8017FFE0, matrix);
}

// .text:0x8003414C size:0xD4
void fn_8003414C(void) {
    return;
}

// .text:0x80034220 size:0x30C
static inline void buildParticleCosTable(void) {
    f32* dst = lbl_8017ED68;
    s32 i;
    for (i = 0; i < GAP80032038_COS_VALUES; i++) {
        *dst++ = cos(3.141592654 * i / GAP80032038_COS_VALUES);
    }
}

/* Rebuild both intrusive free lists and their half-cycle cosine table. */
static inline void initParticlePools(void) {
    s32 i;

    memset(lbl_80180040, 0, sizeof(lbl_80180040));
    for (i = 0; i < GAP80032038_PARTICLES - 1; i++) {
        lbl_80180040[i].next = &lbl_80180040[i + 1];
    }
    lbl_803CBC74 = lbl_80180040;
    lbl_803CBC78 = 0;
    lbl_803CBC84.unk0 = 0;
    lbl_803CBC84.next = NULL;
    memset(lbl_801F8040, 0, sizeof(lbl_801F8040));
    for (i = 0; i < GAP80032038_EMITTERS - 1; i++) {
        lbl_801F8040[i].obj.next = &lbl_801F8040[i + 1].obj;
    }
    lbl_803CBC80 = &lbl_801F8040[0].obj;
    buildParticleCosTable();
    lbl_803CBC7C = 0;
}

void minigamesSetSomePointers(void) {
    lbl_803CBC78 = 1;
    initParticlePools();
}

// .text:0x8003452C size:0x39C
void minigamesGXStuff(void) {
    return;
}

// .text:0x800348C8 size:0x304
void minigamesSetSomePointers2(void) {
    return;
}

// .text:0x80034BCC size:0x120
// Gives every sprite in the lbl_803CBC9C list that matches the source's key the source's
// matrix and its base colour modulated by the source's colour, and flags it. Returns 0.
s32 fn_80034BCC(Gap80032038SpriteSource* source) {
    Gap80032038Sprite* sprite;

    for (sprite = lbl_803CBC9C->head; sprite != NULL; sprite = sprite->next) {
        if (sprite->owner->unk_0x64 == source->key->unk_0x0 && sprite->unk_0x72 == source->key->unk_0x2) {
            PSMTXCopy(source->matrix, sprite->matrix);
            sprite->color.r = source->color.r * sprite->baseColor.r / 255;
            sprite->color.g = source->color.g * sprite->baseColor.g / 255;
            sprite->color.b = source->color.b * sprite->baseColor.b / 255;
            sprite->color.a = source->color.a * sprite->baseColor.a / 255;
            sprite->unk_0xA8 = 1;
        }
    }
    return 0;
}

// .text:0x80034CEC size:0x134
// Releases a task's range of lbl_80371C30: clears the flags of its actors, moves the entries
// after it down over the range (renumbering the tasks that own them) and clears the freed tail.
void fn_80034CEC(Gap80032038Task* task) {
    s32 first = task->slot;
    s32 i;
    s32 dst;

    for (i = 0; i < task->count; i++) {
        if (lbl_80371C30[first + i].actor != NULL) {
            lbl_80371C30[first + i].actor->flags = 0;
        }
    }
    dst = first;
    for (i += first; i < GAP80032038_ACTOR_REF_COUNT; i++, dst++) {
        lbl_80371C30[dst].actor = lbl_80371C30[i].actor;
        lbl_80371C30[dst].owner = lbl_80371C30[i].owner;
        if (lbl_80371C30[dst].owner != NULL) {
            lbl_80371C30[dst].owner->slot = dst;
        }
    }
    for (; dst < GAP80032038_ACTOR_REF_COUNT; dst++) {
        lbl_80371C30[dst].actor = NULL;
        lbl_80371C30[dst].owner = NULL;
    }
}

// .text:0x80034E20 size:0x130
// Gives a task the first free run of lbl_80371C30 and creates one actor per script entry there
// (fn_80034F50), linking each to its parent entry's actor; the task records where its range
// starts and how many entries it has.
void fn_80034E20(Gap80032038Task* task, Gap80032038ScriptEntry* script) {
    Gap80032038ActorRef* base;
    Gap80032038Actor* actor;
    Gap80032038ScriptEntry* entry;
    s32 count = 0;
    s32 first;
    s32 index;
    s32 parent;
    s32 i;

    for (first = 0; first < GAP80032038_ACTOR_REF_COUNT; first++) {
        if (lbl_80371C30[first].actor == NULL) {
            task->slot = first;
            base = &lbl_80371C30[first];
            base->owner = task;
            break;
        }
    }
    /* FAKEMATCH: a second cursor, copied here; walking `script` itself keeps it in r28. */
    entry = script;
    while (TRUE) {
        index = count + first;
        if (entry->type == GAP80032038_SCRIPT_END) {
            break;
        }
        lbl_80371C30[index].actor = fn_80034F50(entry);
        actor = lbl_80371C30[index].actor;
        parent = entry->parent;
        if (parent == 0xFF || count == 0) {
            actor->unk0 = NULL;
        } else {
            actor->unk0 = base[parent].actor;
            actor->unk4 = actor->unk0->unk8;
            actor->unk0->unk8 = actor;
        }
        for (i = 0; i < 10; i++) {
            actor->unkAC[i] = 0xFFFF;
        }
        entry++;
        count++;
    }
    task->count = count;
}

// .text:0x80034F50 size:0x218
// Takes the first free actor of lbl_8039C3E0 and fills it from a script entry: the slot holding
// the entry's resource, position, scale, sequence and draw / play modes, with an identity
// matrix. Returns NULL when all 864 are in use.
Gap80032038Actor* fn_80034F50(Gap80032038ScriptEntry* entry) {
    Gap80032038Actor* actor;
    s32 i;
    s32 slot;

    for (i = 0; i < GAP80032038_ACTOR_REF_COUNT; i++) {
        if (lbl_8039C3E0[i].flags == 0) {
            for (slot = 0; slot < GAP80032038_RESOURCE_SLOT_COUNT; slot++) {
                if (entry->resource == lbl_8023D6C0[slot]) {
                    break;
                }
            }
            actor = &lbl_8039C3E0[i];
            actor->flags = 1;
            if (entry->type == 1) {
                actor->flags |= 4;
            }
            actor->textureOverride = entry->textureOverride;
            actor->texture = entry->textureOverride;
            actor->sequence = entry->sequence;
            actor->unk67 = entry->unk11;
            actor->slot = slot;
            actor->x = entry->x;
            actor->y = entry->y;
            actor->z = 0.0f;
            actor->scale = entry->scale;
            actor->playMode = entry->playMode;
            actor->unk4 = NULL;
            actor->unk8 = NULL;
            actor->unk72 = entry->unk1E;
            actor->unk71 = entry->unk1D;
            if (entry->drawMode == 2) {
                actor->drawMode = 0;
            } else if (entry->drawMode == 3) {
                actor->drawMode = 1;
            } else {
                actor->drawMode = entry->drawMode;
                actor->flags |= 2;
            }
            actor->unk5C = 0;
            actor->unk60 = 0x10000;
            actor->unkA8 = 0;
            PSMTXIdentity(actor->matrix);
            return actor;
        }
    }
    return NULL;
}

// .text:0x80035168 size:0x550
void fn_80035168(void) {
    return;
}

// .text:0x800356B8 size:0x98
void fn_800356B8(void) {
    s32 i;
    for (i = 0; i < 864; i++) {
        lbl_8039C3E0[i].unk0 = NULL;
        lbl_8039C3E0[i].unk4 = NULL;
        lbl_8039C3E0[i].unk8 = NULL;
        lbl_8039C3E0[i].flags = 0;
        PSMTXIdentity(lbl_8039C3E0[i].matrix);
        lbl_80371C30[i].actor = NULL;
        lbl_80371C30[i].owner = NULL;
    }
    fn_80011140();
    lbl_803C5F74[0] = 0;
}

// .text:0x80035750 size:0xE8
/* Index of the first free UI slot, or -1. */
static inline s8 freeUiSlot(void) {
    u8 i;

    for (i = 0; i < 20; i++) {
        if (lbl_803C4BE0[i].file == NULL) {
            return i;
        }
    }
    return -1;
}

// Registers a loaded UI resource in the first free slot (panics if all 20 are taken): records
// the file, its texture archive and its resource id, converts the textures and runs
// fn_8000B9C8 on the layout.
void fn_80035750(void* file, void* textures, s32 resourceID) {
    /* Non-matching: register allocation (slot index, string base and entry pointer). */
    Gap80032038SlotStrings* strings = &lbl_800E68A8;
    s8 slot = freeUiSlot();
    Gap80032038UiSlot* entry;

    if (slot == -1) {
        OSReport(strings->report, slot);
        OSPanic(strings->file, 0x49C, strings->message);
    }
    entry = &lbl_803C4BE0[slot];
    entry->file = file;
    entry->textures = textures;
    entry->layout = file;
    lbl_8023D6C0[slot] = resourceID;
    convertTextureHeader(entry->textures);
    fn_8000B9C8(entry->layout);
}

// .text:0x80035838 size:0x1C8
// Loads the UI resource `desc` describes into the first free UI slot, one step per call, and
// returns TRUE on the call that finishes it: starts the disc read (panics if all 20 slots are
// taken), then, once the loader is idle, resolves the file's texture and layout offsets,
// converts the textures and runs fn_8000B9C8 on the layout.
u8 fn_80035838(void* desc, u8 resourceID) {
    /* Non-matching: the target addresses the strings from the unit's pooled rodata base
       (`addi r3, r28, 0x0`), which needs lbl_800E68A8 defined here (a .rodata split). Also
       registers only: the free slot index is in r0 (r3 here) and the slot address is formed as
       base + offset. Direct global accesses and a slot local are further off. */
    Gap80032038SlotStrings* strings = &lbl_800E68A8;
    Gap80032038UiSlot* entry;
    Gap80032038UiFile* file;
    void** layout;
    BOOL done = FALSE;

    if (lbl_803CBC90 == 2) {
        lbl_803CBC90 = 0;
        lbl_803CBC94 = NULL;
        lbl_803CB810 = -1;
    }
    switch (lbl_803CBC90) {
    case 0:
        if ((lbl_803CBC91 = freeUiSlot()) == -1) {
            OSReport(strings->report);
            OSPanic(strings->file, 0x45A, strings->message);
        }
        lbl_8023D6C0[lbl_803CBC91] = resourceID;
        lbl_803C4BE0[lbl_803CBC91].file = ARAMTransfer(desc, NULL, 0, NULL);
        lbl_803CBC94 = desc;
        lbl_803CB810 = resourceID;
        lbl_803CBC90++;
        break;
    case 1:
        if (lbl_803C6CF8.allowLoad == 1) {
            entry = &lbl_803C4BE0[lbl_803CBC91];
            file = entry->file;
            layout = &entry->layout;
            entry->textures = (u8*)file + file->texturesOffset;
            *layout = (u8*)file + file->layoutOffset;
            convertTextureHeader(entry->textures);
            fn_8000B9C8(*layout);
            done = TRUE;
            lbl_803CBC90++;
        }
        break;
    }
    return done;
}

/* Index of the slot holding resource `resourceID` in lbl_8023D6C0, or -1 (fn_80035DD4's body). */
static inline s32 findResourceSlot(s32 resourceID) {
    s32 i;

    for (i = 0; i < GAP80032038_RESOURCE_SLOT_COUNT; i++) {
        if (resourceID == lbl_8023D6C0[i]) {
            return i;
        }
    }
    return -1;
}

/* Releases the UI slot that holds resource `resourceID`, if any, without freeing its file. */
static inline void releaseResourceSlot(s32 resourceID) {
    s32 slot = findResourceSlot(resourceID);

    if (slot != -1) {
        lbl_803C4BE0[slot].file = NULL;
        lbl_803C4BE0[slot].textures = NULL;
        lbl_8023D6C0[slot] = -1;
        lbl_803C4BE0[slot].layout = NULL;
        PSMTXIdentity(lbl_803C4BE0[slot].matrix);
    }
}

// .text:0x80035A00 size:0x150
// Releases the UI slots of resources 2..24 (their files are not freed).
void fn_80035A00(void) {
    /* Non-matching: registers only, in the inlined release (same as fn_80035CA4: the target
       forms the id offset before loading the zero, so the zero is in r0 and the offset reuses the
       slot's register). Chained stores, an entry / id pointer, a zero local, an early return and
       a nested helper do not change it. */
    s32 resourceID;

    for (resourceID = 0; resourceID < 25; resourceID++) {
        if ((u32)resourceID > 1) {
            releaseResourceSlot(resourceID);
        }
    }
}

// .text:0x80035B50 size:0x154
// Frees the file of the UI slot that holds resource `resourceID`, if any, and releases the slot
// (clears its pointers and id, resets its matrix).
void fn_80035B50(s32 resourceID) {
    s32 slot = findResourceSlot(resourceID);

    if (slot != -1) {
        lbl_8023D6C0[slot] = -1;
        fn_800ACFB0(lbl_803C4BE0[slot].file);
        lbl_803C4BE0[slot].file = NULL;
        lbl_803C4BE0[slot].textures = NULL;
        lbl_803C4BE0[slot].layout = NULL;
        PSMTXIdentity(lbl_803C4BE0[slot].matrix);
    }
}

// .text:0x80035CA4 size:0x130
// Releases the UI slot that holds resource `resourceID`, if any: clears its file pointers and
// id and resets its matrix.
void fn_80035CA4(s32 resourceID) {
    /* Non-matching: registers only in the tail (zero wants r0, the -1 r6 and the id offset r5);
       see fn_80035A00, which inlines the same helper. */
    releaseResourceSlot(resourceID);
}
