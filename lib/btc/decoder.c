/************************************************************
 * Alunos:
 * Francisco Israel Alves Barbosa - 20261045050116
 * Yudi Bezerra Barbosa - 20261045050400
 * Natyellen França de Sousa - 20261045050264
 * Maria Clara Damasceno Sales Melo - 20261045050477
 * Avaliação 04: Trabalho Final
 * 04.505.23 - 2026.2 - Prof. Daniel Ferreira
 * Compilador: GCC 13.3.0
 ************************************************************/

#include "decoder.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int readUint32(FILE *file, uint32_t *value) {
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


int supportedImageSide(uint32_t side) {
    return side == 128 || side == 256 || side == 512 || side == 1024;
}

int validDecoderBlockWidth(uint32_t blockWidth) {
    return blockWidth >= 4 && (blockWidth & (blockWidth - 1)) == 0;
}

int validDimensions(uint32_t width, uint32_t height,
                    uint32_t blockWidth) {
    return width == height && supportedImageSide(width) &&
           validDecoderBlockWidth(blockWidth) && blockWidth <= width;
}


typedef struct {
    int byte;
    int remaining;
} BitReader;

static int readBit(FILE *file, BitReader *reader) {
    if (reader->remaining == 0) {
        reader->byte = fgetc(file);
        if (reader->byte == EOF) {
            return EOF;
        }
        reader->remaining = 8;
    }
    return (reader->byte >> --reader->remaining) & 1;
}

static int readBlock15(FILE *file, BitReader *reader, BitStreamBlock *block,
                     int pixelCount) {
    unsigned int index = 0;
    for (int i = 0; i < 15; ++i) {
        int bit = readBit(file, reader);
        if (bit == EOF) {
            return 0;
        }
        index = (index << 1) | bit;
    }
    if (index >= 32640u) {
        return 0;
    }

 
    unsigned int left = 1, right = 255;
    while (left < right) {
        unsigned int mid = (left + right + 1) / 2;
        if (mid * (mid - 1) / 2 <= index) {
            left = mid;
        } else {
            right = mid - 1;
        }
    }
    block->highValue = (unsigned char)left;
    block->lowValue = (unsigned char)(index - left * (left - 1) / 2);
    block->bitmap = malloc((size_t)pixelCount * sizeof(*block->bitmap));
    if (block->bitmap == NULL) {
        return 0;
    }

    for (int i = 0; i < pixelCount; ++i) {
        block->bitmap[i] = readBit(file, reader);
        if (block->bitmap[i] == EOF) {
            return 0;
        }
    }
    return 1;
}

int readBlock(FILE *file, BitStreamBlock *block, int pixelCount) {
    if (!file || !block || pixelCount <= 0 || pixelCount > 1024 * 1024) {
        return 0;
    }
    long pos = ftell(file);
    if (pos < 0) {
        return 0;
    }
    BitReader reader = {0};
    if (pos > 16) {
        
        unsigned long long bits = (unsigned long long)(pos - 16) * 8;
        unsigned int pending = bits % (15u + pixelCount);
        if (pending > 7) {
            return 0;
        }
        if (pending != 0) {
            if (fseek(file, -1L, SEEK_CUR) != 0) {
                return 0;
            }
            reader.byte = fgetc(file);
            if (reader.byte == EOF) {
                return 0;
            }
            reader.remaining = (int)pending;
        }
    }
    return readBlock15(file, &reader, block, pixelCount);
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
    const unsigned char legacyMagic[4] = {'A', 'M', 'B', 'T'};
    const unsigned char oldFilterMagic[4] = {'A', 'M', 'B', '1'};
    const unsigned char adaptiveMagic[4] = {'A', 'M', 'B', '2'};
    uint32_t width;
    uint32_t height;
    uint32_t encodedBlockWidth;
    if (fread(magic, 1, sizeof(magic), file) != sizeof(magic) ||
        (memcmp(magic, legacyMagic, sizeof(magic)) != 0 &&
         memcmp(magic, oldFilterMagic, sizeof(magic)) != 0 &&
         memcmp(magic, adaptiveMagic, sizeof(magic)) != 0) ||
        !readUint32(file, &width) || !readUint32(file, &height) ||
        !readUint32(file, &encodedBlockWidth)) {
        fclose(file);
        return 0;
    }

    uint32_t blockWidth = encodedBlockWidth;
    if (memcmp(magic, adaptiveMagic, sizeof(magic)) == 0) {
        blockWidth = encodedBlockWidth >> 2;
        stream->gaussianLevel = (int)(encodedBlockWidth & 1u);
        stream->useSharpening = (int)((encodedBlockWidth >> 1) & 1u);
    } else if (memcmp(magic, oldFilterMagic, sizeof(magic)) == 0) {
        blockWidth = encodedBlockWidth >> 1;
        stream->gaussianLevel = 0;
        stream->useSharpening = (int)(encodedBlockWidth & 1u);
    } else {
        stream->gaussianLevel = 0;
        stream->useSharpening = 1;
    }

    if (!validDimensions(width, height, blockWidth)) {
        fclose(file);
        *stream = (BitStream){0};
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

    BitReader reader = {0}; 
    for (int blockIndex = 0; blockIndex < blockCount; ++blockIndex) {
        if (!readBlock15(file, &reader, &stream->blocks[blockIndex], pixelCount)) { 
            fclose(file);
            freeBitStream(stream);
            return 0;
        }
    }

    if (fgetc(file) != EOF || ferror(file)) {
        fclose(file);
        freeBitStream(stream);
        return 0;
    }
    fclose(file);
    return 1;
}


int validBitStreamGeometry(const BitStream *stream) {
    if (stream == NULL || stream->blocks == NULL ||
        stream->imageWidth != stream->imageHeight ||
        !supportedImageSide((uint32_t)stream->imageWidth) ||
        (stream->gaussianLevel != 0 && stream->gaussianLevel != 1) ||
        (stream->useSharpening != 0 && stream->useSharpening != 1) ||
        stream->blockWidth < 4 ||
        !validDecoderBlockWidth((uint32_t)stream->blockWidth) ||
        stream->blockWidth > stream->imageWidth) {
        return 0;
    }

    int blocksPerRow = stream->imageWidth / stream->blockWidth;
    int blocksPerColumn = stream->imageHeight / stream->blockWidth;
    return blocksPerRow == stream->blocksPerRow &&
           blocksPerColumn == stream->blocksPerColumn;
}


int validBlockBitmaps(const BitStream *stream) {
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
