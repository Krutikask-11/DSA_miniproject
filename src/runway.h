#ifndef RUNWAY_H
#define RUNWAY_H

#include "../include/skyflow.h"

/* Queue node stores the address of a registered flight. */
typedef struct QueueNode {
    Flight *flight;
    struct QueueNode *next;
} QueueNode;

/* FIFO queue of flights waiting for a runway. */
typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int count;
} FlightQueue;

/* Runway manager contains the runways and the waiting queue. */
typedef struct {
    Runway runways[MAX_RUNWAYS];
    FlightQueue waitingQueue;
} RunwayManager;

void initRunwayManager(RunwayManager *manager);
int enqueueFlight(RunwayManager *manager, Flight *flight);
int assignNextFlight(RunwayManager *manager);
int releaseRunway(RunwayManager *manager, int runwayId);
void displayWaitingQueue(const RunwayManager *manager);
void displayRunways(const RunwayManager *manager);
void freeWaitingQueue(RunwayManager *manager);

#endif
