#include "metrics.h"
#include <stdio.h>

void metrics_start(Metrics *m) {
    clock_gettime(CLOCK_MONOTONIC, &m->start);
    m->tasks_completed = 0;
}

void metrics_stop(Metrics *m){
    clock_gettime(CLOCK_MONOTONIC, &m->end);
}

void metrics_increment(Metrics *m) {

    m->tasks_completed++;
}

double metrics_elapsed_ms(Metrics *m){

    double elapsed = (m->end.tv_sec - m->start.tv_sec) * 1000.0
                   + (m->end.tv_nsec - m->start.tv_nsec) / 1e6;

    return elapsed;           
}

void metrics_print(Metrics *m, double sequential_ms) {

    double parallel_ms = metrics_elapsed_ms(m);

    printf("\n[METRICS]\n");
    printf("Taches executees : %d\n", m->tasks_completed);
    printf("Temps parallele  : %2.f ms\n", parallel_ms);
    printf("Temps sequentiel : %.2f ms\n", sequential_ms);


    if (parallel_ms > 0) {
        printf("Speedup          : %.2fx\n", sequential_ms / parallel_ms);
    }


}

