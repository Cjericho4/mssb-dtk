#include "Unknown/gap_80025DDC.h"
#include "Unknown/gap_8001196C.h"
#include "C3/actor.h"
#include "math.h"

extern Vec lbl_800E6768;
extern f32 lbl_803CC5E8;
void fn_800B2DD0(GameActor* actor, ActBone* bone);

// .text:0x80025DDC size:0x110
/* Relocate the extra animation archive embedded in a character model. */
void fn_80025DDC(ItemAnimationArchive* archive) {
    ItemKeyRecord* record;
    ItemKeyGroup* group;
    s32 i, j, k;
    archive->owner = NULL;
    if (archive->channels != NULL)
        archive->channels = (ItemAnimationChannel*)((u8*)archive + (u32)archive->channels);
    if (archive->groups != NULL)
        archive->groups = (ItemKeyGroup*)((u8*)archive + (u32)archive->groups);
    if (archive->groups != NULL) {
        for (i = 0; i < archive->groupCount; ++i) {
            group = &archive->groups[i];
            group->records = (ItemKeyRecord*)((u8*)archive + (u32)group->records);
            record = group->records;
            for (j = 0; j < group->recordCount; ++j) {
                record->data = (u8*)archive + (u32)record->data;
                for (k = 0; k < group->columns; ++k) {
                    record->offsets[k] = (u8*)archive + (u32)record->offsets[k];
                }
                record = (ItemKeyRecord*)((u8*)record + group->recordSize);
            }
        }
    }
    if (archive->channels != NULL) {
        for (i = 0; i < archive->channelCount; ++i) {
            archive->channels[i].data = (u8*)archive + (u32)archive->channels[i].data;
        }
    }
}

// .text:0x80025EEC size:0x110
extern ItemTrackDescriptor lbl_803CB7F0;
static inline void resetItemPlayback(ItemPlaybackState* state) {
    if (state) {
        state->frame = 0.0f;
        state->rate = 0.5f;
        state->playing = 1;
        state->cursor = 0;
        state->tick = 0;
        state->previous = -1;
        state->dirty = 1;
        state->callback = NULL;
    }
}
static inline void repeatItemPlayback(ItemPlaybackState* state) {
    if (state) state->repeat = 3;
}
static inline void modeItemPlayback(ItemPlaybackState* state) {
    if (state) state->mode = 3;
}
static inline void selectItemTrack(ItemPlaybackState* state, ItemAnimationSelector* selector, s32 selected) {
    if (state->active = selected > -1) {
        ItemAnimationTrack* track = selector->tracks[selected];
        state->cursor = 0;
        state->count = track->count;
        state->stride = track->stride;
        state->data = track->data;
    } else {
        state->track = lbl_803CB7F0;
    }
}
void fn_80025EEC(ItemAnimationSelector* selector, s32 category, s32 animation) {
    s8 selected;
    ItemPlaybackState* state = &selector->playback;
    selected = selector->categories[category][animation];
    if (selector->selected != -128 && selected == selector->selected) return;
    selectItemTrack(state, selector, selected);
    resetItemPlayback(state);
    repeatItemPlayback(state);
    modeItemPlayback(state);
    selector->selected = selected;
}

// .text:0x80025FFC size:0x134
/* Bind the selected sub-item's script and make its animation tracks and categories addressable. */
void fn_80025FFC(struct ItemAnimationArchive* archive, ItemAnimationSelector* selector) {
    u32 i;
    ItemPlaybackState* state;
    if (archive == NULL || selector == NULL) return;
    if (selector->model == NULL) return;
    selector->playback.archive = archive;
    selector->model->tracks = (ItemAnimationTrack**)((u8*)selector->model + (u32)selector->model->tracks);
    selector->model->categories = (s8**)((u8*)selector->model + (u32)selector->model->categories);
    selector->tracks = selector->model->tracks;
    for (i = 0; i < selector->model->trackCount; ++i) {
        selector->tracks[i] = (ItemAnimationTrack*)((u8*)selector->model + (u32)selector->tracks[i]);
    }
    selector->categoryTable = selector->model->categories;
    for (i = 0; i < selector->model->categoryCount; ++i) {
        selector->categoryTable[i] = (s8*)((u8*)selector->model + (u32)selector->categoryTable[i]);
        selector->categories[i] = selector->categoryTable[i];
    }
    state = &selector->playback;
    resetItemPlayback(state);
    state->track = lbl_803CB7F0;
    selector->selected = -128;
    selector->enabled = 1;
}

// .text:0x80026130 size:0x4
void fn_80026130(void) {
    return;
}

// .text:0x80026134 size:0x2C8
/* Turn bone nine toward a world-space target, limiting the two rotations separately. */
void fn_80026134(s32 slot, struct Vec* target) {
    ControlExt control;
    Mtx basis;
    Vec forward = lbl_800E6768;
    Vec direction, axis;
    Quaternion pitch, rotation;
    f32 angle, sine;
    Gap8001196CAnim* active = g_hugeAnimStruct.slotPtrs[slot];
    Gap8001196CAnim* anim;
    Gap8001196CActorSlot* record;
    GameActor* actor;
    ActBone* bone;
    ActBone* parent;
    s32 index;

    if (active != NULL) {
        anim = active;
        record = &g_hugeAnimStruct.actorEntries[active->blockIndex].slot;
    } else {
        anim = &g_hugeAnimStruct.slots[slot];
        record = &g_hugeAnimStruct.actorEntries[slot].slot;
    }
    index = anim->boneIndices[9];
    actor = (GameActor*)record->actor;
    if (index == 0xFFFF) return;
    bone = actor->boneArray[index];
    memcpy(&control, &bone->animationCtrl, sizeof(control));
    parent = (ActBone*)bone->branch.Parent;
    PSMTXInverse(bone->forwardMtx, basis);
    PSMTXMultVec(basis, target, &direction);
    direction.x = 0.0f;
    PSVECNormalize(&direction, &direction);
    angle = acos(PSVECDotProduct(&forward, &direction));
    if (angle < 0.000001f) axis.x = 1.0f;
    else PSVECCrossProduct(&forward, &direction, &axis);
    if (angle > 1.256637f) angle = 1.256637f;
    angle *= 0.5f;
    pitch.x = axis.x * sin(angle);
    pitch.y = 0.0f;
    pitch.z = 0.0f;
    pitch.w = cos(angle);
    CTRLSetQuat(&control.control, pitch.x, pitch.y, pitch.z, pitch.w);
    CTRLBuildMatrix(&control.control, basis);
    PSMTXConcat(parent->forwardMtx, basis, basis);
    PSMTXInverse(basis, basis);
    PSMTXMultVec(basis, target, &direction);
    PSVECNormalize(&direction, &direction);
    PSVECCrossProduct(&forward, &direction, &axis);
    {
        f32 yaw = acos(PSVECDotProduct(&forward, &direction));
        if (yaw > 0.94247776f) yaw = 0.94247776f;
        angle = yaw * lbl_803CC5E8;
    }
    sine = sin(angle);
    rotation.w = cos(angle);
    rotation.x = axis.x * sine;
    rotation.y = axis.y * sine;
    rotation.z = axis.z * sine;
    PSQUATMultiply(&pitch, &rotation, &pitch);
    CTRLSetQuat(&bone->animationCtrl.control, pitch.x, pitch.y, pitch.z, pitch.w);
    fn_800B2DD0(actor, bone);
}

// .text:0x800263FC size:0x59C
void fn_800263FC(void) {
    return;
}

// .text:0x80026998 size:0x4C0
typedef struct CharacterParticle {
    struct CharacterParticle* next;
    ParticleParamsVec pos, velocity, acceleration;
    u8 _pad28[0x38 - 0x28];
    f32 width, height;
    u8 rgba[4];
    u8 _pad44[4];
    s16 delay, life;
    u8 _pad4C, texture;
    u8 _pad4E[2];
    f32 scaleStep;
    s32 alphaStep;
} CharacterParticle;
void* memcpy(void* destination, const void* source, u32 length);
static inline void initCharacterParticles(Gap80032038Obj* obj, ParticleSpawnParams* params) {
    CharacterParticle* p;
    obj->resource = params->unk0;
    p = (CharacterParticle*)obj->chain;
    do {
        p->texture = params->texture;
        p->life = params->duration;
        p->delay = 0;
        p->velocity.x = params->velocity.x * params->velocityScale;
        p->velocity.y = params->velocity.y * params->velocityScale;
        p->velocity.z = params->velocity.z * params->velocityScale;
        p->acceleration.x = params->acceleration.x * params->accelerationScale;
        p->acceleration.y = params->acceleration.y * params->accelerationScale;
        p->acceleration.z = params->acceleration.z * params->accelerationScale;
        p->width = p->height = params->unk30;
        p->rgba[0] = params->color[0];
        p->rgba[1] = params->color[1];
        p->rgba[2] = params->color[2];
        p->rgba[3] = params->startAlpha;
        memcpy(&p->pos, &params->pos, sizeof(p->pos));
        p->scaleStep = (params->unk34 - params->unk30) / params->duration;
        p->alphaStep = (params->endAlpha - params->startAlpha) / params->duration;
        p = p->next;
    } while (p);
}

/* Spawn the character effect with ID 15 or append particles to its existing group. */
void fn_80026998(struct ParticleSpawnParams* params) {
    RadialParticleGroup work;
    Gap80032038Obj* current;
    Gap80032038Obj* obj;
    if (params == NULL) return;
    current = findParticleObject(15);
    if (current) {
        obj = takeParticleChain((Gap80032038Obj*)&work, params->count, TRUE);
        if (obj) {
            Gap80032038Chain* tail;
            initCharacterParticles(obj, params);
            tail = current->chain;
            if (tail != NULL) {
                while (tail->next != NULL) {
                    tail = tail->next;
                }
                tail->next = obj->chain;
            } else {
                current->chain = obj->chain;
            }
            current->count += obj->count;
        }
    } else {
        obj = createParticleObject(fn_800263FC, 128, 0, params->count, TRUE, 15);
        if (obj) initCharacterParticles(obj, params);
    }
}

// .text:0x80026E58 size:0x4A8
void fn_80026E58(void) {
    return;
}

// .text:0x80027300 size:0x374
#pragma dont_inline on
void fn_80027300(RadialParticleGroup* group, Gap80032038Vec* origin, void* userData, RadialParticleSettings* config, f32 radius) {
    return;
}
#pragma dont_inline off

// .text:0x80027674 size:0x2A4
/* Append a radial burst to an existing effect, or allocate its first group. */
void fn_80027674(Gap80032038Vec* origin, void* userData, RadialParticleSettings* config, u8 id, f32 radius) {
    RadialParticleGroup work;
    Gap80032038Obj* obj = findParticleObject(id);
    if (obj) {
        Gap80032038Obj* added = takeParticleChain((Gap80032038Obj*)&work, config->count, TRUE);
        if (added) {
            Gap80032038Chain* tail;
            fn_80027300((RadialParticleGroup*)added, origin, userData, config, radius);
            tail = obj->chain;
            while (tail && tail->next) tail = tail->next;
            tail->next = added->chain;
            obj->count += added->count;
        }
    } else {
        obj = createParticleObject(fn_80026E58, 128, 1, config->count, TRUE, id);
        if (obj) fn_80027300((RadialParticleGroup*)obj, origin, userData, config, radius);
    }
}
