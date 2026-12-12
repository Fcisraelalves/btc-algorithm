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
