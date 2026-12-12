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