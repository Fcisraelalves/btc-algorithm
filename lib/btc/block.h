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

#ifndef BTC_BLOCK_H
#define BTC_BLOCK_H

#include "bitstream.h"

#define MAX_MODE 3
#define MAX_LEVELS 8
#define MEAN_STEP 3
#define DIFF_STEP 4
#define MAX_DIFF 63
#define MAP_PENALTY 0.3

typedef struct {
    unsigned short split[8];
    unsigned short flat[8];
    unsigned short four[8];
    unsigned short eight[8];
    unsigned short zero[2];
    unsigned short sign[2];
    unsigned short length[2][10];
    unsigned short tail[2][10][10];
    unsigned short firstBit[MAX_MODE + 1][32];
    unsigned short nextBit[MAX_MODE + 1][64];
} Models;

typedef struct {
    int mode;
    int meanDelta;
    int diff;
    unsigned char levels[ROOT_BLOCK * ROOT_BLOCK];
} Leaf;

typedef struct {
    Coder coder;
    Models models;
    const unsigned char *original;
    unsigned char *image;
    int width;
    double lambda;
} Codec;

void resetCodec(Codec *codec);
int log2Side(int size);
int clampTone(int value);
void buildTones(int mean, int diff, int mode, int *tone);
int predictMean(const Codec *codec, int x, int y, int size);
void codeLeaf(Codec *codec, int x, int y, int size, Leaf *leaf);

#endif
