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

#include "lib/btc/encoder.h"
#include "lib/btc/decoder.h"
#include "lib/pgm/filters.h"
#include "lib/pgm/pgm.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int parseBlockWidth(const char *text, int *blockWidth) {
    char *end = NULL;
    long value = strtol(text, &end, 10);
    if (text[0] == '\0' || *end != '\0' || value < 4 || value > INT_MAX) {
        return 0;
    }

    *blockWidth = (int)value;
    return 1;
}

int main(int argc, char *argv[]) {
    struct pgm image = {0};
    struct pgm reconstructed = {0};
    BitStream stream = {0};
    int blockWidth = 4;
    int *bitmap = NULL;
    int gaussianStrength;
    int useSharpening;

    if ((argc != 3 && argc != 4) ||
        (argc == 4 && !parseBlockWidth(argv[3], &blockWidth))) {
        fprintf(stderr, "Uso: %s <entrada.pgm> <saida.bin> [larguraBloco]\n",
                argv[0]);
        return 1;
    }

    readPGMImage(&image, argv[1]);
    if (image.mv <= 0 || image.mv > 255) {
        fprintf(stderr, "Imagem deve ter tons entre 0 e 255.\n");
        free(image.pData);
        return 1;
    }

    bitmap = bitMap(image.pData, image.c, image.r, blockWidth);
    if (bitmap == NULL) {
        fprintf(stderr, "Imagem ou largura de bloco fora do padrão aceito.\n");
        free(image.pData);
        return 1;
    }

    if (!saveBitStream(argv[2], image.pData, bitmap,
                       image.c, image.r, blockWidth)) {
        fprintf(stderr, "Não foi possível gravar o bitstream.\n");
        free(bitmap);
        free(image.pData);
        return 1;
    }

    if (!readBitStream(argv[2], &stream) ||
        !decodeBitStream(&stream, &reconstructed)) {
        fprintf(stderr, "Não foi possível reconstruir o bitstream temporário.\n");
        freeBitStream(&stream);
        free(bitmap);
        free(image.pData);
        return 1;
    }

    if (!chooseAdaptiveFilters(&image, &reconstructed,
                               &gaussianStrength, &useSharpening) ||
        !setBitStreamFilterFlags(argv[2], blockWidth,
                                 gaussianStrength == 7, useSharpening)) {
        fprintf(stderr, "Não foi possível escolher filtros para o bitstream.\n");
        freeBitStream(&stream);
        free(reconstructed.pData);
        free(bitmap);
        free(image.pData);
        return 1;
    }

    freeBitStream(&stream);
    free(reconstructed.pData);
    free(bitmap);
    free(image.pData);
    return 0;
}
