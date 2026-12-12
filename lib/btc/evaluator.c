#include "evaluator.h"
#include <stdio.h>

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