#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>

#include "thread_pool.h"


ThreadPool *g_pool = NULL;

void handle_sigint(int sig) {
    (void)sig;
    printf("\nSignal recu - arret propre\n");
    if (g_pool) thread_pool_destroy(g_pool);
    exit(0);
}

void ma_tache(void *arg) {
    int num = *(int *)arg;
      usleep(5000);
    printf("Tache %d executee par thread %lu\n", num, pthread_self());
}

int main() {

    ThreadPool pool;

    thread_pool_init(&pool,4);

    int taches[10];

    double sequential_ms = 10 * 5.0;

    g_pool = &pool;
    struct sigaction sa;
    sa.sa_handler = handle_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);

    for(int i = 0; i < 10; i++){
        taches[i] = i + 1;

        thread_pool_submit(&pool, ma_tache, &taches[i]);
    }

    

    thread_pool_destroy(&pool);

    metrics_print(&pool.metrics, sequential_ms);

    return 0;
}