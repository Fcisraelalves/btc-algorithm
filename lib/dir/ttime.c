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
