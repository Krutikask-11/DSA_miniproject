#include "scheduler.h"

/* Initialize the request queues and runway array. */
void initializeScheduler(Scheduler *scheduler)
{
    if (scheduler == NULL)
        return;

    scheduler->runwayCount = MAX_RUNWAYS;

    initRequestSystem(&scheduler->requests);
    initRunways(scheduler->runways, scheduler->runwayCount);
}

/* Add a flight to the correct waiting queue. */
int addFlightRequest(Scheduler *scheduler, Flight *flight)
{
    if (scheduler == NULL || flight == NULL)
        return 0;

    return addRequest(&scheduler->requests, flight);
}

/* Find the first free runway and assign the next eligible flight. */
int scheduleNextFlight(Scheduler *scheduler, time_t freeAt)
{
    int i;
    int runwayId;
    Flight *flight;

    if (scheduler == NULL)
        return -1;

    /* Search the runway array for an available runway. */
    runwayId = -1;

    for (i = 0; i < scheduler->runwayCount; i++) {
        if (scheduler->runways[i].status == FREE) {
            runwayId = scheduler->runways[i].runwayId;
            break;
        }
    }

    if (runwayId == -1)
        return -1;

    /* Check whether any flight is waiting. */
    flight = getNextFlight(&scheduler->requests);

    if (flight == NULL)
        return -1;

    /* Remove that flight from its queue and assign it. */
    flight = removeNextFlight(&scheduler->requests);

    if (flight == NULL)
        return -1;

    if (!assignFlightToRunway(
            scheduler->runways,
            scheduler->runwayCount,
            runwayId,
            flight,
            freeAt))
        return -1;

    return runwayId;
}

/* Release a runway using the existing runway module. */
int releaseScheduledRunway(Scheduler *scheduler, int runwayId)
{
    if (scheduler == NULL)
        return 0;

    return releaseRunway(
        scheduler->runways,
        scheduler->runwayCount,
        runwayId
    );
}

/* Display the waiting queues and all runway details. */
void displaySchedulerStatus(const Scheduler *scheduler)
{
    if (scheduler == NULL)
        return;

    printf("\n========== SCHEDULER STATUS ==========\n");
    displayWaitingList(&scheduler->requests);
    displayRunways(scheduler->runways, scheduler->runwayCount);
}

/* Free all dynamically allocated queue nodes. */
void freeScheduler(Scheduler *scheduler)
{
    if (scheduler == NULL)
        return;

    freeRequestSystem(&scheduler->requests);
}
