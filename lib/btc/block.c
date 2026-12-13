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

#include "block.h"

#include <stdlib.h>
#include <string.h>

void resetCodec(Codec *codec) {
    unsigned short *probability = (unsigned short *)&codec->models;
    for (size_t i = 0; i < sizeof(Models) / sizeof(unsigned short); i++)
        probability[i] = PROBABILITY_ONE / 2;
    memset(codec->image, 0, (size_t)codec->width * codec->width);
}

int log2Side(int size) {
    int result = 0;
    while (size > 1) {
        size >>= 1;
        result++;
    }
    return result;
}

int clampTone(int value) {
    return value < 0 ? 0 : value > 255 ? 255 : value;
}

void buildTones(int mean, int diff, int mode, int *tone) {
    int count = 1 << mode;
    int range = diff * DIFF_STEP;
    if (mode == 0) {
        tone[0] = mean;
        return;
    }
    for (int i = 0; i < count; i++)
        tone[i] = clampTone(mean - range / 2 + (range * i + (count - 1) / 2) / (count - 1));
}

int predictMean(const Codec *codec, int x, int y, int size) {
    long sum = 0;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (y > 0) {
            sum += codec->image[(y - 1) * codec->width + x + i];
            count++;
        }
        if (x > 0) {
            sum += codec->image[(y + i) * codec->width + x - 1];
            count++;
        }
    }
    return count ? (int)((sum + count / 2) / count) : 128;
}

static int isAbove(const Codec *codec, int x, int y, int mean) {
    return codec->image[y * codec->width + x] >= mean;
}

static int neighborContext(const Codec *codec, int x, int y, int mean) {
    if (x == 0 && y == 0)
        return 0;
    int left = x ? isAbove(codec, x - 1, y, mean) : isAbove(codec, x, y - 1, mean);
    int top = y ? isAbove(codec, x, y - 1, mean) : left;
    int corner = (x && y) ? isAbove(codec, x - 1, y - 1, mean) : top;
    int farLeft = x > 1 ? isAbove(codec, x - 2, y, mean) : left;
    int farTop = y > 1 ? isAbove(codec, x, y - 2, mean) : top;
    return left | top << 1 | corner << 2 | farLeft << 3 | farTop << 4;
}

static int codeSigned(Codec *codec, int kind, int value) {
    Models *models = &codec->models;
    Coder *coder = &codec->coder;
    if (!codeBit(coder, &models->zero[kind], value != 0))
        return 0;
    int negative = codeBit(coder, &models->sign[kind], value < 0);
    int magnitude = abs(value);
    int target = magnitude ? log2Side(magnitude) : 0;
    int length = 0;
    while (length < 8 && codeBit(coder, &models->length[kind][length], length < target))
        length++;
    int result = 1;
    for (int i = length - 1; i >= 0; i--)
        result = (result << 1) |
                 codeBit(coder, &models->tail[kind][length][i], (magnitude >> i) & 1);
    return negative ? -result : result;
}

static unsigned short *levelModel(Codec *codec, int mode, int node, int context) {
    if (node == 1)
        return &codec->models.firstBit[mode][context];
    return &codec->models.nextBit[mode][node * 8 + (context & 7)];
}

static int cheapestLevel(Codec *codec, int pixel, int mode, int context, const int *tone) {
    int best = 0;
    double bestCost = 1e300;
    for (int i = 0; i < (1 << mode); i++) {
        double error = (double)(pixel - tone[i]) * (pixel - tone[i]);
        if (error >= bestCost)
            continue;
        double bits = 0;
        int node = 1;
        for (int j = mode - 1; j >= 0; j--) {
            int bit = (i >> j) & 1;
            bits += bitCost(*levelModel(codec, mode, node, context), bit);
            node = node * 2 + bit;
        }
        double cost = error + MAP_PENALTY * codec->lambda * bits;
        if (cost < bestCost) {
            bestCost = cost;
            best = i;
        }
    }
    return best;
}

static int codeMode(Codec *codec, int size, int mode) {
    int k = log2Side(size);
    if (codeBit(&codec->coder, &codec->models.flat[k], mode == 0))
        return 0;
    if (!codeBit(&codec->coder, &codec->models.four[k], mode >= 2))
        return 1;
    return codeBit(&codec->coder, &codec->models.eight[k], mode == 3) ? 3 : 2;
}

void codeLeaf(Codec *codec, int x, int y, int size, Leaf *leaf) {
    int predicted = predictMean(codec, x, y, size);
    leaf->mode = codeMode(codec, size, leaf->mode);
    leaf->meanDelta = codeSigned(codec, 0, leaf->meanDelta);
    int mean = clampTone(predicted + leaf->meanDelta * MEAN_STEP);

    if (leaf->mode > 0) {
        int typical = 24 * leaf->mode / DIFF_STEP;
        leaf->diff = codeSigned(codec, 1, leaf->diff - typical) + typical;
    } else {
        leaf->diff = 0;
    }

    int tone[MAX_LEVELS];
    buildTones(mean, leaf->diff, leaf->mode, tone);

    for (int row = 0; row < size; row++)
        for (int col = 0; col < size; col++) {
            int position = (y + row) * codec->width + x + col;
            int level = leaf->levels[row * size + col];
            if (leaf->mode > 0) {
                int context = neighborContext(codec, x + col, y + row, mean);
                if (codec->coder.mode == ESTIMATE)
                    level = cheapestLevel(codec, codec->original[position],
                                          leaf->mode, context, tone);
                int node = 1;
                for (int j = leaf->mode - 1; j >= 0; j--) {
                    int bit = codeBit(&codec->coder,
                                      levelModel(codec, leaf->mode, node, context),
                                      (level >> j) & 1);
                    node = node * 2 + bit;
                }
                level = node - (1 << leaf->mode);
            } else {
                level = 0;
            }
            leaf->levels[row * size + col] = level;
            codec->image[position] = tone[level];
        }
}
