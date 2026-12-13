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

#include "filters.h"

#include "../btc/evaluator.h"

#include <float.h>
#include <stdlib.h>
#include <string.h>

int smoothReconstructedImage(struct pgm *image, int gaussianStrength) {
    if (image == NULL || image->pData == NULL || image->c <= 0 || image->r <= 0 ||
        (gaussianStrength != 5 && gaussianStrength != 7)) {
        return 0;
    }

    size_t pixelCount = (size_t)image->c * image->r;
    unsigned char *smoothed = malloc(pixelCount);
    if (smoothed == NULL) {
        return 0;
    }

    for (int y = 0; y < image->r; ++y) {
        for (int x = 0; x < image->c; ++x) {
            int weightedSum = 0;
            for (int dy = -1; dy <= 1; ++dy) {
                int row = y + dy;
                if (row < 0) row = 0;
                if (row >= image->r) row = image->r - 1;

                for (int dx = -1; dx <= 1; ++dx) {
                    int col = x + dx;
                    if (col < 0) col = 0;
                    if (col >= image->c) col = image->c - 1;

                    int weight = (dx == 0 ? 2 : 1) * (dy == 0 ? 2 : 1);
                    weightedSum += weight * image->pData[row * image->c + col];
                }
            }

            size_t index = (size_t)y * image->c + x;
            int gaussianValue = (weightedSum + 8) / 16;
            int originalValue = image->pData[index];
            if (abs(gaussianValue - originalValue) <= 48) {
                originalValue = ((16 - gaussianStrength) * originalValue +
                                 gaussianStrength * gaussianValue + 8) / 16;
            }
            smoothed[index] = (unsigned char)originalValue;
        }
    }

    memcpy(image->pData, smoothed, pixelCount);
    free(smoothed);
    return 1;
}

int sharpenReconstructedImage(struct pgm *image) {
    if (image == NULL || image->pData == NULL || image->c <= 0 || image->r <= 0) {
        return 0;
    }

    size_t pixelCount = (size_t)image->c * image->r;
    unsigned char *sharpened = malloc(pixelCount);
    if (sharpened == NULL) {
        return 0;
    }

    for (int y = 0; y < image->r; ++y) {
        for (int x = 0; x < image->c; ++x) {
            int weightedSum = 0;
            for (int dy = -1; dy <= 1; ++dy) {
                int row = y + dy;
                if (row < 0) row = 0;
                if (row >= image->r) row = image->r - 1;

                for (int dx = -1; dx <= 1; ++dx) {
                    int col = x + dx;
                    if (col < 0) col = 0;
                    if (col >= image->c) col = image->c - 1;

                    int weight = (dx == 0 ? 2 : 1) * (dy == 0 ? 2 : 1);
                    weightedSum += weight * image->pData[row * image->c + col];
                }
            }

            size_t index = (size_t)y * image->c + x;
            int originalValue = image->pData[index];
            int gaussianValue = (weightedSum + 8) / 16;
            int difference = originalValue - gaussianValue;
            int adjustment = (6 * difference + (difference >= 0 ? 8 : -8)) / 16;
            int sharpenedValue = originalValue + adjustment;
            if (sharpenedValue < 0) sharpenedValue = 0;
            if (sharpenedValue > 255) sharpenedValue = 255;
            sharpened[index] = (unsigned char)sharpenedValue;
        }
    }

    memcpy(image->pData, sharpened, pixelCount);
    free(sharpened);
    return 1;
}

int chooseAdaptiveFilters(const struct pgm *original, struct pgm *reconstructed,
                          int *gaussianStrength, int *useSharpening) {
    if (original == NULL || reconstructed == NULL || gaussianStrength == NULL ||
        useSharpening == NULL || original->pData == NULL ||
        reconstructed->pData == NULL || original->c != reconstructed->c ||
        original->r != reconstructed->r || original->c <= 0 || original->r <= 0) {
        return 0;
    }

    size_t pixelCount = (size_t)reconstructed->c * reconstructed->r;
    unsigned char *originalReconstruction = malloc(pixelCount);
    unsigned char *bestReconstruction = malloc(pixelCount);
    if (originalReconstruction == NULL || bestReconstruction == NULL) {
        free(originalReconstruction);
        free(bestReconstruction);
        return 0;
    }

    memcpy(originalReconstruction, reconstructed->pData, pixelCount);
    double bestMSE = DBL_MAX;
    int bestGaussianStrength = 5;
    int bestSharpening = 0;
    int foundResult = 0;

    for (int gaussianLevel = 0; gaussianLevel <= 1; ++gaussianLevel) {
        int currentGaussianStrength = gaussianLevel == 0 ? 5 : 7;
        for (int sharpening = 0; sharpening <= 1; ++sharpening) {
            memcpy(reconstructed->pData, originalReconstruction, pixelCount);

            if (!smoothReconstructedImage(reconstructed,
                                         currentGaussianStrength)) {
                memcpy(reconstructed->pData, originalReconstruction, pixelCount);
                free(originalReconstruction);
                free(bestReconstruction);
                return 0;
            }
            if (sharpening && !sharpenReconstructedImage(reconstructed)) {
                memcpy(reconstructed->pData, originalReconstruction, pixelCount);
                free(originalReconstruction);
                free(bestReconstruction);
                return 0;
            }

            double mse = calculateMSE(original, reconstructed);
            if (mse < 0.0) {
                memcpy(reconstructed->pData, originalReconstruction, pixelCount);
                free(originalReconstruction);
                free(bestReconstruction);
                return 0;
            }

            if (mse < bestMSE) {
                bestMSE = mse;
                bestGaussianStrength = currentGaussianStrength;
                bestSharpening = sharpening;
                memcpy(bestReconstruction, reconstructed->pData, pixelCount);
                foundResult = 1;
            }
        }
    }

    if (foundResult) {
        memcpy(reconstructed->pData, bestReconstruction, pixelCount);
        *gaussianStrength = bestGaussianStrength;
        *useSharpening = bestSharpening;
    } else {
        memcpy(reconstructed->pData, originalReconstruction, pixelCount);
    }

    free(originalReconstruction);
    free(bestReconstruction);
    return foundResult;
}
