#ifndef __UNKNOWN_gap_8003AE54_H_
#define __UNKNOWN_gap_8003AE54_H_

#include "mssbTypes.h"

extern u8 lbl_803CBCB4;
extern s32 lbl_803CBCB8;

typedef struct Gap8003AE54Buffer {
    u8 _pad0[0x94];
    /* 0x94 */ u8 unk94;
    /* 0x95 */ u8 unk95;
    /* 0x96 */ u8 unk96;
} Gap8003AE54Buffer;
extern Gap8003AE54Buffer lbl_802D4B00;

typedef struct Gap8003AE54Task {
    u8 _pad0[0x14];
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 unk1B;
    u8 result;
    /* 0x1D */ u8 unk1D;
    u8 ready;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
} Gap8003AE54Task;
Gap8003AE54Task* fn_800B0A5C_insertQueue(void (*callback)(void), u16 priority);
typedef struct Gap8003AE54Counter {
    u8 _pad0[0xC];
    struct Gap8003AE54Counter* parent;
    /* 0x10 */ s16 unk10;
} Gap8003AE54Counter;
extern Gap8003AE54Counter* lbl_803CC1B8[2];
typedef union Gap8003AE54Words {
    struct {
        s32 unk0, unk4, unk8, unkC;
        u8 _pad10[0x10];
    };
    struct {
        s32 unk0;
        s32 unk4;
    } pairs[4]; /* one pair per task unk17 value */
    u64 transfer[4];
} Gap8003AE54Words;
extern Gap8003AE54Words lbl_802D4AE0;

u8 fn_8003AE54(void);
void fn_8003AE5C(u8 value);
void fn_8003AE64(void);
u8 fn_8003AE70(s32 arg0);
void fn_8003AECC(void);
void fn_8003B5B0(void);
void fn_8003BB90(void);
void fn_8003BF54(u8 unk15, u8 unk16, u8 unk17, u8 unk18, u8 unk19, u8 unk1A, u8 unk1B, u8 unk20, u8 unk21);
void fn_8003C00C(void);
void fn_8003E8D8(void);
void fn_8003F23C(void);
void fn_8003F2B8(void);
void fn_8004053C(void);
void fn_80040C14(void);
typedef struct Gap8003AE54SaveBlock {
    u16 checksum;
    u16 unk2;
    u8 data[0x4508];
} Gap8003AE54SaveBlock;
typedef struct Gap8003AE54Save {
    u8 _pad0[0x44];
    u16 checksum;
    u16 unk46;
    u8 data[0x5B0];
    Gap8003AE54SaveBlock blocks[3];
} Gap8003AE54Save;
u16 fn_800ABB14(u8* data, s32 size);
s32 fn_80040FE0(Gap8003AE54Save* save);
typedef struct Gap8003AE54CardState {
    u8 _pad0[0x45], choice, _pad46[0xE];
    /* 0x54 */ u32 badBlocks; /* bit 0 header, bits 1..3 the challenge slots whose checksum failed */
} Gap8003AE54CardState;
extern Gap8003AE54CardState lbl_803C50E8;
s32 fn_80041074(Gap8003AE54Save* save, s32 unused, u32 mask);
/* Local view of the memory-card ports in gap_800A97D0.h. */
typedef struct Gap8003AE54CardPorts {
    struct { u8 _pad0[8]; s32 result; u8 _padC[0x1C]; } port[2];
    s32 lastResult;
    u8 status;
} Gap8003AE54CardPorts;
extern Gap8003AE54CardPorts lbl_803C7838;
void fn_8000FE54(Gap8003AE54Counter* task);
void fn_800B0A14_removeQueue(void);
void fn_8004A34C(Gap8003AE54CardState* ui, u8 context, u8 message, s32 a, s32 b);
u16 fn_8004157C(void);
void fn_800415A0(u16 delay);
void fn_800A9E34(u8 channel, u8 slot, u64 transfer);
void fn_80041150(void);

#endif // !__UNKNOWN_gap_8003AE54_H_
