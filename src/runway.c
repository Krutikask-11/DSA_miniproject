#include "runway.h"
#include "flight.h"

void initRunwayManager(RunwayManager *m)
{
    int i;
    if (!m) return;

    m->waitingQueue.front = m->waitingQueue.rear = NULL;

    for (i = 0; i < MAX_RUNWAYS; i++) {
        m->runways[i].runwayId = i + 1;
        m->runways[i].status = FREE;
        m->runways[i].currentFlight = NULL;
        m->runways[i].freeAt = 0;
    }
}

int enqueueFlight(RunwayManager *m, Flight *f)
{
    QueueNode *n;
    if (!m || !f || f->status != REGISTERED) return 0;

    n = malloc(sizeof(QueueNode));
    if (!n) return 0;
    n->flight = f;
    n->next = NULL;

    if (!m->waitingQueue.rear)
        m->waitingQueue.front = n;
    else
        m->waitingQueue.rear->next = n;

    m->waitingQueue.rear = n;
    updateFlightStatus(f, WAITING, -1);
    return 1;
}

int assignNextFlight(RunwayManager *m)
{
    int i;
    QueueNode *n;
    Flight *f;

    if (!m || !m->waitingQueue.front) return -1;

    for (i = 0; i < MAX_RUNWAYS && m->runways[i].status != FREE; i++);
    if (i == MAX_RUNWAYS) return -1;

    n = m->waitingQueue.front;
    f = n->flight;
    m->waitingQueue.front = n->next;
    if (!m->waitingQueue.front) m->waitingQueue.rear = NULL;
    free(n);

    m->runways[i].status = OCCUPIED;
    m->runways[i].currentFlight = f;
    updateFlightStatus(f, ASSIGNED, i + 1);
    return i + 1;
}

int releaseRunway(RunwayManager *m, int id)
{
    int i;
    if (!m) return 0;

    for (i = 0; i < MAX_RUNWAYS; i++)
        if (m->runways[i].runwayId == id &&
            m->runways[i].status == OCCUPIED) {
            updateFlightStatus(m->runways[i].currentFlight, COMPLETED, -1);
            m->runways[i].status = FREE;
            m->runways[i].currentFlight = NULL;
            m->runways[i].freeAt = time(NULL);
            return 1;
        }
    return 0;
}

void displayWaitingQueue(const RunwayManager *m)
{
    QueueNode *p;
    if (!m || !m->waitingQueue.front) {
        printf("\nQueue is empty.\n");
        return;
    }

    for (p = m->waitingQueue.front; p; p = p->next)
        printf("%s - %s\n", p->flight->flightId, p->flight->airline);
}

void displayRunways(const RunwayManager *m)
{
    int i;
    if (!m) return;

    for (i = 0; i < MAX_RUNWAYS; i++)
        printf("Runway %d: %s\n", i + 1,
               m->runways[i].status == FREE ? "FREE" : "OCCUPIED");
}

void freeWaitingQueue(RunwayManager *m)
{
    QueueNode *p, *n;
    if (!m) return;

    for (p = m->waitingQueue.front; p; p = n) {
        n = p->next;
        free(p);
    }
    m->waitingQueue.front = m->waitingQueue.rear = NULL;
}
