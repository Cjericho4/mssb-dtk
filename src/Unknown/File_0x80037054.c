#include <string.h>
#include <math.h>
#include "mssbTypes.h"
#include "HugeAnimStruct.h"
#include "Unknown/File_0x800bdd74.h"
#include "C3/skinning.h"
#include "Dolphin/mtx.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x8001b80c.h"
#include "Unknown/File_0x8004b7f4.h"

// .text 0x80037054-0x80039AA8: one translation unit by its literal pool (docs/splits.md,
// 2026-11-20). The rope / chain simulation attached to hugeAnimStruct objects:
// 0x40-byte nodes (mass, 1/mass, position, previous position, velocity, pinned flag)
// and the hand-track follower task.

#define RF32(p, off) (*(f32*)((u8*)(p) + (off)))
#define RU32(p, off) (*(u32*)((u8*)(p) + (off)))

/* Rigid-body simulation record (fn_800385F0 initialises it); fields not named yet keep their offsets. */
typedef struct RigidBody {
    /* 0x000 */ f32 tip[3];
    /* 0x00C */ f32 pivot[3];
    /* 0x018 */ f32 arm[3];
    /* 0x024 */ f32 mass;
    /* 0x028 */ f32 invMass;
    /* 0x02C */ f32 radius;
    /* 0x030 */ f32 inertia[3];
    /* 0x03C */ f32 invInertia[3];
    /* 0x048 */ f32 timeStep;
    /* 0x04C */ s32 substeps;
    /* 0x050 */ f32 damping;
    /* 0x054 */ f32 restitution;
    /* 0x058 */ Mtx local;
    /* 0x088 */ Mtx rot;
    /* 0x0B8 */ Mtx invRot;
    /* 0x0E8 */ f32 pos[3];
    /* 0x0F4 */ Quaternion quat;
    /* 0x104 */ f32 worldForce[3];
    /* 0x110 */ f32 v110[3];
    /* 0x11C */ f32 velocity[3];
    /* 0x128 */ f32 localVelocity[3];
    /* 0x134 */ f32 torque[3];
    /* 0x140 */ f32 angVel[3];
    /* 0x14C */ u8 flag14C;
    /* 0x14D */ u8 flag14D;
    /* 0x14E */ u8 axis;
    /* 0x14F */ u8 _14F;
    /* 0x150 */ f32 step; // current substep length (copied from 0x48 by fn_80037054)
} RigidBody; // size 0x154

#define RB(p) ((RigidBody*)(p))

void fn_8003819C(RigidBody* obj);

/* Capture state of the tracked actor (fn_80038F08). */
typedef struct TrackCapture {
    /* 0x00 */ Mtx mtx;
    /* 0x30 */ Vec unk30;
    /* 0x3C */ Vec unk3C;
    /* 0x48 */ Vec unk48;
    /* 0x54 */ Vec unk54;
    /* 0x60 */ Vec unk60;
    /* 0x6C */ Vec unk6C;
    /* 0x78 */ s32 state; // -1 = idle
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
} TrackCapture; // size 0x88

Vec lbl_800F79A0 = { 0.0f, 0.0f, 0.0f };
Vec lbl_800F79AC = { 0.0f, 0.0f, 0.0f };
TrackCapture lbl_800F79B8 = {
    { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f } },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, -0.89597f, 0.0f },
    { 0.0f, -0.89597f, 0.0f },
    { 0.0f, 0.89597f, 0.0f },
    { 0.23933218f, 0.02711064f, 0.23933218f },
    0,
    0x19,
    0x24,
    0,
};

s16 lbl_803CB818 = -1;
f32 lbl_803CB81C = 1.0f;
s32 lbl_803CB820 = -1;
f32 lbl_803CB824 = 0.25f;

/* .sbss is laid out in reverse declaration order. */
u8 lbl_803CBCA2;
u8 lbl_803CBCA1;
u8 lbl_803CBCA0;

s32 fn_8003731C(RigidBody* obj, s32* params);
void fn_80038418(RigidBody* obj, f32* pos, Quaternion* orient, f32* outPos, Quaternion* outQuat);
void fn_80038F08(void* actors, void* node, u8 slot);
void fn_80039310(void* state, f32 a, f32 b);



s32 fn_80037054(RigidBody* obj, void* ctx) {
    RigidBody state;
    Vec deltaPos;
    Vec deltaVelocity;
    Vec angularMomentum;
    Quaternion spin;
    f32 maxSpin;
    f32 timeLeft = 1.0f / 60.0f;
    f32 mag;

    obj->step = obj->timeStep;
    memcpy(&state, obj, sizeof(state));
    do {
        fn_8003731C(&state, (s32*)ctx);
        PSVECScale((Vec*)state.worldForce, state.invMass * state.step, &deltaVelocity);
        PSVECAdd((Vec*)state.velocity, &deltaVelocity, (Vec*)state.velocity);
        PSVECScale((Vec*)state.velocity, state.step, &deltaPos);
        PSVECAdd((Vec*)state.pos, &deltaPos, (Vec*)state.pos);
        maxSpin = (f32)*(s32*)((u8*)ctx + 0x1C) / 100000.0f;
        angularMomentum.x = state.inertia[0] * state.angVel[0];
        angularMomentum.y = state.inertia[1] * state.angVel[1];
        angularMomentum.z = state.inertia[2] * state.angVel[2];
        PSVECCrossProduct((Vec*)state.angVel, &angularMomentum, &angularMomentum);
        PSVECSubtract((Vec*)state.torque, &angularMomentum, &angularMomentum);
        angularMomentum.x = angularMomentum.x * state.invInertia[0];
        angularMomentum.y = angularMomentum.y * state.invInertia[1];
        angularMomentum.z = angularMomentum.z * state.invInertia[2];
        PSVECScale(&angularMomentum, state.step, &angularMomentum);
        PSVECAdd((Vec*)state.angVel, &angularMomentum, (Vec*)state.angVel);
        if (maxSpin) {
            mag = PSVECMag((Vec*)state.angVel);
            if (mag > maxSpin) {
                PSVECScale((Vec*)state.angVel, maxSpin / mag, (Vec*)state.angVel);
            }
        }
        memcpy(&spin, state.angVel, sizeof(Vec));
        spin.w = 0.0f;
        PSQUATMultiply(&state.quat, &spin, &spin);
        PSQUATScale(&spin, 0.5f * state.step, &spin);
        PSQUATAdd(&state.quat, &spin, &state.quat);
        PSMTXQuat(state.rot, &state.quat);
        PSMTXInverse(state.rot, state.invRot);
        PSMTXTransApply(state.rot, state.local, state.pos[0], state.pos[1], state.pos[2]);
        PSMTXMultVec(state.invRot, (Vec*)state.velocity, (Vec*)state.localVelocity);
        timeLeft -= state.step;
    } while (timeLeft > 0.0f);
    memcpy(obj, &state, sizeof(state));
    return 0;
}

s32 fn_8003731C(RigidBody* obj, s32* params) {
    Vec q[2];
    Vec p[2];
    Vec c;
    Vec t;
    Vec sv;
    Vec saved;
    Vec w;
    Vec a;
    f32 k0 = params[0] / 100000.0f;
    f32 k1 = params[1] / 100000.0f;
    f32 k3 = params[3] / 100000.0f;
    f32 k4 = params[4] / 100000.0f;
    f32 k5 = params[5] / 100000.0f;
    f32 k6 = params[6] / 100000.0f;
    f32 k8 = params[8] / 100000.0f;
    f32 ty;
    f32 mag;
    s32 k;

    memcpy(&saved, obj->worldForce, 12);
    memset(obj->worldForce, 0, 12);
    memset(obj->v110, 0, 12);
    memset(obj->torque, 0, 12);
    a.z = 0.0f;
    a.x = 0.0f;
    a.y = -RF32(obj, 0x2C);
    PSMTXMultVec(obj->invRot, &a, &a);
    PSVECScale((Vec*)obj->velocity, -obj->damping, &t);
    PSVECAdd((Vec*)obj->worldForce, &t, (Vec*)obj->worldForce);
    PSVECScale((Vec*)obj->angVel, -obj->damping, &w);
    ((f32*)&w)[obj->axis] = 0.0f;
    PSVECAdd((Vec*)obj->torque, &w, (Vec*)obj->torque);

    k = 2;
    while (k-- != 0) {
        PSVECAdd(k == 1 ? (Vec*)obj->pivot : (Vec*)obj->tip, &a, &p[k]);
        PSMTXMultVec(obj->local, &p[k], &q[k]);
        memset(&t, 0, 12);
        t.y = -q[k].y;
        if (t.y >= 0.0f) {
            if (k6 && t.y > k6) {
                t.y = k6;
            }
            PSVECCrossProduct(&p[k], (Vec*)obj->angVel, &c);
            PSMTXMultVec(obj->rot, &c, &c);
            PSVECAdd((Vec*)obj->velocity, &c, &c);
            ty = k0 * t.y + k1 * -c.y;
            t.y = ty;
            mag = fabs(ty);
            if (k3 && mag > k3) {
                t.y = k3 * (ty / mag);
            } else if (mag < k4) {
                continue;
            }
            if (k8) {
                sv.x = -c.x;
                sv.y = 0.0f;
                sv.z = -c.z;
                PSVECScale(&sv, k8, &sv);
                t.x = t.x + sv.x;
                t.z = t.z + sv.z;
            }
            PSVECAdd((Vec*)obj->worldForce, &t, (Vec*)obj->worldForce);
            PSMTXMultVec(obj->invRot, &t, &t);
            PSVECCrossProduct(&p[k], &t, &w);
            PSVECAdd((Vec*)obj->torque, &w, (Vec*)obj->torque);
        }
    }

    t.x = 0.0f;
    t.y = -9.80665f * RF32(obj, 0x24);
    t.z = 0.0f;
    PSVECAdd((Vec*)obj->worldForce, &t, (Vec*)obj->worldForce);
    if (PSVECMag((Vec*)obj->torque) < k5) {
        memset(obj->torque, 0, 12);
    }
    return 0;
}

void fn_80037768(RigidBody* obj, s32 axis, s32 substeps, f32 length, f32 center, f32 radius, f32 mass) {
    obj->axis = axis;
    obj->pivot[0] = 0.0f;
    obj->pivot[1] = 0.0f;
    obj->pivot[2] = 0.0f;
    obj->pivot[axis] = -length * center;
    obj->tip[0] = 0.0f;
    obj->tip[1] = 0.0f;
    obj->tip[2] = 0.0f;
    obj->tip[axis] = length + obj->pivot[axis];
    PSVECSubtract((Vec*)obj, (Vec*)obj->pivot, (Vec*)obj->arm);
    obj->mass = mass;
    obj->invMass = 1.0f / mass;
    obj->radius = radius;
    obj->inertia[0] = obj->inertia[1] = obj->inertia[2] = mass * (radius * radius / 4.0f + length * length / 12.0f);
    obj->inertia[axis] = radius * (mass * radius) / 2.0f;
    obj->invInertia[0] = 1.0f / obj->inertia[0];
    obj->invInertia[1] = 1.0f / obj->inertia[1];
    obj->invInertia[2] = 1.0f / obj->inertia[2];
    obj->substeps = substeps;
    obj->timeStep = (1.0f / 60.0f) / (f32)obj->substeps;
    obj->damping = 0.0f;
    obj->restitution = 0.5f;
    PSMTXIdentity(obj->rot);
    PSMTXIdentity(obj->invRot);
    PSMTXIdentity(obj->local);
    obj->pos[2] = 0.0f;
    obj->pos[1] = 0.0f;
    obj->pos[0] = 0.0f;
    obj->quat.z = 0.0f;
    obj->quat.y = 0.0f;
    obj->quat.x = 0.0f;
    obj->quat.w = 1.0f;
    obj->v110[2] = 0.0f;
    obj->v110[1] = 0.0f;
    obj->v110[0] = 0.0f;
    obj->velocity[2] = 0.0f;
    obj->velocity[1] = 0.0f;
    obj->velocity[0] = 0.0f;
    obj->localVelocity[2] = 0.0f;
    obj->localVelocity[1] = 0.0f;
    obj->localVelocity[0] = 0.0f;
    obj->torque[2] = 0.0f;
    obj->torque[1] = 0.0f;
    obj->torque[0] = 0.0f;
    obj->angVel[2] = 0.0f;
    obj->angVel[1] = 0.0f;
    obj->angVel[0] = 0.0f;
    obj->flag14D = 0;
    obj->flag14C = 0;
}

void fn_80037964(void) {
    removeCurrentDrawingItem();
}

typedef struct {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ void* unk14;
    /* 0x18 */ RigidBody* body;
    /* 0x1C */ void* anim;
    /* 0x20 */ Vec pos;
    /* 0x2C */ Quaternion rotation;
    /* 0x3C */ u16 part;
    /* 0x3E */ u8 objectIndex;
} HandTrackTask;

typedef struct {
    /* 0x000 */ u8 _000[0x162];
    /* 0x162 */ u16 partBones[120];
    /* 0x252 */ u8 _252[3];
    /* 0x255 */ s8 actorSlot;
} HandTrackObject;

void fn_80037984(void) {
    Mtx mtx;
    Vec pos;
    Quaternion quat;
    HandTrackTask* task = (HandTrackTask*)currentDrawingItem;
    HandTrackObject* obj = hugeAnimStruct.objects[task->objectIndex];
    u16 index = obj != NULL ? obj->partBones[task->part] : 0xFFFF;

    PSMTXCopy(hugeAnimStruct.actorTables[0]->entries[obj->actorSlot].actor->boneArray[index]->forwardMtx, mtx);
    mtx[2][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[0][3] = 0.0f;
    C_QUATMtx(&quat, mtx);
    getAnimRelatedCoordinates(task->objectIndex, task->part, (struct _VecXYZ*)&pos);
    if (getHandTrackFlags(task->anim) & 0x10000000) {
        fn_80038418(task->body, &pos.x, &quat, &task->pos.x, &task->rotation);
        currentDrawingItem->func = fn_80037964;
    } else {
        memcpy(&task->pos, &pos, sizeof(Vec));
        memcpy(&task->rotation, &quat, sizeof(Quaternion));
    }
}

void fn_80037AA0(void* body, int index, void* arg, u16 part, void* anim) {
    HandTrackTask* task;

    if (hugeAnimStruct.objects[index] != NULL) {
        task = (HandTrackTask*)insertSceneTask(fn_80037984, 0x6001);
        task->body = body;
        task->objectIndex = index;
        task->part = part;
        task->anim = anim;
        task->unk14 = arg;
    }
}

void fn_80037B18(RigidBody* obj, Vec* force) {
    Vec w;
    Vec v;
    Vec cross;

    PSVECScale((Vec*)obj->arm, 1.0f, &v);
    PSVECAdd(&v, (Vec*)obj->pivot, &v);
    PSMTXMultVec(obj->invRot, force, &w);
    PSVECAdd((Vec*)obj->v110, &w, (Vec*)obj->v110);
    PSVECCrossProduct(&v, &w, &cross);
    PSVECAdd((Vec*)obj->torque, &cross, (Vec*)obj->torque);
}

s32 fn_80037BAC(void* objArg) {
    RigidBody* obj = (RigidBody*)objArg;
    RigidBody stBuf;
    RigidBody* st = &stBuf;
    Vec P[2];
    Vec t;
    Vec n;
    Vec c1;
    Vec c2;
    Vec pv;
    Quaternion q;
    Vec* pt[2];
    s32 flag[2];
    f32 timeLeft = RF32(obj, 0x48);
    f32 denom;
    s32 j;

    memcpy(st, obj, 0x150);
    pt[0] = (Vec*)st->pivot;
    pt[1] = (Vec*)st->tip;
    PSMTXMultVec(st->local, (Vec*)st->pivot, &P[0]);
    PSMTXMultVec(st->local, (Vec*)st->tip, &P[1]);
    st->step = RF32(st, 0x48);
    do {
        PSMTXMultVec(st->invRot, (Vec*)st->velocity, (Vec*)st->localVelocity);
        fn_8003819C((RigidBody*)st);
        PSVECScale((Vec*)st->v110, RF32(st, 0x28) * st->step, &t);
        PSMTXMultVec(st->rot, &t, &t);
        PSVECAdd((Vec*)st->velocity, &t, (Vec*)st->velocity);
        PSVECScale((Vec*)st->velocity, st->step, &t);
        PSVECAdd((Vec*)st->pos, &t, (Vec*)st->pos);
        t.x = RF32(st, 0x30) * RF32(st, 0x140);
        t.y = RF32(st, 0x34) * RF32(st, 0x144);
        t.z = RF32(st, 0x38) * RF32(st, 0x148);
        PSVECCrossProduct((Vec*)st->angVel, &t, &t);
        PSVECSubtract((Vec*)st->torque, &t, &t);
        PSVECScale(&t, st->step, &t);
        RF32(st, 0x140) = t.x * RF32(st, 0x3C) + RF32(st, 0x140);
        RF32(st, 0x144) = t.y * RF32(st, 0x40) + RF32(st, 0x144);
        RF32(st, 0x148) = t.z * RF32(st, 0x44) + RF32(st, 0x148);
        PSVECScale((Vec*)st->angVel, st->step, (Vec*)&q);
        q.w = 0.0f;
        PSQUATMultiply(&st->quat, &q, &q);
        PSQUATScale(&q, 0.5f * st->step, &q);
        PSQUATAdd(&st->quat, &q, &q);
        if (q.x || q.y || q.z || q.w) {
            PSQUATNormalize(&q, &st->quat);
        } else {
            memcpy(&st->quat, &q, 16);
        }
        RF32(st, 0x13C) = 0.0f;
        RF32(st, 0x138) = 0.0f;
        RF32(st, 0x134) = 0.0f;
        RF32(st, 0x118) = 0.0f;
        RF32(st, 0x114) = 0.0f;
        RF32(st, 0x110) = 0.0f;
        PSMTXQuat(st->rot, &st->quat);
        PSMTXInverse(st->rot, st->invRot);
        PSMTXTransApply(st->rot, st->local, RF32(st, 0xE8), RF32(st, 0xEC), RF32(st, 0xF0));
        PSMTXMultVec(st->local, (Vec*)st->pivot, &P[0]);
        PSMTXMultVec(st->local, (Vec*)st->tip, &P[1]);
        flag[0] = (P[0].y < -RF32(st, 0x2C)) ? 0 : (P[0].y > RF32(st, 0x2C) ? -1 : 1);
        flag[1] = (P[1].y < -RF32(st, 0x2C)) ? 0 : (P[1].y > RF32(st, 0x2C) ? -1 : 1);
        if (flag[0] == 0) {
            st->flag14D = 0;
        } else if (st->flag14D != 0) {
            flag[0] = 0;
        }
        if (flag[1] == 0) {
            st->flag14C = 0;
        } else if (st->flag14C != 0) {
            flag[1] = 0;
        }
        if (flag[0] != -1 && flag[1] != -1) {
            PSMTXMultVec(st->invRot, (Vec*)st->velocity, (Vec*)st->localVelocity);
            memcpy(&c1, st->localVelocity, 12);
            memcpy(&c2, st->angVel, 12);
            n.x = 0.0f;
            n.y = 1.0f;
            n.z = 0.0f;
            PSMTXMultVec(st->invRot, &n, &n);
            j = 1;
            do {
                if (flag[j] != 0) {
                    PSVECCrossProduct(&c2, pt[j], &t);
                    PSVECAdd(&c1, &t, &t);
                    PSMTXMultVec(st->rot, &t, &pv);
                    if (pv.y > 0.0f) {
                        PSVECCrossProduct(pt[j], &n, &pv);
                        pv.x = pv.x * RF32(st, 0x3C);
                        pv.y = pv.y * RF32(st, 0x40);
                        pv.z = pv.z * RF32(st, 0x44);
                        PSVECCrossProduct(&pv, pt[j], &pv);
                        denom = RF32(st, 0x28) + PSVECDotProduct(&n, &pv);
                        PSVECScale(&n, (1.0f + st->restitution) * -PSVECDotProduct(&t, &n) / denom, &t);
                        PSVECScale(&t, RF32(st, 0x28), &pv);
                        PSVECAdd((Vec*)st->localVelocity, &pv, (Vec*)st->localVelocity);
                        PSVECCrossProduct(pt[j], &t, &t);
                        t.x = t.x * RF32(st, 0x3C);
                        t.y = t.y * RF32(st, 0x40);
                        t.z = t.z * RF32(st, 0x44);
                        PSVECAdd((Vec*)st->angVel, &t, (Vec*)st->angVel);
                        if (j != 0) {
                            st->flag14C = 1;
                        } else {
                            st->flag14D = 1;
                        }
                    }
                }
            } while (j-- != 0);
            PSMTXMultVec(st->rot, (Vec*)st->localVelocity, (Vec*)st->velocity);
            timeLeft -= st->step;
            if (st->step < timeLeft) {
                st->step = timeLeft;
            }
            memcpy(obj, st, 0x150);
        } else {
            memcpy(st, obj, 0x150);
            st->step *= 0.5f;
        }
    } while (timeLeft > 0.0f);
    return 0;
}

void fn_8003819C(RigidBody* obj) {
    Vec p;
    Vec v;
    Vec c;
    Vec g;
    Vec x;
    s32 i;

    v.x = 0.0f;
    v.y = 9.80665f * RF32(obj, 0x24);
    v.z = 0.0f;
    PSMTXMultVec(obj->invRot, &v, &v);
    PSVECAdd((Vec*)obj->v110, &v, (Vec*)obj->v110);
    for (i = 0; i <= 10; i++) {
        PSVECScale((Vec*)obj->arm, (f32)i / 10.0f, &p);
        PSVECAdd((Vec*)obj->pivot, &p, &p);
        PSVECCrossProduct((Vec*)obj->angVel, &p, &c);
        PSVECAdd(&c, (Vec*)obj->localVelocity, &c);
        PSVECScale(&c, obj->damping, &v);
        if (((u8*)obj)[0x14D] != 0 && ((u8*)obj)[0x14C] != 0) {
            g.x = 0.0f;
            g.y = -9.80665f * RF32(obj, 0x24) / 20.0f;
            g.z = 0.0f;
            if (i > 0 && i < 10) {
                g.y *= 2.0f;
            }
            PSMTXMultVec(obj->invRot, &g, &g);
            PSVECAdd(&v, &g, &v);
        } else if ((((u8*)obj)[0x14D] != 0 && i == 0) || (((u8*)obj)[0x14C] != 0 && i == 10)) {
            g.x = 0.0f;
            g.y = -9.80665f * RF32(obj, 0x24);
            g.z = 0.0f;
            PSMTXMultVec(obj->invRot, &g, &g);
            PSVECAdd(&v, &g, &v);
        }
        PSVECAdd((Vec*)obj->v110, &v, (Vec*)obj->v110);
        PSVECCrossProduct(&p, &v, &x);
        PSVECAdd((Vec*)obj->torque, &x, (Vec*)obj->torque);
    }
}

typedef struct RigidBodyFrame {
    /* 0x00 */ u8 _00[0x58];
    /* 0x58 */ Mtx local;
    /* 0x88 */ Mtx rot;
    /* 0xB8 */ Mtx invRot;
    /* 0xE8 */ f32 pos[3];
    /* 0xF4 */ Quaternion quat;
} RigidBodyFrame;

f32 (*fn_800383BC(RigidBodyFrame* obj))[4] {
    PSMTXQuat(obj->rot, &obj->quat);
    PSMTXInverse(obj->rot, obj->invRot);
    PSMTXTransApply(obj->rot, obj->local, obj->pos[0], obj->pos[1], obj->pos[2]);
    return obj->local;
}

void fn_80038418(RigidBody* obj, f32* pos, Quaternion* orient, f32* outPos, Quaternion* outQuat) {
    Mtx m2;
    Mtx m1;
    Vec v;
    Quaternion q;
    f32 angle;

    v.x = -obj->pivot[0];
    v.y = -obj->pivot[1];
    v.z = -obj->pivot[2];
    PSMTXQuat(obj->rot, orient);
    PSMTXInverse(obj->rot, obj->invRot);
    PSMTXTransApply(obj->rot, obj->local, pos[0], pos[1], pos[2]);
    PSMTXMultVec(obj->local, &v, (Vec*)obj->pos);
    memcpy(&obj->quat, orient, 16);
    PSMTXQuat(m1, outQuat);
    PSMTXTransApply(m1, m2, outPos[0], outPos[1], outPos[2]);
    PSMTXMultVec(m2, &v, &v);
    PSVECSubtract((Vec*)obj->pos, &v, &v);
    PSVECScale(&v, 60.0f, (Vec*)obj->velocity);
    PSMTXMultVec(obj->invRot, (Vec*)obj->velocity, (Vec*)obj->localVelocity);
    memset((u8*)obj + 0x11C, 0, 12);
    memset((u8*)obj + 0x128, 0, 12);
    PSMTXQuat(m2, orient);
    PSMTXQuat(m1, outQuat);
    PSMTXInverse(m1, m1);
    PSMTXConcat(m2, m1, m2);
    C_QUATMtx(&q, m2);
    q.w = acos(q.w);
    angle = 60.0f * (2.0f * q.w);
    q.w = sin(q.w);
    if (q.w) {
        PSVECScale((Vec*)&q, angle / q.w, (Vec*)obj->angVel);
    } else {
        obj->angVel[0] = angle;
        obj->angVel[1] = 0.0f;
        obj->angVel[2] = 0.0f;
    }
}

void fn_800385F0(RigidBody* obj, f32 length, f32 center, f32 radius, f32 mass) {
    RF32(obj, 0xC) = 0.0f;
    RF32(obj, 0x10) = -length * center;
    RF32(obj, 0x14) = 0.0f;
    RF32(obj, 0x0) = 0.0f;
    RF32(obj, 0x4) = length + RF32(obj, 0x10);
    RF32(obj, 0x8) = 0.0f;
    PSVECSubtract((Vec*)obj, (Vec*)obj->pivot, (Vec*)obj->arm);
    RF32(obj, 0x24) = mass;
    RF32(obj, 0x28) = 1.0f / mass;
    RF32(obj, 0x2C) = radius;
    RF32(obj, 0x30) = RF32(obj, 0x38) = mass * (radius * radius / 4.0f + length * length / 12.0f);
    RF32(obj, 0x34) = radius * (mass * radius) / 2.0f;
    RF32(obj, 0x3C) = RF32(obj, 0x44) = 1.0f / RF32(obj, 0x30);
    RF32(obj, 0x40) = 1.0f / RF32(obj, 0x34);
    RU32(obj, 0x4C) = 1;
    RF32(obj, 0x48) = (1.0f / 60.0f) / (f32)(s32)RU32(obj, 0x4C);
    obj->damping = 0.0f;
    obj->restitution = 0.5f;
    PSMTXIdentity(obj->rot);
    PSMTXIdentity(obj->local);
    RF32(obj, 0xF0) = 0.0f;
    RF32(obj, 0xEC) = 0.0f;
    RF32(obj, 0xE8) = 0.0f;
    RF32(obj, 0xFC) = 0.0f;
    RF32(obj, 0xF8) = 0.0f;
    RF32(obj, 0xF4) = 0.0f;
    RF32(obj, 0x100) = 1.0f;
    RF32(obj, 0x118) = 0.0f;
    RF32(obj, 0x114) = 0.0f;
    RF32(obj, 0x110) = 0.0f;
    RF32(obj, 0x124) = 0.0f;
    RF32(obj, 0x120) = 0.0f;
    RF32(obj, 0x11C) = 0.0f;
    RF32(obj, 0x130) = 0.0f;
    RF32(obj, 0x12C) = 0.0f;
    RF32(obj, 0x128) = 0.0f;
    RF32(obj, 0x13C) = 0.0f;
    RF32(obj, 0x138) = 0.0f;
    RF32(obj, 0x134) = 0.0f;
    RF32(obj, 0x148) = 0.0f;
    RF32(obj, 0x144) = 0.0f;
    RF32(obj, 0x140) = 0.0f;
    ((u8*)obj)[0x14D] = 0;
    ((u8*)obj)[0x14C] = 0;
}

typedef struct {
    /* 0x00 */ f32 mass;
    /* 0x04 */ f32 invMass;
    /* 0x08 */ f32 ground;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec prevPos;
    /* 0x24 */ Vec velocity;
    /* 0x30 */ Vec force;
    /* 0x3C */ u32 fixed;
} RopeNode;

typedef struct {
    /* 0x00 */ f32 restLength;
    /* 0x04 */ f32 rebound;
    /* 0x08 */ f32 stiffness;
    /* 0x0C */ f32 damping;
    /* 0x10 */ f32 friction;
    /* 0x14 */ f32 drag;
    /* 0x18 */ f32 windScale;
    /* 0x1C */ f32 stepSquared;
    /* 0x20 */ s32 iterations;
    /* 0x24 */ f32 velocityScale;
} RopeParams;

void fn_800387B0(RopeParams* params, RopeNode* nodes, s32 count, Vec* extra) {
    Vec dv;
    Vec d;
    Vec f;
    RopeNode* n;
    f32 len;
    RopeNode* prev;
    s32 i;
    f32 damp;
    f32 mag;
    f32 m2;
    f32 friction;
    f32 spring;

    n = nodes;
    for (i = 0; i < count; i++) {
        memset(&n->force, 0, sizeof(Vec));
        if (n->fixed == 0) {
            n->force.y = -9.80665f * n->mass;
        }
        if (i == count - 1) {
            PSVECAdd(&n->force, extra, &n->force);
        }
        n++;
    }

    i = count;
    while (--i != 0) {
        n = &nodes[i];
        prev = &nodes[i - 1];
        PSVECSubtract(&n->pos, &prev->pos, &d);
        PSVECSubtract(&n->velocity, &prev->velocity, &dv);
        len = PSVECMag(&d);
        if (len != 0.0f) {
            spring = params->stiffness * (len - params->restLength);
            damp = params->damping * (PSVECDotProduct(&dv, &d) / len);
            PSVECNormalize(&d, &d);
            PSVECScale(&d, -(spring + damp), &d);
            if (n->fixed == 0) {
                PSVECAdd(&n->force, &d, &n->force);
            }
            PSVECScale(&d, -1.0f, &d);
            if (prev->fixed == 0) {
                PSVECAdd(&prev->force, &d, &prev->force);
            }
        }
    }

    n = nodes;
    for (i = 0; i < count; i++) {
        if (n->fixed == 0) {
            memcpy(&dv, &n->velocity, sizeof(Vec));
            memcpy(&d, &n->force, sizeof(Vec));
            PSVECScale(&d, n->invMass, &d);
            PSVECScale(&d, params->windScale, &d);
            PSVECAdd(&dv, &d, &dv);
            memset(&f, 0, sizeof(Vec));
            mag = PSVECMag(&dv);
            if (mag) {
                PSVECScale(&dv, -1.0f, &d);
                PSVECNormalize(&d, &d);
                PSVECScale(&d, params->drag * (mag * mag), &d);
                PSVECAdd(&f, &d, &f);
            }
            if (n->pos.y <= n->ground) {
                if (n->force.y < 0.0f) {
                    friction = n->force.y * params->friction;
                    if (friction < 0.0f) {
                        friction = -friction;
                    }
                    memcpy(&d, &n->force, sizeof(Vec));
                    d.y = 0.0f;
                    mag = PSVECMag(&d);
                    dv.y = 0.0f;
                    m2 = PSVECMag(&dv);
                    if (m2 || mag > friction) {
                        if (m2) {
                            PSVECNormalize(&dv, &d);
                        } else {
                            PSVECNormalize(&d, &d);
                        }
                        PSVECScale(&d, -friction, &d);
                        PSVECAdd(&f, &d, &f);
                    } else {
                        PSVECScale(&n->force, -1.0f, &d);
                        PSVECAdd(&f, &d, &f);
                    }
                }
            }
            PSVECAdd(&n->force, &f, &n->force);
        }
        n++;
    }
}

void fn_80038B48(RopeParams* params, RopeNode* nodes, s32 count, Vec* wind) {
    Vec accel;
    Vec scaledWind;
    Vec step;
    Vec next;
    RopeNode* node;
    f32 stepSquared;
    f32 velocityScale;
    s32 j;
    s32 it;
    f32 y;
    f32 depth;

    PSVECScale(wind, params->windScale, &scaledWind);
    for (it = 0; it < params->iterations; it++) {
        fn_800387B0(params, nodes, count, &scaledWind);
        node = nodes;
        for (j = 0; j < count; j++) {
            PSVECScale(&node->force, node->invMass, &accel);
            velocityScale = params->velocityScale;
            stepSquared = params->stepSquared;
            PSVECScale(&node->pos, 2.0f, &next);
            PSVECSubtract(&next, &node->prevPos, &next);
            PSVECScale(&accel, stepSquared, &step);
            PSVECAdd(&next, &step, &next);
            PSVECSubtract(&next, &node->prevPos, &node->velocity);
            PSVECScale(&node->velocity, velocityScale, &node->velocity);
            memcpy(&node->prevPos, &node->pos, sizeof(Vec));
            memcpy(&node->pos, &next, sizeof(Vec));
            if (node->fixed == 0) {
                y = node->pos.y;
                depth = y - node->ground;
                if (depth < 0.0f) {
                    node->pos.y = -(depth * params->rebound - y);
                    y = node->prevPos.y;
                    depth = y - node->ground;
                    node->prevPos.y = -(depth * params->rebound - y);
                }
            }
            node++;
        }
    }
}

void* fn_80038CD0(s32 count, f32* spacing, void* buf, f32 y, f32 mass) {
    u8* node;
    f32 massMid;
    s32 i;

    memset(buf, 0, count * 0x40);
    massMid = 2.0f * mass;
    node = (u8*)buf;
    for (i = 0; i < count; i++) {
        if (i == 0) {
            RF32(node, 0x0) = mass;
        } else if (i == count - 1) {
            RF32(node, 0x0) = mass;
        } else {
            RF32(node, 0x0) = massMid;
        }
        RF32(node, 0x8) = y;
        RF32(node, 0x4) = 1.0f / RF32(node, 0x0);
        RF32(node, 0xC) = 0.0f;
        RF32(node, 0x10) = spacing[0] * (f32)i + y;
        RF32(node, 0x14) = 0.0f;
        memcpy(node + 0x18, node + 0xC, 12);
        RU32(node, 0x3C) = (i == 0);
        node += 0x40;
    }
    return buf;
}

void fn_80038E2C(void* obj) {
    RF32(obj, 0x0) = 0.8f;
    RF32(obj, 0x4) = 0.5f;
    RF32(obj, 0x8) = 100.0f;
    RF32(obj, 0xC) = 5.0f;
    RF32(obj, 0x10) = 1.5f;
    RF32(obj, 0x14) = 0.001f;
    RU32(obj, 0x20) = 8;
    RF32(obj, 0x18) = 1.0f / (s32)RU32(obj, 0x20) / 60.0f;
    RF32(obj, 0x1C) = RF32(obj, 0x18) * RF32(obj, 0x18);
    RF32(obj, 0x24) = 1.0f / (2.0f * RF32(obj, 0x18));
}

void fn_80038EC4(void* a, void* b, s32 c) {
    if (lbl_800F79B8.state < 0) {
        lbl_800F79B8.state = 0;
    }
    fn_80038F08(a, *(void**)b, (u8)c);
}

#define TRACK_ACTOR(actors, node, idx) \
    (((u8**)*(u32*)((u8*)(node) + 0x18))[*(u16*)((u8*)(actors) + 0x162 + (idx) * 2)])
#define TRACK_MTX(obj) (*(f32(**)[4])((obj) + 0xEC))

static void trackWriteBack(u8* S, void* actors, void* node, Vec* v) {
    u8* obj = TRACK_ACTOR(actors, node, RU32(S, 0x80));

    PSMTXCopy((f32(*)[4])S, TRACK_MTX(obj));
    PSVECScale((Vec*)(S + 0x48), -1.0f, v);
    PSMTXMultVec((f32(*)[4])S, v, v);
    TRACK_MTX(obj)[0][3] = v->x;
    TRACK_MTX(obj)[1][3] = v->y;
    TRACK_MTX(obj)[2][3] = v->z;
    RU32(S, 0x78) = RU32(S, 0x78) + 1;
}

void fn_80038F08(void* actors, void* node, u8 slot) {
    u8* S = (u8*)&lbl_800F79B8;
    u8* obj;
    Vec v;
    Vec cur;
    Mtx dM;
    Mtx T;
    f32 dt = (1.0f / 60.0f) * lbl_803CB81C;
    s32 k;

    obj = TRACK_ACTOR(actors, node, RU32(S, 0x7C) + slot);
    if (*(s32*)(S + 0x78) < 0) {
        return;
    }
    if (*(s32*)(S + 0x78) == 0) {
        PSMTXCopy(TRACK_MTX(obj), (f32(*)[4])S);
        PSMTXMultVec(TRACK_MTX(obj), (Vec*)(S + 0x48), &v);
        RF32(S, 0xC) = v.x;
        RF32(S, 0x1C) = v.y;
        RF32(S, 0x2C) = v.z;
        trackWriteBack(S, actors, node, &v);
    } else if (*(s32*)(S + 0x78) == 1) {
        PSMTXMultVec(TRACK_MTX(obj), (Vec*)(S + 0x48), &v);
        cur.x = RF32(S, 0xC);
        cur.y = RF32(S, 0x1C);
        cur.z = RF32(S, 0x2C);
        PSVECSubtract(&v, &cur, (Vec*)(S + 0x3C));
        if (lbl_803CBCA0 != 0) {
            memcpy(S + 0x3C, &lbl_800F79AC, 12);
        } else {
            PSVECAdd((Vec*)(S + 0x3C), &lbl_800F79A0, (Vec*)(S + 0x3C));
        }
        PSVECScale((Vec*)(S + 0x3C), lbl_803CB824, (Vec*)(S + 0x3C));
        PSVECScale((Vec*)(S + 0x3C), 1.0f / dt, (Vec*)(S + 0x3C));
        for (k = 0; k < 3; k++) {
            dM[k][0] = (TRACK_MTX(obj)[k][0] - ((f32(*)[4])S)[k][0]) / dt;
            dM[k][1] = (TRACK_MTX(obj)[k][1] - ((f32(*)[4])S)[k][1]) / dt;
            dM[k][2] = (TRACK_MTX(obj)[k][2] - ((f32(*)[4])S)[k][2]) / dt;
        }
        dM[2][3] = 0.0f;
        dM[1][3] = 0.0f;
        dM[0][3] = 0.0f;
        PSMTXTranspose(TRACK_MTX(obj), T);
        PSMTXConcat(dM, T, dM);
        RF32(S, 0x30) = dM[2][1];
        RF32(S, 0x34) = dM[0][2];
        RF32(S, 0x38) = dM[1][0];
        PSMTXMultVec(T, (Vec*)(S + 0x30), (Vec*)(S + 0x30));
        PSMTXCopy(TRACK_MTX(obj), (f32(*)[4])S);
        RF32(S, 0xC) = v.x;
        RF32(S, 0x1C) = v.y;
        RF32(S, 0x2C) = v.z;
        PSVECScale((Vec*)(S + 0x30), 0.5f * lbl_803CB824, (Vec*)(S + 0x30));
        trackWriteBack(S, actors, node, &v);
    } else {
        PSMTXTrans(T, RF32(HUGE_ANIM_BYTES, 0xC38), RF32(HUGE_ANIM_BYTES, 0xC3C), RF32(HUGE_ANIM_BYTES, 0xC40));
        PSMTXInverse(T, T);
        fn_80039310(S, -0.12675f, 1.8f);
        {
            u8* o2 = TRACK_ACTOR(actors, node, RU32(S, 0x80));

            PSMTXCopy((f32(*)[4])S, TRACK_MTX(o2));
            PSVECScale((Vec*)(S + 0x48), -1.0f, &v);
            PSMTXMultVec((f32(*)[4])S, &v, &v);
            TRACK_MTX(o2)[0][3] = v.x;
            TRACK_MTX(o2)[1][3] = v.y;
            TRACK_MTX(o2)[2][3] = v.z;
            RU32(S, 0x78) = RU32(S, 0x78) + (RU32(S, 0x78) == 2);
        }
    }
}

void fn_80039310(void* obj, f32 ground, f32 restLimit) {
    u8* S = (u8*)obj;
    Quaternion qr;
    Quaternion qv;
    Mtx rot;
    Mtx M;
    Vec w0;
    Vec acc;
    Vec k;
    Vec d;
    Vec wp;
    Vec n;
    Vec nrm;
    Vec p2;
    Vec a;
    Vec b;
    Vec up;
    f32 invX = 1.0f / RF32(S, 0x6C);
    f32 invY = 1.0f / RF32(S, 0x70);
    f32 invZ = 1.0f / RF32(S, 0x74);
    f32 dt = (1.0f / 60.0f) * lbl_803CB81C;
    f32 mag;
    f32 half;
    f32 height;
    f32 ke;
    f32 denom;
    f32 ang;
    f32 sinHalf;
    f32 cosHalf;
    s32 i;
    s32 j;

    mag = PSVECMag((Vec*)(S + 0x30));
    if (mag >= 50.0f) {
        PSVECScale((Vec*)(S + 0x30), 50.0f / mag, (Vec*)(S + 0x30));
    }
    half = 0.5f * dt;
    PSVECScale((Vec*)(S + 0x3C), half, &k);
    PSMTXTransApply((f32(*)[4])S, (f32(*)[4])S, k.x, k.y, k.z);
    PSVECScale((Vec*)(S + 0x3C), 0.5f * -dt, &k);
    PSVECAdd((Vec*)(S + 0x3C), &k, (Vec*)(S + 0x3C));
    RF32(S, 0x40) = 20.0f * dt + RF32(S, 0x40);
    PSVECScale((Vec*)(S + 0x3C), half, &k);
    PSMTXTransApply((f32(*)[4])S, (f32(*)[4])S, k.x, k.y, k.z);

    memcpy(&w0, S + 0x30, 12);
    memset(&acc, 0, 12);
    d.x = invX * (RF32(S, 0x70) - RF32(S, 0x74));
    d.y = invY * (RF32(S, 0x74) - RF32(S, 0x6C));
    d.z = invZ * (RF32(S, 0x6C) - RF32(S, 0x70));
    PSVECScale(&d, dt, &d);
    for (i = 0; i < 4; i++) {
        k.x = d.x * (w0.y * w0.z - 0.2f * w0.x);
        k.y = d.y * (w0.z * w0.x - 0.2f * w0.y);
        k.z = d.z * (w0.x * w0.y - 0.2f * w0.z);
        if (i == 1 || i == 2) {
            PSVECScale(&k, 2.0f, &k);
        }
        PSVECAdd(&acc, &k, &acc);
        PSVECScale(&k, 0.5f, &w0);
    }
    PSVECScale(&acc, 1.0f / 6.0f, &k);
    PSVECAdd((Vec*)(S + 0x30), &k, (Vec*)(S + 0x30));

    mag = PSVECMag((Vec*)(S + 0x30));
    if (mag > 0.0001f) {
        ang = 0.5f * (-mag * dt);
        qr.w = cos(ang);
        PSVECScale((Vec*)(S + 0x30), (1.0f / mag) * sin(ang), (Vec*)&qr);
    } else {
        qr.x = 0.0f;
        qr.y = 0.0f;
        qr.z = 0.0f;
        qr.w = 1.0f;
    }
    PSMTXQuat(rot, &qr);
    PSMTXConcat((f32(*)[4])S, rot, (f32(*)[4])S);

    for (j = 0; j < 2; j++) {
        u8* pt = S + 0x54 + j * 12;

        PSMTXMultVec((f32(*)[4])S, (Vec*)pt, &wp);
        height = wp.y;
        if (height > ground) {
            PSMTXCopy((f32(*)[4])S, M);
            M[0][3] = 0.0f;
            M[1][3] = 0.0f;
            M[2][3] = 0.0f;
            PSVECCrossProduct((Vec*)(S + 0x30), (Vec*)pt, &wp);
            PSMTXMultVec(M, &wp, &wp);
            PSVECAdd((Vec*)(S + 0x3C), &wp, &wp);
            n.x = wp.x;
            n.y = 1.3f * -wp.y;
            n.z = wp.z;
            nrm.x = 0.0f;
            nrm.y = -1.0f;
            nrm.z = 0.0f;
            PSMTXMultVec(M, (Vec*)pt, &p2);
            PSMTXScale(M, invX, invY, invZ);
            PSMTXConcat((f32(*)[4])S, M, M);
            PSMTXTranspose((f32(*)[4])S, rot);
            PSMTXConcat(M, rot, M);
            PSVECCrossProduct(&p2, &nrm, &wp);
            PSMTXMultVec(M, &wp, &wp);
            PSVECCrossProduct(&wp, &p2, &wp);
            denom = 0.2962963f + PSVECDotProduct(&wp, &nrm);
            n.y = n.y / denom;
            n.x = n.x * -0.1f;
            n.z = n.z * -0.1f;
            RF32(S, 0x40) = RF32(S, 0x40) + n.y / 3.375f;
            RF32(S, 0x3C) = RF32(S, 0x3C) + n.x;
            RF32(S, 0x44) = RF32(S, 0x44) + n.z;
            PSMTXTranspose((f32(*)[4])S, rot);
            rot[0][3] = 0.0f;
            rot[1][3] = 0.0f;
            rot[2][3] = 0.0f;
            PSMTXMultVec(rot, &n, &wp);
            PSVECCrossProduct((Vec*)pt, &wp, &wp);
            nrm.x = RF32(S, 0x30) * RF32(S, 0x6C);
            nrm.y = RF32(S, 0x34) * RF32(S, 0x70);
            nrm.z = RF32(S, 0x38) * RF32(S, 0x74);
            PSVECAdd(&wp, &nrm, &wp);
            RF32(S, 0x30) = wp.x * invX;
            RF32(S, 0x34) = wp.y * invY;
            RF32(S, 0x38) = wp.z * invZ;
            RF32(S, 0x1C) = RF32(S, 0x1C) - (height - ground);
            lbl_803CBCA1 = 1;
        }
    }

    ke = 0.5f * (RF32(S, 0x30) * (RF32(S, 0x6C) * RF32(S, 0x30)) + RF32(S, 0x34) * (RF32(S, 0x70) * RF32(S, 0x34)) +
                 RF32(S, 0x38) * (RF32(S, 0x74) * RF32(S, 0x38))) +
         0.5f * (RF32(S, 0x3C) * RF32(S, 0x3C) + RF32(S, 0x40) * RF32(S, 0x40) + RF32(S, 0x44) * RF32(S, 0x44));
    if (RF32(S, 0x1C) > 0.0f) {
        ke = RF32(S, 0x1C) * 20.0f + ke;
    } else {
        ke = ke - RF32(S, 0x1C) * 20.0f;
    }
    if (ke <= restLimit) {
        RF32(S, 0x1C) = ground;
        RF32(S, 0x44) = 0.0f;
        RF32(S, 0x40) = 0.0f;
        RF32(S, 0x3C) = 0.0f;
        RF32(S, 0x38) = 0.0f;
        RF32(S, 0x34) = 0.0f;
        RF32(S, 0x30) = 0.0f;
        PSMTXMultVec((f32(*)[4])S, (Vec*)(S + 0x54), &a);
        PSMTXMultVec((f32(*)[4])S, (Vec*)(S + 0x60), &b);
        PSVECSubtract(&a, &b, &a);
        half = 0.5f * (f32)sin(a.y / PSVECMag(&a));
        sinHalf = sin(half);
        cosHalf = cos(half);
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        PSVECCrossProduct(&up, &a, &a);
        PSVECScale(&a, sinHalf / PSVECMag(&a), (Vec*)&qv);
        qv.w = cosHalf;
        PSMTXQuat(rot, &qv);
        PSMTXConcat(rot, (f32(*)[4])S, rot);
        PSMTXCopy(rot, (f32(*)[4])S);
    }
}

void fn_80039A4C(void) {
    lbl_800F79B8.state = -1;
    lbl_803CBCA2 = 0;
    memset(&lbl_800F79A0, 0, 12);
    lbl_803CB818 = -1;
    lbl_803CB820 = -1;
    lbl_803CBCA1 = 0;
}

