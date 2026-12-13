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

#ifndef DIR_H
#define DIR_H

typedef void (*PGMFileCallback)(char *path, const char *filename, void *context);

/* Chama callback para cada arquivo .pgm; retorna a quantidade ou -1 em erro. */
int forEachPGMFile(const char *directory, PGMFileCallback callback,
                   void *context);

#endif
