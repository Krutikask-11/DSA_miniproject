
#include "queue.h"

/* Initialize an empty FIFO queue */
void initQueue(Queue *queue)
{
    queue->front = NULL;
    queue->rear = NULL;
}

/* Insert a flight at the rear of the queue */
int enqueue(Queue *queue, Flight *flight)
{
    QueueNode *newNode;

    if (queue == NULL || flight == NULL)
        return 0;

    newNode = (QueueNode *)malloc(sizeof(QueueNode));

    if (newNode == NULL)
        return 0;

    newNode->flight = flight;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        queue->front = newNode;
        queue->rear = newNode;
    }
    else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }

    return 1;
}

/* Remove and return the first flight in the queue */
Flight *dequeue(Queue *queue)
{
    QueueNode *temp;
    Flight *flight;

    if (queue == NULL || queue->front == NULL)
        return NULL;

    temp = queue->front;
    flight = temp->flight;

    queue->front = queue->front->next;

    if (queue->front == NULL)
        queue->rear = NULL;

    free(temp);

    return flight;
}

/* Check whether the normal queue is empty */
int isQueueEmpty(const Queue *queue)
{
    return queue == NULL || queue->front == NULL;
}

/* Display flights in FIFO order */
void displayQueue(const Queue *queue)
{
    QueueNode *current;

    if (isQueueEmpty(queue)) {
        printf("  Empty\n");
        return;
    }

    current = queue->front;

    while (current != NULL) {
        printf("  %s", current->flight->flightId);

        current = current->next;

        if (current != NULL)
            printf(" ->");
    }

    printf("\n");
}

/* Free all normal queue nodes */
void freeQueue(Queue *queue)
{
    QueueNode *current;
    QueueNode *temp;

    if (queue == NULL)
        return;

    current = queue->front;

    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }

    queue->front = NULL;
    queue->rear = NULL;
}

/* Initialize landing, takeoff and emergency queues */
void initRequestSystem(RequestSystem *system)
{
    if (system == NULL)
        return;

    initQueue(&system->landingQueue);
    initQueue(&system->takeoffQueue);
    initPQ(&system->emergencyQueue);
}

/* Add a flight to its appropriate waiting queue */
int addRequest(RequestSystem *system, Flight *flight)
{
    int result;

    if (system == NULL || flight == NULL)
        return 0;

    if (flight->emergencyReason != NONE) {
        result = insertPQ(&system->emergencyQueue, flight);
    }
    else if (flight->type == LANDING) {
        result = enqueue(&system->landingQueue, flight);
    }
    else {
        result = enqueue(&system->takeoffQueue, flight);
    }

    if (result)
        flight->status = WAITING;

    return result;
}

/* Return the next eligible flight without removing it */
Flight *getNextFlight(RequestSystem *system)
{
    if (system == NULL)
        return NULL;

    if (!isPQEmpty(&system->emergencyQueue))
        return system->emergencyQueue.front->flight;

    if (!isQueueEmpty(&system->landingQueue))
        return system->landingQueue.front->flight;

    if (!isQueueEmpty(&system->takeoffQueue))
        return system->takeoffQueue.front->flight;

    return NULL;
}

/* Remove the next eligible flight from its queue */
Flight *removeNextFlight(RequestSystem *system)
{
    if (system == NULL)
        return NULL;

    if (!isPQEmpty(&system->emergencyQueue))
        return extractHighestPriority(&system->emergencyQueue);

    if (!isQueueEmpty(&system->landingQueue))
        return dequeue(&system->landingQueue);

    if (!isQueueEmpty(&system->takeoffQueue))
        return dequeue(&system->takeoffQueue);

    return NULL;
}

/* Display all waiting flights */
void displayWaitingList(const RequestSystem *system)
{
    if (system == NULL)
        return;

    printf("\n========== WAITING LIST ==========\n");

    printf("\nEmergency Flights:\n");
    displayPQ(&system->emergencyQueue);

    printf("\nNormal Landing Flights:\n");
    displayQueue(&system->landingQueue);

    printf("\nNormal Takeoff Flights:\n");
    displayQueue(&system->takeoffQueue);

    printf("\n==================================\n");
}

/* Free all waiting queue nodes */
void freeRequestSystem(RequestSystem *system)
{
    if (system == NULL)
        return;

    freeQueue(&system->landingQueue);
    freeQueue(&system->takeoffQueue);
    freePQ(&system->emergencyQueue);
}
