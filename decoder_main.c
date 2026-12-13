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

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s entrada.bin reconstruida.pgm\n", argv[0]);
        return 1;
    }

    struct pgm image = {0};
    if (!decodeFile(argv[1], &image)) {
        fprintf(stderr, "Bitstream invalido.\n");
        return 1;
    }

    writePGMImage(&image, argv[2]);
    free(image.pData);
    return 0;
}
