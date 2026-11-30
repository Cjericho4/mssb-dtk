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

// MSB-first bit reader over the compressed stream plus its Huffman tree.
typedef struct HVQM4Reader {
    /* 0x00 */ u8* ptr;
    /* 0x04 */ u8 _04[8];
    /* 0x0C */ u8 cur;
    /* 0x0D */ u8 mask;
    /* 0x0E */ u8 _0E[2];
    /* 0x10 */ HVQM4Tree* tree;
} HVQM4Reader; // size 0x14

// The decoder work buffer: three planes at +0, the stream readers at +0x30D8.
typedef struct HVQM4Work {
    /* 0x0000 */ HVQM4Plane plane[3];
    /* 0x00A8 */ HVQM4Tree trees[6];   // 0x808 bytes each, shared by groups of readers
    /* 0x30D8 */ HVQM4Reader reader[13];
    /* 0x31DC */ u8* cursor[3][4]; // byte cursors for the block-code streams (16 bytes apart)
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
    /* 0x24 */ s16 blockStep;
    /* 0x26 */ u8 _26[2];
    /* 0x28 */ s32 rowStep;
    /* 0x2C */ s32 hScale;
    /* 0x30 */ s32 vStride;
} HVQM4PlaneCursor;

extern void fn_800E2C18(u8* dst, s32 dstStride, u8* src, s32 srcStride, s32 xFrac, s32 yFrac);
extern void fn_800E3860(HVQM4Work* w, u8* dst, u8* ref, s32 stride, s32 count, s32 base, s32 blockStride, s32 k, s32 xFrac, s32 yFrac);
extern s32 lbl_800E82D8[]; // 2x3 mode transition table
extern s32 lbl_80328FA0[];

extern s32 lbl_803CC3F8; // sign-extend leaf values
extern s32 lbl_803CC3FC; // leaf value shift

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
        int _one = 1;                     \
        FILL_BYTE(r)                      \
        _bit = (r)->cur & (r)->mask;      \
        (r)->mask = (r)->mask >> _one;    \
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
#pragma dont_inline reset

// Initialises plane `index` for a stream of the given sampling factors.
void fn_800E07E8(HVQM4Seq* seq, s32 index, u8 hSampling, u8 vSampling) {
    HVQM4Plane* plane = &seq->work->plane[index];

    if (hSampling == 2) {
        plane->hShift = 1;
    } else {
        plane->hShift = 0;
    }
    plane->width = seq->width >> plane->hShift;
    if (vSampling == 2) {
        plane->vShift = 1;
    } else {
        plane->vShift = 0;
    }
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
    plane->_12 = plane->stride;
    plane->_14 = plane->stride + 1;
    plane->_18 = 0;
    plane->_24 = 4;
    plane->_1C = plane->width << 2;
    plane->_20 = plane->_1C + 4;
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
#pragma dont_inline on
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
    HVQM4Reader* valueReader = &w->reader[9];
    HVQM4Reader* runReader = &w->reader[11];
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
        HVQM4Reader* valueReader2 = &w->reader[10];
        HVQM4Reader* runReader2 = &w->reader[12];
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

    for (k = 0; k < 3; k++) {
        HVQM4Plane* plane = &w->plane[k];
        HVQM4Reader* deltaReader = &w->reader[k];
        HVQM4Reader* runReader = &w->reader[k + 3];
        u8* dst = plane->data;
        s16 rows = plane->rows;
        s16 run = 0;

        while (rows > 0) {
            u8* prev = dst - plane->stride * 2;
            u8 pred = *prev;
            s16 cols = plane->cols;

            while (cols > 0) {
                s16 delta;
                u8 next;

                if (run == 0) {
                    s16 lo = w->escapeLow;
                    s16 hi = w->escapeHigh;
                    s16 v;
                    s32 sum = 0;

                    do {
                        v = fn_800E0CC8(deltaReader);
                        sum += v;
                    } while (hi >= v || v >= lo);
                    delta = sum;
                    if (delta == 0) {
                        run = fn_800E0CC8(runReader);
                    }
                } else {
                    delta = 0;
                    run--;
                }
                *dst = pred + delta;
                prev += 2;
                next = *prev;
                pred = (next + (u8)(pred + delta) + 1) >> 1;
                cols--;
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
    s32 mirrorW;
    s32 padW;
    s32 copyH;
    s32 mirrorH;
    s32 padH;
    u8* dst;
    u8* prev;
    s32 i;
    s32 j;

    if (cols >= w->blockW) {
        copyW = w->blockW;
        padW = 0;
        mirrorW = 0;
    } else {
        copyW = cols;
        mirrorW = w->blockW - cols;
        if (mirrorW > cols) {
            mirrorW = cols;
        }
        padW = w->blockW - (cols + mirrorW);
    }
    if (rows >= w->blockH) {
        copyH = w->blockH;
        padH = 0;
        mirrorH = 0;
    } else {
        copyH = rows;
        mirrorH = w->blockH - rows;
        if (mirrorH > rows) {
            mirrorH = rows;
        }
        padH = w->blockH - (rows + mirrorH);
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
    u8* tbl = lbl_80328DA0;
    s32 mid = (base + 0x80) * 8 + 4;
    s32 base2 = base * 2;
    s32 v0 = up * 2 - down;
    s32 v1 = -down;
    s32 v2 = -up;
    s32 v3 = down * 2 - up;
    s32 h0 = left * 2 - right;
    s32 h1 = -right;
    s32 h2 = -left;
    s32 h3 = right * 2 - left;
    u8* row = dst;

    row[0] = tbl[(mid + v0 + h0 - base2) >> 3];
    row[1] = tbl[(mid + v0 + h1) >> 3];
    row[2] = tbl[(mid + v0 + h2) >> 3];
    row[3] = tbl[(mid + v0 + h3 - base2) >> 3];
    row = dst + stride;
    row[0] = tbl[(mid + v1 + h0) >> 3];
    row[1] = tbl[(mid + v1 + h1 + base2) >> 3];
    row[2] = tbl[(mid + v1 + h2 + base2) >> 3];
    row[3] = tbl[(mid + v1 + h3) >> 3];
    row += stride;
    row[0] = tbl[(mid + v2 + h0) >> 3];
    row[1] = tbl[(mid + v2 + h1 + base2) >> 3];
    row[2] = tbl[(mid + v2 + h2 + base2) >> 3];
    row[3] = tbl[(mid + v2 + h3) >> 3];
    row += stride;
    row[0] = tbl[(mid + v3 + h0 - base2) >> 3];
    row[1] = tbl[(mid + v3 + h1) >> 3];
    row[2] = tbl[(mid + v3 + h2) >> 3];
    row[3] = tbl[(mid + v3 + h3 - base2) >> 3];
}

// Decodes one 4x4 motion-compensated block: reads a 16-bit block code, fetches the 16
// reference pixels it addresses into `out`, and returns the scaled residual weight.
s32 fn_800E1708(HVQM4Work* w, u8* out, s32* acc, s32 base, s32 stride, s32 k) {
    u8** cursor = &w->cursor[k][0];
    u16 code;
    u8* src;
    s32 colStep;
    s32 rowStep;
    u8 min;
    u8 max;
    s16 v;
    s32 i;
    s32 j;

    *cursor = *cursor + 1;
    code = (cursor[0][-1] << 8);
    code |= *(*cursor)++;
    code = code;
    if (w->landscape != 0) {
        src = (u8*)(base + ((code >> 6) & 0x1F) * stride + (code & 0x3F));
        colStep = 1 << ((code >> 11) & 1);
        rowStep = stride << ((code >> 12) & 1);
    } else {
        src = (u8*)(base + (code & 0x3F) * stride + ((code >> 6) & 0x1F));
        colStep = 1 << ((code >> 12) & 1);
        rowStep = stride << ((code >> 11) & 1);
    }
    max = *src;
    min = *src;
    for (j = 0; j < 4; j++) {
        u8* p = src;

        for (i = 0; i < 4; i++) {
            out[j * 4 + i] = *p;
            if (out[j * 4 + i] > max) {
                max = out[j * 4 + i];
            }
            if (out[j * 4 + i] < min) {
                min = out[j * 4 + i];
            }
            p += colStep;
        }
        src += rowStep;
    }
    HUFF_DECODE((&w->reader[6 + k]), v);
    *acc += v;
    if (code & 0x8000) {
        return (*acc + ((code >> 13) & 3)) * -lbl_80328FA0[max - min];
    }
    return (*acc + ((code >> 13) & 3)) * lbl_80328FA0[max - min];
}

// Chroma variant of fn_800E1BB4: the reference samples are the high nibble of each byte.
s32 fn_800E1BB4(HVQM4Work* w, u8* out, s32* acc, s32 base, s32 stride, s32 k) {
    u8** cursor = &w->cursor[k][0];
    u16 code;
    u8* src;
    s32 colStep;
    s32 rowStep;
    u8 min;
    u8 max;
    s16 v;
    s32 i;
    s32 j;

    *cursor = *cursor + 1;
    code = (cursor[0][-1] << 8);
    code |= *(*cursor)++;
    code = code;
    if (w->landscape != 0) {
        src = (u8*)(base + ((code >> 6) & 0x1F) * stride + (code & 0x3F));
        colStep = 1 << ((code >> 11) & 1);
        rowStep = stride << ((code >> 12) & 1);
    } else {
        src = (u8*)(base + (code & 0x3F) * stride + ((code >> 6) & 0x1F));
        colStep = 1 << ((code >> 12) & 1);
        rowStep = stride << ((code >> 11) & 1);
    }
    max = (*src >> 4) & 0xF;
    min = (*src >> 4) & 0xF;
    for (j = 0; j < 4; j++) {
        u8* p = src;

        for (i = 0; i < 4; i++) {
            out[j * 4 + i] = (*p >> 4) & 0xF;
            if (out[j * 4 + i] > max) {
                max = out[j * 4 + i];
            }
            if (out[j * 4 + i] < min) {
                min = out[j * 4 + i];
            }
            p += colStep;
        }
        src += rowStep;
    }
    HUFF_DECODE((&w->reader[6 + k]), v);
    *acc += v;
    if (code & 0x8000) {
        return (*acc + ((code >> 13) & 3)) * -lbl_80328FA0[max - min];
    }
    return (*acc + ((code >> 13) & 3)) * lbl_80328FA0[max - min];
}

// Accumulates `count` weighted 4x4 blocks (luma) into out[16]; returns the sum / 16.
s32 fn_800E20A0(HVQM4Work* w, s32* out, u8 count, s32 base, s32 stride, s32 k) {
    s32 acc = 0;
    u8 block[16];
    s32 sum;
    s32 i;

    for (i = 0; i < 16; i++) {
        out[i] = 0;
    }
    while (count-- != 0) {
        s32 weight = fn_800E1708(w, block, &acc, base, stride, k);

        for (i = 0; i < 16; i++) {
            out[i] += weight * block[i];
        }
    }
    sum = 0;
    for (i = 0; i < 16; i++) {
        sum += out[i];
    }
    return sum >> 4;
}

// Accumulates `count` weighted 4x4 blocks (chroma) into out[16]; returns the sum / 16.
s32 fn_800E2310(HVQM4Work* w, s32* out, u8 count, s32 base, s32 stride, s32 k) {
    s32 acc = 0;
    u8 block[16];
    s32 sum;
    s32 i;

    for (i = 0; i < 16; i++) {
        out[i] = 0;
    }
    while (count-- != 0) {
        s32 weight = fn_800E1BB4(w, block, &acc, base, stride, k);

        for (i = 0; i < 16; i++) {
            out[i] += weight * block[i];
        }
    }
    sum = 0;
    for (i = 0; i < 16; i++) {
        sum += out[i];
    }
    return sum >> 4;
}

// Reconstructs a 4x4 luma block: mode 6 copies raw bytes from the stream, otherwise the
// weighted block sums are rescaled around `base` and saturated through the clamp table.
void fn_800E2580(HVQM4Work* w, u8* dst, s32 stride, u8 base, u8 mode, s32 k) {
    s32 sums[16];
    u8* tbl = lbl_80328DA0;
    s32 i;
    s32 j;

    if (mode == 6) {
        u8** cursor = &w->cursor[k][0];

        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                dst[j * stride + i] = *(*cursor)++;
            }
        }
    } else {
        s32 bias = fn_800E20A0(w, sums, mode, (s32)w->block, w->blockW, k);
        u8 shift = w->shift;

        bias = ((base + 0x80) << shift) - bias;
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                dst[j * stride + i] = tbl[(sums[j * 4 + i] + bias) >> shift];
            }
        }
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
        u8* row2;

        dst[3] = fill;
        dst[2] = fill;
        dst[1] = fill;
        dst[0] = fill;
        row[3] = fill;
        row[2] = fill;
        row[1] = fill;
        row[0] = fill;
        row2 = row + stride;
        row2[3] = fill;
        row2[2] = fill;
        row2[1] = fill;
        row2[0] = fill;
        row2 += stride;
        row2[3] = fill;
        row2[2] = fill;
        row2[1] = fill;
        row2[0] = fill;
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
        ctx->code += 2;
        *(u16*)&ctx->nextBase = *(u16*)ctx->code;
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
    ctx.upper = plane->data;
    ctx.code = plane->data;
    ctx.lower = plane->data + plane->stride * 2;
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
        cursor->data = plane->data;
        cursor->data2 = plane->data;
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
    s32 i;
    s32 j;

    if (xFrac == 0 && yFrac == 0) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                dst[j * dstStride + i] = src[j * srcStride + i];
            }
        }
    } else if (xFrac != 0 && yFrac == 0) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                dst[j * dstStride + i] = (src[j * srcStride + i] + src[j * srcStride + i + 1] + 1) >> 1;
            }
        }
    } else if (xFrac == 0 && yFrac != 0) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                dst[j * dstStride + i] = (src[j * srcStride + i] + src[(j + 1) * srcStride + i] + 1) >> 1;
            }
        }
    } else {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                dst[j * dstStride + i] = (src[j * srcStride + i] + src[j * srcStride + i + 1] +
                                          src[(j + 1) * srcStride + i] + src[(j + 1) * srcStride + i + 1] + 2) >> 2;
            }
        }
    }
}

// Motion-compensates the blocks of one macroblock position (x, y) in all three planes.
void fn_800E32E8(HVQM4Work* w, HVQM4PlaneCursor* cursor, s32 x, s32 y) {
    s32 xFrac = x & 1;
    s32 yFrac = y & 1;
    s32 i;

    for (i = 0; i < 3; i++) {
        HVQM4Plane* plane = &w->plane[i];
        s32* offset = &plane->_18;
        u8* src = cursor->ref + (y >> (plane->vShift + 1)) * plane->width + (x >> (plane->hShift + 1));
        s32 j;

        for (j = 0; j < plane->scale; j++) {
            fn_800E2C18(cursor->dstBuf + *offset, plane->width, src + *offset, plane->width, xFrac, yFrac);
            offset++;
        }
        cursor++;
    }
}

// Reads the per-block mode tags of one picture type: mode 1 tags every block with a constant,
// otherwise the tags come from run-length coded Huffman streams (luma, then packed chroma).
void fn_800E33AC(HVQM4Work* w, HVQM4PlaneCursor* cursor, s32 mode, s32 flag) {
    u8 tag = (flag << 5) | (mode << 4);
    s32 i;
    s32 j;

    if (mode == 1) {
        for (i = 0; i < 3; i++) {
            HVQM4Plane* plane = &w->plane[i];
            u8* data = cursor[i].data;
            u16* index = &plane->_10;

            for (j = 0; j < plane->scale; j++) {
                data[*index++ * 2 + 1] = tag;
            }
        }
    } else {
        HVQM4Reader* valueReader = &w->reader[9];
        HVQM4Reader* runReader = &w->reader[11];
        u8* data = cursor[0].data;
        u16* index = &w->plane[0]._10;
        s16 v;

        for (j = 0; j < w->plane[0].scale; j++) {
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
            HVQM4Reader* valueReader2 = &w->reader[10];
            HVQM4Reader* runReader2 = &w->reader[12];
            u8* dataU = cursor[1].data;
            u8* dataV = cursor[2].data;
            u16* index2 = &w->plane[1]._10;

            for (j = 0; j < w->plane[1].scale; j++) {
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
    s32 min;
    s32 max;
    s32 dc;
    s32 contrast;
    s32 i;

    weighted = fn_800E2310(w, acc, count - 1, base, blockStride, k);
    fn_800E2C18(pred, 4, ref, stride, xFrac, yFrac);
    mean = 0;
    for (i = 0; i < 16; i++) {
        mean += pred[i];
    }
    mean = (mean + 8) >> 4;
    for (i = 0; i < 16; i++) {
        diff[i] = pred[i] - mean;
    }
    min = diff[0];
    max = diff[0];
    for (i = 1; i < 16; i++) {
        if (diff[i] < min) {
            min = diff[i];
        }
        if (diff[i] > max) {
            max = diff[i];
        }
    }
    reader = &w->reader[k];
    {
        s16 v;
        s32 sum = 0;

        do {
            v = fn_800E0CC8(reader);
            sum += v;
        } while (w->escapeHigh >= v || v >= w->escapeLow);
        dc = ((sum >> w->shift2) << w->shift) - weighted;
    }
    {
        s16 v;
        s32 sum = 0;

        do {
            v = fn_800E0CC8(reader);
            sum += v;
        } while (w->escapeHigh >= v || v >= w->escapeLow);
        contrast = *(s32*)(tbl + 0x240 + (max - min) * 4) * (sum >> w->shift2);
    }
    for (i = 0; i < 16; i++) {
        acc[i] = dc + acc[i] + contrast * diff[i];
    }
    for (i = 0; i < 16; i++) {
        dst[(i >> 2) * stride + (i & 3)] = tbl[pred[i] + (acc[i] >> w->shift) + 0x80];
    }
}

// Predicted-picture block decode: for each block of the macroblock at (x, y) either copy raw
// bytes (mode 6), motion-compensate (mode 0) or run the full residual path (fn_800E3860).
void fn_800E3E3C(HVQM4Work* w, HVQM4PlaneCursor* cursor, s32 x, s32 y) {
    s32 xFrac = x & 1;
    s32 yFrac = y & 1;
    u8* lumaBase = cursor[0].ref + (x >> 1) + ((y >> 1) - 0x10) * w->plane[0].width - 0x20;
    s32 i;

    for (i = 0; i < 3; i++) {
        HVQM4Plane* plane = &w->plane[i];
        u16* index = &plane->_10;
        s32* offset = &plane->_18;
        u8* src = cursor->ref + (y >> (plane->vShift + 1)) * plane->width + (x >> (plane->hShift + 1));
        u8** stream = &w->cursor[i][0];
        s32 j;

        for (j = 0; j < plane->scale; j++) {
            s32 idx = *index++;
            s32 off = *offset++;
            u8* dst = cursor->dstBuf + off;
            s32 mode = cursor->data[idx * 2 + 1] & 0xF;

            if (mode == 6) {
                s32 r;
                s32 c;

                for (r = 0; r < 4; r++) {
                    for (c = 0; c < 4; c++) {
                        dst[r * plane->width + c] = *(*stream)++;
                    }
                }
            } else if (mode == 0) {
                fn_800E2C18(dst, plane->width, src + off, plane->width, xFrac, yFrac);
            } else {
                fn_800E3860(w, dst, src + off, plane->width, mode, (s32)lumaBase, w->plane[0].width, i, xFrac, yFrac);
            }
        }
        cursor++;
    }
}

// Decodes an intra picture: walks the macroblocks, decoding block tags (per-run mode changes)
// and the DC values of the three planes.
void fn_800E423C(HVQM4Seq* seq, HVQM4PlaneCursor* cursor) {
    HVQM4Work* w = seq->work;
    HVQM4Reader* modeReader = &w->tagReader[0];
    HVQM4Reader* stateReader = &w->tagReader[1];
    s32* transitions = lbl_800E82D8;
    s32 modeRun;
    s32 stateRun;
    s32 state;
    s32 tagFlag;
    s32 row = 0;
    s32 col;
    s32 bit;
    s16 v;
    s32 i;
    s32 j;

    if (modeReader->ptr != NULL) {
        READ_BIT(modeReader, bit);
        tagFlag = bit ? 1 : 0;
        modeRun = 0;
        do {
            v = fn_800E0CC8(modeReader);
            modeRun += v;
        } while (v >= 0xFF);
    }
    if (stateReader->ptr != NULL) {
        s32 hi;
        s32 lo;

        READ_BIT(stateReader, bit);
        hi = bit ? 2 : 0;
        READ_BIT(stateReader, bit);
        lo = bit ? 1 : 0;
        state = hi | lo;
        stateRun = 0;
        do {
            v = fn_800E0CC8(stateReader);
            stateRun += v;
        } while (v >= 0xFF);
    }
    while (row < seq->height) {
        col = 0;
        cursor[0].dstBuf = cursor[0].outY;
        cursor[1].dstBuf = cursor[1].outY;
        cursor[2].dstBuf = cursor[2].outY;
        while (col < seq->width) {
            if (stateRun == 0) {
                READ_BIT(stateReader, bit);
                state = transitions[(bit ? 1 : 0) * 3 + state];
                stateRun = 0;
                do {
                    v = fn_800E0CC8(stateReader);
                    stateRun += v;
                } while (v >= 0xFF);
            }
            stateRun--;
            if (state == 0) {
                for (i = 0; i < 3; i++) {
                    HVQM4Plane* plane = &w->plane[i];
                    u16* index = &plane->_10;

                    for (j = 0; j < plane->scale; j++) {
                        s32 idx = *index++;
                        s32 sum = 0;

                        do {
                            v = fn_800E0CC8(&w->reader[i]);
                            sum += v;
                        } while (w->escapeHigh >= v || v >= w->escapeLow);
                        cursor[i].dc += sum;
                        cursor[i].data[idx * 2] = cursor[i].dc;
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
                        v = fn_800E0CC8(modeReader);
                        modeRun += v;
                    } while (v >= 0xFF);
                }
                modeRun--;
                fn_800E33AC(w, cursor, tagFlag, state);
            }
            cursor[0].dstBuf += cursor[0].blockStep;
            cursor[0].data += cursor[0].hScale * 2;
            cursor[1].dstBuf += cursor[1].blockStep;
            cursor[1].data += cursor[1].hScale * 2;
            cursor[2].dstBuf += cursor[2].blockStep;
            cursor[2].data += cursor[2].hScale * 2;
            col += 8;
        }
        for (i = 0; i < 3; i++) {
            cursor[i].outY += cursor[i].rowStep;
            cursor[i].data2 += cursor[i].vStride * 2;
            cursor[i].data = cursor[i].data2;
        }
        row += 8;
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
        u16* index = &plane->_10;
        s32* offset = &plane->_18;
        s32 j;

        for (j = 0; j < plane->scale; j++) {
            s32 idx = *index++;
            u8* code = data + idx * 2;
            u8 base = code[0];
            u8* dst = cursor->dstBuf + *offset++;
            s32 mode = code[1] & 0xF;

            if (mode == 0) {
                u8* up = data + (idx - stride) * 2;
                u8* down = data + (idx + stride) * 2;
                u8 upV = ((up[1] & 0x77) != 0) ? base : up[0];
                u8 leftV = ((code[-1] & 0x77) != 0) ? base : code[-2];
                u8 rightV = ((code[3] & 0x77) != 0) ? base : code[2];
                u8 downV = ((down[1] & 0x77) != 0) ? base : down[0];

                fn_800E156C(dst, width, base, upV, downV, leftV, rightV);
            } else {
                fn_800E2580(w, dst, width, base, mode, i);
            }
        }
        cursor++;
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
    s32 w4 = seq->width / 4;
    s32 h4 = seq->height / 4;
    s32 cw = (seq->hSampling == 2) ? w4 / 2 : w4;
    s32 ch = (seq->vSampling == 2) ? h4 / 2 : h4;

    return (((w4 + 2) * (h4 + 2) + (cw + 2) * (ch + 2) * 2) * 2) + 0x3CD0;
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

extern void fn_800E5940(HVQM4Seq* seq, u8* data, u8* a, u8* b, u8* c);

// HVQM4DecodePpic: a predicted picture is a B picture decode with the same reference twice.
void fn_800E591C(HVQM4Seq* seq, u8* data, u8* ref, u8* out) {
    fn_800E5940(seq, data, ref, out, ref);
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
    buf->landscape = seq->width >= seq->height;
    if (buf->landscape) {
        buf->blockW = 0x46;
        buf->blockH = 0x26;
    } else {
        buf->blockW = 0x26;
        buf->blockH = 0x46;
    }
    buf->reader[0].tree = &buf->trees[0];
    buf->reader[1].tree = &buf->trees[0];
    buf->reader[2].tree = &buf->trees[0];
    buf->reader[3].tree = &buf->trees[1];
    buf->reader[4].tree = &buf->trees[1];
    buf->reader[5].tree = &buf->trees[1];
    buf->reader[6].tree = &buf->trees[2];
    buf->reader[7].tree = &buf->trees[2];
    buf->reader[8].tree = &buf->trees[2];
    buf->reader[9].tree = &buf->trees[3];
    buf->reader[10].tree = &buf->trees[3];
    buf->reader[11].tree = &buf->trees[1];
    buf->reader[12].tree = &buf->trees[1];
    buf->mvReader[0].tree = &buf->trees[4];
    buf->mvReader[1].tree = &buf->trees[4];
    buf->tagReader[0].tree = &buf->trees[5];
    buf->tagReader[1].tree = &buf->trees[5];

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
