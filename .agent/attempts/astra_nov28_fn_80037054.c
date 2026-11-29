/* Standalone native candidate. The callback declaration in gap_80035DD4.h is
 * still a placeholder. This file declares its observed ABI without defining it. */
#include "Dolphin/mtx.h"
#include "stl/mem.h"

typedef struct RigidBody {
    Vec endpoints[3];
    f32 mass, invMass, radius;
    Vec inertia, inverseInertia;
    f32 stepLength;
    s32 steps;
    f32 damping, restitution;
    Mtx transform, rotation, inverse;
    Vec position;
    Quaternion orientation;
    Vec accumulatedForce, localForce, velocity, localVelocity, torque, angularVelocity;
    u8 flags[4];
    f32 dt;
} RigidBody;
typedef char RigidBodySizeCheck[sizeof(RigidBody) == 0x154 ? 1 : -1];

typedef struct RigidBodyParams {
    s32 values[7];
    s32 maxAngularSpeed;
    s32 friction;
} RigidBodyParams;

extern s32 fn_8003731C(RigidBody* body, RigidBodyParams* params);

s32 fn_80037054(RigidBody* original, RigidBodyParams* params) {
    RigidBody body;
    Vec displacement, impulse, angular;
    Quaternion spin;
    f32 remaining = 1.0f / 60.0f;

    original->dt = original->stepLength;
    memcpy(&body, original, sizeof(body));
    do {
        f32 limit, magnitude;
        fn_8003731C(&body, params);
        PSVECScale(&body.accumulatedForce, body.invMass * body.dt, &impulse);
        PSVECAdd(&body.velocity, &impulse, &body.velocity);
        PSVECScale(&body.velocity, body.dt, &displacement);
        PSVECAdd(&body.position, &displacement, &body.position);
        limit = params->maxAngularSpeed / 100000.0f;
        angular.x = body.inertia.x * body.angularVelocity.x;
        angular.y = body.inertia.y * body.angularVelocity.y;
        angular.z = body.inertia.z * body.angularVelocity.z;
        PSVECCrossProduct(&body.angularVelocity, &angular, &angular);
        PSVECSubtract(&body.torque, &angular, &angular);
        angular.x *= body.inverseInertia.x;
        angular.y *= body.inverseInertia.y;
        angular.z *= body.inverseInertia.z;
        PSVECScale(&angular, body.dt, &angular);
        PSVECAdd(&body.angularVelocity, &angular, &body.angularVelocity);
        if (limit != 0.0f) {
            magnitude = PSVECMag(&body.angularVelocity);
            if (magnitude > limit) {
                PSVECScale(&body.angularVelocity, limit / magnitude, &body.angularVelocity);
            }
        }
        memcpy(&spin, &body.angularVelocity, sizeof(Vec));
        spin.w = 0.0f;
        PSQUATMultiply(&body.orientation, &spin, &spin);
        PSQUATScale(&spin, 0.5f * body.dt, &spin);
        PSQUATAdd(&body.orientation, &spin, &body.orientation);
        PSMTXQuat(body.rotation, &body.orientation);
        PSMTXInverse(body.rotation, body.inverse);
        PSMTXTransApply(body.rotation, body.transform, body.position.x, body.position.y, body.position.z);
        PSMTXMultVec(body.inverse, &body.velocity, &body.localVelocity);
        remaining -= body.dt;
    } while (remaining > 0.0f);
    memcpy(original, &body, sizeof(body));
    return 0;
}
