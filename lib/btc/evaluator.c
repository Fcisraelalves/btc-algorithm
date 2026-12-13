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

#include "evaluator.h"
#include <stdio.h>
#include <math.h>

double calculateMSE(const struct pgm *original, const struct pgm *reconstructed) {
    if (original == NULL || reconstructed == NULL ||
        original->pData == NULL || reconstructed->pData == NULL ||
        original->c <= 0 || original->r <= 0 ||
        original->c != reconstructed->c || original->r != reconstructed->r)
    {
        return -1.0;
    }

    double squaredErrorSum = 0.0;

    for (int row = 0; row < original->r; ++row) {
        for (int column = 0; column < original->c; ++column) {
            int pixel = row * original->c + column;
            int difference = (int)original->pData[pixel] -
                             (int)reconstructed->pData[pixel];
            squaredErrorSum += (double)difference * difference;
        }
    }

    return squaredErrorSum / ((double)original->c * original->r);
}

double calculatePSNR(double mse) {
    if (mse < 0.0 || isnan(mse))
    {
        return -1.0;
    }
    if (mse == 0.0)
    {
        return INFINITY;
    }

    return 10.0 * log10((255.0 * 255.0) / mse);
}

double calculateBPP(const char *bitstreamFilename, int imageWidth, int imageHeight) {
    if (bitstreamFilename == NULL || imageWidth <= 0 || imageHeight <= 0)
    {
        return -1.0;
    }

    long fileSize = bitstreamFileSize(bitstreamFilename);
    if (fileSize < 0)
    {
        return -1.0;
    }

    double pixelCount = (double)imageWidth * (double)imageHeight;
    return 8.0 * (double)fileSize / pixelCount;
}

long bitstreamFileSize(const char *bitstreamFilename) {
    if (bitstreamFilename == NULL)
    {
        return -1L;
    }

    FILE *file = fopen(bitstreamFilename, "rb");
    if (file == NULL)
    {
        return -1L;
    }

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return -1L;
    }

    long fileSize = ftell(file);
    fclose(file);
    return fileSize;
}

int appendResultsCSV(const char *csvFilename, const char *imageName,
                     int imageWidth, int imageHeight, long bytes, double bpp,
                     double mse, double psnr, int blockWidth,
                     int gaussianStrength, int useSharpening) {
    if (csvFilename == NULL || imageName == NULL || imageWidth <= 0 ||
        imageHeight <= 0 || bytes < 0 || blockWidth <= 0 ||
        (gaussianStrength != 5 && gaussianStrength != 7) ||
        (useSharpening != 0 && useSharpening != 1)) {
        return 0;
    }

    FILE *file = fopen(csvFilename, "a+");
    if (file == NULL)
    {
        return 0;
    }

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return 0;
    }

    long currentSize = ftell(file);
    if (currentSize < 0)
    {
        fclose(file);
        return 0;
    }
    if (currentSize == 0 &&
        fputs("imagem,largura,altura,bytes,bpp,mse,psnr,parametros\n", file) == EOF)
    {
        fclose(file);
        return 0;
    }

    int result = fprintf(file,
                         "%s,%d,%d,%ld,%.4f,%.2f,%.2f,bloco=%d;par_tons=15bits;gaussiano=%d/16;nitidez=%d\n",
                         imageName, imageWidth, imageHeight, bytes, bpp, mse,
                         psnr, blockWidth, gaussianStrength, useSharpening);
    int closeResult = fclose(file);
    return result >= 0 && closeResult == 0;
}
