#ifndef RUNWAY_H
#define RUNWAY_H

#include "../include/skyflow.h"

/* Initialize all runways */
void initRunways(Runway runways[], int count);

/* Display runway information */
void displayRunways(const Runway runways[], int count);

/* Search runway using runway ID */
Runway *findRunwayById(
    Runway runways[],
    int count,
    int runwayId
);

/* Check runway availability */
int isRunwayAvailable(
    Runway runways[],
    int count,
    int runwayId
);

/* Assign a flight to a runway */
int assignFlightToRunway(
    Runway runways[],
    int count,
    int runwayId,
    Flight *flight,
    time_t freeAt
);

/* Release a runway */
int releaseRunway(
    Runway runways[],
    int count,
    int runwayId
);

#endif
