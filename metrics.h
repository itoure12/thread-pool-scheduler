#ifndef METRICS_H
#define METRICS_H

#include <time.h>

typedef struct {
    struct timespec start;
    struct timespec end;
    int tasks_completed;
} Metrics;

void metrics_start(Metrics *m);
void metrics_stop(Metrics *m);
void metrics_increment(Metrics *m);
double metrics_elapsed_ms(Metrics *m);
void metrics_print(Metrics *m, double sequential_ms);

#endif