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

#include "decoder.h"
#include "block.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void decodeBlock(Codec *codec, int x, int y, int size) {
    if (size > MIN_BLOCK &&
        codeBit(&codec->coder, &codec->models.split[log2Side(size)], 0)) {
        int half = size / 2;
        for (int i = 0; i < 4; i++)
            decodeBlock(codec, x + (i % 2) * half, y + (i / 2) * half, half);
        return;
    }
    Leaf leaf = {0};
    codeLeaf(codec, x, y, size, &leaf);
}

static unsigned long getUint32(const unsigned char *bytes) {
    unsigned long value = 0;
    for (int i = 0; i < 4; i++)
        value |= (unsigned long)bytes[i] << (8 * i);
    return value;
}

int decodeFile(const char *filename, struct pgm *image) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL)
        return 0;

    unsigned char header[HEADER_SIZE];
    if (fread(header, 1, HEADER_SIZE, file) != HEADER_SIZE ||
        memcmp(header, "AMB8", 4) != 0) {
        fclose(file);
        return 0;
    }

    unsigned long width = getUint32(header + 4);
    if (!validImageSide(width) || getUint32(header + 8) != width ||
        getUint32(header + 12) != ROOT_BLOCK) {
        fclose(file);
        return 0;
    }

    size_t pixelCount = width * width;
    unsigned char *data = calloc(pixelCount, 2);
    unsigned char *pixels = malloc(pixelCount);
    Codec *codec = calloc(1, sizeof(*codec));
    size_t length = data ? fread(data, 1, pixelCount, file) : 0;
    fclose(file);
    if (length == 0 || pixels == NULL || codec == NULL) {
        free(data);
        free(pixels);
        free(codec);
        return 0;
    }

    codec->image = pixels;
    codec->width = width;
    resetCodec(codec);
    startDecoder(&codec->coder, data);
    for (unsigned long y = 0; y < width; y += ROOT_BLOCK)
        for (unsigned long x = 0; x < width; x += ROOT_BLOCK)
            decodeBlock(codec, x, y, ROOT_BLOCK);
    free(codec);
    free(data);

    image->tipo = 5;
    image->c = width;
    image->r = width;
    image->mv = 255;
    image->pData = pixels;
    return 1;
}
