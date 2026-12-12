#ifndef BTC_EVALUATOR_H
#define BTC_EVALUATOR_H

#include "../pgm/pgm.h"

double calculateMSE(const struct pgm *original, const struct pgm *reconstructed);

double calculatePSNR(double mse);

long bitstreamFileSize(const char *bitstreamFilename);

double calculateBPP(const char *bitstreamFilename, int imageWidth, int imageHeight);

#endif