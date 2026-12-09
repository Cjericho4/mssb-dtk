#include "mssbTypes.h"

// 0x800DFDD4-0x800E6330: the HVQM4 ("HVQM4 1.3") movie decoder, the last code in
// the link, called only from Unknown/movie.c (docs/splits.md, 2026-11-21).
// Hudson's HVQM4 video decoder: HVQM4InitDecoder / InitSeqObj / BuffSize / SetBuffer /
// DecodeIpic / DecodePpic / DecodeBpic (the entry points below are named by role).

#define HVQM4_CLAMP_COUNT 512
#define HVQM4_RECIP_COUNT 512

// One image plane of the decoder's work buffer (0x38 bytes, three of them at +0).
typedef struct HVQM4Plane {
    /* 0x00 */ u8* base;     // start of the plane's cell buffer (guard border included)
    /* 0x04 */ u8* data;     // first visible cell; 16-bit cells, only the low byte is used
    /* 0x08 */ u16 cols;     // blocks per row
    /* 0x0A */ u16 rows;     // block rows
    /* 0x0C */ u16 stride;   // cols + 2 (guard cells)
    /* 0x0E */ u16 rowCount; // rows + 2
    /* 0x10 */ u16 _10;
    /* 0x12 */ u16 _12;
    /* 0x14 */ u16 _14;
    /* 0x16 */ u16 _16;
    /* 0x18 */ s32 _18;
    /* 0x1C */ s32 _1C;
    /* 0x20 */ s32 _20;
    /* 0x24 */ s32 _24;
    /* 0x28 */ u16 width;
    /* 0x2A */ u16 height;
    /* 0x2C */ s32 pixels;
    /* 0x30 */ u8 hShift;
    /* 0x31 */ u8 vShift;
    /* 0x32 */ u8 hScale;
    /* 0x33 */ u8 vScale;
    /* 0x34 */ u8 scale;
    /* 0x35 */ u8 _35[3];
} HVQM4Plane; // size 0x38

// Canonical Huffman tree as read from the stream: node counter, then the left and right
// child tables (entries below 0x100 are leaves).
typedef struct HVQM4Tree {
    /* 0x000 */ s32 count;
    /* 0x004 */ s32 root;
    /* 0x008 */ s16 left[0x200];
    /* 0x408 */ s16 right[0x200];
} HVQM4Tree;

// A byte stream cut out of the picture data (ptr is the read position).
typedef struct HVQM4Stream {
    /* 0x00 */ u8* ptr;
    /* 0x04 */ u8* start;
    /* 0x08 */ u32 size;
    /* 0x0C */ u8 _0C;
    /* 0x0D */ u8 mask;
    /* 0x0E */ u8 _0E[2];
} HVQM4Stream; // size 0x10

// MSB-first bit reader over the compressed stream plus its Huffman tree.
typedef struct HVQM4Reader {
    /* 0x00 */ u8* ptr;
    /* 0x04 */ u8* start;
    /* 0x08 */ u32 size;
    /* 0x0C */ u8 cur;
    /* 0x0D */ u8 mask;
    /* 0x0E */ u8 _0E[2];
    /* 0x10 */ HVQM4Tree* tree;
} HVQM4Reader; // size 0x14

// The decoder work buffer: three planes at +0, the stream readers at +0x30D8.
typedef struct HVQM4Work {
    /* 0x0000 */ HVQM4Plane plane[3];
    /* 0x00A8 */ HVQM4Tree trees[6];   // 0x808 bytes each, shared by groups of readers
    /* 0x30D8 */ HVQM4Reader dcReader[3];     // per-plane escape-coded DC sums (also the contrast term in fn_800E3860)
    /* 0x3114 */ HVQM4Reader dcRunReader[3];  // per-plane zero-run lengths of the DC planes
    /* 0x3150 */ HVQM4Reader weightReader[3]; // per-plane block weights (fn_800E1708 / fn_800E1BB4)
    /* 0x318C */ HVQM4Reader valueReader[2];  // flat-plane / block-tag values: luma, chroma
    /* 0x31B4 */ HVQM4Reader runReader[2];    // zero-run lengths for valueReader: luma, chroma
    /* 0x31DC */ HVQM4Stream stream[3]; // raw byte streams for the block codes
    /* 0x320C */ HVQM4Reader mvReader[2]; // motion vector x / y streams
    /* 0x3234 */ HVQM4Reader tagReader[2]; // block-tag mode / run streams
    /* 0x325C */ u16 blockW;
    /* 0x325E */ u16 blockH;
    /* 0x3260 */ u8 landscape; // width >= height
    /* 0x3261 */ u8 block[0x3CC6 - 0x3261];
    /* 0x3CC6 */ s16 escapeLow;
    /* 0x3CC8 */ s16 escapeHigh;
    /* 0x3CCA */ u8 shift; // fixed-point shift of the weighted block sums
    /* 0x3CCB */ u8 shift2;
    /* 0x3CCC */ u8 mvShiftX[2];
    /* 0x3CCE */ u8 mvShiftY[2];
} HVQM4Work;

// Sequence object handed out to the movie player (header fields at +4 are big-endian in the stream).
typedef struct HVQM4Seq {
    /* 0x00 */ HVQM4Work* work;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u8 hSampling;
    /* 0x09 */ u8 vSampling;
} HVQM4Seq;

extern s16 fn_800E0CC8(HVQM4Reader* reader);

// Per-block decode state shared by fn_800E2898 / fn_800E29DC / fn_800E2AB0.
typedef struct HVQM4BlockCtx {
    /* 0x00 */ s32 k;        // stream index
    /* 0x04 */ u8* upper;    // 2 bytes per block: reference row above
    /* 0x08 */ u8* code;     // 2-byte block codes
    /* 0x0C */ u8* lower;    // reference row below
    /* 0x10 */ u8 nextBase;
    /* 0x11 */ u8 nextMode;
    /* 0x12 */ u8 base;
    /* 0x13 */ u8 mode;
    /* 0x14 */ u8 last;
} HVQM4BlockCtx;

// Per-plane cursor set up by fn_800E2B8C (0x34 bytes, one per plane).
typedef struct HVQM4PlaneCursor {
    /* 0x00 */ s32 run;      // remaining zero-run length while decoding block tags
    /* 0x04 */ s32 dc;       // running DC predictor
    /* 0x08 */ u8* data;
    /* 0x0C */ u8* data2;
    /* 0x10 */ u8* outY;
    /* 0x14 */ u8* dstBuf;   // destination picture for this plane
    /* 0x18 */ u8* ref;      // reference picture for this plane
    /* 0x1C */ u8* outU;
    /* 0x20 */ u8* outV;
    /* 0x24 */ u16 blockStep;
    /* 0x26 */ u8 _26[2];
    /* 0x28 */ s32 rowStep;
    /* 0x2C */ s32 hScale;
    /* 0x30 */ s32 vStride;
} HVQM4PlaneCursor;

extern void fn_800E2C18(u8* dst, s32 dstStride, u8* src, s32 srcStride, s32 xFrac, s32 yFrac);
extern void fn_800E3860(HVQM4Work* w, u8* dst, u8* ref, s32 stride, s32 count, s32 base, s32 blockStride, s32 k, s32 xFrac, s32 yFrac);
// Mode transition table (2 x 3), indexed [bit * 3 + state].
const s32 lbl_800E82D8[6] = { 1, 2, 0, 2, 0, 1 };
extern s32 lbl_80328FA0[];

s32 lbl_803CC3FC; // leaf value shift
s32 lbl_803CC3F8; // sign-extend leaf values

// Decoder-wide lookup tables (0x80328DA0, .bss of another unit): saturate table at +0x000,
// 16-step reciprocal table at +0x200 and 1/n table at +0x240.
extern u8 lbl_80328DA0[];

// Refills the reader's byte when exhausted, then tests the next bit (MSB first).
#define FILL_BYTE(r)                 \
    if ((r)->mask == 0) {            \
        (r)->cur = *(r)->ptr++;      \
        (r)->mask = 0x80;            \
    }

#define READ_BIT(r, out)                  \
    do {                                  \
        u8 _bit;                          \
        FILL_BYTE(r)                      \
        _bit = (r)->cur & (r)->mask;      \
        (r)->mask >>= 1;                  \
        (out) = (_bit != 0);              \
    } while (0)

// Inline form of fn_800E0CC8: walks the reader's Huffman tree down to a leaf.
#define HUFF_DECODE(r, out)                         \
    do {                                            \
        HVQM4Tree* _tree = (r)->tree;               \
        s16 _node = (s16)_tree->root;               \
        while (_node >= 0x100) {                    \
            int _b;                                 \
            READ_BIT(r, _b);                        \
            if (_b) {                               \
                _node = _tree->right[_node];        \
            } else {                                \
                _node = _tree->left[_node];         \
            }                                       \
        }                                           \
        (out) = _tree->left[_node];                 \
    } while (0)

// IMA ADPCM tables (HVQM4 stores its audio as 4-bit IMA ADPCM): step index adjustment and the
// 89-entry step size table.
s32 lbl_80117FE0[16] = { -1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8 };
s32 lbl_80118020[89] = {
    7,     8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,    25,
    28,    31,    34,    37,    41,    45,    50,    55,    60,    66,    73,    80,    88,    97,
    107,   118,   130,   143,   157,   173,   190,   209,   230,   253,   279,   307,   337,   371,
    408,   449,   494,   544,   598,   658,   724,   796,   876,   963,   1060,  1166,  1282,  1411,
    1552,  1707,  1878,  2066,  2272,  2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,
    5894,  6484,  7132,  7845,  8630,  9493,  10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350,
    22385, 24623, 27086, 29794, 32767,
};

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

// Decodes `count` IMA ADPCM frames for `channels` channels into `dst` (a ring buffer);
// mode 1 first reads the per-channel initial sample / step index header.
void fn_800DFDD4(u8* src, s16* dst, s32 channels, u32 mode, u32 count, HVQM4AudioState* state) {
    s32 diff[2];
    s32 step[2];
    s32 sample[2];
    s32 index[2];
    s32 high;
    s32 i;

    if (src == NULL) {
        return;
    }
    if (mode == 1) {
        for (i = 0; i < channels; i++) {
            u8 lo = src[1];

            state[i].sample = (lo & 0x80) | (src[0] << 8);
            state[i].index = lo & 0x7F;
            src += 2;
        }
        for (i = channels - 1; i >= 0; i--) {
            *dst++ = state[i].sample;
            if (state[i].ringEnd != NULL && dst > state[i].ringEnd) {
                dst = state[i].ringStart;
            }
        }
        count--;
    }
    high = 1;
    for (i = 0; i < channels; i++) {
        sample[i] = state[i].sample;
        index[i] = state[i].index;
    }
    do {
        for (i = 0; i < channels; i++) {
            s32 nibble;

            if (high != 0) {
                nibble = *src >> 4;
            } else {
                nibble = *src++ & 0xF;
            }
            step[i] = lbl_80118020[index[i]];
            diff[i] = step[i] >> 3;
            if (nibble & 1) {
                diff[i] += step[i] >> 2;
            }
            if (nibble & 2) {
                diff[i] += step[i] >> 1;
            }
            if (nibble & 4) {
                diff[i] += step[i];
            }
            if (nibble & 8) {
                diff[i] = -diff[i];
            }
            sample[i] += diff[i];
            if (sample[i] > 0x7FFF) {
                sample[i] = 0x7FFF;
            } else if (sample[i] < -0x8000) {
                sample[i] = -0x8000;
            }
            index[i] += lbl_80117FE0[nibble];
            if (index[i] < 0) {
                index[i] = 0;
            } else if (index[i] > 0x58) {
                index[i] = 0x58;
            }
            high ^= 1;
        }
        for (i = channels - 1; i >= 0; i--) {
            if (channels == 2) {
                *dst++ = sample[i];
            } else {
                dst[0] = sample[i];
                dst[1] = sample[i];
                dst += 2;
            }
            if (state[i].ringEnd != NULL && dst >= state[i].ringEnd) {
                dst = state[i].ringStart;
            }
        }
    } while (--count != 0);
    for (i = 0; i < channels; i++) {
        state[i].src = src;
        state[i].phase = high;
        state[i].dst = dst;
        state[i].sample = sample[i];
        state[i].index = index[i];
    }
}

// Builds the saturation and reciprocal lookup tables.
void fn_800E0488(void) {
    u8* clampTable = lbl_80328DA0;
    u32* stepRecip = (u32*)(lbl_80328DA0 + 0x200);
    u32* recip = (u32*)(lbl_80328DA0 + 0x240);
    s32 i;

    for (i = -128; i < HVQM4_CLAMP_COUNT - 128; i++) {
        *clampTable++ = (i < 0) ? 0 : (i > 255) ? 255 : i;
    }
    stepRecip[0] = 0;
    for (i = 1; i < 16; i++) {
        stepRecip[i] = (0x1000 / (i * 16)) << 4;
    }
    recip[0] = 0;
    for (i = 1; i < HVQM4_RECIP_COUNT; i++) {
        recip[i] = 0x1000 / i;
    }
}

// Initialises plane `index` for a stream of the given sampling factors.
void fn_800E07E8(HVQM4Seq* seq, s32 index, u8 hSampling, u8 vSampling) {
    HVQM4Plane* plane = &seq->work->plane[index];

    plane->hShift = (hSampling == 2) ? 1 : 0;
    plane->width = seq->width >> plane->hShift;
    plane->vShift = (vSampling == 2) ? 1 : 0;
    plane->height = seq->height >> plane->vShift;
    plane->pixels = plane->width * plane->height;
    plane->hScale = 2 >> plane->hShift;
    plane->vScale = 2 >> plane->vShift;
    plane->scale = plane->hScale * plane->vScale;
    plane->cols = seq->width / (hSampling * 4);
    plane->rows = seq->height / (vSampling * 4);
    plane->stride = plane->cols + 2;
    plane->rowCount = plane->rows + 2;
    plane->_10 = 0;
    plane->_16 = 1;
    plane->_14 = (plane->_12 = plane->stride) + 1;
    plane->_18 = 0;
    plane->_24 = 4;
    plane->_20 = (plane->_1C = plane->width << 2) + 4;
}

// Reads a Huffman tree from the stream (recursively); returns the node index or leaf byte.
s16 fn_800E0904(HVQM4Tree* tree, HVQM4Reader* reader) {
    s16 value;
    s32 node;
    int bit;

    READ_BIT(reader, bit);
    if (bit) {
        node = tree->count;
        tree->count = node + 1;
        tree->left[node] = fn_800E0904(tree, reader);
        tree->right[node] = fn_800E0904(tree, reader);
        return node;
    }
    READ_BIT(reader, bit);
    value = bit ? 0x80 : 0;
    READ_BIT(reader, bit);
    value |= bit ? 0x40 : 0;
    READ_BIT(reader, bit);
    value |= bit ? 0x20 : 0;
    READ_BIT(reader, bit);
    value |= bit ? 0x10 : 0;
    READ_BIT(reader, bit);
    value |= bit ? 0x08 : 0;
    READ_BIT(reader, bit);
    value |= bit ? 0x04 : 0;
    READ_BIT(reader, bit);
    value |= bit ? 0x02 : 0;
    READ_BIT(reader, bit);
    value |= bit ? 0x01 : 0;
    {
        s16 leaf = value;

        if (lbl_803CC3F8 != 0 && value > 0x7F) {
            leaf -= 0x100;
        }
        tree->left[value] = leaf << lbl_803CC3FC;
    }
    return value;
}

// Decodes one symbol from the reader's Huffman tree.
s16 fn_800E0CC8(HVQM4Reader* reader) {
    HVQM4Tree* tree = reader->tree;
    s16 node = (s16)tree->root;

    while (node >= 0x100) {
        int bit;

        READ_BIT(reader, bit);
        if (bit) {
            node = tree->right[node];
        } else {
            node = tree->left[node];
        }
    }
    return tree->left[node];
}

// Decodes the three downsampled "flat" planes: run-length coded zeros plus Huffman values.
void fn_800E0D60(HVQM4Work* w) {
    HVQM4Reader* valueReader = &w->valueReader[0];
    HVQM4Reader* runReader = &w->runReader[0];
    u8* out = w->plane[0].data;
    s32 run = 0;
    s16 rows = w->plane[0].rows;
    s16 cols;
    s16 v;

    while (rows > 0) {
        cols = w->plane[0].cols;
        while (cols > 0) {
            if (run == 0) {
                HUFF_DECODE(valueReader, v);
                if (v == 0) {
                    HUFF_DECODE(runReader, run);
                }
                out[1] = v;
            } else {
                out[1] = 0;
                run--;
            }
            out += 2;
            cols--;
        }
        out += 4;
        rows--;
    }
    {
        u8* outU = w->plane[1].data;
        u8* outV = w->plane[2].data;
        HVQM4Reader* valueReader2 = &w->valueReader[1];
        HVQM4Reader* runReader2 = &w->runReader[1];
        s16 cols2 = w->plane[1].cols;
        s16 rows2 = w->plane[1].rows;

        run = 0;
        while (rows2 > 0) {
            cols = cols2;
            while (cols > 0) {
                if (run == 0) {
                    HUFF_DECODE(valueReader2, v);
                    if (v == 0) {
                        HUFF_DECODE(runReader2, run);
                    }
                    outU[1] = v & 0xF;
                    outV[1] = (v >> 4) & 0xF;
                } else {
                    outU[1] = 0;
                    outV[1] = 0;
                    run--;
                }
                outU += 2;
                outV += 2;
                cols--;
            }
            outU += 4;
            outV += 4;
            rows2--;
        }
    }
}

// Decodes the three DC planes: each cell is the previous row's neighbour plus a Huffman
// delta (with escape sums), zero deltas run-length coded.
void fn_800E10B4(HVQM4Work* w) {
    s32 k;
    u8* prev;
    s32 pred;
    s32 n;

    for (k = 0; k < 3; k++) {
        HVQM4Plane* plane = &w->plane[k];
        u8* dst = plane->data;
        s32 rows = plane->rows;
        s32 cols = plane->cols;
        s32 stride2 = plane->stride * 2;
        s32 run = 0;

        while (rows > 0) {
            prev = dst - stride2;
            pred = *prev;
            n = cols;

            while (n > 0) {
                s32 delta;

                if (run == 0) {
                    s16 lo = w->escapeLow;
                    s16 hi = w->escapeHigh;
                    s16 v;
                    s32 sum = 0;

                    do {
                        v = fn_800E0CC8(&w->dcReader[k]);
                        sum += v;
                    } while (hi >= v || v >= lo);
                    delta = (s16)sum;
                    if (delta == 0) {
                        run = fn_800E0CC8(&w->dcRunReader[k]);
                    }
                } else {
                    delta = 0;
                    run--;
                }
                *dst = pred + delta;
                pred = (*(prev += 2) + (u8)(pred + delta) + 1) >> 1;
                n--;
                dst += 2;
            }
            dst += 4;
            rows--;
        }
    }
}

// Fetches a blockW x blockH block of plane 0 at (x, y) into w->block (4-bit samples),
// mirroring past the right/bottom edge and zero padding beyond that.
void fn_800E11C8(HVQM4Work* w, s32 x, s32 y) {
    HVQM4Plane* plane = &w->plane[0];
    s32 stride = plane->stride;
    u8* src = plane->data + (x + y * stride) * 2;
    s32 cols = plane->cols;
    s32 rows = plane->rows;
    s32 copyW;
    s32 mirrorH;
    u8* prev;
    s32 i;
    s32 padH;
    s32 copyH;
    u8* dst;
    s32 mirrorW;
    s32 padW;
    s32 j;

    if (cols < w->blockW) {
        copyW = cols;
        mirrorW = w->blockW - cols;
        if (mirrorW > cols) {
            mirrorW = cols;
        }
        padW = w->blockW - (cols + mirrorW);
    } else {
        copyW = w->blockW;
        padW = 0;
        mirrorW = 0;
    }
    if (rows < w->blockH) {
        copyH = rows;
        mirrorH = w->blockH - rows;
        if (mirrorH > rows) {
            mirrorH = rows;
        }
        padH = w->blockH - (rows + mirrorH);
    } else {
        copyH = w->blockH;
        padH = 0;
        mirrorH = 0;
    }

    dst = w->block;
    for (j = copyH; j > 0; j--) {
        u8* s = src;

        for (i = copyW; i > 0; i--) {
            *dst++ = (*s >> 4) & 0xF;
            s += 2;
        }
        for (i = mirrorW; i > 0; i--) {
            s -= 2;
            *dst++ = (*s >> 4) & 0xF;
        }
        for (i = padW; i > 0; i--) {
            *dst++ = 0;
        }
        src += stride * 2;
    }
    prev = dst - w->blockW;
    for (j = mirrorH; j > 0; j--) {
        u8* r = prev;

        for (i = w->blockW; i > 0; i--) {
            *dst++ = *r++;
        }
        prev -= w->blockW;
    }
    for (j = padH; j > 0; j--) {
        for (i = w->blockW; i > 0; i--) {
            *dst++ = 0;
        }
    }
}

// Writes a 4x4 block from a base level and four edge samples: each pixel is the base plus a
// vertical (up/down) and a horizontal (left/right) ramp, rounded and saturated through the
// clamp table.
void fn_800E156C(u8* dst, s32 stride, u8 base, u8 up, u8 down, u8 left, u8 right) {
    s32 mid = (base + 0x80) * 8 + 4;
    s32 base2 = base * 2;
    s32 dv = up - down;
    s32 dh = left - right;
    s32 ul = up + left - base2;
    s32 ur = up + right - base2;
    s32 dr = down + right - base2;
    s32 sum = dv + dh;
    s32 diff = dv - dh;
    s32 p = mid + sum;
    s32 uml = up - left;
    s32 umr = up - right;
    s32 m = mid + diff;
    s32 dl = left + down - base2;
    s32 n = mid - diff;
    s32 dml = down - left;
    s32 q = mid - sum;
    s32 dmr = down - right;
    u8* row = dst;
    u8* tbl = lbl_80328DA0;

    row[0] = tbl[(ul + p) >> 3];
    row[1] = tbl[(uml + p) >> 3];
    row[2] = tbl[(umr + m) >> 3];
    row[3] = tbl[(ur + m) >> 3];
    row += stride;
    row[0] = tbl[(p - uml) >> 3];
    row[1] = tbl[(mid - dr) >> 3];
    row[2] = tbl[(mid - dl) >> 3];
    row[3] = tbl[(m - umr) >> 3];
    row += stride;
    row[0] = tbl[(n - dml) >> 3];
    row[1] = tbl[(mid - ur) >> 3];
    row[2] = tbl[(mid - ul) >> 3];
    row[3] = tbl[(q - dmr) >> 3];
    row += stride;
    row[0] = tbl[(dl + n) >> 3];
    row[1] = tbl[(dml + n) >> 3];
    row[2] = tbl[(dmr + q) >> 3];
    row[3] = tbl[(dr + q) >> 3];
}

// Decodes one 4x4 motion-compensated block: reads a 16-bit block code, fetches the 16
// reference pixels it addresses into `out`, and returns the scaled residual weight.
// One pixel of a 4x4 motion block: store it and widen the block's min / max.
#define MINMAX_PIX(n, val)           \
    if ((out[n] = (val)) > max) {    \
        max = out[n];                \
    }                                \
    if (out[n] < min) {              \
        min = out[n];                \
    }

s32 fn_800E1708(HVQM4Work* w, u8* out, s32* acc, s32 base, s32 stride, s32 k) {
    u16 code;
    u8* src;
    s32 colStep;
    s32 rowStep;
    u8 min;
    u8 max;
    s16 v;

    code = *w->stream[k].ptr++ << 8;
    code |= *w->stream[k].ptr++;
    if (w->landscape != 0) {
        src = (u8*)(base + ((code >> 6) & 0x1F) * stride + (code & 0x3F));
        colStep = 1 << ((code >> 11) & 1);
        rowStep = stride << ((code >> 12) & 1);
    } else {
        src = (u8*)(base + (code & 0x3F) * stride + ((code >> 6) & 0x1F));
        colStep = 1 << ((code >> 12) & 1);
        rowStep = stride << ((code >> 11) & 1);
    }
    {
        u8* p;

        max = min = out[0] = *src;
        p = src + colStep;
        MINMAX_PIX(1, *p)
        p += colStep;
        MINMAX_PIX(2, *p)
        p += colStep;
        MINMAX_PIX(3, *p)
        src += rowStep;
        MINMAX_PIX(4, *src)
        p = src + colStep;
        MINMAX_PIX(5, *p)
        p += colStep;
        MINMAX_PIX(6, *p)
        p += colStep;
        MINMAX_PIX(7, *p)
        src += rowStep;
        MINMAX_PIX(8, *src)
        p = src + colStep;
        MINMAX_PIX(9, *p)
        p += colStep;
        MINMAX_PIX(10, *p)
        p += colStep;
        MINMAX_PIX(11, *p)
        src += rowStep;
        MINMAX_PIX(12, *src)
        p = src + colStep;
        MINMAX_PIX(13, *p)
        p += colStep;
        MINMAX_PIX(14, *p)
        p += colStep;
        MINMAX_PIX(15, *p)
    }
    HUFF_DECODE((&w->weightReader[k]), v);
    *acc += v;
    if (code & 0x8000) {
        return (*acc + ((code >> 13) & 3)) * -lbl_80328FA0[max - min];
    }
    return (*acc + ((code >> 13) & 3)) * lbl_80328FA0[max - min];
}

// Chroma variant of fn_800E1BB4: the reference samples are the high nibble of each byte.
s32 fn_800E1BB4(HVQM4Work* w, u8* out, s32* acc, s32 base, s32 stride, s32 k) {
    u16 code;
    u8* src;
    s32 colStep;
    s32 rowStep;
    u8 min;
    u8 max;
    s16 v;

    code = *w->stream[k].ptr++ << 8;
    code |= *w->stream[k].ptr++;
    if (w->landscape != 0) {
        src = (u8*)(base + ((code >> 6) & 0x1F) * stride + (code & 0x3F));
        colStep = 1 << ((code >> 11) & 1);
        rowStep = stride << ((code >> 12) & 1);
    } else {
        src = (u8*)(base + (code & 0x3F) * stride + ((code >> 6) & 0x1F));
        colStep = 1 << ((code >> 12) & 1);
        rowStep = stride << ((code >> 11) & 1);
    }
    {
        u8* p;

        max = min = out[0] = (*src >> 4) & 0xF;
        p = src + colStep;
        MINMAX_PIX(1, (*p >> 4) & 0xF)
        p += colStep;
        MINMAX_PIX(2, (*p >> 4) & 0xF)
        p += colStep;
        MINMAX_PIX(3, (*p >> 4) & 0xF)
        src += rowStep;
        MINMAX_PIX(4, (*src >> 4) & 0xF)
        p = src + colStep;
        MINMAX_PIX(5, (*p >> 4) & 0xF)
        p += colStep;
        MINMAX_PIX(6, (*p >> 4) & 0xF)
        p += colStep;
        MINMAX_PIX(7, (*p >> 4) & 0xF)
        src += rowStep;
        MINMAX_PIX(8, (*src >> 4) & 0xF)
        p = src + colStep;
        MINMAX_PIX(9, (*p >> 4) & 0xF)
        p += colStep;
        MINMAX_PIX(10, (*p >> 4) & 0xF)
        p += colStep;
        MINMAX_PIX(11, (*p >> 4) & 0xF)
        src += rowStep;
        MINMAX_PIX(12, (*src >> 4) & 0xF)
        p = src + colStep;
        MINMAX_PIX(13, (*p >> 4) & 0xF)
        p += colStep;
        MINMAX_PIX(14, (*p >> 4) & 0xF)
        p += colStep;
        MINMAX_PIX(15, (*p >> 4) & 0xF)
    }
    HUFF_DECODE((&w->weightReader[k]), v);
    *acc += v;
    if (code & 0x8000) {
        return (*acc + ((code >> 13) & 3)) * -lbl_80328FA0[max - min];
    }
    return (*acc + ((code >> 13) & 3)) * lbl_80328FA0[max - min];
}

// Accumulates `count` weighted 4x4 blocks (luma) into out[16]; returns the sum / 16.
s32 fn_800E20A0(HVQM4Work* w, s32* out, u8 count, s32 base, s32 stride, s32 k) {
    s32 weight;
    u32 i;
    u8 block[16];
    s32 acc = 0;

    out[0] = out[1] = out[2] = out[3] = out[4] = out[5] = out[6] = out[7] = out[8] = out[9] = out[10] = out[11] =
        out[12] = out[13] = out[14] = out[15] = 0;
    while (count-- != 0) {
        weight = fn_800E1708(w, block, &acc, base, stride, k);

        for (i = 0; i < 16; i++) {
            out[i] += weight * block[i];
        }
    }
    return (out[0] + out[1] + out[2] + out[3] + out[4] + out[5] + out[6] + out[7] + out[8] + out[9] + out[10] +
            out[11] + out[12] + out[13] + out[14] + out[15]) >> 4;
}

// Accumulates `count` weighted 4x4 blocks (chroma) into out[16]; returns the sum / 16.
s32 fn_800E2310(HVQM4Work* w, s32* out, u8 count, s32 base, s32 stride, s32 k) {
    s32 acc = 0;
    u8 block[16];
    u32 i;

    out[0] = out[1] = out[2] = out[3] = out[4] = out[5] = out[6] = out[7] = out[8] = out[9] = out[10] = out[11] =
        out[12] = out[13] = out[14] = out[15] = 0;
    while (count-- != 0) {
        s32 weight = fn_800E1BB4(w, block, &acc, base, stride, k);

        for (i = 0; i < 16; i++) {
            out[i] += weight * block[i];
        }
    }
    return (out[0] + out[1] + out[2] + out[3] + out[4] + out[5] + out[6] + out[7] + out[8] + out[9] + out[10] +
            out[11] + out[12] + out[13] + out[14] + out[15]) >> 4;
}

// Reconstructs a 4x4 luma block: mode 6 copies raw bytes from the stream, otherwise the
// weighted block sums are rescaled around `base` and saturated through the clamp table.
void fn_800E2580(HVQM4Work* w, u8* dst, s32 stride, u8 base, u8 mode, s32 k) {
    s32 sums[16];
    u8* tbl = lbl_80328DA0;

    if (mode == 6) {
        u8** cursor = &w->stream[k].ptr;
        u8* d = dst + stride;

        dst[0] = *(*cursor)++;
        dst[1] = *(*cursor)++;
        dst[2] = *(*cursor)++;
        dst[3] = *(*cursor)++;
        d[0] = *(*cursor)++;
        d[1] = *(*cursor)++;
        d[2] = *(*cursor)++;
        d[3] = *(*cursor)++;
        d += stride;
        d[0] = *(*cursor)++;
        d[1] = *(*cursor)++;
        d[2] = *(*cursor)++;
        d[3] = *(*cursor)++;
        d += stride;
        d[0] = *(*cursor)++;
        d[1] = *(*cursor)++;
        d[2] = *(*cursor)++;
        d[3] = *(*cursor)++;
    } else {
        u8 shift = w->shift;
        s32 bias = fn_800E20A0(w, sums, mode, (s32)w->block, w->blockW, k);

        bias = ((base + 0x80) << shift) - bias;
        dst[0] = tbl[(sums[0] + bias) >> shift];
        dst[1] = tbl[(sums[1] + bias) >> shift];
        dst[2] = tbl[(sums[2] + bias) >> shift];
        dst[3] = tbl[(sums[3] + bias) >> shift];
        dst += stride;
        dst[0] = tbl[(sums[4] + bias) >> shift];
        dst[1] = tbl[(sums[5] + bias) >> shift];
        dst[2] = tbl[(sums[6] + bias) >> shift];
        dst[3] = tbl[(sums[7] + bias) >> shift];
        dst += stride;
        dst[0] = tbl[(sums[8] + bias) >> shift];
        dst[1] = tbl[(sums[9] + bias) >> shift];
        dst[2] = tbl[(sums[10] + bias) >> shift];
        dst[3] = tbl[(sums[11] + bias) >> shift];
        dst += stride;
        dst[0] = tbl[(sums[12] + bias) >> shift];
        dst[1] = tbl[(sums[13] + bias) >> shift];
        dst[2] = tbl[(sums[14] + bias) >> shift];
        dst[3] = tbl[(sums[15] + bias) >> shift];
    }
}

// Reconstructs one 4x4 block of a plane according to its mode code.
void fn_800E2898(HVQM4Work* w, u8* dst, s32 stride, HVQM4BlockCtx* ctx) {
    u8 base;

    if (ctx->mode == 0) {
        u8* upper = ctx->upper;
        u8 a;
        u8 b;
        u8 c;

        base = ctx->base;
        a = ((upper[1] & 0x77) != 0) ? base : upper[0];
        b = ((ctx->lower[1] & 0x77) != 0) ? base : ctx->lower[0];
        c = ((ctx->nextMode & 0x77) != 0) ? base : ctx->nextBase;
        fn_800E156C(dst, stride, base, a, b, ctx->last, c);
        ctx->last = base;
    } else if (ctx->mode == 8) {
        u8 fill = ctx->base;
        u8* row = dst + stride;

        dst[3] = fill;
        dst[2] = fill;
        dst[1] = fill;
        dst[0] = fill;
        row[3] = fill;
        row[2] = fill;
        row[1] = fill;
        row[0] = fill;
        row += stride;
        row[3] = fill;
        row[2] = fill;
        row[1] = fill;
        row[0] = fill;
        row += stride;
        row[3] = fill;
        row[2] = fill;
        row[1] = fill;
        row[0] = fill;
        ctx->last = fill;
    } else {
        fn_800E2580(w, dst, stride, ctx->base, ctx->mode, ctx->k);
        ctx->last = ctx->nextBase;
    }
    ctx->upper += 2;
    ctx->lower += 2;
}

// Decodes one row of blocks.
void fn_800E29DC(HVQM4Work* w, u8* dst, s32 stride, HVQM4BlockCtx* ctx, s32 count) {
    s32 n = count - 1;

    *(u16*)&ctx->nextBase = *(u16*)ctx->code;
    ctx->last = *ctx->code;
    while (n > 0) {
        *(u16*)&ctx->base = *(u16*)&ctx->nextBase;
        *(u16*)&ctx->nextBase = *(u16*)(ctx->code += 2);
        fn_800E2898(w, dst, stride, ctx);
        dst += 4;
        n--;
    }
    *(u16*)&ctx->base = *(u16*)&ctx->nextBase;
    ctx->code += 6;
    fn_800E2898(w, dst, stride, ctx);
    ctx->upper += 4;
    ctx->lower += 4;
}

// Decodes a whole plane of blocks into `dst`.
void fn_800E2AB0(HVQM4Work* w, s32 index, u8* dst) {
    HVQM4Plane* plane = &w->plane[index];
    s32 cols = plane->cols;
    s32 stride = plane->width;
    s32 step = stride << 2;
    HVQM4BlockCtx ctx;
    s32 rows;

    ctx.k = index;
    ctx.lower = (ctx.code = ctx.upper = plane->data) + plane->stride * 2;
    fn_800E29DC(w, dst, stride, &ctx, cols);
    dst += step;
    ctx.upper = plane->data;
    for (rows = plane->rows - 2; rows > 0; rows--) {
        fn_800E29DC(w, dst, stride, &ctx, cols);
        dst += step;
    }
    ctx.lower = ctx.code;
    fn_800E29DC(w, dst, stride, &ctx, cols);
}

// Sets up the three per-plane cursors.
void fn_800E2B8C(HVQM4Work* w, HVQM4PlaneCursor* cursor, u8* outY, u8* outU, u8* outV) {
    s32 i;

    for (i = 0; i < 3; i++) {
        HVQM4Plane* plane = &w->plane[i];

        cursor->run = 0;
        cursor->dc = 0x7F;
        cursor->outY = outY;
        cursor->outU = outU;
        cursor->outV = outV;
        cursor->data2 = cursor->data = plane->data;
        cursor->blockStep = 8 >> plane->hShift;
        cursor->rowStep = (8 >> plane->vShift) * plane->width;
        cursor->hScale = plane->hScale;
        cursor->vStride = plane->stride * plane->vScale;
        cursor++;
        outY += plane->pixels;
        outU += plane->pixels;
        outV += plane->pixels;
    }
}

// Half-pel motion compensation of a 4x4 block: copy, horizontal, vertical or bilinear average.
void fn_800E2C18(u8* dst, s32 dstStride, u8* src, s32 srcStride, s32 xFrac, s32 yFrac) {
    u8* s0;
    u8* s1;
    u8* d;

    if (xFrac == 0 && yFrac == 0) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        s0 = src + srcStride;
        d = dst + dstStride;
        d[0] = s0[0];
        d[1] = s0[1];
        d[2] = s0[2];
        d[3] = s0[3];
        s0 += srcStride;
        d += dstStride;
        d[0] = s0[0];
        d[1] = s0[1];
        d[2] = s0[2];
        d[3] = s0[3];
        s0 += srcStride;
        d += dstStride;
        d[0] = s0[0];
        d[1] = s0[1];
        d[2] = s0[2];
        d[3] = s0[3];
    } else if (xFrac != 0 && yFrac == 0) {
        dst[0] = (src[0] + src[1] + 1) >> 1;
        dst[1] = (src[1] + src[2] + 1) >> 1;
        dst[2] = (src[2] + src[3] + 1) >> 1;
        dst[3] = (src[3] + src[4] + 1) >> 1;
        s0 = src + srcStride;
        d = dst + dstStride;
        d[0] = (s0[0] + s0[1] + 1) >> 1;
        d[1] = (s0[1] + s0[2] + 1) >> 1;
        d[2] = (s0[2] + s0[3] + 1) >> 1;
        d[3] = (s0[3] + s0[4] + 1) >> 1;
        s0 += srcStride;
        d += dstStride;
        d[0] = (s0[0] + s0[1] + 1) >> 1;
        d[1] = (s0[1] + s0[2] + 1) >> 1;
        d[2] = (s0[2] + s0[3] + 1) >> 1;
        d[3] = (s0[3] + s0[4] + 1) >> 1;
        s0 += srcStride;
        d += dstStride;
        d[0] = (s0[0] + s0[1] + 1) >> 1;
        d[1] = (s0[1] + s0[2] + 1) >> 1;
        d[2] = (s0[2] + s0[3] + 1) >> 1;
        d[3] = (s0[3] + s0[4] + 1) >> 1;
    } else if (xFrac == 0 && yFrac != 0) {
        s1 = src + srcStride;
        dst[0] = (src[0] + s1[0] + 1) >> 1;
        dst[1] = (src[1] + s1[1] + 1) >> 1;
        dst[2] = (src[2] + s1[2] + 1) >> 1;
        dst[3] = (src[3] + s1[3] + 1) >> 1;
        s0 = src + srcStride;
        s1 = s0 + srcStride;
        d = dst + dstStride;
        d[0] = (s0[0] + s1[0] + 1) >> 1;
        d[1] = (s0[1] + s1[1] + 1) >> 1;
        d[2] = (s0[2] + s1[2] + 1) >> 1;
        d[3] = (s0[3] + s1[3] + 1) >> 1;
        s0 += srcStride;
        s1 += srcStride;
        d += dstStride;
        d[0] = (s0[0] + s1[0] + 1) >> 1;
        d[1] = (s0[1] + s1[1] + 1) >> 1;
        d[2] = (s0[2] + s1[2] + 1) >> 1;
        d[3] = (s0[3] + s1[3] + 1) >> 1;
        s0 += srcStride;
        s1 += srcStride;
        d += dstStride;
        d[0] = (s0[0] + s1[0] + 1) >> 1;
        d[1] = (s0[1] + s1[1] + 1) >> 1;
        d[2] = (s0[2] + s1[2] + 1) >> 1;
        d[3] = (s0[3] + s1[3] + 1) >> 1;
    } else if (xFrac != 0 && yFrac != 0) {
        s1 = src + srcStride;
        dst[0] = (src[0] + src[1] + s1[0] + s1[1] + 2) >> 2;
        dst[1] = (src[1] + src[2] + s1[1] + s1[2] + 2) >> 2;
        dst[2] = (src[2] + src[3] + s1[2] + s1[3] + 2) >> 2;
        dst[3] = (src[3] + src[4] + s1[3] + s1[4] + 2) >> 2;
        s0 = src + srcStride;
        s1 = s0 + srcStride;
        d = dst + dstStride;
        d[0] = (s0[0] + s0[1] + s1[0] + s1[1] + 2) >> 2;
        d[1] = (s0[1] + s0[2] + s1[1] + s1[2] + 2) >> 2;
        d[2] = (s0[2] + s0[3] + s1[2] + s1[3] + 2) >> 2;
        d[3] = (s0[3] + s0[4] + s1[3] + s1[4] + 2) >> 2;
        s0 += srcStride;
        s1 += srcStride;
        d += dstStride;
        d[0] = (s0[0] + s0[1] + s1[0] + s1[1] + 2) >> 2;
        d[1] = (s0[1] + s0[2] + s1[1] + s1[2] + 2) >> 2;
        d[2] = (s0[2] + s0[3] + s1[2] + s1[3] + 2) >> 2;
        d[3] = (s0[3] + s0[4] + s1[3] + s1[4] + 2) >> 2;
        s0 += srcStride;
        s1 += srcStride;
        d += dstStride;
        d[0] = (s0[0] + s0[1] + s1[0] + s1[1] + 2) >> 2;
        d[1] = (s0[1] + s0[2] + s1[1] + s1[2] + 2) >> 2;
        d[2] = (s0[2] + s0[3] + s1[2] + s1[3] + 2) >> 2;
        d[3] = (s0[3] + s0[4] + s1[3] + s1[4] + 2) >> 2;
    }
}

// Motion-compensates the blocks of one macroblock position (x, y) in all three planes.
void fn_800E32E8(HVQM4Work* w, HVQM4PlaneCursor* cursor, s32 x, s32 y) {
    s32 i;

    for (i = 0; i < 3; i++) {
        HVQM4Plane* plane = &w->plane[i];
        s32* offset = &plane->_18;
        u8* src = cursor->ref + ((x >> (plane->hShift + 1)) + (y >> (plane->vShift + 1)) * plane->width);
        u8 scale = plane->scale;
        s32 j;

        for (j = 0; j < scale; j++) {
            s32 off = *offset++;

            fn_800E2C18(cursor->dstBuf + off, plane->width, src + off, plane->width, x & 1, y & 1);
        }
        cursor++;
    }
}

// Reads the per-block mode tags of one picture type: mode 1 tags every block with a constant,
// otherwise the tags come from run-length coded Huffman streams (luma, then packed chroma).
void fn_800E33AC(HVQM4Work* w, HVQM4PlaneCursor* cursor, s32 mode, s32 flag) {
    u8 tag = (flag << 5) | (mode << 4);
    s32 j;
    s32 i;

    if (mode == 1) {
        for (i = 0; i < 3; i++) {
            HVQM4Plane* plane = &w->plane[i];
            u8* data = cursor[i].data;
            u16* index = &plane->_10;
            s32 scale = plane->scale;

            for (j = 0; j < scale; j++) {
                data[*index++ * 2 + 1] = tag;
            }
        }
    } else {
        HVQM4Reader* valueReader = &w->valueReader[0];
        HVQM4Reader* runReader = &w->runReader[0];
        u8* data = cursor[0].data;
        u16* index = &w->plane[0]._10;
        s16 v;
        s32 scale = w->plane[0].scale;

        for (j = 0; j < scale; j++) {
            s32 idx = *index++;

            if (cursor[0].run == 0) {
                HUFF_DECODE(valueReader, v);
                if (v == 0) {
                    data[idx * 2 + 1] = tag;
                    HUFF_DECODE(runReader, cursor[0].run);
                } else {
                    data[idx * 2 + 1] = tag | v;
                }
            } else {
                data[idx * 2 + 1] = tag;
                cursor[0].run--;
            }
        }
        {
            HVQM4Plane* plane1 = &w->plane[1];
            HVQM4Reader* valueReader2 = &w->valueReader[1];
            HVQM4Reader* runReader2 = &w->runReader[1];
            u8* dataU = cursor[1].data;
            u8* dataV = cursor[2].data;
            u16* index2 = &plane1->_10;
            s32 scale2 = plane1->scale;

            for (j = 0; j < scale2; j++) {
                s32 idx = *index2++;

                if (cursor[1].run == 0) {
                    HUFF_DECODE(valueReader2, v);
                    if (v == 0) {
                        dataU[idx * 2 + 1] = tag;
                        dataV[idx * 2 + 1] = tag;
                        HUFF_DECODE(runReader2, cursor[1].run);
                    } else {
                        dataU[idx * 2 + 1] = tag | (v & 0xF);
                        dataV[idx * 2 + 1] = tag | ((v >> 4) & 0xF);
                    }
                } else {
                    dataU[idx * 2 + 1] = tag;
                    dataV[idx * 2 + 1] = tag;
                    cursor[1].run--;
                }
            }
        }
    }
}

// Reconstructs a predicted 4x4 luma block: motion-compensated reference plus two Huffman-coded
// corrections (a DC offset and a contrast-scaled pattern from the weighted neighbour sum).
void fn_800E3860(HVQM4Work* w, u8* dst, u8* ref, s32 stride, s32 count, s32 base, s32 blockStride,
                 s32 k, s32 xFrac, s32 yFrac) {
    s32 acc[16];
    u8 pred[16];
    s32 diff[16];
    HVQM4Reader* reader;
    u8* tbl = lbl_80328DA0;
    s32 weighted;
    s32 mean;
    s32 max;
    s32 min;
    s32 dc;
    s32 contrast;
    u8 shift;
    u32 i;

    weighted = fn_800E2310(w, acc, count - 1, base, blockStride, k);
    fn_800E2C18(pred, 4, ref, stride, xFrac, yFrac);
    mean = (pred[0] + pred[1] + pred[2] + pred[3] + pred[4] + pred[5] + pred[6] + pred[7] + pred[8] + pred[9] +
            pred[10] + pred[11] + pred[12] + pred[13] + pred[14] + pred[15] + 8) >> 4;
    min = max = diff[0] = pred[0] - mean;
    if ((diff[1] = pred[1] - mean) < min) {
        min = diff[1];
    }
    if (diff[1] > max) {
        max = diff[1];
    }
    if ((diff[2] = pred[2] - mean) < min) {
        min = diff[2];
    }
    if (diff[2] > max) {
        max = diff[2];
    }
    if ((diff[3] = pred[3] - mean) < min) {
        min = diff[3];
    }
    if (diff[3] > max) {
        max = diff[3];
    }
    if ((diff[4] = pred[4] - mean) < min) {
        min = diff[4];
    }
    if (diff[4] > max) {
        max = diff[4];
    }
    if ((diff[5] = pred[5] - mean) < min) {
        min = diff[5];
    }
    if (diff[5] > max) {
        max = diff[5];
    }
    if ((diff[6] = pred[6] - mean) < min) {
        min = diff[6];
    }
    if (diff[6] > max) {
        max = diff[6];
    }
    if ((diff[7] = pred[7] - mean) < min) {
        min = diff[7];
    }
    if (diff[7] > max) {
        max = diff[7];
    }
    if ((diff[8] = pred[8] - mean) < min) {
        min = diff[8];
    }
    if (diff[8] > max) {
        max = diff[8];
    }
    if ((diff[9] = pred[9] - mean) < min) {
        min = diff[9];
    }
    if (diff[9] > max) {
        max = diff[9];
    }
    if ((diff[10] = pred[10] - mean) < min) {
        min = diff[10];
    }
    if (diff[10] > max) {
        max = diff[10];
    }
    if ((diff[11] = pred[11] - mean) < min) {
        min = diff[11];
    }
    if (diff[11] > max) {
        max = diff[11];
    }
    if ((diff[12] = pred[12] - mean) < min) {
        min = diff[12];
    }
    if (diff[12] > max) {
        max = diff[12];
    }
    if ((diff[13] = pred[13] - mean) < min) {
        min = diff[13];
    }
    if (diff[13] > max) {
        max = diff[13];
    }
    if ((diff[14] = pred[14] - mean) < min) {
        min = diff[14];
    }
    if (diff[14] > max) {
        max = diff[14];
    }
    if ((diff[15] = pred[15] - mean) < min) {
        min = diff[15];
    }
    if (diff[15] > max) {
        max = diff[15];
    }
    reader = &w->dcReader[k];
    shift = w->shift;
    {
        s16 lo = w->escapeLow;
        s16 hi = w->escapeHigh;
        s16 v;
        s32 sum = 0;

        do {
            v = fn_800E0CC8(reader);
            sum += v;
        } while (hi >= v || v >= lo);
        dc = ((sum >> w->shift2) << shift) - weighted;
    }
    {
        s16 lo = w->escapeLow;
        s16 hi = w->escapeHigh;
        s16 v;
        s32 sum = 0;

        do {
            v = fn_800E0CC8(reader);
            sum += v;
        } while (hi >= v || v >= lo);
        contrast = ((s32*)(tbl + 0x240))[max - min] * (sum >> w->shift2);
    }
    for (i = 0; i < 16; i++) {
        acc[i] = dc + contrast * diff[i] + acc[i];
    }
    for (i = 0; i < 16; i += 4) {
        dst[0] = tbl[pred[i] + (acc[i] >> shift) + 0x80];
        dst[1] = tbl[pred[i + 1] + (acc[i + 1] >> shift) + 0x80];
        dst[2] = tbl[pred[i + 2] + (acc[i + 2] >> shift) + 0x80];
        dst[3] = tbl[pred[i + 3] + (acc[i + 3] >> shift) + 0x80];
        dst += stride;
    }
}

// Copies a raw 4x4 block from the byte stream.
static inline void copyRaw(u8* dst, s32 stride, u8** stream) {
    u8* row;

    dst[0] = *(*stream)++;
    dst[1] = *(*stream)++;
    dst[2] = *(*stream)++;
    dst[3] = *(*stream)++;
    row = dst + stride;
    row[0] = *(*stream)++;
    row[1] = *(*stream)++;
    row[2] = *(*stream)++;
    row[3] = *(*stream)++;
    row += stride;
    row[0] = *(*stream)++;
    row[1] = *(*stream)++;
    row[2] = *(*stream)++;
    row[3] = *(*stream)++;
    row += stride;
    row[0] = *(*stream)++;
    row[1] = *(*stream)++;
    row[2] = *(*stream)++;
    row[3] = *(*stream)++;
}

// Predicted-picture block decode: for each block of the macroblock at (x, y) either copy raw
// bytes (mode 6), motion-compensate (mode 0) or run the full residual path (fn_800E3860).
void fn_800E3E3C(HVQM4Work* w, HVQM4PlaneCursor* cursor, s32 x, s32 y) {
    u8* lumaBase = cursor[0].ref + (x >> 1) + (((y >> 1) - 0x10) * w->plane[0].width - 0x20);
    s32 i;

    for (i = 0; i < 3; i++) {
        HVQM4Plane* plane = &w->plane[i];
        u16* index = &plane->_10;
        s32* offset = &plane->_18;
        u8* src = cursor->ref + ((x >> (plane->hShift + 1)) + (y >> (plane->vShift + 1)) * plane->width);
        u8 scale = plane->scale;
        u8** stream = &w->stream[i].ptr;
        s32 j;

        for (j = 0; j < scale; j++) {
            s32 idx = *index++;
            s32 off = *offset++;
            u8* dst = cursor->dstBuf + off;
            u8 mode = cursor->data[idx * 2 + 1] & 0xF;

            if (mode == 6) {
                copyRaw(dst, plane->width, stream);
            } else if (mode == 0) {
                fn_800E2C18(dst, plane->width, src + off, plane->width, x & 1, y & 1);
            } else {
                fn_800E3860(w, dst, src + off, plane->width, mode, (s32)lumaBase, w->plane[0].width, i, x & 1, y & 1);
            }
        }
        cursor++;
    }
}

// Reconstructs the intra blocks of every plane from their codes.
void fn_800E40E4(HVQM4Work* w, HVQM4PlaneCursor* cursor) {
    s32 i;

    for (i = 0; i < 3; i++) {
        HVQM4Plane* plane = &w->plane[i];
        u8* data = cursor->data;
        s32 width = plane->width;
        s32 stride = plane->stride;
        u8 scale = plane->scale;
        u16* index = &plane->_10;
        s32* offset = &plane->_18;
        s32 j;

        for (j = 0; j < scale; j++) {
            s32 idx = *index++;
            u8* code = data + idx * 2;
            u8 base = code[0];
            u8* dst = cursor->dstBuf + *offset++;
            u8 mode = code[1] & 0xF;

            if (mode == 0) {
                u8* up = data + (idx - stride) * 2;
                u8 upV = ((up[1] & 0x77) != 0) ? base : up[0];
                u8 leftV = ((code[-1] & 0x77) != 0) ? base : code[-2];
                u8 rightV = ((code[3] & 0x77) != 0) ? base : code[2];
                u8* down = data + (idx + stride) * 2;
                u8 downV = ((down[1] & 0x77) != 0) ? base : down[0];

                fn_800E156C(dst, width, base, upV, downV, leftV, rightV);
            } else {
                fn_800E2580(w, dst, width, base, mode, i);
            }
        }
        cursor++;
    }
}

// Decodes an intra picture: walks the macroblocks, decoding block tags (per-run mode changes)
// and the DC values of the three planes.
void fn_800E423C(HVQM4Seq* seq, HVQM4PlaneCursor* cursor) {
    HVQM4Work* w = seq->work;
    const s32* transitions;
    s32 modeRun;
    s32 stateRun;
    s32 state;
    s32 tagFlag;
    s32 row;
    s32 col;
    s32 bit;
    s16 v;
    s32 i;
    s32 j;

    if (w->tagReader[0].ptr != NULL) {
        READ_BIT(&w->tagReader[0], bit);
        tagFlag = bit ? 1 : 0;
        modeRun = 0;
        do {
            v = fn_800E0CC8(&w->tagReader[0]);
            modeRun += v;
        } while (v >= 0xFF);
    }
    if (w->tagReader[1].ptr != NULL) {
        s32 hi;
        s32 lo;

        READ_BIT(&w->tagReader[1], bit);
        hi = bit ? 2 : 0;
        READ_BIT(&w->tagReader[1], bit);
        if (bit) {
            lo = 1;
        } else {
            lo = 0;
        }
        state = hi | lo;
        stateRun = 0;
        do {
            v = fn_800E0CC8(&w->tagReader[1]);
            stateRun += v;
        } while (v >= 0xFF);
    }
    transitions = lbl_800E82D8;
    for (row = 0; row < seq->height; row += 8) {
        for (i = 0; i < 3; i++) {
            HVQM4PlaneCursor* c = &cursor[i];

            c->dstBuf = c->outY;
        }
        for (col = 0; col < seq->width; col += 8) {
            if (stateRun == 0) {
                READ_BIT(&w->tagReader[1], bit);
                state = transitions[(bit ? 1 : 0) * 3 + state];
                stateRun = 0;
                do {
                    v = fn_800E0CC8(&w->tagReader[1]);
                    stateRun += v;
                } while (v >= 0xFF);
            }
            stateRun--;
            if (state == 0) {
                for (i = 0; i < 3; i++) {
                    HVQM4PlaneCursor* c = &cursor[i];
                    HVQM4Plane* plane = &w->plane[i];
                    HVQM4Reader* reader = &w->dcReader[i];
                    u16* index = &plane->_10;
                    s32 scale = plane->scale;

                    for (j = 0; j < scale; j++) {
                        s32 idx = *index++;
                        s32 sum = 0;
                        s16 high = w->escapeHigh;
                        s16 low = w->escapeLow;

                        do {
                            v = fn_800E0CC8(reader);
                            sum += v;
                        } while (high >= v || v >= low);
                        c->data[idx * 2] = c->dc += sum;
                    }
                }
                fn_800E33AC(w, cursor, 0, state);
            } else {
                cursor[0].dc = 0x7F;
                cursor[1].dc = 0x7F;
                cursor[2].dc = 0x7F;
                if (modeRun == 0) {
                    tagFlag ^= 1;
                    modeRun = 0;
                    do {
                        v = fn_800E0CC8(&w->tagReader[0]);
                        modeRun += v;
                    } while (v >= 0xFF);
                }
                modeRun--;
                fn_800E33AC(w, cursor, tagFlag, state);
            }
            for (i = 0; i < 3; i++) {
                HVQM4PlaneCursor* c = &cursor[i];

                c->dstBuf += c->blockStep;
                c->data += c->hScale * 2;
            }
        }
        for (i = 0; i < 3; i++) {
            HVQM4PlaneCursor* c = &cursor[i];

            c->outY += c->rowStep;
            c->data = c->data2 += c->vStride * 2;
        }
    }
}

// Reads one motion-vector component delta (Huffman value plus extra low bits) and wraps it.
#define READ_MV(reader, shiftBits, out)                                    \
    do {                                                                    \
        s32 _range = 1 << ((shiftBits) + 5);                                \
        s32 _acc = 0;                                                       \
        s16 _h;                                                             \
        s32 _k;                                                             \
        s32 _val;                                                           \
        _h = fn_800E0CC8(reader);                                           \
        _val = _h << (shiftBits);                                           \
        for (_k = (shiftBits) - 1; _k >= 0; _k--) {                         \
            int _bit;                                                       \
            READ_BIT(reader, _bit);                                         \
            _val += (_bit ? 1 : 0) << _k;                                   \
        }                                                                   \
        _acc += _val;                                                       \
        if (_acc >= _range) {                                               \
            _acc -= _range * 2;                                             \
        } else if (_acc < -_range) {                                        \
            _acc += _range * 2;                                             \
        }                                                                   \
        (out) = _acc;                                                       \
    } while (0)

// Decodes a predicted picture into the three planes starting at outY / outU / outV.
void fn_800E46D4(HVQM4Seq* seq, u8* outY, u8* outU, u8* outV) {
    HVQM4PlaneCursor cursor[3];
    HVQM4Work* w = seq->work;
    s32 refSet = -1;
    s32 y = 0;
    s32 x;
    s32 i;

    fn_800E2B8C(w, cursor, outY, outU, outV);
    fn_800E423C(seq, cursor);
    cursor[0].outY = outY;
    cursor[0].data = w->plane[0].data;
    cursor[0].data2 = w->plane[0].data;
    cursor[1].outY = outY + w->plane[0].pixels;
    cursor[1].data = w->plane[1].data;
    cursor[1].data2 = w->plane[1].data;
    cursor[2].outY = cursor[1].outY + w->plane[1].pixels;
    cursor[2].data = w->plane[2].data;
    cursor[2].data2 = w->plane[2].data;
    while (y < seq->height) {
        x = 0;
        cursor[0].dstBuf = cursor[0].outY;
        cursor[1].dstBuf = cursor[1].outY;
        cursor[2].dstBuf = cursor[2].outY;
        while (x < seq->width) {
            u8 tag = cursor[0].data[1];
            s32 refSel = (tag >> 5) & 3;

            if (refSel == 0) {
                fn_800E40E4(w, cursor);
            } else {
                s32 mvx = 0;
                s32 mvy = 0;
                s32 which = refSel - 1;

                if (which != refSet) {
                    refSet = which;
                    if (which == 0) {
                        cursor[0].ref = cursor[0].outU;
                        cursor[1].ref = cursor[1].outU;
                        cursor[2].ref = cursor[2].outU;
                    } else {
                        cursor[0].ref = cursor[0].outV;
                        cursor[1].ref = cursor[1].outV;
                        cursor[2].ref = cursor[2].outV;
                    }
                }
                READ_MV((&w->mvReader[0]), w->mvShiftX[refSet], mvx);
                READ_MV((&w->mvReader[1]), w->mvShiftY[refSet], mvy);
                if (((tag >> 4) & 1) == 0) {
                    fn_800E3E3C(w, cursor, x * 2 + mvx, y * 2 + mvy);
                } else {
                    fn_800E32E8(w, cursor, x * 2 + mvx, y * 2 + mvy);
                }
            }
            for (i = 0; i < 3; i++) {
                cursor[i].dstBuf += cursor[i].blockStep;
                cursor[i].data += cursor[i].hScale * 2;
            }
            x += 8;
        }
        for (i = 0; i < 3; i++) {
            cursor[i].outY += cursor[i].rowStep;
            cursor[i].data2 += cursor[i].vStride * 2;
            cursor[i].data = cursor[i].data2;
        }
        y += 8;
    }
}

// HVQM4InitDecoder: builds the global lookup tables.
void fn_800E4AC8(void) {
    fn_800E0488();
}

// HVQM4InitSeqObj: reads width, height and sampling factors from the 6-byte stream header.
void fn_800E4AE8(HVQM4Seq* seq, u8* header) {
    seq->width = (header[0] << 8) | header[1];
    seq->height = (header[2] << 8) | header[3];
    seq->hSampling = header[4];
    seq->vSampling = header[5];
}

// HVQM4BuffSize: bytes of work buffer the sequence needs.
u32 fn_800E4B1C(HVQM4Seq* seq) {
    s32 w4;
    s32 h4;
    s32 cw;
    s32 ch;

    w4 = seq->width / 4;
    cw = (seq->hSampling == 2) ? w4 >> 1 : w4;
    h4 = seq->height / 4;
    ch = (seq->vSampling == 2) ? h4 >> 1 : h4;

    return (((w4 + 2) * (h4 + 2) + (cw + 2) * (ch + 2) * 2) * 2) + 0x3CD0;
}

// HVQM4SetBuffer: lays the work buffer out (planes, Huffman trees, guard borders).
void fn_800E4B90(HVQM4Seq* seq, HVQM4Work* buf) {
    u8* p;
    s32 i;
    s32 j;

    seq->work = buf;
    fn_800E07E8(seq, 0, 1, 1);
    fn_800E07E8(seq, 1, seq->hSampling, seq->vSampling);
    fn_800E07E8(seq, 2, seq->hSampling, seq->vSampling);
    if ((buf->landscape = seq->width >= seq->height) != 0) {
        buf->blockW = 0x46;
        buf->blockH = 0x26;
    } else {
        buf->blockW = 0x26;
        buf->blockH = 0x46;
    }
    buf->valueReader[0].tree = buf->valueReader[1].tree = &buf->trees[3];
    buf->runReader[0].tree = buf->runReader[1].tree = &buf->trees[1];
    buf->dcReader[0].tree = buf->dcReader[1].tree = buf->dcReader[2].tree = &buf->trees[0];
    buf->dcRunReader[0].tree = buf->dcRunReader[1].tree = buf->dcRunReader[2].tree = &buf->trees[1];
    buf->weightReader[0].tree = buf->weightReader[1].tree = buf->weightReader[2].tree = &buf->trees[2];
    buf->mvReader[0].tree = buf->mvReader[1].tree = &buf->trees[4];
    buf->tagReader[0].tree = buf->tagReader[1].tree = &buf->trees[5];

    p = (u8*)buf + sizeof(HVQM4Work);
    for (i = 0; i < 3; i++) {
        HVQM4Plane* plane = &buf->plane[i];
        u8* row;

        plane->base = p;
        plane->data = p + plane->stride * 2 + 2;
        p += plane->stride * plane->rowCount * 2;
        row = plane->base;
        for (j = plane->stride; j > 0; j--) {
            row[0] = 0x7F;
            row[1] = 0xFF;
            row += 2;
        }
        row = p;
        for (j = plane->stride; j > 0; j--) {
            row[-2] = 0x7F;
            row[-1] = 0xFF;
            row -= 2;
        }
        row = plane->base + plane->stride * 2;
        for (j = plane->rowCount - 2; j > 0; j--) {
            row[0] = 0x7F;
            row[1] = 0xFF;
            row += plane->stride * 2;
        }
        row = plane->base + plane->stride * 4 - 2;
        for (j = plane->rowCount - 2; j > 0; j--) {
            row[0] = 0x7F;
            row[1] = 0xFF;
            row += plane->stride * 2;
        }
    }
}

// Big-endian 32-bit read from the picture header.
#define READ_BE32(p) (((p)[0] << 24) | ((p)[1] << 16) | ((p)[2] << 8) | (p)[3])

// Points `stream` at the data block stored at the given picture offset (size 0 = absent).
#define SETUP_STREAM(stream, data, blocks, index)                          \
    do {                                                                    \
        u8* _block = (blocks) + READ_BE32((data) + 8 + (index) * 4);       \
        (stream)->size = READ_BE32(_block);                                 \
        if ((stream)->size == 0) {                                          \
            (stream)->ptr = (stream)->start = NULL;                         \
        } else {                                                            \
            (stream)->ptr = (stream)->start = _block + 4;                   \
        }                                                                   \
        (stream)->mask = 0;                                                 \
    } while (0)

// Reads the Huffman tree of `reader` (empty when the stream is absent).
#define READ_TREE(reader, signExtend, shiftBits)                \
    do {                                                        \
        HVQM4Reader* _r = (reader);                             \
        HVQM4Tree* _t = _r->tree;                               \
        lbl_803CC3F8 = (signExtend);                            \
        lbl_803CC3FC = (shiftBits);                             \
        _t->count = 0x100;                                      \
        if (_r->size != 0) {                                    \
            _t->root = (s16)fn_800E0904(_t, _r);                \
        } else {                                                \
            _t->root = 0;                                       \
        }                                                       \
    } while (0)

// HVQM4DecodeIpic: decodes an intra picture into `out` (Y, U, V planes back to back).
void fn_800E4FF4(HVQM4Seq* seq, u8* data, u8* out) {
    u8* blocks = data + 0x48;
    HVQM4Work* w = seq->work;
    s32 i;

    w->shift = data[1];
    SETUP_STREAM(&w->valueReader[0], data, blocks, 0);
    SETUP_STREAM(&w->runReader[0], data, blocks, 1);
    SETUP_STREAM(&w->valueReader[1], data, blocks, 2);
    SETUP_STREAM(&w->runReader[1], data, blocks, 3);
    SETUP_STREAM(&w->dcReader[0], data, blocks, 4);
    SETUP_STREAM(&w->weightReader[0], data, blocks, 5);
    SETUP_STREAM(&w->stream[0], data, blocks, 6);
    SETUP_STREAM(&w->dcReader[1], data, blocks, 7);
    SETUP_STREAM(&w->weightReader[1], data, blocks, 8);
    SETUP_STREAM(&w->stream[1], data, blocks, 9);
    SETUP_STREAM(&w->dcReader[2], data, blocks, 10);
    SETUP_STREAM(&w->weightReader[2], data, blocks, 11);
    SETUP_STREAM(&w->stream[2], data, blocks, 12);
    SETUP_STREAM(&w->dcRunReader[0], data, blocks, 13);
    SETUP_STREAM(&w->dcRunReader[1], data, blocks, 14);
    SETUP_STREAM(&w->dcRunReader[2], data, blocks, 15);
    READ_TREE(&w->valueReader[0], 0, 0);
    READ_TREE(&w->runReader[0], 0, 0);
    READ_TREE(&w->dcReader[0], 1, data[0]);
    READ_TREE(&w->weightReader[0], 0, 2);
    w->escapeLow = 0x7F << data[0];
    w->escapeHigh = -0x80 << data[0];
    fn_800E0D60(w);
    fn_800E10B4(w);
    fn_800E11C8(w, (data[4] << 8) | data[5], (data[6] << 8) | data[7]);
    for (i = 0; i < 3; i++) {
        fn_800E2AB0(w, i, out);
        out += w->plane[i].pixels;
    }
}

extern void fn_800E5940(HVQM4Seq* seq, u8* data, u8* a, u8* b, u8* c);

// HVQM4DecodePpic: a predicted picture is a B picture decode with the same reference twice.
void fn_800E591C(HVQM4Seq* seq, u8* data, u8* ref, u8* out) {
    fn_800E5940(seq, data, ref, out, ref);
}

// HVQM4DecodeBpic: decodes a bidirectionally predicted picture from two references.
void fn_800E5940(HVQM4Seq* seq, u8* data, u8* outY, u8* outU, u8* outV) {
    u8* blocks = data + 0x4C;
    HVQM4Work* w = seq->work;

    w->shift = data[1];
    w->shift2 = data[0];
    w->mvShiftX[0] = data[2];
    w->mvShiftY[0] = data[3];
    w->mvShiftX[1] = data[4];
    w->mvShiftY[1] = data[5];
    SETUP_STREAM(&w->valueReader[0], data, blocks, 0);
    SETUP_STREAM(&w->runReader[0], data, blocks, 1);
    SETUP_STREAM(&w->valueReader[1], data, blocks, 2);
    SETUP_STREAM(&w->runReader[1], data, blocks, 3);
    SETUP_STREAM(&w->dcReader[0], data, blocks, 4);
    SETUP_STREAM(&w->weightReader[0], data, blocks, 5);
    SETUP_STREAM(&w->stream[0], data, blocks, 6);
    SETUP_STREAM(&w->dcReader[1], data, blocks, 7);
    SETUP_STREAM(&w->weightReader[1], data, blocks, 8);
    SETUP_STREAM(&w->stream[1], data, blocks, 9);
    SETUP_STREAM(&w->dcReader[2], data, blocks, 10);
    SETUP_STREAM(&w->weightReader[2], data, blocks, 11);
    SETUP_STREAM(&w->stream[2], data, blocks, 12);
    SETUP_STREAM(&w->mvReader[0], data, blocks, 13);
    SETUP_STREAM(&w->mvReader[1], data, blocks, 14);
    SETUP_STREAM(&w->tagReader[1], data, blocks, 15);
    SETUP_STREAM(&w->tagReader[0], data, blocks, 16);
    READ_TREE(&w->valueReader[0], 0, 0);
    READ_TREE(&w->runReader[0], 0, 0);
    READ_TREE(&w->dcReader[0], 1, data[0]);
    READ_TREE(&w->weightReader[0], 0, 2);
    READ_TREE(&w->mvReader[0], 1, 0);
    READ_TREE(&w->tagReader[1], 0, 0);
    w->escapeLow = 0x7F << data[0];
    w->escapeHigh = -0x80 << data[0];
    fn_800E46D4(seq, outY, outU, outV);
}
