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

#include "ttime.h"

void startTimer(Timer *timer) {
    if (timer != 0) {
        timer->start = clock();
    }
}

double elapsedSeconds(const Timer *timer) {
    if (timer == 0 || timer->start == (clock_t)-1) {
        return -1.0;
    }

    clock_t end = clock();
    if (end == (clock_t)-1) {
        return -1.0;
    }

    return (double)(end - timer->start) / CLOCKS_PER_SEC;
}
