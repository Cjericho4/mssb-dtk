#ifndef __UNKNOWN_FILE_0X800363D8_H_
#define __UNKNOWN_FILE_0X800363D8_H_

#include "mssbTypes.h"

// What fn_8000CEF0 fills in for one frame of a layout element. The callers' stack frames put the
// size between 0x4C and 0x54 bytes; rep_7730 fn_1_25F98's frame pins it at 0x50.
typedef struct LayoutFrameInfo {
    /* 0x00 */ u8 _00[0x4];
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 _05;
    /* 0x06 */ u16 textureIndex;
    /* 0x08 */ u8 _08[0xC];
    /* 0x14 */ s16 x;
    /* 0x16 */ s16 y;
    /* 0x18 */ u8 _18[0x4];
    /* 0x1C */ u32 color;
    /* 0x20 */ u8 _20[0x30];
} LayoutFrameInfo;

u32 fn_8000CEF0(void* layout, u32 element, u32 part, int frame, LayoutFrameInfo* out);
void load_Icon(void *scene, int handle, u32 part, u32 element, int frame);

#endif // !__UNKNOWN_FILE_0X800363D8_H_
