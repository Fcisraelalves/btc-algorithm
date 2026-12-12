#include "decoder.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


static int readUint32(FILE *file, uint32_t *value) {
    unsigned char bytes[4];
    if (fread(bytes, 1, sizeof(bytes), file) != sizeof(bytes)) {
        return 0;
    }

    *value = (uint32_t)bytes[0] |
             ((uint32_t)bytes[1] << 8) |
             ((uint32_t)bytes[2] << 16) |
             ((uint32_t)bytes[3] << 24);
    return 1;
}


static int supportedImageSide(uint32_t side) {
    return side == 128 || side == 256 || side == 512 || side == 1024;
}

static int validBlockWidth(uint32_t blockWidth) {
    return blockWidth >= 4 && (blockWidth & (blockWidth - 1)) == 0;
}

static int validDimensions(uint32_t width, uint32_t height,
                           uint32_t blockWidth) {
    return width == height && supportedImageSide(width) &&
           validBlockWidth(blockWidth) && blockWidth <= width;
}


static int readBlock(FILE *file, BitStreamBlock *block, int pixelCount) {
    unsigned char tones[2];
    if (fread(tones, 1, sizeof(tones), file) != sizeof(tones)) {
        return 0;
    }

    block->highValue = tones[0];
    block->lowValue = tones[1];
    block->bitmap = malloc((size_t)pixelCount * sizeof(*block->bitmap));
    if (block->bitmap == NULL) {
        return 0;
    }

    unsigned char packedByte = 0;
    for (int i = 0; i < pixelCount; ++i) {
        if (i % 8 == 0 && fread(&packedByte, 1, 1, file) != 1) {
            return 0;
        }
        block->bitmap[i] = (packedByte >> (7 - i % 8)) & 1;
    }

    return 1;
}


void freeBitStream(BitStream *stream) {
    if (stream == NULL) {
        return;
    }

    if (stream->blocks != NULL && stream->blocksPerRow > 0 &&
        stream->blocksPerColumn > 0) {
        int blockCount = stream->blocksPerRow * stream->blocksPerColumn;
        for (int i = 0; i < blockCount; ++i) {
            free(stream->blocks[i].bitmap);
        }
    }
    free(stream->blocks);
    *stream = (BitStream){0};
}