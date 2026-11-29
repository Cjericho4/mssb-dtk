#ifndef __UNKNOWN_gap_8000B9C8_H_
#define __UNKNOWN_gap_8000B9C8_H_

#include "mssbTypes.h"
#include "menus/menu_ui.h"
#include "Dolphin/mtx.h"
typedef struct MenuUiXY { f32 x, y; } MenuUiXY;
typedef struct MenuUiPoint { Vec pos; f32 pad; } MenuUiPoint;
typedef union MenuUiTransformQuad {
    MenuUiXY input[4];
    MenuUiPoint output[4];
} MenuUiTransformQuad;
typedef struct MenuUiCornerStyle {
    struct { s32 x, y; } offsets[4];
    u32 colors[4];
} MenuUiCornerStyle;
typedef union Gap80035DD4Query Gap80035DD4Query;
u8* memset(u8* memory, s32 value, u32 size);
u8* memcpy(u8* dst, const u8* src, u32 size);
typedef struct Gap8000B9C8Direction { f32 sine, cosine; } Gap8000B9C8Direction;
f64 sin(f64 angle);
f64 cos(f64 angle);
typedef struct Gap8000B9C8Texture Gap8000B9C8Texture;
extern Gap8000B9C8Texture lbl_800E9920;
extern Gap8000B9C8Texture* lbl_803CBBE8;
void convertTextureHeader(Gap8000B9C8Texture* texture);
typedef struct Gap8000B9C8LightState {
    u8 _pad0[0x7FE];
    /* 0x7FE */ u8 mask;
    u8 _pad7FF;
} Gap8000B9C8LightState;
extern Gap8000B9C8LightState lbl_80366B18;
typedef struct Gap8000B9C8PoolNode {
    u8 _pad0[0x8];
    /* 0x8 */ s32 value;
} Gap8000B9C8PoolNode;
extern Gap8000B9C8PoolNode lbl_800E9908[2];
extern u8 lbl_803CBBC0;
extern u8 lbl_803CB760[8];
void fn_800A7D4C(s32 index, Gap8000B9C8PoolNode* node);

void fn_8000B9C8(MenuUiSpriteBank* bank);
void fn_8000BA3C(void);
void fn_8000C194(void);
void fn_8000CC4C(MenuUiSpriteBank* bank, MenuUiFrameList* list, void* value, u32 offset, u32 size);
u32 fn_8000CEF0(MenuUiSpriteBank* data, s32 sequence, s32 list, s32 frame, Gap80035DD4Query* out);
void fn_8000D164(void);
void fn_8000D838(void);
void fn_8000D8A4(void);
void fn_8000DC9C(void);
void fn_8000E030(void);
void fn_8000E2D4(void);
void fn_8000E764(f32 angle, Gap8000B9C8Direction* direction);
typedef struct MenuUiDrawVertex {
    Vec pos;
    u32 color;
    u16 s, t;
} MenuUiDrawVertex;
typedef struct MenuUiDrawState {
    MenuUiDrawVertex vertices[4];
    u8 _pad50[0x20];
    Gap8000B9C8Texture* archive;
    u8 _pad74[4];
    void* source;
    u16 colorMode;
    u8 mode;
} MenuUiDrawState;
typedef struct MenuUiSpriteAttrs { u8 type, flags; u16 texture; } MenuUiSpriteAttrs;
extern MenuUiDrawState lbl_80366188;
void fn_8000E7BC(MenuUiSpriteAttrs* sprite, const Mtx matrix, MenuUiCornerStyle* style, u32 colorMode);
void SetSpriteRect(void);
void fn_8000EC0C(void);
void AddVec2iToQuad(MenuUiTransformQuad* quad, const Mtx matrix, MenuUiCornerStyle* style);
void fn_8000F150(void);
void fn_8000F3E8(s32 type);
void somethingSetTexturePointer(void);
void fn_8000F4B8(s32 a, s32 b, s32 c, s32 d);
void fn_8000F534(void);

#endif // !__UNKNOWN_gap_8000B9C8_H_
