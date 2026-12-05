#include "runway.h"

/* Initialize runway details */
void initRunways(Runway runways[], int count)
{
    int i;

    if (runways == NULL || count <= 0)
        return;

    for (i = 0; i < count; i++)
    {
        (runways + i)->runwayId = i + 1;
        (runways + i)->status = FREE;
        (runways + i)->currentFlight = NULL;
        (runways + i)->freeAt = (time_t)0;
    }
}

/* Display all runway details */
void displayRunways(const Runway runways[], int count)
{
    int i;

    if (runways == NULL || count <= 0)
    {
        printf("\nNo runway information available.\n");
        return;
    }

    printf("\n========== RUNWAY DETAILS ==========\n");

    for (i = 0; i < count; i++)
    {
        printf("\nRunway ID: %d", (runways + i)->runwayId);

        if ((runways + i)->status == FREE)
            printf("\nStatus: Free");
        else
            printf("\nStatus: Occupied");

        if ((runways + i)->currentFlight != NULL)
            printf("\nFlight ID: %s",
                   (runways + i)->currentFlight->flightId);
        else
            printf("\nFlight ID: None");

        printf("\n");
    }

    printf("====================================\n");
}

/* Search for a runway by ID and return its address */
Runway *findRunwayById(
    Runway runways[],
    int count,
    int runwayId)
{
    int i;

    if (runways == NULL || count <= 0)
        return NULL;

    for (i = 0; i < count; i++)
    {
        if ((runways + i)->runwayId == runwayId)
            return (runways + i);
    }

    return NULL;
}

/* Check whether a runway is free */
int isRunwayAvailable(
    Runway runways[],
    int count,
    int runwayId)
{
    Runway *ptr;

    ptr = findRunwayById(runways, count, runwayId);

    if (ptr == NULL)
        return 0;

    return ptr->status == FREE;
}

/* Assign a flight to a free runway */
int assignFlightToRunway(
    Runway runways[],
    int count,
    int runwayId,
    Flight *flight,
    time_t freeAt)
{
    Runway *ptr;

    if (flight == NULL)
        return 0;

    ptr = findRunwayById(runways, count, runwayId);

    if (ptr == NULL || ptr->status != FREE)
        return 0;

    ptr->status = OCCUPIED;
    ptr->currentFlight = flight;
    ptr->freeAt = freeAt;

    flight->status = ASSIGNED;
    flight->assignedRunway = runwayId;

    return 1;
}

/* Release an occupied runway */
int releaseRunway(
    Runway runways[],
    int count,
    int runwayId)
{
    Runway *ptr;

    ptr = findRunwayById(runways, count, runwayId);

    if (ptr == NULL || ptr->status != OCCUPIED)
        return 0;

    if (ptr->currentFlight != NULL)
    {
        ptr->currentFlight->status = COMPLETED;
        ptr->currentFlight->assignedRunway = -1;
    }

    ptr->status = FREE;
    ptr->currentFlight = NULL;
    ptr->freeAt = (time_t)0;

    return 1;
}
