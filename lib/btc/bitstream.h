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

typedef struct {
    unsigned char highValue;
    unsigned char lowValue;
    int *bitmap;
} BitStreamBlock;

typedef struct {
    int imageWidth;
    int imageHeight;
    int blockWidth;
    int gaussianLevel;
    int useSharpening;
    int blocksPerRow;
    int blocksPerColumn;
    BitStreamBlock *blocks;
} BitStream;

#endif
