#include "Unknown/gap_8001B200.h"
#include "Unknown/gap_8001196C.h"

typedef struct PitchBankLoadState {
    u8 reset;
    u8 pitching;
    u8 _pad2;
    u8 fielding;
} PitchBankLoadState;
extern PitchBankLoadState lbl_803CBC3C;

enum {
    ANIMATION_SLOT_COUNT = 13,
    ANIMATION_TIMER_LIMIT = 600,
    ANIMATION_NONE = -1,
    ANIMATION_SWITCH_IMMEDIATE = 1,
    ANIMATION_SWITCH_ON_END = 2,
    ANIMATION_DISPATCH_ALTERNATE = 2
};

/* Partial view: the flag at +0x28 gates animation frame counting. */
typedef struct AnimationDispatchGameState {
    u8 _pad0[0x28];
    u8 unk_0x28;
} AnimationDispatchGameState;
extern AnimationDispatchGameState lbl_80366158;

/* gap_800B117C.h cannot be included alongside gap_8001196C.h: their ANIMGet
 * bank-buffer declarations disagree. Use its GameActor query signatures here;
 * the legacy Gap8001196CActor view still needs reconciling with GameActor.
 * gap_80048BEC.h also has a conflicting settings view and its event dispatcher
 * lacks the f1 frame argument forwarded unchanged to the callback in retail. */
struct GameActor;
f32 fn_800B4A44(struct GameActor* actor, u16 index);
f32 fn_800B4C40(struct GameActor* actor);
s32 fn_8004AD54(u32 mode, u32 character);
void fn_8004B208(Gap8001196CAnim* anim, s32 animation, s32 channel, f32 frame);

// .text:0x8001B200 size:0x14
void fn_8001B200(void) {
    g_hugeAnimStruct.unk308C = NULL;
}

// .text:0x8001B214 size:0x10
void fn_8001B214(void* value) {
    g_hugeAnimStruct.unk308C = value;
}

extern Gap8001196CAnim lbl_8036C4FC[13]; /* saved copy of the 13 slot records */

// .text:0x8001B224 size:0xAC
// Restores the 13 slot records from their saved copy and restarts each live slot's animation
// one frame past where it was (fielder slots 0..8 always, other slots only when unk25D is set).
void fn_8001B224(void) {
    s32 i;

    memcpy(g_hugeAnimStruct.slots, lbl_8036C4FC, sizeof(g_hugeAnimStruct.slots));
    for (i = 0; i < 13; i++) {
        Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[i];

        if (anim != NULL && (anim->unk25D != 0 || i <= 8)) {
            fn_8001BE50(i, anim->animID, anim->unk25F, anim->unk262, (s16)(anim->unk6A + 1), anim->unk265, 0);
        }
    }
}

// .text:0x8001B2D0 size:0x38
/* Snapshot all thirteen character animation slots. */
void fn_8001B2D0(void) {
    memcpy(lbl_8036C4FC,g_hugeAnimStruct.slots,sizeof(g_hugeAnimStruct.slots));
}

// .text:0x8001B308 size:0x54
// Points the actor record of a slot at the slot's mirror-bone table (mirrored) or clears the
// pointer (not mirrored).
void fn_8001B308(s32 slot, BOOL mirrored) {
    Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[slot];
    Gap8001196CActorRecord* record;

    if (anim == NULL) {
        return;
    }
    record = &((Gap8001196CActorTable*)g_hugeAnimStruct.actorEntries)->records[anim->blockIndex];
    if (!mirrored) {
        record->mirrorBones = NULL;
    } else {
        record->mirrorBones = anim->mirrorBones;
    }
}

/* Actor bone index of bone id `id` on an animation slot's model, 0xFFFF if there is none. */
static inline s32 animBoneIndex(Gap8001196CAnim* anim, s32 id) {
    if (anim != NULL) {
        return anim->boneIndices[id];
    }
    return 0xFFFF;
}

// .text:0x8001B35C size:0x17C
// Height of one of a slot's bones (part 0, 1, 2 = bone id 3, 2, 1) above the slot's position, in
// half-unit steps: 1, 2, ... for heights below 0 (down to -30) and -1, -2, ... from 0.5 up (below
// 30); 0 otherwise or when the slot is empty.
s32 fn_8001B35C(s32 slot, s32 part) {
    Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[slot];
    Vec pos;
    s32 bone = 1;
    s32 steps = 0;
    s32 boneIndex;
    f32 height;
    f32 limit;

    if (anim == NULL) {
        return 0;
    }
    switch (part) {
    case 1:
        bone = 2;
        break;
    case 0:
        bone = 3;
        break;
    case 2:
        bone = 1;
        break;
    }
    /* FAKEMATCH: the target repeats the NULL test here (two dead `beq`s). */
    if (anim != NULL) {
        boneIndex = animBoneIndex(anim, bone);
        if (boneIndex == 0xFFFF) {
            height = 0.0f;
        } else {
            fn_800B2C44(((Gap8001196CActorTable*)g_hugeAnimStruct.actorEntries)->records[anim->blockIndex].slot.actor,
                        boneIndex, &pos);
            height = pos.y;
            height += anim->position.y;
        }
    }
    height -= anim->position.y;
    if (height < 0.0f && height >= -30.0f) {
        steps = 1;
        limit = -0.5f;
        while (TRUE) {
            if (height > limit) {
                break;
            }
            limit -= 0.5f;
            steps++;
        }
    } else if (height >= 0.5f && height < 30.0f) {
        limit = 0.5f;
        while (TRUE) {
            if (height < limit) {
                break;
            }
            limit += 0.5f;
            steps--;
        }
    }
    return steps;
}

// .text:0x8001B4D8 size:0x114
/* Reads the root motion of actor record `index` into `delta` and stores its root bone indices. */
static inline void readRootMotion(Gap8001196CActorTable* table, u16 index, u16 bone, u16 bone2, Vec* delta) {
    fn_800B2C44(table->records[index].slot.actor, table->records[index].slot.actor->unk_0x80, delta);
    table->records[index].rootBone = bone;
    table->records[index].rootBone2 = bone2;
}

// Once per animation (unk268 latches it): adds the root motion fn_800B2C44 reports for the
// slot's actor to the slot's position and records the root bone index in the actor entry.
void fn_8001B4D8(s32 slot, s32 apply) {
    Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[slot];
    Vec step;
    Vec delta;
    s32 block;

    if (anim != NULL) {
        block = anim->blockIndex;
        if (apply != 0 && anim->unk268 == 0) {
            readRootMotion((Gap8001196CActorTable*)g_hugeAnimStruct.actorEntries, block, animBoneIndex(anim, 0),
                           animBoneIndex(anim, 0), &delta);
            step = delta;
            anim->position.x += step.x;
            anim->position.y += step.y;
            anim->position.z += step.z;
            anim->unk268 = 1;
        }
    }
}

// .text:0x8001B5EC size:0x13C
// Reads (and discards) the root motion of the slot's actor and records its root bone indices:
// bone id 0 twice when rootOnly is set, else bone ids 0 and 4.
void fn_8001B5EC(s32 slot, s32 rootOnly) {
    Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[slot];
    Vec delta;
    Vec rootDelta;
    s32 block;

    if (anim != NULL) {
        block = anim->blockIndex;
        if (rootOnly == 0) {
            readRootMotion((Gap8001196CActorTable*)g_hugeAnimStruct.actorEntries, block, animBoneIndex(anim, 0),
                           animBoneIndex(anim, 4), &delta);
        } else {
            readRootMotion((Gap8001196CActorTable*)g_hugeAnimStruct.actorEntries, block, animBoneIndex(anim, 0),
                           animBoneIndex(anim, 0), &rootDelta);
        }
    }
}

// .text:0x8001B728 size:0xE4
// World position of bone id `bone` of an animation slot's actor, from fn_800B2C10 plus the
// slot's position. FALSE (out untouched) when the slot is empty or the model has no such bone.
BOOL fn_8001B728(s32 slot, s32 bone, Vec* out) {
    Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[slot];
    s32 boneIndex;

    if (anim == NULL) {
        return FALSE;
    }
    boneIndex = animBoneIndex(anim, bone);
    if (boneIndex == 0xFFFF) {
        return FALSE;
    }
    fn_800B2C10(((Gap8001196CActorTable*)g_hugeAnimStruct.actorEntries)->records[anim->blockIndex].slot.actor,
                boneIndex, out);
    out->x += anim->position.x;
    out->y += anim->position.y;
    out->z += anim->position.z;
    return TRUE;
}

// .text:0x8001B80C size:0x10C
// World position of bone id `bone` of an animation slot's actor (the bone's position from
// fn_800B2C44 plus the slot's position). FALSE when the slot is empty or, with `out` zeroed, when
// the model has no such bone.
BOOL getAnimRelatedCoordinates(s32 slot, s32 bone, Vec* out) {
    Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[slot];
    Vec pos;
    s32 boneIndex;

    if (anim == NULL) {
        return FALSE;
    }
    boneIndex = animBoneIndex(anim, bone);
    if (boneIndex == 0xFFFF) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return FALSE;
    }
    fn_800B2C44(((Gap8001196CActorTable*)g_hugeAnimStruct.actorEntries)->records[anim->blockIndex].slot.actor,
                boneIndex, &pos);
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
    out->x += anim->position.x;
    out->y += anim->position.y;
    out->z += anim->position.z;
    return TRUE;
}

// .text:0x8001B918 size:0x78
// Sets the animation a slot plays after its current one (unk66) with its parameters; flags26B
// of -1 selects 5. Animations 0x3F..0x68 also set unk26E.
void QueueCharacterAnimation(s32 slot, s32 animation, u8 flags261, u8 flags264, s16 frames, u8 flags267, s32 flags26B) {
    Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[slot];

    anim->unk66 = animation;
    anim->unk6E = frames;
    anim->unk261 = flags261;
    anim->unk264 = flags264;
    anim->unk267 = flags267;
    anim->unk26E = 0;
    if (flags26B == -1) {
        anim->unk26B = 5;
    } else {
        anim->unk26B = flags26B;
    }
    if ((animation >= 0x3F && animation < 0x4B) || (animation >= 0x4B && animation < 0x69)) {
        g_hugeAnimStruct.slotPtrs[slot]->unk26E = 1;
    }
}

// .text:0x8001B990 size:0xB4
// Requests animation `animation` on a slot (nextAnim) with its parameters and clears the queued
// one. switchMode 1 does nothing when the slot already plays it; 3 means 1 without that test.
// flags26A of -1 selects 5. Animations 0x3F..0x68 also set unk26D.
void AnimateCharacter(s32 slot, s32 animation, u8 flags260, u8 switchMode, u8 flags263, s16 frames, u8 flags266,
                      s32 flags26A) {
    Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[slot];

    if (anim == NULL) {
        return;
    }
    if (switchMode == ANIMATION_SWITCH_IMMEDIATE && anim->animID == animation) {
        return;
    }
    if (switchMode == 3) {
        switchMode = ANIMATION_SWITCH_IMMEDIATE;
    }
    anim->nextAnim = animation;
    anim->unk6C = frames;
    anim->unk260 = flags260;
    anim->unk25E = switchMode;
    anim->unk263 = flags263;
    anim->unk266 = flags266;
    anim->unk26D = 0;
    if (flags26A == -1) {
        anim->unk26A = 5;
    } else {
        anim->unk26A = flags26A;
    }
    anim->unk66 = ANIMATION_NONE;
    if ((animation >= 0x3F && animation < 0x4B) || (animation >= 0x4B && animation < 0x69)) {
        g_hugeAnimStruct.slotPtrs[slot]->unk26D = 1;
    }
}

// .text:0x8001BA44 size:0x40C
/* FAKEMATCH: retain calls to the still-unimplemented animation installers. */
#pragma dont_inline on
void fn_8001BA44(s32 slot, s32 animation, s32 flags260, s32 flags263, s32 frames, s32 flags266, s32 flags26A) {
    return;
}

// .text:0x8001BE50 size:0x3E4
void fn_8001BE50(s32 slot, s32 animation, s32 flags260, s32 flags263, s32 frames, s32 flags266, s32 flags26A) {
    return;
}

#pragma dont_inline off
// .text:0x8001C234 size:0x2F4
// Advances pending gameplay animations and reports changed slots before dispatching frame sound events.
void fn_8001C234(u32* changedSlots) {
    Gap8001196CAnim* anim;
    s32 slot;
    Gap8001196CAnimTable* animations = &g_hugeAnimStruct;
    AnimationDispatchGameState* gameState = &lbl_80366158;
    Gap8001196CGameSettings* settings = &g_d_GameSettings;
    f32 frame;
    f32 duration;
    s32 boneIndex;
    s32 overrideFrame;

    *changedSlots = 0;
    for (slot = 0; slot < ANIMATION_SLOT_COUNT; slot++) {
        anim = animations->slotPtrs[slot];
        if (anim != NULL && anim->unk25D != 0) {
            if (anim->unk6A < ANIMATION_TIMER_LIMIT && gameState->unk_0x28 == 0 && lbl_803CBC3C.reset == 0 && anim->unk_0x26F == 0) {
                anim->unk6A++;
            }
            duration = 1.0f;
            if (animations->slotPtrs[slot] != NULL) boneIndex = (animations->slotPtrs[slot])->boneIndices[4];
            else boneIndex = 0xFFFF;
            if (boneIndex != 0xFFFF) {
                duration = fn_800B4A44((struct GameActor*)animations->actorEntries[anim->blockIndex].slot.actor, boneIndex);
            }
            anim->unk68 = duration / anim->unk4C;
            overrideFrame = anim->unk70;
            if ((s16)overrideFrame >= 0) anim->unk68 = overrideFrame;
            anim->unk70 = ANIMATION_NONE;
            if (anim->unk25E == ANIMATION_SWITCH_IMMEDIATE ||
                (anim->unk25E == ANIMATION_SWITCH_ON_END && anim->unk68 == 0 && anim->unk6A > 1) || anim->animID == ANIMATION_NONE) {
                *changedSlots |= 1 << slot;
                if (anim->nextAnim >= 0) {
                    frame = anim->unk6C;
                    if (settings->unk11 != 0 && settings->unk_0x06 == ANIMATION_DISPATCH_ALTERNATE) {
                        fn_8001BA44(slot, anim->nextAnim, anim->unk260, anim->unk263, anim->unk6C, anim->unk266, anim->unk26A);
                    } else {
                        fn_8001BE50(slot, anim->nextAnim, anim->unk260, anim->unk263, anim->unk6C, anim->unk266, anim->unk26A);
                    }
                    anim->unk60 = anim->animID;
                    anim->animID = anim->nextAnim;
                    anim->nextAnim = ANIMATION_NONE;
                    anim->unk25F = anim->unk260;
                    anim->unk262 = anim->unk263;
                    anim->unk265 = anim->unk266;
                    anim->unk269 = anim->unk26A;
                    anim->unk26C = anim->unk26D;
                    anim->unk6A = 0;
                    if (anim->unk66 >= 0) {
                        anim->nextAnim = anim->unk66;
                        anim->unk6C = anim->unk6E;
                        anim->unk260 = anim->unk261;
                        anim->unk263 = anim->unk264;
                        anim->unk25E = ANIMATION_SWITCH_ON_END;
                        anim->unk266 = anim->unk267;
                        anim->unk26A = anim->unk26B;
                        anim->unk26D = anim->unk26E;
                        anim->unk66 = ANIMATION_NONE;
                        continue;
                    }
                } else {
                    frame = 0.0f;
                }
                anim->unk25E = 0;
            } else {
                frame = fn_800B4C40((struct GameActor*)animations->actorEntries[anim->blockIndex].slot.actor);
            }
            if (lbl_803CBC3C.reset == 0) {
                fn_8004B208(anim, anim->animID, fn_8004AD54(settings->unk_0x09, anim->unk_0x275), frame);
            }
        }
    }
}

// .text:0x8001C528 size:0x60
// Resets the animation state of all 13 slot records: no current, next or queued animation,
// counters and flags cleared, switch mode 1 (immediate).
void fn_8001C528(void) {
    s32 i;

    for (i = 0; i < ANIMATION_SLOT_COUNT; i++) {
        g_hugeAnimStruct.slots[i].unk60 = ANIMATION_NONE;
        g_hugeAnimStruct.slots[i].animID = ANIMATION_NONE;
        g_hugeAnimStruct.slots[i].nextAnim = ANIMATION_NONE;
        g_hugeAnimStruct.slots[i].unk66 = ANIMATION_NONE;
        g_hugeAnimStruct.slots[i].unk68 = 0;
        g_hugeAnimStruct.slots[i].unk6A = 0;
        g_hugeAnimStruct.slots[i].unk25E = ANIMATION_SWITCH_IMMEDIATE;
        g_hugeAnimStruct.slots[i].unk25F = 0;
        g_hugeAnimStruct.slots[i].unk262 = 0;
        g_hugeAnimStruct.slots[i].unk268 = 0;
        g_hugeAnimStruct.slots[i].unk269 = 0;
        g_hugeAnimStruct.slots[i].unk26A = 0;
        g_hugeAnimStruct.slots[i].unk26B = 0;
        g_hugeAnimStruct.slots[i].unk_0x26F = 0;
    }
}

// .text:0x8001C588 size:0xF4
/* Load track six for the character assigned to the second fielding slot. */
s32 fn_8001C588(s32 characterId) {
    if (lbl_803CBC3C.fielding == 0) {
        if (lbl_803C6CF8.allowLoad != 1) goto notReady;
        lbl_803CBC3C.fielding = 1;
    }
    if (lbl_803CBC3C.fielding == 1) {
        ARAMTransfer(&lbl_803CB790[characterId * SUBFILE_TRACKS + 6], g_hugeAnimStruct.secondFielderBank, 0, NULL);
        lbl_803CBC3C.fielding = 2;
    } else if (lbl_803CBC3C.fielding == 2 && lbl_803C6CF8.allowLoad == 1) {
        ANIMGet((struct ANIMBank*)g_hugeAnimStruct.secondFielderBank);
        if (g_hugeAnimStruct.slotPtrs[1]->slotTables[4] == NULL)
            g_hugeAnimStruct.slotPtrs[1]->slotTables[4] = (struct Gap8001196CSlotTable*)g_hugeAnimStruct.secondFielderBank;
        return 1;
    }
notReady:
    lbl_803CBC3C.reset = 0;
    return 0;
}

// .text:0x8001C67C size:0x2A4
void fn_8001C67C_animation(void) {
    return;
}

// .text:0x8001C920 size:0x120
/* Loads the pitching animation bank, selecting track 5 or 18 by game mode. */
s32 fn_8001C920(s32 charID) {
    s32 track;
    if (lbl_803CBC3C.pitching == 0) {
        if (lbl_803C6CF8.allowLoad != 1) goto notReady;
        lbl_803CBC3C.pitching = 1;
    }
    if (lbl_803CBC3C.pitching == 1) {
        if (g_d_GameSettings.unk11 || g_d_GameSettings.mode == GAME_TYPE_PRACTICE) {
            track = charID * SUBFILE_TRACKS + 18; /* practice / alternate pitching bank */
        } else {
            track = charID * SUBFILE_TRACKS + 5; /* normal pitching bank */
        }
        ARAMTransfer(&lbl_803CB790[track], g_hugeAnimStruct.pitchingAnimBank, 0, NULL);
        lbl_803CBC3C.pitching = 2;
    } else if (lbl_803CBC3C.pitching == 2) {
        if (lbl_803C6CF8.allowLoad == 1) {
            ANIMGet((struct ANIMBank*)g_hugeAnimStruct.pitchingAnimBank);
            if (g_hugeAnimStruct.slotPtrs[0]->animBankC == NULL) {
                g_hugeAnimStruct.slotPtrs[0]->animBankC = g_hugeAnimStruct.pitchingAnimBank;
            }
            return 1;
        }
    }
notReady:
    lbl_803CBC3C.reset = 0;
    return 0;
}

// .text:0x8001CA40 size:0xD0
/* Converts light set `lightSet` of lbl_800F7478 into the four runtime lights and hands the
   normalised direction of the first one to fn_800BEBCC. */
static inline void applyLightSet(s32 selected) {
    u8 lightSet = (u8)selected;
    Vec direction;
    s32 i;

    g_d_GameSettings.lightSet = selected;
    for (i = 0; i < 4; i++) {
        fn_80023B90(&lbl_800F7478[lightSet].lights[i], &lbl_80367318[i]);
    }
    direction.x = lbl_80367318[0].x;
    direction.y = lbl_80367318[0].y;
    direction.z = lbl_80367318[0].z;
    PSVECNormalize(&direction, &direction);
    fn_800BEBCC(0, direction);
}

// Selects light set `lightSet`.
void fn_8001CA40(u8 lightSet) {
    applyLightSet(lightSet);
}

// .text:0x8001CB10 size:0xC4
/* Hands the normalised direction of the first runtime light to fn_800BEBCC. */
static inline void applyFirstLightDirection(void) {
    Vec direction;

    direction.x = lbl_80367318[0].x;
    direction.y = lbl_80367318[0].y;
    direction.z = lbl_80367318[0].z;
    PSVECNormalize(&direction, &direction);
    fn_800BEBCC(0, direction);
}

// Converts `count` light specs into the runtime lights and applies the first one's direction.
void fn_8001CB10(Gap8001B200LightSpec* specs, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        fn_80023B90(&specs[i], &lbl_80367318[i]);
    }
    applyFirstLightDirection();
}

// .text:0x8001CBD4 size:0xF4
// Selects the stadium's light set: row unk_0x09 of lbl_800F7478, or the alternate row seven
// further on in mode 7.
void fn_8001CBD4(void) {
    s32 lightSet;

    if (g_d_GameSettings.mode == 7) {
        lightSet = g_d_GameSettings.unk_0x09 + 7;
    } else {
        lightSet = g_d_GameSettings.unk_0x09;
    }
    applyLightSet(lightSet);
}

// .text:0x8001CCC8 size:0x1AC
// Sets the scene lighting up: selects the stadium's light set as fn_8001CBD4 does, applies its
// ambient colour when it has one, and creates the four LIT lights from the runtime lights
// (constant attenuation, their position and colour).
void fn_8001CCC8(void) {
    /* FAKEMATCH: an alias of lbl_80367318 held in r31 for the LIT loop only */
    Gap8001B200Light* lights = lbl_80367318;
    s32 lightSet;
    s32 i;

    g_hugeAnimStruct.numLights = 4;
    if (g_d_GameSettings.mode == 7) {
        lightSet = g_d_GameSettings.unk_0x09 + 7;
    } else {
        lightSet = g_d_GameSettings.unk_0x09;
    }
    applyLightSet(lightSet);
    fn_800BD2DC();
    if (lbl_800F7478[g_d_GameSettings.lightSet].ambient.a != 0) {
        fn_800BD2CC(1, lbl_800F7478[g_d_GameSettings.lightSet].ambient);
    }
    for (i = 0; i < 4; i++) {
        LITAlloc(&g_hugeAnimStruct.lights[i]);
        LITInitAttn(g_hugeAnimStruct.lights[i], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        LITInitPos(g_hugeAnimStruct.lights[i], lights[i].x, lights[i].y, lights[i].z);
        LITInitColor(g_hugeAnimStruct.lights[i], lights[i].color);
    }
}

// .text:0x8001CE74 size:0x200
// Sets the scene lighting up as fn_8001CCC8 does and then gives the four lights to every actor
// of the table at offset 0x6C, when there is one.
void fn_8001CE74(void) {
    /* Non-matching: one register only, in the auto-inlined fn_8001CCC8 (the light set index is in
       r0, the target keeps it in r6 as the stand-alone fn_8001CCC8 does). Writing the body out,
       split inlines for the selection / ambient / light loop and declaration orders are no
       closer; the inlined call is what gives the target's stack slots and loop registers. */
    s32 actor;

    fn_8001CCC8();
    if (g_hugeAnimStruct.actorEntries6C != NULL) {
        for (actor = 0; actor < g_hugeAnimStruct.actorEntries6C->count; actor++) {
            fn_800BD548(&g_hugeAnimStruct.actorEntries6C[actor].slot, 4, g_hugeAnimStruct.lights[0],
                        g_hugeAnimStruct.lights[1], g_hugeAnimStruct.lights[2], g_hugeAnimStruct.lights[3]);
        }
    }
}

// .text:0x8001D074 size:0x5C
// Sets or clears flag 0x04 (actor byte +0x98) on the actor of an animation slot.
void fn_8001D074(s32 slot, BOOL set) {
    Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[slot];
    Gap8001196CActor* actor;

    if (anim == NULL) {
        return;
    }
    actor = g_hugeAnimStruct.actorEntries[anim->blockIndex].slot.actor;
    if (set) {
        actor->unk98 |= 4;
    } else {
        actor->unk98 &= 0xFB;
    }
}

// .text:0x8001D0D0 size:0x40
/* Set the uniform scale of an actor in the animation table at offset 0x68. */
void fn_8001D0D0(s32 index, f32 scale) {
    CTRLSetScale(&g_hugeAnimStruct.actorEntries68[index].slot.control, scale, scale, scale);
}

// .text:0x8001D110 size:0x38
/* Set the scale of an actor in the animation table at offset 0x68. */
void fn_8001D110(s32 index, f32 x, f32 y, f32 z) {
    CTRLSetScale(&g_hugeAnimStruct.actorEntries68[index].slot.control, x, y, z);
}

// .text:0x8001D148 size:0x38
/* Set the scale of an actor in the animation table at offset 0x64. */
void fn_8001D148(s32 index, f32 x, f32 y, f32 z) {
    CTRLSetScale(&g_hugeAnimStruct.actorEntries64[index].slot.control, x, y, z);
}

// .text:0x8001D180 size:0x154
// Attaches (attach != 0) or detaches a sub-item (bat, glove, hand) on the actor in `slotKind`:
// the owner bone is the one lbl_803CB7B4[item] names; attaching copies the display attachment of
// the sub-item model's last bone that has one (odd items use the pair's second model).
void fn_8001D180(s32 slotKind, s32 item, s32 attach) {
    /* Non-matching: registers only (the slot pointer is loaded into r8 instead of r6 and copied
       to r9); an inline lookup helper, a copied pointer and declaration order do not change it. */
    Gap8001196CAnim* owner = g_hugeAnimStruct.slotPtrs[slotKind];
    Gap8001196CActor* subActor;
    Gap8001196CActor** actors;
    Gap8001196CActor* actor;
    s32 n;
    Gap8001196CBone* ownerBone;
    Gap8001196CBone* subBone;
    s32 boneIdx;
    s32 actorIndex;

    if (owner != NULL) {
        boneIdx = owner->boneIndices[lbl_803CB7B4[item]];
    } else {
        boneIdx = 0xFFFF;
    }
    if (boneIdx == 0xFFFF) {
        return;
    }
    /* FAKEMATCH: the retail one-iteration countdown over the owner's actor pointer. */
    actors = owner->actors;
    actorIndex = 0;
    do {
        actor = *actors;
        if (attach == 0) {
            if (actor != NULL) {
                ownerBone = actor->boneArray[boneIdx];
                if (ownerBone != NULL) {
                    ownerBone->attachment = 0;
                }
            }
        } else if (lbl_800EEAAC[owner->charID] >= 0) {
            if (owner->subItems != NULL) {
                ownerBone = actor->boneArray[boneIdx];
                if (item & 1) {
                    subActor = g_hugeAnimStruct.subItemActorEntries[owner->subItems->obj1.index0].slot.actor;
                } else {
                    subActor = g_hugeAnimStruct.subItemActorEntries[owner->subItems->obj0.index0].slot.actor;
                }
                if (subActor == NULL) {
                    return;
                }
                n = subActor->totalBones;
                do {
                    n--;
                    subBone = subActor->boneArray[n];
                    if (subBone->attachment != 0) {
                        ownerBone->attachment = subBone->attachment;
                        return;
                    }
                } while (n != 0);
                return;
            }
        }
        actors--;
    } while (actorIndex-- != 0);
}

// .text:0x8001D2D4 size:0x8A0
void fn_8001D2D4(void) {
    return;
}

// .text:0x8001DB74 size:0x1E4
void fn_8001DB74(void) {
    return;
}

// .text:0x8001DD58 size:0x14C
// Draws an actor in `view` when its visibility bit for that view is set: the skinned (or
// unskinned) mesh, then every bone on the draw list with its own world matrix. The variable
// arguments are the lights, handed on to DOVARender.
void fn_8001DD58(Gap8001B200DrawActor* actor, s32 view, void* camera, u8 numLights, ...) {
    va_list list;
    Gap8001B200DrawBone* bone;

    if (actor->visible & (1 << (view * 3))) {
        if (actor->dispObj != NULL) {
            GXInvalidateVtxCache();
            va_start(list, numLights);
            if (actor->unk7C != NULL) {
                DOVARender(actor->dispObj, camera, numLights, &list);
            } else {
                DOVARenderSkin(actor->dispObj, camera, actor->skinMtxArray, actor->skinInvMtxArray, numLights, &list);
            }
        }
        for (bone = actor->drawList; bone != NULL; bone = bone->next) {
            if (bone->dispObj != NULL) {
                DOSetWorldMatrix(bone->dispObj, bone->worldMtx);
            }
            va_start(list, numLights);
            DOVARender(bone->dispObj, camera, numLights, &list);
        }
    }
}

// .text:0x8001DEA4 size:0x234
/* Pass the slot's selected lights to the variable-argument actor renderer. */
void fn_8001DEA4(struct Gap8001196CActorRecord* record, s32 view, void* camera) {
    Gap8001B200DrawActor* actor = (Gap8001B200DrawActor*)record->slot.actor;
    if (record->slot.callback) record->slot.callback((struct Gap8001E460Object*)record);
    switch (record->lightCount) {
    case 0:
        fn_8001DD58(actor, view, camera, 0);
        break;
    case 1:
        fn_8001DD58(actor, view, camera, 1, record->lights[0]);
        break;
    case 2:
        fn_8001DD58(actor, view, camera, 2, record->lights[0], record->lights[1]);
        break;
    case 3:
        fn_8001DD58(actor, view, camera, 3, record->lights[0], record->lights[1], record->lights[2]);
        break;
    case 4:
        fn_8001DD58(actor, view, camera, 4, record->lights[0], record->lights[1], record->lights[2], record->lights[3]);
        break;
    case 5:
        fn_8001DD58(actor, view, camera, 5, record->lights[0], record->lights[1], record->lights[2], record->lights[3], record->lights[4]);
        break;
    case 6:
        fn_8001DD58(actor, view, camera, 6, record->lights[0], record->lights[1], record->lights[2], record->lights[3], record->lights[4], record->lights[5]);
        break;
    case 7:
        fn_8001DD58(actor, view, camera, 7, record->lights[0], record->lights[1], record->lights[2], record->lights[3], record->lights[4], record->lights[5], record->lights[6]);
        break;
    case 8:
        fn_8001DD58(actor, view, camera, 8, record->lights[0], record->lights[1], record->lights[2], record->lights[3], record->lights[4], record->lights[5], record->lights[6], record->lights[7]);
        break;
    }
}

// .text:0x8001E0D8 size:0x388
extern Gap8001196CAnim* lbl_803CBC18;
void fn_800B9948(void (*callback)(void));
void fn_800B993C(void);
void GXSetZMode(u8 enabled, s32 comparison, u8 update);
void GXSetCullMode(s32 cull);
void GXSetBlendMode(s32 type, s32 source, s32 destination, s32 operation);

/* Draw active character slots with their own opacity, view transform, callback and lights. */
void fn_8001E0D8(struct Gap8001196CActorEntry* entries, s32 view, Mtx camera) {
    Gap8001196CActorRecord* record;
    u16 i;
    Mtx transform;
    u8 lastAlpha = 255;
    Gap8001B200Color color = lbl_800F7478[g_d_GameSettings.lightSet].ambient;
    GXSetZMode(TRUE, 3, TRUE);
    GXSetCullMode(2);
    GXSetBlendMode(1, 4, 5, 0);
    for (i = 0; i < entries->count; ++i) {
        Gap8001196CAnim* anim = g_hugeAnimStruct.slotPtrs[i];
        if (!anim || anim->unk25D == 2) continue;
        record = (Gap8001196CActorRecord*)&g_hugeAnimStruct.actorEntries[anim->blockIndex].slot;
        if (!record->slot.actor || !record->drawEnabled) continue;
        if (lastAlpha != anim->unk277) {
            lastAlpha = anim->unk277;
            if (255 - lastAlpha) {
                color.a = lastAlpha;
                if (!lastAlpha) continue;
                fn_800BD2CC(1, color);
            } else fn_800BD2CC(1, lbl_800F7478[g_d_GameSettings.lightSet].ambient);
        }
        PSMTXTrans(transform, anim->position.x, anim->position.y, anim->position.z);
        PSMTXConcat(camera, transform, transform);
        fn_800B9948(anim->drawCallback);
        lbl_803CBC18 = anim;
        fn_8001DEA4(record, view, transform);
    }
    fn_800B993C();
}
