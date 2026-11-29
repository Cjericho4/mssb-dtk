#ifndef __UNKNOWN_gap_800DFDD4_H_
#define __UNKNOWN_gap_800DFDD4_H_

#include "mssbTypes.h"
typedef struct Gap800DFDD4Header {
    u32 unk0;
    u16 width;
    u16 height;
    u8 format;
    u8 flags;
} Gap800DFDD4Header;

void fn_800DFDD4(void);
void fn_800E0488(void);
void fn_800E07E8(void);
void fn_800E0904(void);
typedef struct MovieHuffmanTree {
    u32 _pad0;
    u32 root;
    s16 zero[512];
    s16 one[512];
} MovieHuffmanTree;
typedef struct MovieBitReader {
    const u8* next;
    u8 _pad4[8];
    u8 bits;
    u8 mask;
    u8 _padE[2];
    const MovieHuffmanTree* tree;
} MovieBitReader;
s16 fn_800E0CC8(MovieBitReader* reader);
void fn_800E0D60(void);
void fn_800E10B4(void);
void fn_800E11C8(void);
void fn_800E156C(u8* dst, s32 stride, u8 value, u8 above, u8 below, u8 left, u8 right);
void fn_800E1708(void);
void fn_800E1BB4(void);
void fn_800E20A0(void);
void fn_800E2310(void);
struct MovieDecoder;
void fn_800E2580(struct MovieDecoder* decoder, u8* dst, s32 stride, u8 value, u8 mode, s32 plane);
struct MovieDecoder;
typedef union MovieBlockSample {
    u16 packed;
    struct { u8 value, mode; } sample;
} MovieBlockSample;
typedef struct MovieBlockWindow {
    s32 plane;
    const MovieBlockSample* above;
    const MovieBlockSample* current;
    const MovieBlockSample* below;
    MovieBlockSample right;
    MovieBlockSample center;
    u8 left;
} MovieBlockWindow;
void fn_800E2898(struct MovieDecoder* decoder, u8* dst, s32 stride, MovieBlockWindow* window);
void fn_800E29DC(struct MovieDecoder* decoder, u8* dst, s32 stride, MovieBlockWindow* window, s32 columns);
void fn_800E2AB0(void);
typedef struct MoviePlaneLayout {
    u8 _pad0[4];
    s32 initialRange;
    u8 _pad8[4];
    u16 width;
    u8 _padE[0x1A];
    u16 stride;
    u8 _pad2A[2];
    u32 size;
    u8 hShift, vShift, sampleStep, rowScale;
    u8 _pad34[4];
} MoviePlaneLayout;
typedef struct MoviePlaneState {
    s32 offset, limit, rangeStart, rangeEnd;
    u8* current;
    u8 _pad14[8];
    u8* previous;
    u8* next;
    u16 blockWidth;
    u8 _pad26[2];
    s32 blockStride, sampleStep, rowStep;
} MoviePlaneState;
void fn_800E2B8C(const MoviePlaneLayout* layout, MoviePlaneState* plane, u8* current, u8* previous, u8* next);
void fn_800E2C18(void);
void fn_800E32E8(void);
void fn_800E33AC(void);
void fn_800E3860(void);
void fn_800E3E3C(void);
void fn_800E40E4(void);
void fn_800E423C(void);
void fn_800E46D4(void);
void fn_800E4AC8(void);
void fn_800E4AE8(Gap800DFDD4Header* header, u8* bytes);
u32 fn_800E4B1C(Gap800DFDD4Header* header);
void fn_800E4B90(Gap800DFDD4Header* header);
void fn_800E4FF4(void);
void fn_800E591C(void);
void fn_800E5940(void);

#endif // !__UNKNOWN_gap_800DFDD4_H_
