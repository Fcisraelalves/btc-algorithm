#ifndef BTC_DECODER_H
#define BTC_DECODER_H

#include "bitstream.h"
#include "../pgm/pgm.h"


int readBitStream(const char *filename, BitStream *stream);


int decodeBitStream(const BitStream *stream, struct pgm *image);
void freeBitStream(BitStream *stream);

#endif