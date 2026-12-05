
#include "flight.h"

/* Initialize an empty flight registry */
void initFlightRegistry(FlightRegistry *registry)
{
    registry->head = NULL;
    registry->count = 0;
}

/* Validate the flight details */
int validateInput(const Flight *flight)
{
    if (flight == NULL)
        return 0;

    if (flight->flightId[0] == '\0' ||
        strlen(flight->flightId) >= FLIGHT_ID_LENGTH)
        return 0;

    if (flight->airline[0] == '\0' ||
        strlen(flight->airline) >= AIRLINE_NAME_LENGTH)
        return 0;

    if (flight->type != LANDING &&
        flight->type != TAKEOFF)
        return 0;

    if (flight->emergencyReason != NONE &&
        flight->emergencyReason != LOW_FUEL &&
        flight->emergencyReason != MEDICAL)
        return 0;

    return 1;
}

/* Check whether the flight ID already exists */
int isDuplicateId(
    const FlightRegistry *registry,
    const char *flightId)
{
    FlightNode *current;

    if (registry == NULL || flightId == NULL)
        return 0;

    current = registry->head;

    while (current != NULL) {
        if (strcmp(current->data.flightId, flightId) == 0)
            return 1;

        current = current->next;
    }

    return 0;
}

/* Register a new flight at the end of the linked list */
int registerFlight(
    FlightRegistry *registry,
    const Flight *flight)
{
    FlightNode *newNode;
    FlightNode *current;

    if (registry == NULL || !validateInput(flight))
        return 0;

    if (isDuplicateId(registry, flight->flightId))
        return 0;

    newNode = (FlightNode *)malloc(sizeof(FlightNode));

    if (newNode == NULL)
        return 0;

    newNode->data = *flight;
    newNode->data.status = REGISTERED;
    newNode->data.assignedRunway = -1;
    newNode->data.requestSequence = 0;
    newNode->data.requestTime = (time_t)0;
    newNode->next = NULL;

    if (registry->head == NULL) {
        registry->head = newNode;
    }
    else {
        current = registry->head;

        while (current->next != NULL)
            current = current->next;

        current->next = newNode;
    }

    registry->count++;

    return 1;
}

/* Search for a flight by ID and return its address */
Flight *findFlightById(
    FlightRegistry *registry,
    const char *flightId)
{
    FlightNode *current;

    if (registry == NULL || flightId == NULL)
        return NULL;

    current = registry->head;

    while (current != NULL) {
        if (strcmp(current->data.flightId, flightId) == 0)
            return &current->data;

        current = current->next;
    }

    return NULL;
}

/* Display all registered flights */
void displayAllFlights(const FlightRegistry *registry)
{
    FlightNode *current;

    if (registry == NULL || registry->head == NULL) {
        printf("\nNo flights registered.\n");
        return;
    }

    current = registry->head;

    printf("\n========== FLIGHT DETAILS ==========\n");

    while (current != NULL) {
        Flight *f = &current->data;

        printf("\nFlight ID: %s", f->flightId);
        printf("\nAirline: %s", f->airline);

        printf("\nType: %s",
               f->type == LANDING ? "Landing" : "Takeoff");

        if (f->emergencyReason == MEDICAL)
            printf("\nEmergency: Medical");
        else if (f->emergencyReason == LOW_FUEL)
            printf("\nEmergency: Low Fuel");
        else
            printf("\nEmergency: None");

        printf("\nStatus: ");

        switch (f->status) {
            case REGISTERED:
                printf("Registered");
                break;

            case WAITING:
                printf("Waiting");
                break;

            case ASSIGNED:
                printf("Assigned");
                break;

            case COMPLETED:
                printf("Completed");
                break;

            default:
                printf("Unknown");
        }

        printf("\nRunway: ");

        if (f->assignedRunway == -1)
            printf("Not assigned\n");
        else
            printf("%d\n", f->assignedRunway);

        current = current->next;
    }

    printf("\n====================================\n");
}

/* Update a flight's status and runway information */
void updateFlightStatus(
    Flight *flight,
    FlightStatus newStatus,
    int runwayId)
{
    if (flight == NULL)
        return;

    flight->status = newStatus;

    if (newStatus == ASSIGNED)
        flight->assignedRunway = runwayId;
    else
        flight->assignedRunway = -1;
}

/* Free every registered flight node */
void freeFlightRegistry(FlightRegistry *registry)
{
    FlightNode *current;
    FlightNode *temp;

    if (registry == NULL)
        return;

    current = registry->head;

    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }

    registry->head = NULL;
    registry->count = 0;
}
