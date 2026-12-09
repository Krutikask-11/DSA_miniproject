
#include "scheduler.h"

/* Read a string safely from the user */
static void readLine(
    const char *message,
    char *buffer,
    size_t size)
{
    size_t length;
    int ch;

    printf("%s", message);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    }
    else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
}

/* Read an integer without accepting invalid text */
static int readInteger(const char *message)
{
    char input[64];
    char extra;
    int value;

    while (1) {
        readLine(message, input, sizeof(input));

        if (sscanf(input, "%d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input. Enter a number.\n");
    }
}

/* Register a new flight */
static void registerFlightMenu(Scheduler *scheduler)
{
    Flight flight;
    int choice;

    memset(&flight, 0, sizeof(flight));

    readLine(
        "Enter Flight ID: ",
        flight.flightId,
        sizeof(flight.flightId)
    );

    readLine(
        "Enter Airline Name: ",
        flight.airline,
        sizeof(flight.airline)
    );

    printf("\n1. Landing\n");
    printf("2. Takeoff\n");

    choice = readInteger("Choose flight type: ");

    if (choice == 1)
        flight.type = LANDING;
    else if (choice == 2)
        flight.type = TAKEOFF;
    else {
        printf("Invalid flight type.\n");
        return;
    }

    printf("\n0. No Emergency\n");
    printf("1. Low Fuel\n");
    printf("2. Medical Emergency\n");

    choice = readInteger("Choose emergency reason: ");

    if (choice == 0)
        flight.emergencyReason = NONE;
    else if (choice == 1)
        flight.emergencyReason = LOW_FUEL;
    else if (choice == 2)
        flight.emergencyReason = MEDICAL;
    else {
        printf("Invalid emergency choice.\n");
        return;
    }

    if (registerFlight(&scheduler->registry, &flight)) {
        printf("\nFlight registered successfully.\n");
    }
    else {
        printf("\nRegistration failed.\n");
        printf("Check the details or duplicate flight ID.\n");
    }
}

/* Submit a request for an existing flight */
static void submitRequestMenu(Scheduler *scheduler)
{
    char flightId[FLIGHT_ID_LENGTH];

    readLine(
        "Enter registered Flight ID: ",
        flightId,
        sizeof(flightId)
    );

    if (!submitFlightRequest(scheduler, flightId)) {
        printf("Request could not be submitted.\n");
    }
}

/* Display all menu options */
static void displayMenu(void)
{
    printf("\n====================================\n");
    printf("       SKYFLOW AIRPORT SYSTEM\n");
    printf("====================================\n");

    printf("1. Register Flight\n");
    printf("2. Submit Flight Request\n");
    printf("3. Show Waiting List\n");
    printf("4. Process Next Flight\n");
    printf("5. Complete Operation\n");
    printf("6. Show Runway Status\n");
    printf("7. Display All Flights\n");
    printf("8. Show Flight Status\n");
    printf("0. Exit\n");

    printf("====================================\n");
}

/* Main function controlling the entire application */
int main(void)
{
    Scheduler scheduler;
    int numberOfRunways;
    int choice;
    int runwayId;
    char flightId[FLIGHT_ID_LENGTH];

    printf("\nWELCOME TO SKYFLOW\n");

    do {
        numberOfRunways = readInteger(
            "Enter number of runways (1-10): "
        );

        if (numberOfRunways < 1 ||
            numberOfRunways > MAX_RUNWAYS) {

            printf("Enter a value between 1 and 10.\n");
        }

    } while (numberOfRunways < 1 ||
             numberOfRunways > MAX_RUNWAYS);

    if (!initScheduler(&scheduler, numberOfRunways)) {
        printf("System initialization failed.\n");
        return EXIT_FAILURE;
    }

    do {
        displayMenu();

        choice = readInteger("Enter your choice: ");

        switch (choice) {

            case 1:
                registerFlightMenu(&scheduler);
                break;

            case 2:
                submitRequestMenu(&scheduler);
                break;

            case 3:
                displayWaitingList(&scheduler.requests);
                break;

            case 4:
                processNextFlight(&scheduler);
                break;

            case 5:
                runwayId = readInteger(
                    "Enter runway ID: "
                );

                completeOperation(&scheduler, runwayId);
                break;

            case 6:
                displayRunwayStatus(
                    scheduler.runways,
                    scheduler.numberOfRunways
                );
                break;

            case 7:
                displayAllFlights(&scheduler.registry);
                break;

            case 8:
                readLine(
                    "Enter Flight ID: ",
                    flightId,
                    sizeof(flightId)
                );

                showFlightStatus(&scheduler, flightId);
                break;

            case 0:
                printf("\nExiting SKYFLOW...\n");
                break;

            default:
                printf("\nInvalid menu choice.\n");
        }

    } while (choice != 0);

    /* Release every dynamically allocated resource */
    destroyScheduler(&scheduler);

    printf("All allocated memory released.\n");
    printf("Thank you for using SKYFLOW!\n");

    return EXIT_SUCCESS;
}
