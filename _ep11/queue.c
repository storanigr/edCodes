#include "queue.h"
#include <stdlib.h>
#include <assert.h>

// TODO: define struct queue_node (the info and the next node) and struct queue
struct queue_node{
    //Queue *info;
    int info;
    QueueNode *next;
};

// (first node, last node and number of customers), and implement the five
struct queue{
    QueueNode *head;
    QueueNode *tail; //(tail = (head + n) % n_max)
    int numberOFcostumers;
};

// functions of queue.h.

// Returns a new empty queue.
// Cost: O(1).
Queue *q_create(void){
    Queue *q = (Queue*) malloc(sizeof(Queue));

    if (q == NULL)
        return NULL;
    
    q->head = q->tail = NULL;
    q->numberOFcostumers = 0;

    return q;
}

// Inserts x at the end of q.
// Cost: O(1).
void q_enqueue(Queue *q, int x){

    if (q == NULL)
        return;

    QueueNode *new = (QueueNode*) malloc(sizeof(QueueNode));
    if (new == NULL)
        return;

    new->info = x;
    new->next = NULL;

    if (q->head == NULL)
        q->head = new;
    else
        q->tail->next = new;
    
    q->tail = new;
    q->numberOFcostumers++;
}

// Removes the first element of q and returns it.
// Requires: q is not empty.
// Cost: O(1).
int q_dequeue(Queue *q){   
    assert(q != NULL && q->head != NULL);
    
    QueueNode *oldQNF = q->head;
    int infoQNF = oldQNF->info;

    // if(q->head != q->tail)
    //     q->head = q->head->next;
    // else
    //     q-> head = q->tail = NULL;
    q->head = oldQNF->next;
    if (q->head == NULL)
        q->tail = NULL;
    
    q->numberOFcostumers--;

    free(oldQNF);
    return infoQNF;
}

// Returns the number of elements of q.
// Cost: O(1).
int q_size(Queue *q){
    if (q == NULL)
        return 0;
    return q->numberOFcostumers;
}

// Frees q.
// Cost: O(n).
void q_free(Queue *q){
    if (q == NULL)
        return;
    
    QueueNode *oldQNF = q->head;
    while(oldQNF != NULL){
        QueueNode *tempNxt = oldQNF->next;
        free(oldQNF);
        oldQNF = tempNxt;
    }
    free(q);
}
