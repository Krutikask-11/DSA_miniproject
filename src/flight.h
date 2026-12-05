
#ifndef FLIGHT_H
#define FLIGHT_H

#include "../include/skyflow.h"

/* Initialize the flight registry */
void initFlightRegistry(FlightRegistry *registry);

/* Validate flight details */
int validateInput(const Flight *flight);

/* Check duplicate flight IDs */
int isDuplicateId(
    const FlightRegistry *registry,
    const char *flightId
);

/* Register a new flight */
int registerFlight(
    FlightRegistry *registry,
    const Flight *flight
);

/* Find a flight using its ID */
Flight *findFlightById(
    FlightRegistry *registry,
    const char *flightId
);

/* Display all registered flights */
void displayAllFlights(
    const FlightRegistry *registry
);

/* Update flight status */
void updateFlightStatus(
    Flight *flight,
    FlightStatus newStatus,
    int runwayId
);

/* Free all registered flight nodes */
void freeFlightRegistry(FlightRegistry *registry);

#endif
