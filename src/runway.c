#include "runway.h"
#include "flight.h"

int initRunwayManager(RunwayManager *m)
{
    int i;
    if (!m) return 0;

    m->count = MAX_RUNWAYS;
    m->runways = malloc(m->count * sizeof(Runway));
    if (!m->runways) return 0;

    m->front = m->rear = NULL;
    for (i = 0; i < m->count; i++) {
        m->runways[i].runwayId = i + 1;
        m->runways[i].status = FREE;
        m->runways[i].currentFlight = NULL;
        m->runways[i].freeAt = 0;
        m->underMaintenance[i] = 0;
    }
    return 1;
}

int findFreeRunway(const RunwayManager *m)
{
    int i;
    if (!m || !m->runways) return -1;

    for (i = 0; i < m->count; i++)
        if (m->runways[i].status == FREE && !m->underMaintenance[i])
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

int addMaintenanceRequest(RunwayManager *m, int id)
{
    int i;
    MaintenanceNode *n;
    if (!m || !m->runways) return 0;

    for (i = 0; i < m->count && m->runways[i].runwayId != id; i++);
    if (i == m->count || m->runways[i].status != FREE ||
        m->underMaintenance[i])
        return 0;

    n = malloc(sizeof(MaintenanceNode));
    if (!n) return 0;

    n->runwayId = id;
    n->next = NULL;
    if (m->rear) m->rear->next = n;
    else m->front = n;
    m->rear = n;
    m->underMaintenance[i] = 1;
    return 1;
}

int processMaintenance(RunwayManager *m)
{
    int id, i;
    MaintenanceNode *n;
    if (!m || !m->front) return -1;

    n = m->front;
    id = n->runwayId;
    m->front = n->next;
    if (!m->front) m->rear = NULL;
    free(n);

    for (i = 0; i < m->count; i++)
        if (m->runways[i].runwayId == id) {
            m->underMaintenance[i] = 0;
            return id;
        }
    return -1;
}

void displayMaintenanceQueue(const RunwayManager *m)
{
    MaintenanceNode *p;
    if (!m || !m->front) {
        printf("Maintenance queue is empty.\n");
        return;
    }
    for (p = m->front; p; p = p->next)
        printf("Runway %d\n", p->runwayId);
}

void displayRunways(const RunwayManager *m)
{
    int i;
    if (!m || !m->runways) return;

    for (i = 0; i < m->count; i++)
        printf("Runway %d: %s\n", m->runways[i].runwayId,
               m->underMaintenance[i] ? "MAINTENANCE" :
               (m->runways[i].status == FREE ? "FREE" : "OCCUPIED"));
}

void freeRunwayManager(RunwayManager *m)
{
    MaintenanceNode *p, *n;
    if (!m) return;

    for (p = m->front; p; p = n) {
        n = p->next;
        free(p);
    }
    free(m->runways);
    m->runways = NULL;
    m->front = m->rear = NULL;
    m->count = 0;
}
