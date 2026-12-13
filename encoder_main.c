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

#include "lib/btc/bitstream.h"
#include "lib/btc/encoder.h"
#include "lib/pgm/pgm.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    double targetBpp = argc == 4 ? atof(argv[3]) : 2.0;
    if (argc < 3 || argc > 4 || targetBpp < 0.3 || targetBpp > 8) {
        fprintf(stderr, "Uso: %s entrada.pgm saida.bin [bpp]\n", argv[0]);
        return 1;
    }

    struct pgm image = {0};
    readPGMImage(&image, argv[1]);
    if (image.c != image.r || !validImageSide(image.c) ||
        image.mv <= 0 || image.mv > 255) {
        fprintf(stderr, "Imagem fora do padrao: use 128, 256, 512 ou 1024.\n");
        free(image.pData);
        return 1;
    }

    int success = saveBitStream(argv[2], image.pData, image.c, targetBpp);
    free(image.pData);
    if (!success)
        fprintf(stderr, "Nao foi possivel salvar o bitstream.\n");
    return success ? 0 : 1;
}
