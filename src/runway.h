
#ifndef RUNWAY_H
#define RUNWAY_H

#include "../include/skyflow.h"

int initRunways(
    Runway **runways,
    int numberOfRunways
);

int checkAvailability(
    const Runway *runways,
    int numberOfRunways
);

int assignRunway(
    Runway *runways,
    int numberOfRunways,
    Flight *flight
);

int releaseRunway(
    Runway *runways,
    int numberOfRunways,
    int runwayId
);

void displayRunwayStatus(
    const Runway *runways,
    int numberOfRunways
);

void freeRunways(Runway *runways);

#endif

