#ifndef BTC_EVALUATOR_H
#define BTC_EVALUATOR_H

#include "../pgm/pgm.h"

double calculateMSE(const struct pgm *original, const struct pgm *reconstructed);

double calculatePSNR(double mse);

double calculateBPP(const char *bitstreamFilename, int imageWidth, int imageHeight);

long bitstreamFileSize(const char *bitstreamFilename);

int appendResultsCSV(const char *csvFilename, const char *imageName, int imageWidth, int imageHeight, long bytes, double bpp, double mse, double psnr, int blockWidth);

#endif