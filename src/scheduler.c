
#include "scheduler.h"

/* Initialize flight registry, queues and runways */
int initScheduler(
    Scheduler *scheduler,
    int numberOfRunways)
{
    if (scheduler == NULL)
        return 0;

    scheduler->runways = NULL;
    scheduler->numberOfRunways = 0;
    scheduler->nextSequence = 1;

    initFlightRegistry(&scheduler->registry);
    initRequestSystem(&scheduler->requests);

    if (!initRunways(
            &scheduler->runways,
            numberOfRunways)) {

        freeRequestSystem(&scheduler->requests);
        freeFlightRegistry(&scheduler->registry);

        return 0;
    }

    scheduler->numberOfRunways = numberOfRunways;

    return 1;
}

/* Free all dynamically allocated system memory */
void destroyScheduler(Scheduler *scheduler)
{
    if (scheduler == NULL)
        return;

    freeRequestSystem(&scheduler->requests);
    freeRunways(scheduler->runways);
    freeFlightRegistry(&scheduler->registry);

    scheduler->runways = NULL;
    scheduler->numberOfRunways = 0;
}

/* Submit a registered flight to the waiting system */
int submitFlightRequest(
    Scheduler *scheduler,
    const char *flightId)
{
    Flight *flight;

    if (scheduler == NULL || flightId == NULL)
        return 0;

    flight = findFlightById(
        &scheduler->registry,
        flightId
    );

    if (flight == NULL || flight->status != REGISTERED)
        return 0;

    flight->requestTime = time(NULL);
    flight->requestSequence = scheduler->nextSequence++;

    /* Assign priority according to urgency */
    if (flight->emergencyReason == MEDICAL) {
        flight->priority = PRIORITY_MEDICAL;
    }
    else if (flight->emergencyReason == LOW_FUEL) {
        flight->priority = PRIORITY_LOW_FUEL;
    }
    else if (flight->type == LANDING) {
        flight->priority = PRIORITY_NORMAL_LANDING;
    }
    else {
        flight->priority = PRIORITY_NORMAL_TAKEOFF;
    }

    if (!addRequest(&scheduler->requests, flight))
        return 0;

    printf("\nRequest accepted for flight %s.\n",
           flight->flightId);

    return 1;
}

/* Select and assign the next waiting flight */
int processNextFlight(Scheduler *scheduler)
{
    Flight *flight;
    Flight *removedFlight;
    int runwayId;

    if (scheduler == NULL)
        return 0;

    /* Check the next flight without removing it */
    flight = getNextFlight(&scheduler->requests);

    if (flight == NULL) {
        printf("\nNo flights are waiting.\n");
        return 0;
    }

    /* Check and allocate an available runway */
    runwayId = assignRunway(
        scheduler->runways,
        scheduler->numberOfRunways,
        flight
    );

    /* Do not remove the flight if all runways are busy */
    if (runwayId == -1) {
        printf("\nAll runways are occupied.\n");
        printf("Flight %s remains in the waiting queue.\n",
               flight->flightId);

        return 0;
    }

    /* Remove flight only after successful runway assignment */
    removedFlight = removeNextFlight(&scheduler->requests);

    if (removedFlight != flight) {

        /* Roll back the runway assignment if something went wrong */
        releaseRunway(
            scheduler->runways,
            scheduler->numberOfRunways,
            runwayId
        );

        printf("Scheduling error occurred.\n");
        return 0;
    }

    /* Update flight status */
    updateFlightStatus(
        flight,
        ASSIGNED,
        runwayId
    );

    printf("\nFlight %s assigned successfully.\n",
           flight->flightId);

    printf("Assigned Runway: %d\n", runwayId);

    return 1;
}

/* Complete the operation and release its runway */
int completeOperation(
    Scheduler *scheduler,
    int runwayId)
{
    int i;
    Flight *flight = NULL;

    if (scheduler == NULL)
        return 0;

    /* Find the flight currently using this runway */
    for (i = 0; i < scheduler->numberOfRunways; i++) {

        if (scheduler->runways[i].runwayId == runwayId &&
            scheduler->runways[i].status == OCCUPIED) {

            flight = scheduler->runways[i].currentFlight;
            break;
        }
    }

    if (flight == NULL) {
        printf("\nRunway is not occupied or ID is invalid.\n");
        return 0;
    }

    /* Release the runway */
    if (!releaseRunway(
            scheduler->runways,
            scheduler->numberOfRunways,
            runwayId)) {

        printf("Could not release runway.\n");
        return 0;
    }

    /* Mark flight operation as completed */
    updateFlightStatus(
        flight,
        COMPLETED,
        -1
    );

    printf("\nFlight %s operation completed.\n",
           flight->flightId);

    printf("Runway %d is now FREE.\n", runwayId);

    return 1;
}

/* Display the status of a particular flight */
void showFlightStatus(
    Scheduler *scheduler,
    const char *flightId)
{
    Flight *flight;

    if (scheduler == NULL || flightId == NULL)
        return;

    flight = findFlightById(
        &scheduler->registry,
        flightId
    );

    if (flight == NULL) {
        printf("\nFlight ID not found.\n");
        return;
    }

    printf("\nFlight ID: %s\n", flight->flightId);
    printf("Airline: %s\n", flight->airline);

    printf("Status: ");

    switch (flight->status) {

        case REGISTERED:
            printf("Registered\n");
            break;

        case WAITING:
            printf("Waiting\n");
            break;

        case ASSIGNED:
            printf("Assigned\n");
            break;

        case COMPLETED:
            printf("Completed\n");
            break;

        default:
            printf("Unknown\n");
    }

    if (flight->assignedRunway == -1)
        printf("Runway: Not assigned\n");
    else
        printf("Runway: %d\n", flight->assignedRunway);
}

