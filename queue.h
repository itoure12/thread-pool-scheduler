#ifndef QUEUE_H
#define QUEUE_H

typedef void (*task_func)(void *arg);

typedef struct Task {
    task_func func;
    void *arg;
    struct Task *next;
} Task;

typedef struct {
    Task *head;
    Task *tail;
    int size;
} Queue;

void queue_init(Queue *q);
int  queue_push(Queue *q, task_func func, void *arg);
Task *queue_pop(Queue *q);
void queue_destroy(Queue *q);

#endif