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

#ifndef BTC_DECODER_H
#define BTC_DECODER_H

#include "bitstream.h"
#include "../pgm/pgm.h"


int readBitStream(const char *filename, BitStream *stream);


int decodeBitStream(const BitStream *stream, struct pgm *image);
void freeBitStream(BitStream *stream);

#endif