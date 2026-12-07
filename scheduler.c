#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Scheduler.h"


// =====================================
// 1. INITIALIZE SCHEDULER
// =====================================

void initializeScheduler(Scheduler *s)
{
    s->normalQueue.front = 0;
    s->normalQueue.rear = -1;
    s->normalQueue.count = 0;

    s->priorityQueue.size = 0;

    s->head = NULL;

    strcpy(s->runways[0].name, "09L/27R");
    strcpy(s->runways[1].name, "09R/27L");
    strcpy(s->runways[2].name, "14/32");

    for (int i = 0; i < MAX_RUNWAYS; i++)
    {
        s->runways[i].occupied = 0;
    }
}


// =====================================
// 2. NORMAL QUEUE OPERATIONS
// =====================================

void enqueueFlight(Scheduler *s, Flight f)
{
    Queue *q = &s->normalQueue;

    if (q->count == MAX_FLIGHTS)
    {
        printf("Queue is full!\n");
        return;
    }

    q->rear = (q->rear + 1) % MAX_FLIGHTS;

    q->items[q->rear] = f;

    q->count++;

    printf("Flight added to normal queue.\n");
}


// Remove flight from normal queue

Flight dequeueFlight(Queue *q)
{
    Flight f = q->items[q->front];

    q->front = (q->front + 1) % MAX_FLIGHTS;

    q->count--;

    return f;
}


// =====================================
// 3. PRIORITY QUEUE OPERATIONS
// =====================================

void enqueuePriorityFlight(Scheduler *s, Flight f)
{
    PriorityQueue *pq = &s->priorityQueue;

    if (pq->size == MAX_FLIGHTS)
    {
        printf("Priority queue is full!\n");
        return;
    }

    int i = pq->size;

    pq->items[i] = f;

    pq->size++;

    // Heap insertion

    while (i > 0)
    {
        int parent = (i - 1) / 2;

        if (pq->items[parent].priority <=
            pq->items[i].priority)
        {
            break;
        }

        Flight temp = pq->items[parent];

        pq->items[parent] = pq->items[i];

        pq->items[i] = temp;

        i = parent;
    }

    printf("Priority flight added successfully.\n");
}


// Remove highest priority flight

Flight dequeuePriority(PriorityQueue *pq)
{
    Flight result = pq->items[0];

    pq->items[0] = pq->items[pq->size - 1];

    pq->size--;

    int i = 0;

    // Heap adjustment

    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < pq->size &&
            pq->items[left].priority <
            pq->items[smallest].priority)
        {
            smallest = left;
        }

        if (right < pq->size &&
            pq->items[right].priority <
            pq->items[smallest].priority)
        {
            smallest = right;
        }

        if (smallest == i)
        {
            break;
        }

        Flight temp = pq->items[i];

        pq->items[i] = pq->items[smallest];

        pq->items[smallest] = temp;

        i = smallest;
    }

    return result;
}


// =====================================
// 4. DISPLAY WAITING FLIGHTS
// =====================================

void displayWaitingFlights(Scheduler *s)
{
    printf("\n--- NORMAL QUEUE ---\n");

    Queue *q = &s->normalQueue;

    if (q->count == 0)
    {
        printf("No normal flights waiting.\n");
    }
    else
    {
        for (int i = 0; i < q->count; i++)
        {
            int index = (q->front + i) % MAX_FLIGHTS;

            printf("%s\n", q->items[index].flightID);
        }
    }

    printf("\n--- PRIORITY QUEUE ---\n");

    PriorityQueue *pq = &s->priorityQueue;

    if (pq->size == 0)
    {
        printf("No priority flights waiting.\n");
    }
    else
    {
        for (int i = 0; i < pq->size; i++)
        {
            printf("%s - Priority: %d\n",
                   pq->items[i].flightID,
                   pq->items[i].priority);
        }
    }
}


// =====================================
// 5. ARRAY TRAVERSAL
// FIND AVAILABLE RUNWAY
// =====================================

int findAvailableRunway(Scheduler *s)
{
    for (int i = 0; i < MAX_RUNWAYS; i++)
    {
        if (s->runways[i].occupied == 0)
        {
            return i;
        }
    }

    return -1;
}


// =====================================
// 6. LINKED LIST INSERTION
// =====================================

void insertScheduledFlight(Scheduler *s,
                           Flight f,
                           char runway[])
{
    Node *newNode = (Node *)malloc(sizeof(Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->flight = f;

    strcpy(newNode->runway, runway);

    newNode->next = NULL;

    if (s->head == NULL)
    {
        s->head = newNode;
    }
    else
    {
        Node *temp = s->head;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }
}


// =====================================
// 7. LINKED LIST TRAVERSAL
// =====================================

void displayScheduledFlights(Scheduler *s)
{
    Node *temp = s->head;

    printf("\n--- SCHEDULED FLIGHTS ---\n");

    if (temp == NULL)
    {
        printf("No scheduled flights.\n");
        return;
    }

    while (temp != NULL)
    {
        printf("Flight ID: %s\n",
               temp->flight.flightID);

        printf("Runway: %s\n",
               temp->runway);

        printf("---------------------\n");

        temp = temp->next;
    }
}


// =====================================
// 8. SEQUENTIAL PROCESSING
// AND RUNWAY ASSIGNMENT
// =====================================

void scheduleNextFlight(Scheduler *s)
{
    Flight f;

    int available = findAvailableRunway(s);

    if (available == -1)
    {
        printf("All runways are occupied!\n");
        return;
    }

    if (s->priorityQueue.size > 0)
    {
        f = dequeuePriority(&s->priorityQueue);
    }
    else if (s->normalQueue.count > 0)
    {
        f = dequeueFlight(&s->normalQueue);
    }
    else
    {
        printf("No flights waiting!\n");
        return;
    }

    s->runways[available].occupied = 1;

    s->runways[available].assignedFlight = f;

    insertScheduledFlight(
        s,
        f,
        s->runways[available].name
    );

    printf("\nFlight Scheduled Successfully!\n");

    printf("Flight ID: %s\n", f.flightID);

    printf("Assigned Runway: %s\n",
           s->runways[available].name);
}


// =====================================
// 9. DISPLAY RUNWAY STATUS
// =====================================

void displayRunwayStatus(Scheduler *s)
{
    printf("\n--- RUNWAY STATUS ---\n");

    for (int i = 0; i < MAX_RUNWAYS; i++)
    {
        printf("%d. %s : ",
               i + 1,
               s->runways[i].name);

        if (s->runways[i].occupied)
        {
            printf("Occupied (Flight: %s)\n",
                   s->runways[i].assignedFlight.flightID);
        }
        else
        {
            printf("Available\n");
        }
    }
}


// =====================================
// 10. RESOURCE MANAGEMENT
// RELEASE RUNWAY
// =====================================

void releaseRunway(Scheduler *s, int runwayNumber)
{
    if (runwayNumber < 1 ||
        runwayNumber > MAX_RUNWAYS)
    {
        printf("Invalid runway number!\n");
        return;
    }

    int index = runwayNumber - 1;

    if (s->runways[index].occupied == 1)
    {
        printf("Flight %s has left runway %s.\n",
               s->runways[index].assignedFlight.flightID,
               s->runways[index].name);

        s->runways[index].occupied = 0;

        printf("Runway released successfully!\n");
    }
    else
    {
        printf("Runway is already available!\n");
    }
}


// =====================================
// 11. POINTER DEMONSTRATION
// =====================================

void pointerDemo()
{
    Flight f = {"FL101", 1};

    Flight *ptr = &f;

    printf("\n--- POINTER DEMONSTRATION ---\n");

    printf("Flight ID: %s\n", ptr->flightID);

    printf("Priority: %d\n", ptr->priority);

    printf("Address of Flight: %p\n", (void *)ptr);
}


// =====================================
// 12. FREE LINKED LIST MEMORY
// =====================================

void freeScheduledFlights(Scheduler *s)
{
    Node *temp = s->head;

    while (temp != NULL)
    {
        Node *next = temp->next;

        free(temp);

        temp = next;
    }

    s->head = NULL;
}