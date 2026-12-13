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

#ifndef PGM_FILTERS_H
#define PGM_FILTERS_H

#include "pgm.h"

int smoothReconstructedImage(struct pgm *image, int gaussianStrength);
int sharpenReconstructedImage(struct pgm *image);
int chooseAdaptiveFilters(const struct pgm *original, struct pgm *reconstructed,
                          int *gaussianStrength, int *useSharpening);

#endif
