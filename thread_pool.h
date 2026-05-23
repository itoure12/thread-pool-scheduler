#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <pthread.h>
#include "queue.h"
#include "metrics.h" 

typedef struct {
    pthread_t *threads;
    int num_threads;
    Queue queue;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    int stop;
    Metrics metrics;
} ThreadPool;

void thread_pool_init(ThreadPool *pool, int num_threads);
void thread_pool_submit(ThreadPool *pool, task_func func, void *arg);
void thread_pool_destroy(ThreadPool *pool);

#endif