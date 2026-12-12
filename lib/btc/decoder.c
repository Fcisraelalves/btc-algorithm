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


int readBitStream(const char *filename, BitStream *stream) {
    if (filename == NULL || stream == NULL) {
        return 0;
    }
    *stream = (BitStream){0};

    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        return 0;
    }

    unsigned char magic[4];
    const unsigned char expectedMagic[4] = {'A', 'M', 'B', 'T'};
    uint32_t width;
    uint32_t height;
    uint32_t blockWidth;
    if (fread(magic, 1, sizeof(magic), file) != sizeof(magic) ||
        memcmp(magic, expectedMagic, sizeof(magic)) != 0 ||
        !readUint32(file, &width) || !readUint32(file, &height) ||
        !readUint32(file, &blockWidth)) {
        fclose(file);
        return 0;
    }

    if (!validDimensions(width, height, blockWidth)) {
        fclose(file);
        return 0;
    }

    stream->imageWidth = (int)width;
    stream->imageHeight = (int)height;
    stream->blockWidth = (int)blockWidth;
    stream->blocksPerRow = stream->imageWidth / stream->blockWidth;
    stream->blocksPerColumn = stream->imageHeight / stream->blockWidth;

    if (stream->blocksPerRow > INT_MAX / stream->blocksPerColumn) {
        fclose(file);
        *stream = (BitStream){0};
        return 0;
    }

    int blockCount = stream->blocksPerRow * stream->blocksPerColumn;
    int pixelCount = stream->blockWidth * stream->blockWidth;
    stream->blocks = calloc((size_t)blockCount, sizeof(*stream->blocks));
    if (stream->blocks == NULL) {
        fclose(file);
        *stream = (BitStream){0};
        return 0;
    }

    for (int blockIndex = 0; blockIndex < blockCount; ++blockIndex) {
        if (!readBlock(file, &stream->blocks[blockIndex], pixelCount)) {
            fclose(file);
            freeBitStream(stream);
            return 0;
        }
    }

    fclose(file);
    return 1;
}


static int validBitStreamGeometry(const BitStream *stream) {
    if (stream == NULL || stream->blocks == NULL ||
        stream->imageWidth != stream->imageHeight ||
        !supportedImageSide((uint32_t)stream->imageWidth) ||
        stream->blockWidth < 4 ||
        !validBlockWidth((uint32_t)stream->blockWidth) ||
        stream->blockWidth > stream->imageWidth) {
        return 0;
    }

    int blocksPerRow = stream->imageWidth / stream->blockWidth;
    int blocksPerColumn = stream->imageHeight / stream->blockWidth;
    return blocksPerRow == stream->blocksPerRow &&
           blocksPerColumn == stream->blocksPerColumn;
}


static int validBlockBitmaps(const BitStream *stream) {
    int blockCount = stream->blocksPerRow * stream->blocksPerColumn;
    int pixelsPerBlock = stream->blockWidth * stream->blockWidth;

    for (int blockIndex = 0; blockIndex < blockCount; ++blockIndex) {
        const int *bitmap = stream->blocks[blockIndex].bitmap;
        if (bitmap == NULL) {
            return 0;
        }
        for (int i = 0; i < pixelsPerBlock; ++i) {
            if (bitmap[i] != 0 && bitmap[i] != 1) {
                return 0;
            }
        }
    }
    return 1;
}


int decodeBitStream(const BitStream *stream, struct pgm *image) {
    if (image == NULL || !validBitStreamGeometry(stream) ||
        !validBlockBitmaps(stream)) {
        return 0;
    }

    int blocksPerRow = stream->imageWidth / stream->blockWidth;
    int blockCount = stream->blocksPerRow * stream->blocksPerColumn;
    int imagePixelCount = stream->imageWidth * stream->imageHeight;

    unsigned char *pixels = malloc((size_t)imagePixelCount * sizeof(*pixels));
    if (pixels == NULL) {
        return 0;
    }

    for (int blockIndex = 0; blockIndex < blockCount; ++blockIndex) {
        int blockX = (blockIndex % blocksPerRow) * stream->blockWidth;
        int blockY = (blockIndex / blocksPerRow) * stream->blockWidth;
        const BitStreamBlock *block = &stream->blocks[blockIndex];

        for (int row = 0; row < stream->blockWidth; ++row) {
            for (int col = 0; col < stream->blockWidth; ++col) {
                int blockPixel = row * stream->blockWidth + col;
                int imagePixel = (blockY + row) * stream->imageWidth + blockX + col;
                pixels[imagePixel] = block->bitmap[blockPixel]
                    ? block->highValue
                    : block->lowValue;
            }
        }
    }

    image->tipo = 5;
    image->c = stream->imageWidth;
    image->r = stream->imageHeight;
    image->mv = 255;
    image->pData = pixels;
    return 1;
}