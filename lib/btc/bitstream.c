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

#include "bitstream.h"

#include <math.h>

#define TOP_VALUE (1UL << 24)

void startEncoder(Coder *coder, unsigned char *data) {
    *coder = (Coder){0};
    coder->mode = ENCODE;
    coder->data = data;
    coder->range = 0xFFFFFFFFUL;
    coder->pending = 1;
}

static void shiftLow(Coder *coder) {
    if ((coder->low & 0xFFFFFFFFULL) < 0xFF000000ULL || (coder->low >> 32) != 0) {
        unsigned char carry = coder->low >> 32;
        unsigned char byte = coder->cache;
        do {
            coder->data[coder->position++] = byte + carry;
            byte = 0xFF;
        } while (--coder->pending);
        coder->cache = (coder->low >> 24) & 0xFF;
    }
    coder->pending++;
    coder->low = (coder->low << 8) & 0xFFFFFFFFULL;
}

void finishEncoder(Coder *coder) {
    for (int i = 0; i < 5; i++)
        shiftLow(coder);
}

void startDecoder(Coder *coder, unsigned char *data) {
    *coder = (Coder){0};
    coder->mode = DECODE;
    coder->data = data;
    coder->range = 0xFFFFFFFFUL;
    for (int i = 0; i < 5; i++)
        coder->code = ((coder->code << 8) | data[coder->position++]) & 0xFFFFFFFFUL;
}

double bitCost(unsigned short probability, int bit) {
    int chance = bit ? PROBABILITY_ONE - probability : probability;
    return -log2((double)chance / PROBABILITY_ONE);
}

int codeBit(Coder *coder, unsigned short *probability, int bit) {
    if (coder->mode == ESTIMATE) {
        coder->cost += bitCost(*probability, bit);
    } else {
        unsigned long bound = (coder->range >> 12) * *probability;
        if (coder->mode == ENCODE) {
            if (bit) {
                coder->low += bound;
                coder->range -= bound;
            } else {
                coder->range = bound;
            }
        } else if (coder->code < bound) {
            coder->range = bound;
            bit = 0;
        } else {
            coder->code -= bound;
            coder->range -= bound;
            bit = 1;
        }
        while (coder->range < TOP_VALUE) {
            coder->range <<= 8;
            if (coder->mode == ENCODE)
                shiftLow(coder);
            else
                coder->code = ((coder->code << 8) | coder->data[coder->position++]) & 0xFFFFFFFFUL;
        }
    }

    if (bit)
        *probability -= *probability >> 4;
    else
        *probability += (PROBABILITY_ONE - *probability) >> 4;
    return bit;
}

int validImageSide(long side) {
    return side == 128 || side == 256 || side == 512 || side == 1024;
}
