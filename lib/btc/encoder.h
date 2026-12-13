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

#ifndef BTC_ENCODER_H
#define BTC_ENCODER_H

#include "bitstream.h"

double meanBlock(const unsigned char *pixels, int blockWidth, int imageWidth,
                 int pixelCount, const unsigned char *blockStart);

/* Retorna o bitmap alocado, ou NULL se os argumentos/alocação forem inválidos. */
int *bitMap(const unsigned char *pixels, int imageWidth, int imageHeight,
            int blockWidth);

/* bitmap deve apontar para o início do bloco dentro do mapa global. */
/* Retorna 1 em caso de sucesso e 0 para argumentos inválidos. */
int lowHighValues(const int *bitmap, int blockWidth, int imageWidth,
                  int pixelCount, const unsigned char *blockStart,
                  int *highValue, int *lowValue);

/* Grava cabeçalho, tons por bloco e bitmap compactado em bits. */
int saveBitStream(const char *filename, const unsigned char *pixels,
                  const int *bitmap, int imageWidth, int imageHeight,
                  int blockWidth);

int setBitStreamFilterFlags(const char *filename, int blockWidth,
                            int gaussianLevel, int useSharpening);

#endif
