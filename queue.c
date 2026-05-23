#include "queue.h"
#include <stdlib.h>

void queue_init(Queue *q) {
    
    q->head = NULL;

    q->tail = NULL;

    q->size = 0;
}

int queue_push(Queue *q, task_func func, void *arg) {

    Task *nouvelle_tache = malloc(sizeof(Task));

    if(nouvelle_tache == NULL){
        return -1;
    }
    
    nouvelle_tache->func = func;

    nouvelle_tache->arg = arg;

    nouvelle_tache->next = NULL;

    if(q->tail == NULL) {

        q->head = nouvelle_tache;

        q->tail = nouvelle_tache;
    } else{

        q->tail->next = nouvelle_tache;

        q->tail = nouvelle_tache;
    }

    q->size++;

    return 0;

}

Task *queue_pop(Queue *q) {

    if (q->head == NULL) {
        return NULL;
    }

    Task *tache = q->head;

    q->head = q->head->next;

    if (q->head == NULL) {
        q->tail = NULL;
    }

    q->size--;

    return tache;
}



void queue_destroy(Queue *q) {

    Task *courant = q->head;

    while (courant != NULL) {

        Task *suivant = courant->next;

        free(courant);

        courant = suivant;
    }

    q->head = NULL;

    q->tail = NULL;

    q->size = 0;
}
