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

#ifndef BTC_BITSTREAM_H
#define BTC_BITSTREAM_H

#include <stddef.h>

#define HEADER_SIZE 16
#define ROOT_BLOCK 16
#define MIN_BLOCK 4
#define PROBABILITY_ONE 4096

typedef enum { ESTIMATE, ENCODE, DECODE } CoderMode;

typedef struct {
    CoderMode mode;
    double cost;
    unsigned char *data;
    size_t position;
    unsigned long long low;
    unsigned long range;
    unsigned long code;
    unsigned char cache;
    long pending;
} Coder;

void startEncoder(Coder *coder, unsigned char *data);
void finishEncoder(Coder *coder);
void startDecoder(Coder *coder, unsigned char *data);
double bitCost(unsigned short probability, int bit);
int codeBit(Coder *coder, unsigned short *probability, int bit);
int validImageSide(long side);

#endif
