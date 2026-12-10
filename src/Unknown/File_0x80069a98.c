#include "Unknown/File_0x80069a98.h"
#include "Unknown/File_0x80034cec.h"
#include "Unknown/File_0x800b0a14.h"
#include "text/text.h"

extern DrawingSceneStruct* lbl_803CBD30;
extern u8 lbl_80366158[0x30];

void endDemo(void) {
    removeGraphicsElementFromScene(lbl_803CBD30);
    lbl_803CBD30 = NULL;
    lbl_80366158[0x2A] = 2;
}

#define SCENE_RECORD(scene, n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(scene))->firstHandle + (n)].object)

void fn_80069AD4(void) {
    if (lbl_80366158[0x2A] == 2) {
        removeCurrentDrawingItem();
    }
}

void fn_80069B08(void) {
    DrawingSceneStruct* item = currentDrawingItem;

    if (lbl_80366158[0x2A] != 0) {
        SCENE_RECORD(item, 0)->frame = 0;
        SCENE_RECORD(item, 0)->flags |= UI_FLAG_VISIBLE;
        currentDrawingItem->func = fn_80069AD4;
    }
}
