
#ifndef SKYFLOW_H
#define SKYFLOW_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FLIGHT_ID_LENGTH 16
#define AIRLINE_NAME_LENGTH 50
#define MAX_RUNWAYS 10

/* Flight operation type */
typedef enum {
    LANDING = 1,
    TAKEOFF = 2
} FlightType;

/* Emergency reason */
typedef enum {
    NONE = 0,
    LOW_FUEL = 1,
    MEDICAL = 2
} EmergencyReason;

/* Smaller number means higher priority */
typedef enum {
    PRIORITY_MEDICAL = 1,
    PRIORITY_LOW_FUEL = 2,
    PRIORITY_NORMAL_LANDING = 3,
    PRIORITY_NORMAL_TAKEOFF = 4
} FlightPriority;

/* Flight status */
typedef enum {
    REGISTERED = 1,
    WAITING = 2,
    ASSIGNED = 3,
    COMPLETED = 4
} FlightStatus;

/* Runway status */
typedef enum {
    FREE = 1,
    OCCUPIED = 2
} RunwayStatus;

/* Main flight information */
typedef struct {
    char flightId[FLIGHT_ID_LENGTH];
    char airline[AIRLINE_NAME_LENGTH];

    FlightType type;
    FlightPriority priority;
    EmergencyReason emergencyReason;

    time_t requestTime;
    unsigned long requestSequence;

    FlightStatus status;
    int assignedRunway;

} Flight;

/* Linked list node for registered flights */
typedef struct FlightNode {
    Flight data;
    struct FlightNode *next;
} FlightNode;

/* Flight registry */
typedef struct {
    FlightNode *head;
    int count;
} FlightRegistry;

/* Runway information */
typedef struct {
    int runwayId;
    RunwayStatus status;
    Flight *currentFlight;
    time_t freeAt;
} Runway;

#endif
