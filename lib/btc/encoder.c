#include "encoder.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

int validBlock(int blockWidth, int imageWidth, int pixelCount,
               const unsigned char *blockStart) {
    if (blockStart == NULL || blockWidth <= 0 || imageWidth < blockWidth) {
        return 0;
    }
    if (blockWidth > INT_MAX / blockWidth) {
        return 0;
    }
    return pixelCount == blockWidth * blockWidth;
}

int validImageSide(int imageSide) {
    return imageSide == 128 || imageSide == 256 ||
           imageSide == 512 || imageSide == 1024;
}

int validEncoderBlockWidth(int blockWidth) {
    return blockWidth >= 4 && (blockWidth & (blockWidth - 1)) == 0;
}

int validImage(const unsigned char *pixels, int imageWidth,
               int imageHeight, int blockWidth) {
    if (pixels == NULL || imageWidth <= 0 || imageHeight <= 0 || blockWidth <= 0) {
        return 0;
    }
    if (imageWidth != imageHeight || !validImageSide(imageWidth) ||
        !validEncoderBlockWidth(blockWidth) || blockWidth > imageWidth) {
        return 0;
    }
    return 1;
}


double meanBlock(const unsigned char *pixels, int blockWidth, int imageWidth,
                 int pixelCount, const unsigned char *blockStart) {
    if (pixels == NULL || !validBlock(blockWidth, imageWidth, pixelCount,
                                      blockStart)) {
        return 0.0;
    }

    unsigned long long sum = 0;
    const unsigned char *rowStart = blockStart;
    for (int row = 0; row < blockWidth; ++row) {
        for (int col = 0; col < blockWidth; ++col) {
            sum += rowStart[col];
        }
        if (row + 1 < blockWidth) {
            rowStart += imageWidth;
        }
    }

    return (double)sum / pixelCount;
}

int *bitMap(const unsigned char *pixels, int imageWidth, int imageHeight,
            int blockWidth) {
    if (!validImage(pixels, imageWidth, imageHeight, blockWidth)) {
        return NULL;
    }

    int pixelCount = blockWidth * blockWidth;
    int imagePixelCount = imageWidth * imageHeight;
    int *bitmap = calloc((size_t)imagePixelCount, sizeof(*bitmap));
    if (bitmap == NULL) {
        return NULL;
    }

    for (int blockY = 0; blockY < imageHeight; blockY += blockWidth) {
        for (int blockX = 0; blockX < imageWidth; blockX += blockWidth) {
            const unsigned char *blockStart = pixels + blockY * imageWidth + blockX;
            double mean = meanBlock(pixels, blockWidth, imageWidth,
                                    pixelCount, blockStart);

            for (int row = 0; row < blockWidth; ++row) {
                const unsigned char *pixelRow = blockStart + row * imageWidth;
                int *bitmapRow = bitmap + (blockY + row) * imageWidth + blockX;
                for (int col = 0; col < blockWidth; ++col) {
                    bitmapRow[col] = pixelRow[col] >= mean ? 1 : 0;
                }
            }
        }
    }

    return bitmap;
}


int lowHighValues(const int *bitmap, int blockWidth, int imageWidth,
                  int pixelCount, const unsigned char *blockStart,
                  int *highValue, int *lowValue) {
    if (bitmap == NULL || highValue == NULL || lowValue == NULL ||
        !validBlock(blockWidth, imageWidth, pixelCount, blockStart)) {
        return 0;
    }

    unsigned long long highSum = 0;
    unsigned long long lowSum = 0;
    int highCount = 0;

    const unsigned char *pixelRow = blockStart;
    const int *bitmapRow = bitmap;
    for (int row = 0; row < blockWidth; ++row) {
        for (int col = 0; col < blockWidth; ++col) {
            if (bitmapRow[col] == 1) {
                highSum += pixelRow[col];
                ++highCount;
            } else if (bitmapRow[col] == 0) {
                lowSum += pixelRow[col];
            } else {
                return 0;
            }
        }
        if (row + 1 < blockWidth) {
            pixelRow += imageWidth;
            bitmapRow += imageWidth;
        }
    }

    if (highCount == 0 || highCount == pixelCount) {
        unsigned long long sum = highSum + lowSum;
        int mean = (int)((sum + pixelCount / 2) / pixelCount);
        *highValue = mean;
        *lowValue = mean;
        return 1;
    }

    int lowCount = pixelCount - highCount;
    *highValue = (int)((highSum + highCount / 2) / highCount);
    *lowValue = (int)((lowSum + lowCount / 2) / lowCount);

    return 1;
}


int writeUint32(FILE *file, uint32_t value) {
    unsigned char bytes[4] = {
        (unsigned char)(value & 0xff),
        (unsigned char)((value >> 8) & 0xff),
        (unsigned char)((value >> 16) & 0xff),
        (unsigned char)((value >> 24) & 0xff)
    };
    return fwrite(bytes, 1, sizeof(bytes), file) == sizeof(bytes);
}

int writeBlockBitmap(FILE *file, const int *bitmap, int blockWidth,
                     int imageWidth, int blockX, int blockY) {
    unsigned char packedByte = 0;
    int bitPosition = 0;

    for (int row = 0; row < blockWidth; ++row) {
        const int *mapPixel = bitmap + (blockY + row) * imageWidth + blockX;
        for (int col = 0; col < blockWidth; ++col) {
            packedByte |= (unsigned char)(mapPixel[col] << (7 - bitPosition));
            ++bitPosition;
            if (bitPosition == 8) {
                if (fwrite(&packedByte, 1, 1, file) != 1) {
                    return 0;
                }
                packedByte = 0;
                bitPosition = 0;
            }
        }
    }

    return bitPosition == 0 || fwrite(&packedByte, 1, 1, file) == 1;
}


typedef struct {
    unsigned char byte;
    int used;
} BitWriter;

static int writeBit(FILE *file, BitWriter *writer, int bit) {
    writer->byte |= (unsigned char)(bit << (7 - writer->used));
    if (++writer->used == 8) {
        if (fputc(writer->byte, file) == EOF) {
            return 0;
        }
        *writer = (BitWriter){0};
    }
    return 1;
}

static int writeBlock15(FILE *file, BitWriter *writer, const int *bitmapBlock,
                        int blockWidth, int imageWidth, int high, int low) {
  
    int uniform = high == low;
    int uniformBit = high != 0;
    if (uniform) {
        if (uniformBit) {
            --low;
        } else {
            high = 1;
        }
    }

    int invert = high < low;
    if (invert) {
        int temp = high;
        high = low;
        low = temp;
    }

    unsigned int index = (unsigned int)high * (high - 1) / 2 + low;
    for (int i = 14; i >= 0; --i) {
        if (!writeBit(file, writer, (index >> i) & 1)) {
            return 0;
        }
    }

    for (int row = 0; row < blockWidth; ++row) {
        const int *mapPixel = bitmapBlock + row * imageWidth;
        for (int col = 0; col < blockWidth; ++col) {
            int bit = uniform ? uniformBit : (mapPixel[col] ^ invert);
            if (!writeBit(file, writer, bit)) {
                return 0;
            }
        }
    }
    return 1;
}


int saveBitStream(const char *filename, const unsigned char *pixels,
                  const int *bitmap, int imageWidth, int imageHeight,
                  int blockWidth) {
    if (filename == NULL || bitmap == NULL ||
        !validImage(pixels, imageWidth, imageHeight, blockWidth)) {
        return 0;
    }

    for (int i = 0; i < imageWidth * imageHeight; ++i) {
        if (bitmap[i] != 0 && bitmap[i] != 1) {
            return 0;
        }
    }

    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        return 0;
    }

    BitWriter writer = {0}; 
    const unsigned char magic[4] = {'A', 'M', 'B', 'T'};
    int success = fwrite(magic, 1, sizeof(magic), file) == sizeof(magic);
    if (success) {
        success = writeUint32(file, (uint32_t)imageWidth);
    }
    if (success) {
        success = writeUint32(file, (uint32_t)imageHeight);
    }
    if (success) {
        success = writeUint32(file, (uint32_t)blockWidth);
    }
    int pixelCount = blockWidth * blockWidth;

    for (int blockY = 0; success && blockY < imageHeight; blockY += blockWidth) {
        for (int blockX = 0; success && blockX < imageWidth; blockX += blockWidth) {
            const unsigned char *blockStart = pixels + blockY * imageWidth + blockX;
            const int *bitmapBlock = bitmap + blockY * imageWidth + blockX;
            int highValue;
            int lowValue;

            success = lowHighValues(bitmapBlock, blockWidth, imageWidth,
                                    pixelCount, blockStart,
                                    &highValue, &lowValue);
            if (success) {
               
                success = writeBlock15(file, &writer, bitmapBlock, blockWidth,
                                       imageWidth, highValue, lowValue);
            }
        }
    }

  
    if (success && writer.used != 0) {
        success = fputc(writer.byte, file) != EOF;
    }

    if (fclose(file) != 0) {
        success = 0;
    }
    return success;
}
