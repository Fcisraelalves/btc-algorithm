#ifndef BTC_BITSTREAM_H
#define BTC_BITSTREAM_H

typedef struct {
    unsigned char highValue;
    unsigned char lowValue;
    int *bitmap;
} BitStreamBlock;

typedef struct {
    int imageWidth;
    int imageHeight;
    int blockWidth;
    int blocksPerRow;
    int blocksPerColumn;
    BitStreamBlock *blocks;
} BitStream;

#endif
