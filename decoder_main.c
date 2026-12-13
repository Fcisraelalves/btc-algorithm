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

#include "lib/btc/decoder.h"
#include "lib/pgm/filters.h"
#include "lib/pgm/pgm.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    BitStream stream = {0};
    struct pgm image = {0};

    if (argc != 3) {
        fprintf(stderr, "Uso: %s <entrada.bin> <saida.pgm>\n", argv[0]);
        return 1;
    }

    if (!readBitStream(argv[1], &stream)) {
        fprintf(stderr, "Não foi possível ler o bitstream.\n");
        return 1;
    }

    if (!decodeBitStream(&stream, &image)) {
        fprintf(stderr, "Não foi possível reconstruir a imagem.\n");
        freeBitStream(&stream);
        return 1;
    }

    int gaussianStrength = stream.gaussianLevel ? 7 : 5;
    if (!smoothReconstructedImage(&image, gaussianStrength)) {
        fprintf(stderr, "Não foi possível aplicar o filtro gaussiano.\n");
        freeBitStream(&stream);
        free(image.pData);
        return 1;
    }
    if (stream.useSharpening && !sharpenReconstructedImage(&image)) {
        fprintf(stderr, "Não foi possível aplicar o filtro de nitidez.\n");
        freeBitStream(&stream);
        free(image.pData);
        return 1;
    }

    writePGMImage(&image, argv[2]);
    freeBitStream(&stream);
    free(image.pData);
    return 0;
}
