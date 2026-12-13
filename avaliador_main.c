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

#include "lib/btc/evaluator.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Uso: %s entrada.pgm reconstruida.pgm saida.bin\n", argv[0]);
        return 1;
    }

    struct pgm original = {0}, rebuilt = {0};
    readPGMImage(&original, argv[1]);
    readPGMImage(&rebuilt, argv[2]);

    double mse = calculateMSE(&original, &rebuilt);
    double psnr = calculatePSNR(mse);
    double bpp = calculateBPP(argv[3], original.c, original.r);
    long bytes = bitstreamFileSize(argv[3]);
    const char *slash = strrchr(argv[1], '/');
    const char *name = slash == NULL ? argv[1] : slash + 1;

    int success = mse >= 0 && bpp >= 0 &&
        appendResultsCSV("resultados.csv", name, original.c, original.r,
                         bytes, bpp, mse, psnr);
    if (success)
        printf("MSE=%.2f PSNR=%.2f bpp=%.4f\n", mse, psnr, bpp);

    free(original.pData);
    free(rebuilt.pData);
    return success ? 0 : 1;
}
