#ifndef RUNWAY_H
#define RUNWAY_H

#include "../include/skyflow.h"

typedef struct MaintenanceNode {
    int runwayId;
    struct MaintenanceNode *next;
} MaintenanceNode;

typedef struct {
    Runway *runways;
    int count;
    int underMaintenance[MAX_RUNWAYS];
    MaintenanceNode *front, *rear;
} RunwayManager;

int initRunwayManager(RunwayManager *m);
int findFreeRunway(const RunwayManager *m);
Runway *findRunwayById(RunwayManager *m, int id);
int assignFlightToRunway(RunwayManager *m, Flight *f);
int releaseRunway(RunwayManager *m, int id);
int addMaintenanceRequest(RunwayManager *m, int id);
int processMaintenance(RunwayManager *m);
void displayMaintenanceQueue(const RunwayManager *m);
void displayRunways(const RunwayManager *m);
void freeRunwayManager(RunwayManager *m);

#endif
