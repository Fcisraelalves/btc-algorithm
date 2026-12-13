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

#include "encoder.h"
#include "block.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int split;
    int x;
    int y;
    int size;
    Leaf leaf;
} Node;

typedef struct {
    Node *nodes;
    int count;
} Tree;

static void fitTones(const Codec *codec, int x, int y, int size, int mode,
                     double *low, double *high) {
    const unsigned char *block = codec->original + y * codec->width + x;
    double sum = 0;
    int minimum = 255, maximum = 0;
    for (int row = 0; row < size; row++)
        for (int col = 0; col < size; col++) {
            int value = block[row * codec->width + col];
            sum += value;
            if (value < minimum) minimum = value;
            if (value > maximum) maximum = value;
        }
    double mean = sum / (size * size);
    *low = *high = mean;
    if (mode == 0 || minimum == maximum)
        return;

    int steps = (1 << mode) - 1;
    *low = minimum;
    *high = maximum;
    for (int iteration = 0; iteration < 6; iteration++) {
        double aa = 0, ab = 0, bb = 0, av = 0, bv = 0;
        for (int row = 0; row < size; row++)
            for (int col = 0; col < size; col++) {
                int value = block[row * codec->width + col];
                int level;
                if (iteration == 0 && steps == 1) {
                    level = value >= mean;
                } else {
                    double position = *high > *low ? (value - *low) / (*high - *low) * steps : 0;
                    level = (int)(position + 0.5);
                    if (level < 0) level = 0;
                    if (level > steps) level = steps;
                }
                double b = (double)level / steps, a = 1 - b;
                aa += a * a;
                ab += a * b;
                bb += b * b;
                av += a * value;
                bv += b * value;
            }
        double determinant = aa * bb - ab * ab;
        if (determinant < 1e-9) {
            *low = *high = mean;
            break;
        }
        *low = (av * bb - bv * ab) / determinant;
        *high = (bv * aa - av * ab) / determinant;
    }
}

static void prepareLeaf(const Codec *codec, int x, int y, int size, int mode, Leaf *leaf) {
    double low, high;
    fitTones(codec, x, y, size, mode, &low, &high);
    int mean = (int)floor((low + high) / 2 + 0.5);
    int range = (int)floor(high - low + 0.5);
    int predicted = predictMean(codec, x, y, size);

    *leaf = (Leaf){0};
    leaf->mode = mode;
    leaf->meanDelta = (int)lround((mean - predicted) / (double)MEAN_STEP);
    leaf->diff = (range + DIFF_STEP / 2) / DIFF_STEP;
    if (leaf->diff > MAX_DIFF) leaf->diff = MAX_DIFF;
    if (mode > 0 && leaf->diff < 1) leaf->diff = 1;
}

static double blockError(const Codec *codec, int x, int y, int size) {
    double error = 0;
    for (int row = y; row < y + size; row++)
        for (int col = x; col < x + size; col++) {
            int position = row * codec->width + col;
            int difference = codec->original[position] - codec->image[position];
            error += (double)difference * difference;
        }
    return error;
}

static void copyBlock(unsigned char *target, int targetStride,
                      const unsigned char *source, int sourceStride, int size) {
    for (int row = 0; row < size; row++)
        memcpy(target + row * targetStride, source + row * sourceStride, size);
}

static double chooseBlock(Codec *codec, Tree *tree, int x, int y, int size) {
    int k = log2Side(size);
    unsigned char *area = codec->image + y * codec->width + x;
    Models start = codec->models, best = codec->models;
    double startCost = codec->coder.cost, bestCost = 0, bestScore = 1e300;
    Leaf bestLeaf;
    unsigned char bestArea[ROOT_BLOCK * ROOT_BLOCK];
    int base = tree->count;

    for (int mode = 0; mode <= MAX_MODE; mode++) {
        codec->models = start;
        codec->coder.cost = startCost;
        Leaf leaf;
        if (size > MIN_BLOCK)
            codeBit(&codec->coder, &codec->models.split[k], 0);
        prepareLeaf(codec, x, y, size, mode, &leaf);
        codeLeaf(codec, x, y, size, &leaf);
        double score = blockError(codec, x, y, size) +
                       codec->lambda * (codec->coder.cost - startCost);
        if (score < bestScore) {
            bestScore = score;
            bestCost = codec->coder.cost;
            best = codec->models;
            bestLeaf = leaf;
            copyBlock(bestArea, size, area, codec->width, size);
        }
    }

    if (size > MIN_BLOCK) {
        codec->models = start;
        codec->coder.cost = startCost;
        codeBit(&codec->coder, &codec->models.split[k], 1);
        tree->nodes[base].split = 1;
        tree->nodes[base].size = size;
        tree->count = base + 1;
        int half = size / 2;
        double error = 0;
        for (int i = 0; i < 4; i++)
            error += chooseBlock(codec, tree, x + (i % 2) * half, y + (i / 2) * half, half);
        if (error + codec->lambda * (codec->coder.cost - startCost) < bestScore)
            return error;
    }

    codec->models = best;
    codec->coder.cost = bestCost;
    tree->nodes[base] = (Node){0, x, y, size, bestLeaf};
    tree->count = base + 1;
    copyBlock(area, codec->width, bestArea, size, size);
    return blockError(codec, x, y, size);
}

static void emitNode(Codec *codec, Tree *tree, int *next) {
    Node *node = &tree->nodes[(*next)++];
    int k = log2Side(node->size);
    if (node->split) {
        codeBit(&codec->coder, &codec->models.split[k], 1);
        for (int i = 0; i < 4; i++)
            emitNode(codec, tree, next);
        return;
    }
    if (node->size > MIN_BLOCK)
        codeBit(&codec->coder, &codec->models.split[k], 0);
    codeLeaf(codec, node->x, node->y, node->size, &node->leaf);
}

static size_t encodeImage(Codec *codec, Tree *tree, unsigned char *output) {
    resetCodec(codec);
    codec->coder = (Coder){0};
    codec->coder.mode = ESTIMATE;
    tree->count = 0;
    for (int y = 0; y < codec->width; y += ROOT_BLOCK)
        for (int x = 0; x < codec->width; x += ROOT_BLOCK)
            chooseBlock(codec, tree, x, y, ROOT_BLOCK);

    resetCodec(codec);
    startEncoder(&codec->coder, output);
    int next = 0;
    while (next < tree->count)
        emitNode(codec, tree, &next);
    finishEncoder(&codec->coder);
    return codec->coder.position;
}

static void putUint32(unsigned char *bytes, unsigned long value) {
    for (int i = 0; i < 4; i++)
        bytes[i] = (value >> (8 * i)) & 0xff;
}

int saveBitStream(const char *filename, const unsigned char *pixels, int width,
                  double targetBpp) {
    size_t pixelCount = (size_t)width * width;
    long maxBytes = (long)(targetBpp * pixelCount / 8) - HEADER_SIZE;
    Codec *codec = calloc(1, sizeof(*codec));
    Tree tree = { malloc(pixelCount / 8 * sizeof(Node)), 0 };
    unsigned char *image = malloc(pixelCount);
    unsigned char *output = malloc(pixelCount * 4);
    unsigned char *bestOutput = malloc(pixelCount * 4);
    size_t bestLength = 0;
    int success = 0;

    if (codec && tree.nodes && image && output && bestOutput) {
        codec->original = pixels;
        codec->image = image;
        codec->width = width;

        double low = log(0.3), high = log(5000);
        for (int iteration = 0; iteration < 10; iteration++) {
            double middle = (low + high) / 2;
            codec->lambda = exp(middle);
            size_t length = encodeImage(codec, &tree, output);
            if (length <= (size_t)maxBytes) {
                high = middle;
                bestLength = length;
                memcpy(bestOutput, output, length);
            } else {
                low = middle;
            }
        }

        unsigned char header[HEADER_SIZE] = {'A', 'M', 'B', '8'};
        putUint32(header + 4, width);
        putUint32(header + 8, width);
        putUint32(header + 12, ROOT_BLOCK);

        FILE *file = bestLength ? fopen(filename, "wb") : NULL;
        if (file != NULL) {
            success = fwrite(header, 1, HEADER_SIZE, file) == HEADER_SIZE &&
                      fwrite(bestOutput, 1, bestLength, file) == bestLength;
            if (fclose(file) != 0)
                success = 0;
        }
    }

    free(codec);
    free(tree.nodes);
    free(image);
    free(output);
    free(bestOutput);
    return success;
}
