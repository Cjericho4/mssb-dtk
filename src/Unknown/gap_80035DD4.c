#include "Unknown/gap_80035DD4.h"
#include "stl/math.h"

// .text:0x80035DD4 size:0xFC
// Index of the slot holding resource `resourceID` in lbl_8023D6C0, or -1 if none does.
s32 fn_80035DD4(s32 resourceID) {
    s32 i;

    for (i = 0; i < GAP80035DD4_RESOURCE_SLOT_COUNT; i++) {
        if (resourceID == lbl_8023D6C0[i]) {
            return i;
        }
    }
    return -1;
}

// .text:0x80035ED0 size:0x1C
void fn_80035ED0(s32 index) {
    lbl_8039C3E0[index].unk54 = 0;
}

// .text:0x80035EEC size:0x34
void fn_80035EEC(s32 value, s32 index) {
    if (lbl_8039C3E0[index].unk5C > (u32)(value << 16)) {
        lbl_8039C3E0[index].unk5C = value << 16;
        lbl_8039C3E0[index].unk68 = 0;
    }
}

// .text:0x80035F20 size:0x214
void fn_80035F20(void) {
    return;
}

// .text:0x80036134 size:0xE0
// Moves scene object `target` to the point that list `list` of object `index`'s current
// animation frame gives.
void fn_80036134(Gap80035DD4Task* task, s32 index, s32 list, s32 target) {
    Gap80035DD4Query query;
    Gap80035DD4Node* node = lbl_80371C30[task->baseIndex + index].node;
    s16 x;
    s16 y;

    fn_8000CEF0(lbl_803C4BE0[node->model].data, node->frame, list, node->unk5C >> 16, &query);
    x = query.x;
    y = query.y;
    lbl_80371C30[task->baseIndex + target].node->x = x;
    lbl_80371C30[task->baseIndex + target].node->y = y;
}

// .text:0x80036214 size:0x5C
s32 fn_80036214(Gap80035DD4Task* task, s32 index, s32 a, s32 b) {
    Gap80035DD4Query query;
    Gap80035DD4Node* node = lbl_80371C30[task->baseIndex + index].node;
    fn_8000CEF0(lbl_803C4BE0[node->model].data, node->frame, a, b, &query);
    return query.result;
}

// .text:0x80036270 size:0x80
void fn_80036270(Gap80035DD4Task* task, s32 index, s32 a, s32 b, s16* x, s16* y) {
    Gap80035DD4Query query;
    Gap80035DD4Node* node = lbl_80371C30[task->baseIndex + index].node;
    fn_8000CEF0(lbl_803C4BE0[node->model].data, node->frame, a, b, &query);
    *x = query.x;
    *y = query.y;
}

// .text:0x800362F0 size:0xE8
// Clears every per-layer texture override of scene object `id` (sets all ten to 0xFFFF).
void fn_800362F0(Gap80035DD4Task* scene, s32 id) {
    s32 i;

    for (i = 0; i < 10; i++) {
        lbl_80371C30[scene->baseIndex + id].node->textureOverrides[i] = 0xFFFF;
    }
}

// .text:0x800363D8 size:0xC4
/* Bind a per-layer texture override from a sprite-bank sequence/frame.
 * The resource belongs to the destination pane; sequence is NOT a pane ID.
 * fn_8000CEF0 expands list 0's record and its +6 textureIndex is copied into
 * overrides[layer]. An invalid query selects texture0; layers >=10 do nothing. */
void fn_800363D8(Gap80035DD4Task* task, s32 pane, u32 layer, s32 sequence, s32 frame) {
    Gap80035DD4Query query;
    u16 texture;
    if (layer < 10) {
        if (fn_8000CEF0(lbl_803C4BE0[lbl_80371C30[task->baseIndex + pane].node->model].data,
                           sequence, 0, frame, &query)) texture = query.frame.textureIndex;
        else texture = 0;
        lbl_80371C30[task->baseIndex + pane].node->textureOverrides[layer] = texture;
    }
}

// .text:0x8003649C size:0xD0
// Copies the texture index of a sprite-bank sequence/frame (0 if the query fails) into every
// record of list `layer` of the pane's own sequence (fn_8000CC4C patches 2 bytes at record +6).
void fn_8003649C(Gap80035DD4Task* task, s32 pane, s32 layer, s32 sequence, s32 frame) {
    /* Non-matching: registers / order only (15 lines). The target keeps the UI-slot table base in
       r3 and the scaled index in r0 (here swapped), and scales `layer` before the pane sequence,
       with the sequence table in r6 and the list in r4. A node-less expression, typed
       sequences[]/lists[] access (folds the +8), locals for the offsets and inlining the list
       expression into the call do not change it. */
    Gap80035DD4Query query;
    u16 texture;
    Gap80035DD4Node* node = lbl_80371C30[task->baseIndex + pane].node;
    MenuUiSpriteBank** holder;
    u16 paneSequence;
    MenuUiSpriteBank* bank;
    MenuUiFrameList* list;
    MenuUiRecord* record;

    paneSequence = node->frame;
    /* FAKEMATCH: stepping a slot pointer to its 15th word (Gap80035DD4Model.data, 0x38) is the
       only form found that gives the target's lwzu. */
    holder = (MenuUiSpriteBank**)&lbl_803C4BE0[node->model];
    bank = *(holder += 14);
    if (fn_8000CEF0(bank, sequence, 0, frame, &query)) texture = query.frame.textureIndex;
    else texture = 0;
    /* FAKEMATCH: the tables are indexed as pointer arrays past their two header words so the +8
       is added to the index (lwzx) instead of folded into the displacement. */
    list = ((MenuUiFrameList**)((MenuUiSequence**)(*holder)->sequences)[paneSequence + 2])[layer + 2];
    record = list->records;
    fn_8000CC4C(*holder, list, &texture, (u8*)&record->frame.textureIndex - (u8*)record, sizeof(texture));
}

// .text:0x8003656C size:0xE0
// Same as fn_8003649C for the 4-byte payload word at record +0x1C (MenuUiFrame.words[6]).
void fn_8003656C(Gap80035DD4Task* task, s32 pane, s32 layer, s32 sequence, s32 frame) {
    /* Non-matching: registers / order only, the same differences as fn_8003649C (slot table base
       and index registers swapped, sequence table wants r6); see the notes there. */
    Gap80035DD4Query query;
    u32 value;
    Gap80035DD4Node* node = lbl_80371C30[task->baseIndex + pane].node;
    MenuUiSpriteBank** holder;
    MenuUiSpriteBank* bank;
    u16 paneSequence;
    MenuUiFrameList* list;
    MenuUiRecord* record;

    paneSequence = node->frame;
    /* FAKEMATCH: see fn_8003649C (lwzu, index +8). */
    holder = (MenuUiSpriteBank**)&lbl_803C4BE0[node->model];
    bank = *(holder += 14);
    if (fn_8000CEF0(bank, sequence, 0, frame, &query)) value = query.frame.words[6];
    else value = 0;
    list = ((MenuUiFrameList**)((MenuUiSequence**)(*holder)->sequences)[paneSequence + 2])[layer + 2];
    record = list->records;
    fn_8000CC4C(bank, list, &value, (u8*)&record->frame.words[6] - (u8*)record, sizeof(value));
}

// .text:0x8003664C size:0x1D8
void fn_8003664C(void) {
    return;
}

// .text:0x80036824 size:0x1B8
void fn_80036824(void) {
    return;
}

// .text:0x800369DC size:0x60
void fn_800369DC(f32 zoom) {
    f32 scale;
    if (0.0f != zoom) {
        scale = 1.0f / zoom;
        C_MTXFrustum(lbl_801F8640, -0.175f * scale, 0.175f * scale, 0.25f * scale, -0.25f * scale, 1.0f, 512.0f);
    }
}

// .text:0x80036A3C size:0x24C
void fn_80036A3C(void) {
    s32 orders[23];
    s32 i;
    C_MTXFrustum(lbl_801F8680, -0.175f, 0.175f, -0.25f, 0.25f, 1.0f, 512.0f);
    for (i = 0; i < 23; i++) {
        switch (i) {
        case 12: orders[i] = 9; break;
        case 11: orders[i] = 10; break;
        case 10: case 13: case 14: orders[i] = 11; break;
        case 0: orders[i] = 13; break;
        default: orders[i] = 12; break;
        }
    }
    fn_800B2854(lbl_801F86C0, 0x45000, lbl_801F8680, 0, 23, orders, 0);
    fn_800B27A4(10);
    for (i = 13; i < 23; i++) fn_800B0D38(i, 2);
    for (i = 0; i < GAP80035DD4_RESOURCE_SLOT_COUNT; i++) lbl_8023D6C0[i] = -1;
    lbl_803CBBE4 = 0;
    lbl_803CBBE0 = 2.0f;
    lbl_803CBBDC = 1280.0f;
    memset((u8*)lbl_8039C3E0, 0, GAP80035DD4_RESOURCE_SLOT_COUNT * sizeof(*lbl_8039C3E0));
    lbl_80366188.first = 0;
    lbl_80366188.second = 0;
}

// .text:0x80036C88 size:0x3CC
void fn_80036C88(void) {
    return;
}

// .text:0x80037054 size:0x2C8
void fn_80037054(void) {
    return;
}

// .text:0x8003731C size:0x44C
/* Accumulate the ground-contact force and torque at each end of the rod. */
s32 fn_8003731C(Gap80035DD4Xform* body, const Gap80035DD4Contact* contact) {
    Vec worldPoints[2], localPoints[2];
    Vec contactVelocity, force, friction, previousForce;
    union { Vec vector; f32 components[3]; } torque;
    Vec surfaceOffset;
    f32 spring = contact->spring / 100000.0f;
    f32 damping = contact->damping / 100000.0f;
    f32 maxForce = contact->maxForce / 100000.0f;
    f32 minForce = contact->minForce / 100000.0f;
    f32 minTorque = contact->minTorque / 100000.0f;
    f32 maxPenetration = contact->maxPenetration / 100000.0f;
    f32 frictionScale = contact->friction / 100000.0f;
    f32 magnitude;
    s32 i;
    memcpy(&previousForce, &body->worldForce, sizeof(Vec));
    memset(&body->worldForce, 0, sizeof(Vec));
    memset(&body->force, 0, sizeof(Vec));
    memset(&body->torque, 0, sizeof(Vec));
    surfaceOffset.x = surfaceOffset.z = 0.0f;
    surfaceOffset.y = -body->radius;
    PSMTXMultVec(body->inv, &surfaceOffset, &surfaceOffset);
    PSVECScale(&body->velocity, -body->damping, &force);
    PSVECAdd(&body->worldForce, &force, &body->worldForce);
    PSVECScale(&body->angularVelocity, -body->damping, &torque.vector);
    torque.components[body->freeAxis] = 0.0f;
    PSVECAdd(&body->torque, &torque.vector, &body->torque);
    for (i = 2; i--;) {
        PSVECAdd(i == 1 ? &body->endpoints[1] : &body->endpoints[0], &surfaceOffset, &localPoints[i]);
        PSMTXMultVec(body->result, &localPoints[i], &worldPoints[i]);
        memset(&force, 0, sizeof(Vec));
        force.y = -worldPoints[i].y;
        if (force.y >= 0.0f) {
            if (maxPenetration && force.y > maxPenetration) {
                force.y = maxPenetration;
            }
            PSVECCrossProduct(&localPoints[i], &body->angularVelocity, &contactVelocity);
            PSMTXMultVec(body->rot, &contactVelocity, &contactVelocity);
            PSVECAdd(&body->velocity, &contactVelocity, &contactVelocity);
            force.y = spring * force.y + damping * -contactVelocity.y;
            magnitude = FABS(force.y);
            if (maxForce && magnitude > maxForce) {
                force.y = maxForce * (force.y / magnitude);
            } else if (magnitude < minForce) {
                continue;
            }
            if (frictionScale) {
                friction.x = -contactVelocity.x;
                friction.y = 0.0f;
                friction.z = -contactVelocity.z;
                PSVECScale(&friction, frictionScale, &friction);
                force.x += friction.x;
                force.z += friction.z;
            }
            PSVECAdd(&body->worldForce, &force, &body->worldForce);
            PSMTXMultVec(body->inv, &force, &force);
            PSVECCrossProduct(&localPoints[i], &force, &torque.vector);
            PSVECAdd(&body->torque, &torque.vector, &body->torque);
        }
    }
    force.x = 0.0f;
    force.y = -9.80665f * body->mass;
    force.z = 0.0f;
    PSVECAdd(&body->worldForce, &force, &body->worldForce);
    if (PSVECMag(&body->torque) < minTorque) {
        memset(&body->torque, 0, sizeof(Vec));
    }
    return 0;
}

// .text:0x80037768 size:0x1FC
void fn_80037768(void) {
    return;
}

// .text:0x80037964 size:0x20
void fn_80037964(void) {
    fn_800B0A14_removeQueue();
}

// .text:0x80037984 size:0x11C
// Queue task: reads the world position and rotation of bone `unk3C` of the task's actor slot.
// While the key animation unk1C has flag 0x10000000 they go through fn_80038418 into the task
// record and the task ends on its next run; otherwise they are copied there as they are.
void fn_80037984(void) {
    Gap80035DD4SlotTask* task = lbl_803CC1B8;
    Gap80035DD4AnimSlot* slot = g_hugeAnimStruct.slotPtrs[task->slotKind];
    Gap80035DD4SlotActor* actor = g_hugeAnimStruct.actorEntries[slot->blockIndex].actor;
    f32 mtx[3][4];
    Gap80035DD4Vec pos;
    Gap80035DD4Quat quat;
    u16 boneIndex;

    if (slot != NULL) {
        boneIndex = slot->boneIndices[task->unk3C];
    } else {
        boneIndex = 0xFFFF;
    }
    PSMTXCopy(actor->boneArray[boneIndex]->matrix, mtx);
    mtx[2][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[0][3] = 0.0f;
    C_QUATMtx(&quat, mtx);
    getAnimRelatedCoordinates(task->slotKind, task->unk3C, &pos);
    if (fn_80024D2C(task->unk1C) & 0x10000000) {
        fn_80038418(task->unk18, &pos, &quat, &task->pos, &task->quat);
        lbl_803CC1B8->callback = fn_80037964;
    } else {
        memcpy(&task->pos, &pos, sizeof(pos));
        memcpy(&task->quat, &quat, sizeof(quat));
    }
}

// .text:0x80037AA0 size:0x78
// Queues an fn_80037984 task (priority 0x6001) for actor slot `slotKind` if that slot is live,
// passing the four parameters through the task record.
void fn_80037AA0(void* unk18, s32 slotKind, s32 unk14, s32 unk3C, struct Gap80035DD4KeyAnimation* unk1C) {
    Gap80035DD4SlotTask* task;

    if (g_hugeAnimStruct.slotPtrs[slotKind] != NULL) {
        task = (Gap80035DD4SlotTask*)fn_800B0A5C_insertQueue(fn_80037984, 0x6001);
        task->unk18 = unk18;
        task->slotKind = slotKind;
        task->unk3C = unk3C;
        task->unk1C = unk1C;
        task->unk14 = unk14;
    }
}

// .text:0x80037B18 size:0x94
void fn_80037B18(Gap80035DD4Xform* xf, Gap80035DD4Vec* force) {
    Gap80035DD4Vec world;
    Gap80035DD4Vec arm;
    Gap80035DD4Vec cross;
    PSVECScale(&xf->span, 1.0f, &arm);
    PSVECAdd(&arm, &xf->endpoints[1], &arm);
    PSMTXMultVec(xf->inv, force, &world);
    PSVECAdd(&xf->force, &world, &xf->force);
    PSVECCrossProduct(&arm, &world, &cross);
    PSVECAdd(&xf->torque, &cross, &xf->torque);
}

// .text:0x80037BAC size:0x5F0
void fn_80037BAC(void) {
    return;
}

// .text:0x8003819C size:0x220
/* Distribute the rod's weight and damping over eleven sample points. */
void fn_8003819C(Gap80035DD4Xform* body) {
    Vec arm;
    Vec force;
    Vec velocity;
    Vec weight;
    Vec torque;
    s32 i;
    force.x = 0.0f;
    force.y = 9.80665f * body->mass;
    force.z = 0.0f;
    PSMTXMultVec(body->inv, &force, &force);
    PSVECAdd(&body->force, &force, &body->force);
    for (i = 0; i <= 10; i++) {
        PSVECScale(&body->span, (f32)i / 10.0f, &arm);
        PSVECAdd(&body->endpoints[1], &arm, &arm);
        PSVECCrossProduct(&body->angularVelocity, &arm, &velocity);
        PSVECAdd(&velocity, &body->localVelocity, &velocity);
        PSVECScale(&velocity, body->damping, &force);
        if (body->weightedStart && body->weightedEnd) {
            weight.x = 0.0f;
            weight.y = -9.80665f * body->mass / 20.0f;
            weight.z = 0.0f;
            if (i > 0 && i < 10) {
                weight.y *= 2.0f;
            }
            PSMTXMultVec(body->inv, &weight, &weight);
            PSVECAdd(&force, &weight, &force);
        } else if ((body->weightedStart && i == 0) || (body->weightedEnd && i == 10)) {
            weight.x = 0.0f;
            weight.y = -9.80665f * body->mass;
            weight.z = 0.0f;
            PSMTXMultVec(body->inv, &weight, &weight);
            PSVECAdd(&force, &weight, &force);
        }
        PSVECAdd(&body->force, &force, &body->force);
        PSVECCrossProduct(&arm, &force, &torque);
        PSVECAdd(&body->torque, &torque, &body->torque);
    }
}

// .text:0x800383BC size:0x5C
f32 (*fn_800383BC(Gap80035DD4Xform* xf))[4] {
    PSMTXQuat(xf->rot, &xf->quat);
    PSMTXInverse(xf->rot, xf->inv);
    PSMTXTransApply(xf->rot, xf->result, xf->x, xf->y, xf->z);
    return xf->result;
}

// .text:0x80038418 size:0x1D8
void fn_80038418(void* unk18, Gap80035DD4Vec* pos, Gap80035DD4Quat* quat, Gap80035DD4Vec* outPos, Gap80035DD4Quat* outQuat) {
    return;
}

// .text:0x800385F0 size:0x1C0
void fn_800385F0(void) {
    return;
}

// .text:0x800387B0 size:0x398
/* Preserve the call while the spring-force routine is incomplete. */
#pragma dont_inline on
void fn_800387B0(Gap80035DD4Physics* physics, ChallengeLinePoint* points, s32 count, Vec* impulse) {
    return;
}
#pragma dont_inline reset

// .text:0x80038B48 size:0x188
/* Advance the rope with Verlet integration and resolve floor penetration. */
void fn_80038B48(Gap80035DD4Physics* physics, ChallengeLinePoint* points, s32 count, Vec* impulse) {
    Vec acceleration;
    Vec scaledImpulse;
    ChallengeLinePoint* point;
    s32 i, step;
    PSVECScale(impulse, physics->dt, &scaledImpulse);
    for (step = 0; step < physics->steps; step++) {
        fn_800387B0(physics, points, count, &scaledImpulse);
        for (point = points, i = 0; i < count; point++, i++) {
            Vec displacement;
            Vec nextPosition;
            f32 dtSq, velocityScale;
            PSVECScale(&point->force, point->invMass, &acceleration);
            velocityScale = physics->inverseTwoDt;
            dtSq = physics->dtSq;
            PSVECScale(&point->position, 2.0f, &nextPosition);
            PSVECSubtract(&nextPosition, &point->previousPosition, &nextPosition);
            PSVECScale(&acceleration, dtSq, &displacement);
            PSVECAdd(&nextPosition, &displacement, &nextPosition);
            PSVECSubtract(&nextPosition, &point->previousPosition, &point->velocity);
            PSVECScale(&point->velocity, velocityScale, &point->velocity);
            memcpy(&point->previousPosition, &point->position, sizeof(Vec));
            memcpy(&point->position, &nextPosition, sizeof(Vec));
            if (!point->pinned) {
                f32 depth = point->position.y - point->radius;
                if (depth < 0.0f) {
                    point->position.y -= depth * physics->floorCorrection;
                    depth = point->previousPosition.y - point->radius;
                    point->previousPosition.y -= depth * physics->floorCorrection;
                }
            }
        }
    }
}

// .text:0x80038CD0 size:0x15C
/* Give each rope point its mass and starting height, then anchor the first point. */
ChallengeLinePoint* fn_80038CD0(s32 count, Gap80035DD4Physics* physics, ChallengeLinePoint* points,
                                f32 radius, f32 mass) {
    ChallengeLinePoint* point;
    s32 i;
    memset((u8*)points, 0, count * sizeof(*points));
    for (i = 0, point = points; i < count; i++, point++) {
        if (i == 0) {
            point->mass = mass;
        } else if (i == count - 1) {
            point->mass = mass;
        } else {
            point->mass = 2.0f * mass;
        }
        point->radius = radius;
        point->invMass = 1.0f / point->mass;
        point->position.x = 0.0f;
        point->position.y = physics->restLength * i + radius;
        point->position.z = 0.0f;
        memcpy(&point->previousPosition, &point->position, sizeof(point->position));
        point->pinned = (i == 0);
    }
    return points;
}

// .text:0x80038E2C size:0x98
void fn_80038E2C(Gap80035DD4Physics* phys) {
    phys->restLength = 0.8f;
    phys->floorCorrection = 0.5f;
    phys->stiffness = 100.0f;
    phys->damping = 5.0f;
    phys->floorFriction = 1.5f;
    phys->drag = 0.001f;
    phys->steps = 8;
    phys->dt = (1.0f / phys->steps) / 60.0f;
    phys->dtSq = phys->dt * phys->dt;
    phys->inverseTwoDt = 1.0f / (2.0f * phys->dt);
}

// .text:0x80038EC4 size:0x44
void fn_80038EC4(Gap80035DD4Request* request, Gap80035DD4Actor** actor, u8 count) {
    if (lbl_800F79B8.index < 0) lbl_800F79B8.index = 0;
    fn_80038F08(request, *actor, count);
}

// .text:0x80038F08 size:0x408
#pragma dont_inline on
void fn_80038F08(Gap80035DD4Request* request, Gap80035DD4Actor* actor, u32 count) {
    return;
}

#pragma dont_inline reset

// .text:0x80039310 size:0x73C
void fn_80039310(void) {
    return;
}

// .text:0x80039A4C size:0x5C
void fn_80039A4C(void) {
    lbl_800F79B8.index = -1;
    lbl_803CBCA2[0] = 0;
    memset(lbl_800F79A0.bytes, 0, 0xC);
    lbl_803CB818 = -1;
    lbl_803CB820 = -1;
    lbl_803CBCA1 = 0;
}
