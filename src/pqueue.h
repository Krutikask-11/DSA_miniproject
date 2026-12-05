
#ifndef PQUEUE_H
#define PQUEUE_H

#include "../include/skyflow.h"

/* Priority queue linked-list node */
typedef struct PQNode {
    Flight *flight;
    struct PQNode *next;
} PQNode;

/* Priority queue */
typedef struct {
    PQNode *front;
} PriorityQueue;

void initPQ(PriorityQueue *pq);
int insertPQ(PriorityQueue *pq, Flight *flight);
Flight *extractHighestPriority(PriorityQueue *pq);
int isPQEmpty(const PriorityQueue *pq);
void displayPQ(const PriorityQueue *pq);
void freePQ(PriorityQueue *pq);

#endif
