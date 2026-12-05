#include "runway.h"
#include "flight.h"

/* Initialize every runway and the empty waiting queue. */
void initRunwayManager(RunwayManager *manager)
{
    int i;

    if (manager == NULL)
        return;

    manager->waitingQueue.front = NULL;
    manager->waitingQueue.rear = NULL;
    manager->waitingQueue.count = 0;

    for (i = 0; i < MAX_RUNWAYS; i++) {
        manager->runways[i].runwayId = i + 1;
        manager->runways[i].status = FREE;
        manager->runways[i].currentFlight = NULL;
        manager->runways[i].freeAt = (time_t)0;
    }
}

/* Add a registered flight at the rear of the FIFO queue. */
int enqueueFlight(RunwayManager *manager, Flight *flight)
{
    QueueNode *newNode;

    if (manager == NULL || flight == NULL || flight->status != REGISTERED)
        return 0;

    newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (newNode == NULL)
        return 0;

    newNode->flight = flight;
    newNode->next = NULL;

    if (manager->waitingQueue.rear == NULL) {
        manager->waitingQueue.front = newNode;
        manager->waitingQueue.rear = newNode;
    } else {
        manager->waitingQueue.rear->next = newNode;
        manager->waitingQueue.rear = newNode;
    }

    manager->waitingQueue.count++;
    updateFlightStatus(flight, WAITING, -1);
    return 1;
}

/* Assign the front flight to the first free runway. Returns runway ID,
   or -1 if the queue is empty or every runway is occupied. */
int assignNextFlight(RunwayManager *manager)
{
    int i;
    QueueNode *frontNode;
    Flight *flight;

    if (manager == NULL || manager->waitingQueue.front == NULL)
        return -1;

    for (i = 0; i < MAX_RUNWAYS; i++) {
        if (manager->runways[i].status == FREE)
            break;
    }

    if (i == MAX_RUNWAYS)
        return -1;

    frontNode = manager->waitingQueue.front;
    flight = frontNode->flight;

    manager->waitingQueue.front = frontNode->next;
    if (manager->waitingQueue.front == NULL)
        manager->waitingQueue.rear = NULL;

    free(frontNode);
    manager->waitingQueue.count--;

    manager->runways[i].status = OCCUPIED;
    manager->runways[i].currentFlight = flight;
    manager->runways[i].freeAt = (time_t)0;
    updateFlightStatus(flight, ASSIGNED, manager->runways[i].runwayId);

    return manager->runways[i].runwayId;
}

/* Complete the flight using the runway and make the runway free. */
int releaseRunway(RunwayManager *manager, int runwayId)
{
    int i;

    if (manager == NULL)
        return 0;

    for (i = 0; i < MAX_RUNWAYS; i++) {
        if (manager->runways[i].runwayId == runwayId) {
            if (manager->runways[i].status != OCCUPIED)
                return 0;

            if (manager->runways[i].currentFlight != NULL)
                updateFlightStatus(manager->runways[i].currentFlight,
                                   COMPLETED, -1);

            manager->runways[i].status = FREE;
            manager->runways[i].currentFlight = NULL;
            manager->runways[i].freeAt = time(NULL);
            return 1;
        }
    }

    return 0;
}

/* Display flights from front to rear without removing them. */
void displayWaitingQueue(const RunwayManager *manager)
{
    QueueNode *current;
    int position = 1;

    if (manager == NULL || manager->waitingQueue.front == NULL) {
        printf("\nNo flights waiting in the queue.\n");
        return;
    }

    printf("\n========== WAITING FLIGHT QUEUE ==========\n");
    current = manager->waitingQueue.front;

    while (current != NULL) {
        printf("%d. Flight ID: %s | Airline: %s\n",
               position,
               current->flight->flightId,
               current->flight->airline);
        current = current->next;
        position++;
    }

    printf("==========================================\n");
}

/* Display the status of all runways. */
void displayRunways(const RunwayManager *manager)
{
    int i;

    if (manager == NULL)
        return;

    printf("\n============= RUNWAY STATUS =============\n");
    for (i = 0; i < MAX_RUNWAYS; i++) {
        printf("Runway %d: ", manager->runways[i].runwayId);

        if (manager->runways[i].status == FREE) {
            printf("FREE\n");
        } else {
            printf("OCCUPIED");
            if (manager->runways[i].currentFlight != NULL)
                printf(" - Flight %s",
                       manager->runways[i].currentFlight->flightId);
            printf("\n");
        }
    }
    printf("=========================================\n");
}

/* Free queue nodes only; flight records belong to the flight registry. */
void freeWaitingQueue(RunwayManager *manager)
{
    QueueNode *current;
    QueueNode *temp;

    if (manager == NULL)
        return;

    current = manager->waitingQueue.front;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }

    manager->waitingQueue.front = NULL;
    manager->waitingQueue.rear = NULL;
    manager->waitingQueue.count = 0;
}
