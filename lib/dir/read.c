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

#include "dir.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int isPGMFile(const char *filename) {
    const char *extension = strrchr(filename, '.');
    return extension != NULL && strcmp(extension, ".pgm") == 0;
}

int forEachPGMFile(const char *directory, PGMFileCallback callback,
                   void *context) {
    if (directory == NULL || callback == NULL) {
        return -1;
    }

    DIR *dir = opendir(directory);
    if (dir == NULL) {
        perror(directory);
        return -1;
    }

    int fileCount = 0;
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.' || !isPGMFile(entry->d_name)) {
            continue;
        }

        size_t pathLength = strlen(directory) + strlen(entry->d_name) + 2;
        char *path = malloc(pathLength);
        if (path == NULL) {
            closedir(dir);
            return -1;
        }

        snprintf(path, pathLength, "%s/%s", directory, entry->d_name);
        callback(path, entry->d_name, context);
        free(path);
        ++fileCount;
    }

    closedir(dir);
    return fileCount;
}
