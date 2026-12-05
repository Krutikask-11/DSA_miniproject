#ifndef RUNWAY_H
#define RUNWAY_H

#include "../include/skyflow.h"

typedef struct QueueNode {
    Flight *flight;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front, *rear;
} FlightQueue;

typedef struct {
    Runway runways[MAX_RUNWAYS];
    FlightQueue waitingQueue;
} RunwayManager;

void initRunwayManager(RunwayManager *m);
int enqueueFlight(RunwayManager *m, Flight *f);
int assignNextFlight(RunwayManager *m);
int releaseRunway(RunwayManager *m, int id);
void displayWaitingQueue(const RunwayManager *m);
void displayRunways(const RunwayManager *m);
void freeWaitingQueue(RunwayManager *m);

#endif
