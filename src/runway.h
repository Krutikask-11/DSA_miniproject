#ifndef RUNWAY_H
#define RUNWAY_H

#include "../include/skyflow.h"

typedef struct {
    Runway *runways;
    int count;
} RunwayManager;

int initRunwayManager(RunwayManager *m);
int findFreeRunway(const RunwayManager *m);
Runway *findRunwayById(RunwayManager *m, int id);
int assignFlightToRunway(RunwayManager *m, Flight *f);
int releaseRunway(RunwayManager *m, int id);
void displayRunways(const RunwayManager *m);
void freeRunwayManager(RunwayManager *m);

#endif
