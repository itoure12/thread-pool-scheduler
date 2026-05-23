#include "thread_pool.h"
#include <stdlib.h>

void *worker(void *arg);

void thread_pool_init(ThreadPool *pool, int num_threads) {

    pool->threads = malloc(sizeof(pthread_t) * num_threads);

    pool->num_threads = num_threads;

    pool->stop = 0;

    queue_init(&pool->queue); 
    metrics_start(&pool->metrics);

    pthread_mutex_init(&pool->mutex, NULL);

    pthread_cond_init(&pool->cond, NULL);

    for(int i = 0; i < num_threads; i++){

        pthread_create(
            &pool->threads[i],
            NULL,
            worker,
            pool
        );
    }
}

void *worker(void *arg){

    ThreadPool *pool = (ThreadPool*)arg;
    
    while(1) {
    
        pthread_mutex_lock(&pool->mutex);

        while(pool->queue.size == 0 && pool->stop == 0) {
            pthread_cond_wait(&pool->cond, &pool->mutex);
        }

        if(pool->stop == 1 && pool->queue.size == 0) {

            pthread_mutex_unlock(&pool->mutex);
            break;
        }

        Task *tache = queue_pop(&pool->queue);

        pthread_mutex_unlock(&pool->mutex);

        if(tache != NULL) {
            tache->func(tache->arg);
            pthread_mutex_lock(&pool->mutex);
            metrics_increment(&pool->metrics);
            pthread_mutex_unlock(&pool->mutex); 
            
            free(tache);
        }



    }

    return NULL;

}

void thread_pool_submit(ThreadPool *pool, task_func func, void *arg) {

    pthread_mutex_lock(&pool->mutex);

    queue_push(&pool->queue, func, arg);

    pthread_cond_signal(&pool->cond);

     pthread_mutex_unlock(&pool->mutex);
}

void thread_pool_destroy(ThreadPool *pool) {

    pthread_mutex_lock(&pool->mutex);

    pool->stop = 1;

    pthread_cond_broadcast(&pool->cond);

    pthread_mutex_unlock(&pool->mutex);

    for (int i = 0; i < pool->num_threads; i++){

        pthread_join(pool->threads[i], NULL);

    }

    metrics_stop(&pool->metrics);

    free(pool->threads);

    queue_destroy(&pool->queue);

    pthread_mutex_destroy(&pool->mutex);

    pthread_cond_destroy(&pool->cond);


}