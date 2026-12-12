#ifndef DIR_H
#define DIR_H

typedef void (*PGMFileCallback)(char *path, const char *filename, void *context);

/* Chama callback para cada arquivo .pgm; retorna a quantidade ou -1 em erro. */
int forEachPGMFile(const char *directory, PGMFileCallback callback,
                   void *context);

#endif
