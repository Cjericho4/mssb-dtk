#include "Unknown/gap_800DFDD4.h"

// .text:0x800DFDD4 size:0x6B4
void fn_800DFDD4(void) {
    return;
}

// .text:0x800E0488 size:0x360
void fn_800E0488(void) {
    return;
}

// .text:0x800E07E8 size:0x11C
/* Set the dimensions, block grid, and four sub-block offsets for a video plane. */
void fn_800E07E8(Gap800DFDD4Header* header, s32 index, u8 horizontal, u8 vertical) {
    u16 border;
    s32 fourRows;
    MoviePlaneLayout* plane = &header->decoder->planes[index];

    plane->hShift = horizontal == 2 ? 1 : 0;
    plane->stride = header->width >> plane->hShift;
    plane->vShift = vertical == 2 ? 1 : 0;
    plane->height = header->height >> plane->vShift;
    plane->size = plane->stride * plane->height;
    plane->sampleStep = 2 >> plane->hShift;
    plane->rowScale = 2 >> plane->vShift;
    plane->count = plane->sampleStep * plane->rowScale;
    plane->columns = header->width / (4 * horizontal);
    plane->rows = header->height / (4 * vertical);
    plane->borderStride = plane->columns + 2;
    plane->borderRows = plane->rows + 2;
    plane->sampleOffsets[0] = 0;
    plane->sampleOffsets[3] = 1;
    border = plane->borderStride;
    plane->sampleOffsets[1] = border;
    plane->sampleOffsets[2] = border + 1;
    plane->pixelOffsets[0] = 0;
    plane->pixelOffsets[3] = 4;
    fourRows = plane->stride * 4;
    plane->pixelOffsets[1] = fourRows;
    plane->pixelOffsets[2] = fourRows + 4;
}

// .text:0x800E0904 size:0x3C4
void fn_800E0904(void) {
    return;
}

// .text:0x800E0CC8 size:0x98
/* Decode one symbol by following the current bits through the movie's Huffman tree. */
s16 fn_800E0CC8(MovieBitReader* reader) {
    const MovieHuffmanTree* tree = reader->tree;
    s16 node = tree->root;

    while (node >= 256) {
        u8 bit;
        if (reader->mask == 0) {
            reader->bits = *reader->next++;
            reader->mask = 0x80;
        }
        bit = reader->bits & reader->mask;
        reader->mask >>= 1;
        if (bit) {
            node = tree->one[node];
        } else {
            node = tree->zero[node];
        }
    }
    return tree->zero[node];
}

// .text:0x800E0D60 size:0x354
void fn_800E0D60(void) {
    return;
}

// .text:0x800E10B4 size:0x114
void fn_800E10B4(void) {
    return;
}

// .text:0x800E11C8 size:0x3A4
void fn_800E11C8(void) {
    return;
}

// .text:0x800E156C size:0x19C
/* FAKEMATCH: retain calls until the movie block operation is recovered. */
#pragma dont_inline on
void fn_800E156C(u8* dst, s32 stride, u8 value, u8 above, u8 below, u8 left, u8 right) {
    return;
}
#pragma dont_inline off

// .text:0x800E1708 size:0x4AC
void fn_800E1708(void) {
    return;
}

// .text:0x800E1BB4 size:0x4EC
void fn_800E1BB4(void) {
    return;
}

// .text:0x800E20A0 size:0x270
void fn_800E20A0(void) {
    return;
}

// .text:0x800E2310 size:0x270
void fn_800E2310(void) {
    return;
}

// .text:0x800E2580 size:0x318
/* FAKEMATCH: retain calls until the movie block operation is recovered. */
#pragma dont_inline on
void fn_800E2580(struct MovieDecoder* decoder, u8* dst, s32 stride, u8 value, u8 mode, s32 plane) {
    return;
}
#pragma dont_inline off

// .text:0x800E2898 size:0x144
/* Decode a four-pixel block from its neighboring samples and coding mode. */
void fn_800E2898(struct MovieDecoder* decoder, u8* dst, s32 stride, MovieBlockWindow* window) {
    u8 value;
    if (window->center.sample.mode == 0) {
        u8 above, below, right;
        value = window->center.sample.value;
        above = (window->above->sample.mode & 0x77) ? value : window->above->sample.value;
        below = (window->below->sample.mode & 0x77) ? value : window->below->sample.value;
        right = (window->right.sample.mode & 0x77) ? value : window->right.sample.value;
        fn_800E156C(dst, stride, value, above, below, window->left, right);
        window->left = value;
    } else if (window->center.sample.mode == 8) {
        u8* row = dst + stride;
        value = window->center.sample.value;
        dst[0] = dst[1] = dst[2] = dst[3] = value;
        row[0] = row[1] = row[2] = row[3] = value;
        row += stride;
        row[0] = row[1] = row[2] = row[3] = value;
        row += stride;
        row[0] = row[1] = row[2] = row[3] = value;
        window->left = value;
    } else {
        fn_800E2580(decoder, dst, stride, window->center.sample.value, window->center.sample.mode, window->plane);
        window->left = window->right.sample.value;
    }
    window->above++;
    window->below++;
}

// .text:0x800E29DC size:0xD4
/* Decode a row of 4-by-4 blocks and extend the neighborhood at its right edge. */
void fn_800E29DC(struct MovieDecoder* decoder, u8* dst, s32 stride, MovieBlockWindow* window, s32 columns) {
    s32 remaining = columns - 1;
    window->right.packed = window->current->packed;
    window->left = window->current->sample.value;
    while (remaining > 0) {
        window->center.packed = window->right.packed;
        window->right.packed = (++window->current)->packed;
        fn_800E2898(decoder, dst, stride, window);
        dst += 4;
        remaining--;
    }
    window->center.packed = window->right.packed;
    window->current += 3;
    fn_800E2898(decoder, dst, stride, window);
    window->above += 2;
    window->below += 2;
}

// .text:0x800E2AB0 size:0xDC
void fn_800E2AB0(void) {
    return;
}

// .text:0x800E2B8C size:0x8C
/* Initialize the sampling state and frame-buffer pointers for all three image planes. */
void fn_800E2B8C(const MoviePlaneLayout* layout, MoviePlaneState* plane, u8* current, u8* previous, u8* next) {
    s32 i;
    for (i = 0; i < 3; i++, layout++, plane++) {
        u32 size;
        plane->offset = 0;
        plane->limit = 127;
        plane->current = current;
        plane->previous = previous;
        plane->next = next;
        plane->rangeEnd = plane->rangeStart = layout->samples;
        plane->blockWidth = 8 >> layout->hShift;
        plane->blockStride = (8 >> layout->vShift) * layout->stride;
        plane->sampleStep = layout->sampleStep;
        plane->rowStep = layout->borderStride * layout->rowScale;
        size = layout->size;
        current += size;
        previous += size;
        next += size;
    }
}

// .text:0x800E2C18 size:0x6D0
void fn_800E2C18(void) {
    return;
}

// .text:0x800E32E8 size:0xC4
void fn_800E32E8(void) {
    return;
}

// .text:0x800E33AC size:0x4B4
void fn_800E33AC(void) {
    return;
}

// .text:0x800E3860 size:0x5DC
void fn_800E3860(void) {
    return;
}

// .text:0x800E3E3C size:0x2A8
void fn_800E3E3C(void) {
    return;
}

// .text:0x800E40E4 size:0x158
void fn_800E40E4(void) {
    return;
}

// .text:0x800E423C size:0x498
void fn_800E423C(void) {
    return;
}

// .text:0x800E46D4 size:0x3F4
void fn_800E46D4(void) {
    return;
}

// .text:0x800E4AC8 size:0x20
void fn_800E4AC8(void) {
    return;
}

// .text:0x800E4AE8 size:0x34
void fn_800E4AE8(Gap800DFDD4Header* header, u8* bytes) {
    header->width = (bytes[0] << 8) | bytes[1];
    header->height = (bytes[2] << 8) | bytes[3];
    header->format = bytes[4];
    header->flags = bytes[5];
}

// .text:0x800E4B1C size:0x74
// Counts the decoder workspace for a frame, including the border around each plane.
u32 fn_800E4B1C(Gap800DFDD4Header* header) {
    s32 cols = header->width / 4;
    s32 chromaCols = header->format == 2 ? cols >> 1 : cols;
    s32 rows = header->height / 4;
    s32 chromaRows = header->flags == 2 ? rows >> 1 : rows;
    return 0x3CD0 + 2 * ((cols + 2) * (rows + 2) + 2 * ((chromaCols + 2) * (chromaRows + 2)));
}

// .text:0x800E4B90 size:0x464
void fn_800E4B90(Gap800DFDD4Header* header, struct MovieDecoder* decoder) {
    return;
}

// .text:0x800E4FF4 size:0x928
void fn_800E4FF4(void) {
    return;
}

// .text:0x800E591C size:0x24
void fn_800E591C(void) {
    return;
}

// .text:0x800E5940 size:0x9F0
void fn_800E5940(void) {
    return;
}
