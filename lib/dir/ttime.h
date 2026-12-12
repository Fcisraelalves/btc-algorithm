#ifndef TTIME_H
#define TTIME_H

#include <time.h>

typedef struct {
    clock_t start;
} Timer;

void startTimer(Timer *timer);
double elapsedSeconds(const Timer *timer);

#endif
