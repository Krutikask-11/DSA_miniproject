#include <stdio.h>
#include "Scheduler.h"

int main()
{
    Scheduler s;

    initializeScheduler(&s);

    int choice;
    int runwayNumber;

    Flight f;

    while (1)
    {
        printf("\n================================\n");
        printf("       SKYFLOW SCHEDULER\n");
        printf("================================\n");

        printf("1. Add Flight to Queue\n");
        printf("2. Add Priority Flight\n");
        printf("3. Display Waiting Flights\n");
        printf("4. Schedule Next Flight\n");
        printf("5. Display Scheduled Flights\n");
        printf("6. Display Runway Status\n");
        printf("7. Release Runway\n");
        printf("8. Pointer Demonstration\n");
        printf("9. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice)
        {
            case 1:

                printf("Enter Flight ID: ");
                scanf("%19s", f.flightID);

                f.priority = 0;

                enqueueFlight(&s, f);

                break;


            case 2:

                printf("Enter Flight ID: ");
                scanf("%19s", f.flightID);

                printf("Enter Priority (1 = Highest): ");

                if (scanf("%d", &f.priority) != 1 ||
                    f.priority < 1)
                {
                    printf("Invalid priority!\n");

                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF);

                    break;
                }

                enqueuePriorityFlight(&s, f);

                break;


            case 3:

                displayWaitingFlights(&s);

                break;


            case 4:

                scheduleNextFlight(&s);

                break;


            case 5:

                displayScheduledFlights(&s);

                break;


            case 6:

                displayRunwayStatus(&s);

                break;


            case 7:

                printf("Enter Runway Number (1-3): ");

                if (scanf("%d", &runwayNumber) == 1)
                {
                    releaseRunway(&s, runwayNumber);
                }
                else
                {
                    printf("Invalid input!\n");

                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                }

                break;


            case 8:

                pointerDemo();

                break;


            case 9:

                freeScheduledFlights(&s);

                printf("\nThank You for Using SKYFLOW!\n");

                return 0;


            default:

                printf("Invalid Choice! Try Again.\n");
        }
    }

    return 0;
}