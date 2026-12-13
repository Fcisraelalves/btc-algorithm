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
#include "lib/btc/encoder.h"
#include "lib/btc/evaluator.h"
#include "lib/btc/bitstream.h"
#include "lib/dir/dir.h"
#include "lib/dir/ttime.h"
#include "lib/pgm/pgm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    double targetBpp;
    int processedCount;
    int failedCount;
    double mseSum;
    double psnrSum;
    double bppSum;
    double maximumBpp;
} BatchMetrics;

int initializeResultsCSV(void) {
    FILE *file = fopen("resultados.csv", "w");
    if (file == NULL) {
        perror("resultados.csv");
        return 0;
    }

    int success = fputs("imagem,largura,altura,bytes,bpp,mse,psnr,parametros\n",
                        file) != EOF;
    if (fclose(file) != 0) {
        success = 0;
    }
    return success;
}

int createOutputPaths(const char *filename, char *bitstreamPath,
                      size_t bitstreamPathSize, char *imagePath,
                      size_t imagePathSize) {
    const char *extension = strrchr(filename, '.');
    size_t stemLength = extension == NULL
        ? strlen(filename)
        : (size_t)(extension - filename);

    int bitstreamLength = snprintf(bitstreamPath, bitstreamPathSize,
                                   "output/compressed/%.*s.bin",
                                   (int)stemLength, filename);
    int imageLength = snprintf(imagePath, imagePathSize,
                               "output/reconstructed/%.*s-r.pgm",
                               (int)stemLength, filename);
    return bitstreamLength >= 0 && (size_t)bitstreamLength < bitstreamPathSize &&
           imageLength >= 0 && (size_t)imageLength < imagePathSize;
}

void processImage(char *inputPath, const char *filename, void *context) {
    BatchMetrics *metrics = context;
    struct pgm inputImage = {0};
    struct pgm reconstructedImage = {0};
    char bitstreamPath[4096];
    char reconstructedPath[4096];
    int succeeded = 0;

    if (!createOutputPaths(filename, bitstreamPath, sizeof(bitstreamPath),
                           reconstructedPath, sizeof(reconstructedPath))) {
        fprintf(stderr, "Caminho de saída muito longo: %s\n", filename);
        goto cleanup;
    }

    readPGMImage(&inputImage, inputPath);
    if (inputImage.c != inputImage.r || !validImageSide(inputImage.c) ||
        inputImage.mv <= 0 || inputImage.mv > 255) {
        fprintf(stderr, "Imagem fora do padrão aceito: %s.\n", filename);
        goto cleanup;
    }

    if (!saveBitStream(bitstreamPath, inputImage.pData, inputImage.c,
                       metrics->targetBpp)) {
        fprintf(stderr, "Não foi possível salvar o bitstream de %s.\n", filename);
        goto cleanup;
    }

    if (!decodeFile(bitstreamPath, &reconstructedImage)) {
        fprintf(stderr, "Não foi possível reconstruir %s.\n", filename);
        goto cleanup;
    }

    writePGMImage(&reconstructedImage, reconstructedPath);

    double mse = calculateMSE(&inputImage, &reconstructedImage);
    double psnr = calculatePSNR(mse);
    double bpp = calculateBPP(bitstreamPath, inputImage.c, inputImage.r);
    long bytes = bitstreamFileSize(bitstreamPath);
    if (mse < 0.0 || psnr < 0.0 || bpp < 0.0 || bytes < 0) {
        fprintf(stderr, "Não foi possível calcular métricas para %s.\n", filename);
        goto cleanup;
    }

    if (!appendResultsCSV("resultados.csv", filename, inputImage.c, inputImage.r,
                          bytes, bpp, mse, psnr)) {
        fprintf(stderr, "Não foi possível registrar métricas para %s.\n", filename);
        goto cleanup;
    }

    printf("%s: MSE=%.6f, PSNR=%.6f dB, bpp=%.6f\n",
           filename, mse, psnr, bpp);
    metrics->mseSum += mse;
    metrics->psnrSum += psnr;
    metrics->bppSum += bpp;
    if (bpp > metrics->maximumBpp) {
        metrics->maximumBpp = bpp;
    }
    ++metrics->processedCount;
    succeeded = 1;

cleanup:
    if (!succeeded) {
        ++metrics->failedCount;
    }
    free(inputImage.pData);
    free(reconstructedImage.pData);
}

int main(int argc, char *argv[]) {
    double targetBpp = argc > 1 ? atof(argv[1]) : 2.0;
    const char *imageDirectory = argc > 2 ? argv[2] : "pgm_images";
    if (argc > 3 || targetBpp < 0.3 || targetBpp > 8) {
        fprintf(stderr, "Uso: %s [bpp] [pastaImagens]\n", argv[0]);
        return 1;
    }

    if (!initializeResultsCSV()) {
        return 1;
    }

    BatchMetrics metrics = {0};
    metrics.targetBpp = targetBpp;
    Timer timer;
    startTimer(&timer);

    int fileCount = forEachPGMFile(imageDirectory, processImage, &metrics);
    if (fileCount < 0) {
        return 1;
    }

    double seconds = elapsedSeconds(&timer);
    printf("\nImagens encontradas: %d\n", fileCount);
    printf("Imagens processadas: %d\n", metrics.processedCount);
    printf("Imagens com falha: %d\n", metrics.failedCount);
    if (metrics.processedCount > 0) {
        printf("MSE médio: %.6f\n",
               metrics.mseSum / metrics.processedCount);
        printf("PSNR médio: %.6f dB\n",
               metrics.psnrSum / metrics.processedCount);
        printf("bpp médio: %.6f\n",
               metrics.bppSum / metrics.processedCount);
        printf("bpp máximo: %.6f\n", metrics.maximumBpp);
    }
    if (seconds >= 0.0) {
        printf("Tempo total: %.3f s\n", seconds);
    }

    return metrics.failedCount == 0 ? 0 : 1;
}
