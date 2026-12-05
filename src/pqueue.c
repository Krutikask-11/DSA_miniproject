
#include "pqueue.h"

/* Initialize an empty priority queue */
void initPQ(PriorityQueue *pq)
{
    pq->front = NULL;
}

/* Check whether a flight should come before another flight */
static int shouldComeBefore(const Flight *a, const Flight *b)
{
    if (a->priority != b->priority)
        return a->priority < b->priority;

    return a->requestSequence < b->requestSequence;
}

/* Insert a flight according to priority and arrival order */
int insertPQ(PriorityQueue *pq, Flight *flight)
{
    PQNode *newNode;
    PQNode *current;

    if (pq == NULL || flight == NULL)
        return 0;

    newNode = (PQNode *)malloc(sizeof(PQNode));

    if (newNode == NULL)
        return 0;

    newNode->flight = flight;
    newNode->next = NULL;

    if (pq->front == NULL ||
        shouldComeBefore(flight, pq->front->flight)) {

        newNode->next = pq->front;
        pq->front = newNode;

        return 1;
    }

    current = pq->front;

    while (current->next != NULL &&
           !shouldComeBefore(flight, current->next->flight)) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;

    return 1;
}

/* Remove the highest-priority flight */
Flight *extractHighestPriority(PriorityQueue *pq)
{
    PQNode *temp;
    Flight *flight;

    if (pq == NULL || pq->front == NULL)
        return NULL;

    temp = pq->front;
    flight = temp->flight;

    pq->front = pq->front->next;

    free(temp);

    return flight;
}

/* Check whether the priority queue is empty */
int isPQEmpty(const PriorityQueue *pq)
{
    return pq == NULL || pq->front == NULL;
}

/* Display emergency flights in priority order */
void displayPQ(const PriorityQueue *pq)
{
    PQNode *current;

    if (isPQEmpty(pq)) {
        printf("  No emergency flights.\n");
        return;
    }

    current = pq->front;

    while (current != NULL) {
        printf("  Flight: %s | Priority: %d\n",
               current->flight->flightId,
               current->flight->priority);

        current = current->next;
    }
}

/* Free all priority queue nodes */
void freePQ(PriorityQueue *pq)
{
    PQNode *current;
    PQNode *temp;

    if (pq == NULL)
        return;

    current = pq->front;

    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }

    pq->front = NULL;
}
