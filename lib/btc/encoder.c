#include "encoder.h"
#include "../useful/memory.h"

#include <limits.h>
#include <stdio.h>

static int validBlock(int blockWidth, int imageWidth, int pixelCount,
                      const unsigned char *blockStart) {
    if (blockStart == NULL || blockWidth <= 0 || imageWidth < blockWidth) {
        return 0;
    }
    if (blockWidth > INT_MAX / blockWidth) {
        return 0;
    }
    return pixelCount == blockWidth * blockWidth;
}

static int validImageSide(int imageSide) {
    return imageSide == 128 || imageSide == 256 ||
           imageSide == 512 || imageSide == 1024;
}


static int validImage(const unsigned char *pixels, int imageWidth,
                      int imageHeight, int blockWidth) {
    if (pixels == NULL || imageWidth <= 0 || imageHeight <= 0 || blockWidth <= 0) {
        return 0;
    }
    if (imageWidth != imageHeight || !validImageSide(imageWidth) ||
        !validBlockWidth(blockWidth) || blockWidth > imageWidth) {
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
    int *bitmap = NULL;
    if (!alocateMemory(imagePixelCount, 1, &bitmap)) {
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