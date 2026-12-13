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

#ifndef BTC_EVALUATOR_H
#define BTC_EVALUATOR_H

#include "../pgm/pgm.h"

double calculateMSE(const struct pgm *original, const struct pgm *reconstructed);

double calculatePSNR(double mse);

double calculateBPP(const char *bitstreamFilename, int imageWidth, int imageHeight);

long bitstreamFileSize(const char *bitstreamFilename);

int appendResultsCSV(const char *csvFilename, const char *imageName,
                     int imageWidth, int imageHeight, long bytes, double bpp,
                     double mse, double psnr, int blockWidth,
                     int gaussianStrength, int useSharpening);

#endif
