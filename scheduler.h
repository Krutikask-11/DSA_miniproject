#ifndef SCHEDULER_H
#define SCHEDULER_H

#define MAX_FLIGHTS 100
#define MAX_RUNWAYS 3

// Flight structure
typedef struct {
    char flightID[20];
    int priority;
} Flight;

// Queue structure
typedef struct {
    Flight items[MAX_FLIGHTS];
    int front;
    int rear;
    int count;
} Queue;

// Priority Queue structure
typedef struct {
    Flight items[MAX_FLIGHTS];
    int size;
} PriorityQueue;

// Linked List node
typedef struct Node {
    Flight flight;
    char runway[10];
    struct Node *next;
} Node;

// Runway structure
typedef struct {
    char name[10];
    int occupied;
    Flight assignedFlight;
} Runway;

// Main Scheduler structure
typedef struct {
    Queue normalQueue;
    PriorityQueue priorityQueue;
    Node *head;
    Runway runways[MAX_RUNWAYS];
} Scheduler;


// Function declarations

void initializeScheduler(Scheduler *s);

void enqueueFlight(Scheduler *s, Flight f);

void enqueuePriorityFlight(Scheduler *s, Flight f);

void displayWaitingFlights(Scheduler *s);

void scheduleNextFlight(Scheduler *s);

void displayScheduledFlights(Scheduler *s);

void displayRunwayStatus(Scheduler *s);

void releaseRunway(Scheduler *s, int runwayNumber);

void pointerDemo();

#endif