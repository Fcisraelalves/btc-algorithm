#ifndef BTC_ENCODER_H
#define BTC_ENCODER_H

#include "bitstream.h"

#endif

double meanBlock(const unsigned char *pixels, int blockWidth, int imageWidth,
                 int pixelCount, const unsigned char *blockStart);
 
int *bitMap(const unsigned char *pixels, int imageWidth, int imageHeight,
            int blockWidth);

int lowHighValues(const int *bitmap, int blockWidth, int imageWidth,
                  int pixelCount, const unsigned char *blockStart,
                  int *highValue, int *lowValue);