
#ifndef QUEUE_H
#define QUEUE_H

#include "../include/skyflow.h"
#include "pqueue.h"

/* Node of a normal queue */
typedef struct QueueNode {
    Flight *flight;
    struct QueueNode *next;
} QueueNode;

/* FIFO queue */
typedef struct {
    QueueNode *front;
    QueueNode *rear;
} Queue;

/* Complete request management system */
typedef struct {
    Queue landingQueue;
    Queue takeoffQueue;
    PriorityQueue emergencyQueue;
} RequestSystem;

/* Normal queue functions */
void initQueue(Queue *queue);
int enqueue(Queue *queue, Flight *flight);
Flight *dequeue(Queue *queue);
int isQueueEmpty(const Queue *queue);
void displayQueue(const Queue *queue);
void freeQueue(Queue *queue);

/* Request management functions */
void initRequestSystem(RequestSystem *system);
int addRequest(RequestSystem *system, Flight *flight);
Flight *getNextFlight(RequestSystem *system);
Flight *removeNextFlight(RequestSystem *system);
void displayWaitingList(const RequestSystem *system);
void freeRequestSystem(RequestSystem *system);

#endif
