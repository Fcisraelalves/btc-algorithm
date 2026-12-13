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
#include "lib/btc/evaluator.h"
#include "lib/pgm/pgm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    struct pgm original = {0};
    struct pgm reconstructed = {0};
    BitStream stream = {0};

    if (argc != 4) {
        fprintf(stderr,
                "Uso: %s <original.pgm> <reconstruida.pgm> <bitstream.bin>\n",
                argv[0]);
        return 1;
    }

    readPGMImage(&original, argv[1]);
    readPGMImage(&reconstructed, argv[2]);

    if (original.mv <= 0 || original.mv > 255 ||
        reconstructed.mv <= 0 || reconstructed.mv > 255) {
        fprintf(stderr, "As imagens devem ter tons entre 0 e 255.\n");
        free(original.pData);
        free(reconstructed.pData);
        return 1;
    }

    if (!readBitStream(argv[3], &stream)) {
        fprintf(stderr, "Não foi possível ler o bitstream.\n");
        free(original.pData);
        free(reconstructed.pData);
        return 1;
    }

    if (original.c != reconstructed.c || original.r != reconstructed.r ||
        original.c != stream.imageWidth || original.r != stream.imageHeight) {
        fprintf(stderr, "As imagens e o bitstream têm dimensões diferentes.\n");
        freeBitStream(&stream);
        free(original.pData);
        free(reconstructed.pData);
        return 1;
    }

    double mse = calculateMSE(&original, &reconstructed);
    double psnr = calculatePSNR(mse);
    double bpp = calculateBPP(argv[3], original.c, original.r);
    long bytes = bitstreamFileSize(argv[3]);

    if (mse < 0.0 || psnr < 0.0 || bpp < 0.0 || bytes < 0) {
        fprintf(stderr, "Não foi possível calcular as métricas.\n");
        freeBitStream(&stream);
        free(original.pData);
        free(reconstructed.pData);
        return 1;
    }

    const char *imageName = strrchr(argv[1], '/');
    imageName = imageName == NULL ? argv[1] : imageName + 1;

    if (!appendResultsCSV("resultados.csv", imageName,
                          original.c, original.r, bytes, bpp, mse, psnr,
                          stream.blockWidth, stream.gaussianLevel ? 7 : 5,
                          stream.useSharpening)) {
        fprintf(stderr, "Não foi possível atualizar resultados.csv.\n");
        freeBitStream(&stream);
        free(original.pData);
        free(reconstructed.pData);
        return 1;
    }

    printf("MSE=%.6f, PSNR=%.6f dB, bpp=%.6f\n", mse, psnr, bpp);

    freeBitStream(&stream);
    free(original.pData);
    free(reconstructed.pData);
    return 0;
}
