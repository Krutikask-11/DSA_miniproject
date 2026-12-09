
#include "runway.h"

/* Allocate and initialize all runways */
int initRunways(Runway **runways, int numberOfRunways)
{
    int i;

    if (runways == NULL ||
        numberOfRunways < 1 ||
        numberOfRunways > MAX_RUNWAYS)
        return 0;

    *runways = (Runway *)malloc(
        numberOfRunways * sizeof(Runway)
    );

    if (*runways == NULL)
        return 0;

    for (i = 0; i < numberOfRunways; i++) {
        (*runways)[i].runwayId = i + 1;
        (*runways)[i].status = FREE;
        (*runways)[i].currentFlight = NULL;
        (*runways)[i].freeAt = (time_t)0;
    }

    return 1;
}

/* Count the number of free runways */
int checkAvailability(
    const Runway *runways,
    int numberOfRunways)
{
    int i;
    int count = 0;

    if (runways == NULL)
        return 0;

    for (i = 0; i < numberOfRunways; i++) {
        if (runways[i].status == FREE &&
            runways[i].currentFlight == NULL) {
            count++;
        }
    }

    return count;
}

/* Assign the first available runway to a flight */
int assignRunway(
    Runway *runways,
    int numberOfRunways,
    Flight *flight)
{
    int i;

    if (runways == NULL || flight == NULL)
        return -1;

    if (flight->status != WAITING)
        return -1;

    for (i = 0; i < numberOfRunways; i++) {

        if (runways[i].status == FREE &&
            runways[i].currentFlight == NULL) {

            runways[i].status = OCCUPIED;
            runways[i].currentFlight = flight;
            runways[i].freeAt = (time_t)0;

            return runways[i].runwayId;
        }
    }

    return -1;
}

/* Release an occupied runway */
int releaseRunway(
    Runway *runways,
    int numberOfRunways,
    int runwayId)
{
    int i;

    if (runways == NULL)
        return 0;

    for (i = 0; i < numberOfRunways; i++) {

        if (runways[i].runwayId == runwayId &&
            runways[i].status == OCCUPIED &&
            runways[i].currentFlight != NULL) {

            runways[i].status = FREE;
            runways[i].currentFlight = NULL;
            runways[i].freeAt = (time_t)0;

            return 1;
        }
    }

    return 0;
}

/* Display the status of all runways */
void displayRunwayStatus(
    const Runway *runways,
    int numberOfRunways)
{
    int i;

    if (runways == NULL) {
        printf("Runway information unavailable.\n");
        return;
    }

    printf("\n========== RUNWAY STATUS ==========\n");

    for (i = 0; i < numberOfRunways; i++) {

        printf("Runway %d: ", runways[i].runwayId);

        if (runways[i].status == FREE) {
            printf("FREE\n");
        }
        else {
            printf("OCCUPIED by %s\n",
                   runways[i].currentFlight->flightId);
        }
    }

    printf("===================================\n");
}

/* Release dynamically allocated runway memory */
void freeRunways(Runway *runways)
{
    free(runways);
}
