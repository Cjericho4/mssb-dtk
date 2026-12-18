#ifndef __HVQM4_HVQM4DEC_H_
#define __HVQM4_HVQM4DEC_H_

#include "mssbTypes.h"

typedef struct HVQM4Work HVQM4Work;

// Sequence object handed out to the movie player (header fields at +4 are big-endian in the stream).
typedef struct HVQM4Seq {
    /* 0x00 */ HVQM4Work* work;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u8 hSampling;
    /* 0x09 */ u8 vSampling;
} HVQM4Seq;

// Per-channel decoder state (0x18 bytes).
typedef struct HVQM4AudioState {
    /* 0x00 */ u8* src;
    /* 0x04 */ s16* dst;
    /* 0x08 */ s16 sample;
    /* 0x0A */ u8 phase;      // 1 = next nibble is the high one
    /* 0x0B */ u8 index;
    /* 0x0C */ u8 _0C[4];
    /* 0x10 */ s16* ringStart;
    /* 0x14 */ s16* ringEnd;
} HVQM4AudioState;

void fn_800DFDD4(u8* src, s16* dst, s32 channels, u32 mode, u32 count, HVQM4AudioState* state);
void HVQM4InitDecoder(void);
void HVQM4InitSeqObj(HVQM4Seq* seq, u8* header);
u32 HVQM4BuffSize(HVQM4Seq* seq);
void HVQM4SetBuffer(HVQM4Seq* seq, HVQM4Work* buf);
void HVQM4DecodeIpic(HVQM4Seq* seq, u8* data, u8* out);
void HVQM4DecodePpic(HVQM4Seq* seq, u8* data, u8* ref, u8* out);
void HVQM4DecodeBpic(HVQM4Seq* seq, u8* data, u8* outY, u8* outU, u8* outV);

#endif
