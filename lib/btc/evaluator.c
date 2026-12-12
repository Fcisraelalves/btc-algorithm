#include "evaluator.h"
#include <stdio.h>
#include <math.h>

double calculateMSE(const struct pgm *original, const struct pgm *reconstructed) {
    if (original == NULL || reconstructed == NULL ||
        original->pData == NULL || reconstructed->pData == NULL ||
        original->c <= 0 || original->r <= 0 ||
        original->c != reconstructed->c || original->r != reconstructed->r) {
        return -1.0;
    }

    size_t pixelCount = (size_t)original->c * (size_t)original->r;
    double squaredErrorSum = 0.0;

    for (size_t i = 0; i < pixelCount; ++i) {
        int difference = (int)original->pData[i] - (int)reconstructed->pData[i];
        squaredErrorSum += (double)difference * difference;
    }

    return squaredErrorSum / (double)pixelCount;
}

double calculatePSNR(double mse) {
    if (mse < 0.0 || isnan(mse)) {
        return -1.0;
    }
    if (mse == 0.0) {
        return INFINITY;
    }

    return 10.0 * log10((255.0 * 255.0) / mse);
}

long bitstreamFileSize(const char *bitstreamFilename) {
    if (bitstreamFilename == NULL) {
        return -1L;
    }

    FILE *file = fopen(bitstreamFilename, "rb");
    if (file == NULL) {
        return -1L;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return -1L;
    }

    long fileSize = ftell(file);
    fclose(file);
    return fileSize;
}