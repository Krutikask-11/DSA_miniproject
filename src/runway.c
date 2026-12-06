#include "runway.h"
#include "flight.h"

int initRunwayManager(RunwayManager *m)
{
    int i;
    if (!m) return 0;

    m->count = MAX_RUNWAYS;
    m->runways = malloc(m->count * sizeof(Runway));
    if (!m->runways) return 0;

    for (i = 0; i < m->count; i++) {
        m->runways[i].runwayId = i + 1;
        m->runways[i].status = FREE;
        m->runways[i].currentFlight = NULL;
        m->runways[i].freeAt = 0;
    }
    return 1;
}

int findFreeRunway(const RunwayManager *m)
{
    int i;
    if (!m || !m->runways) return -1;

    for (i = 0; i < m->count; i++)
        if (m->runways[i].status == FREE)
            return i;
    return -1;
}

Runway *findRunwayById(RunwayManager *m, int id)
{
    int i;
    if (!m || !m->runways) return NULL;

    for (i = 0; i < m->count; i++)
        if (m->runways[i].runwayId == id)
            return &m->runways[i];
    return NULL;
}

int assignFlightToRunway(RunwayManager *m, Flight *f)
{
    int i;
    if (!m || !f || !m->runways) return 0;

    i = findFreeRunway(m);
    if (i == -1) return 0;

    m->runways[i].status = OCCUPIED;
    m->runways[i].currentFlight = f;
    updateFlightStatus(f, ASSIGNED, i + 1);
    return i + 1;
}

int releaseRunway(RunwayManager *m, int id)
{
    Runway *r = findRunwayById(m, id);
    if (!r || r->status != OCCUPIED || !r->currentFlight)
        return 0;

    updateFlightStatus(r->currentFlight, COMPLETED, -1);
    r->status = FREE;
    r->currentFlight = NULL;
    r->freeAt = time(NULL);
    return 1;
}

void displayRunways(const RunwayManager *m)
{
    int i;
    if (!m || !m->runways) return;

    for (i = 0; i < m->count; i++)
        printf("Runway %d: %s\n", m->runways[i].runwayId,
               m->runways[i].status == FREE ? "FREE" : "OCCUPIED");
}

void freeRunwayManager(RunwayManager *m)
{
    if (!m) return;
    free(m->runways);
    m->runways = NULL;
    m->count = 0;
}
