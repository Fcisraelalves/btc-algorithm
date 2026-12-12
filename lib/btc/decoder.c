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
