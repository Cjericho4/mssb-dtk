#include "mssbTypes.h"

// 0x800DFDD4-0x800E6330: the HVQM4 ("HVQM4 1.3") movie decoder, the last code in
// the link, called only from Unknown/movie.c (docs/splits.md, 2026-11-21).
// Hudson's HVQM4 video decoder: HVQM4InitDecoder / InitSeqObj / BuffSize / SetBuffer /
// DecodeIpic / DecodePpic / DecodeBpic (the entry points below are named by role).

#define HVQM4_CLAMP_COUNT 512
#define HVQM4_RECIP_COUNT 512

// One image plane of the decoder's work buffer (0x38 bytes, three of them at +0).
typedef struct HVQM4Plane {
    /* 0x00 */ u8 _00[4];
    /* 0x04 */ u8* data;     // 16-bit cells; only the low byte is used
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
    /* 0x00A8 */ u8 _0A8[0x30D8 - 0xA8];
    /* 0x30D8 */ HVQM4Reader reader[13];
    /* 0x31DC */ u8* cursor[3][4]; // byte cursors for the block-code streams (16 bytes apart)
    /* 0x320C */ u8 _320C[0x325C - 0x320C];
    /* 0x325C */ u16 blockW;
    /* 0x325E */ u16 blockH;
    /* 0x3260 */ u8 _3260;
    /* 0x3261 */ u8 block[0x3CC6 - 0x3261];
    /* 0x3CC6 */ s16 escapeLow;
    /* 0x3CC8 */ s16 escapeHigh;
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

// Writes a 4x4 block from a base level and four corner deltas (bilinear blend through the
// saturation table; the +0x80 bias is folded into the constant).
void fn_800E156C(u8* dst, s32 stride, u8 base, u8 b, u8 a, u8 d, u8 c) {
    u8* tbl = lbl_80328DA0;
    u8* row;

    row = dst + 0;
    row[0] = tbl[(6 * base + 2 * b - a + 2 * d - c + 1028) >> 3];
    row[1] = tbl[(8 * base + 2 * b - a - c + 1028) >> 3];
    row[2] = tbl[(8 * base + 2 * b - a - d + 1028) >> 3];
    row[3] = tbl[(6 * base + 2 * b - a - d + 2 * c + 1028) >> 3];
    row = dst + stride*1;
    row[0] = tbl[(8 * base - a + 2 * d - c + 1028) >> 3];
    row[1] = tbl[(10 * base - a - c + 1028) >> 3];
    row[2] = tbl[(10 * base - a - d + 1028) >> 3];
    row[3] = tbl[(8 * base - a - d + 2 * c + 1028) >> 3];
    row = dst + stride*2;
    row[0] = tbl[(8 * base - b + 2 * d - c + 1028) >> 3];
    row[1] = tbl[(10 * base - b - c + 1028) >> 3];
    row[2] = tbl[(10 * base - b - d + 1028) >> 3];
    row[3] = tbl[(8 * base - b - d + 2 * c + 1028) >> 3];
    row = dst + stride*3;
    row[0] = tbl[(6 * base - b + 2 * a + 2 * d - c + 1028) >> 3];
    row[1] = tbl[(8 * base - b + 2 * a - c + 1028) >> 3];
    row[2] = tbl[(8 * base - b + 2 * a - d + 1028) >> 3];
    row[3] = tbl[(6 * base - b + 2 * a - d + 2 * c + 1028) >> 3];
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
    if (w->_3260 != 0) {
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
    if (w->_3260 != 0) {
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
