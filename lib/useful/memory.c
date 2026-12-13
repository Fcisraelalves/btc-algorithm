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

#include "memory.h"

#include <stdio.h>
#include <stdlib.h>

int alocateMemory(const int size, const unsigned char reset, int **ptr) {
    if (size <= 0 || ptr == NULL) {
        return 0;
    }

    if (reset) {
        *ptr = calloc(size, sizeof(int));
    } else {
        *ptr = malloc(size * sizeof(int));
    }

    if (*ptr == NULL) {
        puts("Sem memória suficiente!");
        return 0;
    }

    return 1;
}
