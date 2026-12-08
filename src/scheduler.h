#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "../include/skyflow.h"
#include "queue.h"
#include "runway.h"

/* Scheduler connects the waiting queues with runway management. */
typedef struct {
    RequestSystem requests;
    Runway runways[MAX_RUNWAYS];
    int runwayCount;
} Scheduler;

/* Initialize queues and all runways. */
void initializeScheduler(Scheduler *scheduler);

/* Add a registered flight to the appropriate waiting queue. */
int addFlightRequest(Scheduler *scheduler, Flight *flight);

/* Schedule the next eligible flight on the first free runway.
   Returns the assigned runway ID, or -1 if scheduling is not possible. */
int scheduleNextFlight(Scheduler *scheduler, time_t freeAt);

/* Release a runway by its ID. */
int releaseScheduledRunway(Scheduler *scheduler, int runwayId);

/* Display waiting flights and runway status. */
void displaySchedulerStatus(const Scheduler *scheduler);

/* Free the dynamically allocated waiting-queue nodes. */
void freeScheduler(Scheduler *scheduler);

#endif
