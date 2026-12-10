#include "Unknown/File_0x8005268c.h"
#include "Unknown/File_0x80052694.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "Unknown/File_0x80052734.h"
#include "Dolphin/mtx.h"
#include "Dolphin/mtxext.h"
#include "stl/math.h"
#include "Unknown/File_0x80052968.h"
#include "Unknown/File_0x80052f98.h"
#include "Unknown/File_0x800b0724.h"
#include "C3/control/frustum.h"
#include "Dolphin/stl.h"
#include "Unknown/File_0x800b0a14.h"

void fn_800521B0(void);

/* Starts the drawing-item task that fades the actor's alpha from its animation
 * entry; the task stops itself once obj[0x252] no longer matches the value
 * stored here. */
DrawingSceneStruct* fn_80052634(u8* obj, void* entry) {
    DrawingSceneStruct* task = insertSceneTask(fn_800521B0, 4);

    *(u8**)((u8*)task + 0x18) = obj;
    *(void**)((u8*)task + 0x14) = entry;
    ((u8*)task)[0x1C] = obj[0x252];
    return task;
}

int scissorMode = 1;

/* .sbss is laid out in reverse declaration order. */
int currentMode;
void* lbl_803CBD10;

u32 returnsCurrentMode(void) {
    return currentMode;
}

void setScissorAndProjection(int mode) {
    if (mode < 0) {
        mode = 0;
    } else if (mode >= 2) {
        mode = 1;
    }
    currentMode = mode;
    GXSetProjection((&cameras[2])[mode].proj, GX_PERSPECTIVE);
    if (scissorMode == 1) {
        GXSetScissor(0, 0, 640, 448);
    } else if (scissorMode == 2) {
        GXSetScissor(mode * 320, 0, 320, 448);
    }
}

camera_803c639c_s* returnFloatFromModeIndex(int mode) {
    if (mode < 0) {
        mode = 0;
    } else if (mode >= 2) {
        mode = 1;
    }
    return &cameras[mode] + 2;
}

camera_803c639c_s* fn_80052768_getCamera(int mode) {
    if (mode < 0) {
        mode = 0;
    } else if (mode >= 2) {
        mode = 1;
    }
    return &cameras[mode];
}

void setScissorMode(int mode) {
    if (mode < 1) {
        mode = 1;
    } else if (mode > 2) {
        mode = 2;
    }
    scissorMode = mode;
}

int returnScissorMode(void) {
    return scissorMode;
}

/* Defined with an int-width result, while every caller (via
 * Unknown/File_0x800527c4.h) sees a u8 return and truncates it; the header is
 * deliberately not included here so both views can coexist. */
BOOL isWorldPosOnScreen(Vec* pos) {
    Vec v;

    v.x = pos->x;
    v.y = -fabs(pos->y);
    v.z = pos->z;
    PSMTXMultVec(cameras[0].view, &v, &v);
    PSMTX44MultVec(cameras[0].proj, &v, &v);
    return !(v.x > 1.0f | v.x < -1.0f | v.y > 1.0f | v.y < -1.0f | v.z > 0.0f | v.z < -1.0f);
}

void fn_800528AC(fn_800528AC_parameter callback) {
    lbl_803CBD10 = callback;
}

void fn_800528B4(void) {
    lbl_803CBD10 = NULL;
}

// Projects a world position through the main camera to 640x448 screen coordinates.
void fn_800528C0(f32 x, f32 y, f32 z, s16* outX, s16* outY) {
    Vec v;

    v.x = x;
    v.y = y;
    v.z = z;
    PSMTXMultVec(cameras[0].view, &v, &v);
    PSMTX44MultVec(cameras[0].proj, &v, &v);
    {
        f32 halfWidth = 320.0f;
        f32 halfHeight = 224.0f;

        *outX = (s16)(v.x * halfWidth + halfWidth);
        *outY = (s16)(-v.y * halfHeight + halfHeight);
    }
}

#define CAM_LOOK(n)                                                                              \
    do {                                                                                         \
        if (lbl_803CBD10 != NULL) {                                                              \
            ((fn_800528AC_parameter)lbl_803CBD10)(&cameras[n]);                                  \
        }                                                                                        \
        makeLookAtMatrix(cameras[n].view, &cameras[n].eye, &cameras[n].Up, &cameras[n].target); \
    } while (0)

#define CAM_PROJECT(n, slot, t, b, l, r)                                                          \
    do {                                                                                         \
        scale = 1.0f / cameras[n].zoom;                                                          \
        C_MTXFrustum(cameras[n].proj, -0.175f * scale, 0.175f * scale, (t) * scale, (b) * scale, \
                     1.0f, 512.0f);                                                              \
        fn_800B806C(slot, -240.0f * scale, 240.0f * scale, (l) * scale, (r) * scale, -512.0f,     \
                    -1.0f, 1280.0f);                                                             \
    } while (0)

void graphics_relatedToVsScreen(void) {
    f32 scale;

    if (scissorMode == 1) {
        CAM_LOOK(0);
        CAM_PROJECT(0, 0, 0.25f, -0.25f, -320.0f, 320.0f);
        fn_80011640(cameras[0].view, cameras[0].view);
        CAM_PROJECT(0, 0, 0.25f, -0.25f, -320.0f, 320.0f);
    } else if (scissorMode == 2) {
        CAM_LOOK(1);
        CAM_PROJECT(1, 0, 0.25f, -0.25f, -320.0f, 320.0f);
        fn_80011640(cameras[1].view, cameras[1].view);
        CAM_PROJECT(1, 1, 0.375f, -0.125f, -160.0f, 160.0f);
        CAM_LOOK(0);
        CAM_PROJECT(0, 0, 0.25f, -0.25f, -320.0f, 320.0f);
        fn_80011640(cameras[0].view, cameras[0].view);
        CAM_PROJECT(0, 0, 0.125f, -0.375f, -160.0f, 160.0f);
    }

    memcpy(&cameras[2], cameras, 0x150);
    fn_800369DC(cameras[0].zoom);
}

static inline void resetCameras(void) {
    int i;
    camera_803c639c_s* cam;

    scissorMode = 1;
    cam = cameras;
    for (i = 0; i < 2; i++, cam++) {
        f32 inv;

        cam->eye.x = 0.0f;
        cam->eye.y = -1.0f;
        cam->eye.z = -5.0f;
        cam->target.x = 0.0f;
        cam->target.y = -1.0f;
        cam->target.z = -4.0f;
        cam->Up.x = 0.0f;
        cam->Up.y = 1.0f;
        cam->Up.z = 0.0f;
        cam->zoom = 1.0f;
        inv = 1.0f / cam->zoom;
        C_MTXFrustum(cam->proj, -0.175f * inv, 0.175f * inv, 0.25f * inv, -0.25f * inv, 1.0f, 512.0f);
        fn_800B806C(0, -240.0f * inv, 240.0f * inv, -320.0f * inv, 320.0f * inv, -512.0f, -1.0f, 1280.0f);
    }
    lbl_803C60BC._00 = 0.0f;
    lbl_803C60BC._04 = -1.0f;
    lbl_803C60BC._08 = 0.0f;
    lbl_803C60BC._0C = 0.0f;
    lbl_803C60BC._10 = -1.0f;
    lbl_803C60BC._14 = 1.0f;
    lbl_803C60BC._24 = -3.1415927f;
    lbl_803C60BC._28 = 0.0f;
    lbl_803C60BC._2C = 0.0f;
    lbl_803C60BC._3C = 1;
    lbl_803C60BC._3D = 0;
    lbl_803CBD10 = NULL;
}

void fn_80052D70(void) {
    resetCameras();
}

void possiblyTransitionBlackScreen(void) {
    resetCameras();
    currentDrawingItem->func = graphics_relatedToVsScreen;
}
