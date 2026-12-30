#include <stdio.h>
#include <string.h>

// 0 = RED, 1 = YELLOW, 2 = GREEN
typedef struct {
    char name[10];
    int vehicles;
    int signal;
    int waitingTime;
    int served;
} Lane;

void initializeLanes(Lane lanes[]);
void generateVehicles(Lane lanes[]);
void displayStatus(Lane lanes[]);
int changeSignal(Lane lanes[], int current);

int main() {
    Lane lanes[4];
    int current = 0; // starts with North (index 0)
    int choice;

    initializeLanes(lanes);

    do {
        printf("\n--- Traffic Signal Simulation (Progress Build) ---\n");
        printf("1. Enter vehicles for each lane\n");
        printf("2. View current signal status\n");
        printf("3. Change signal to next direction\n");
        printf("4. Start full simulation (not ready yet)\n");
        printf("5. View final statistics (not ready yet)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            // clear bad input if user types a letter
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            choice = -1;
        }

        switch (choice) {
            case 1:
                generateVehicles(lanes);
                break;

            case 2:
                displayStatus(lanes);
                break;

            case 3:
                current = changeSignal(lanes, current);
                break;

            case 4:
                printf("\nFull simulation with timer and vehicle passing is still in progress.\n");
                break;

            case 5:
                printf("\nWaiting time, statistics and file saving will be added next.\n");
                break;

            case 0:
                printf("\nExiting program.\n");
                break;

            default:
                printf("\nInvalid choice. Please enter a number from 0 to 5.\n");
        }
    } while (choice != 0);

    return 0;
}

void initializeLanes(Lane lanes[]) {
    char names[4][10] = {"North", "South", "East", "West"};
    int i;

    for (i = 0; i < 4; i++) {
        strcpy(lanes[i].name, names[i]);
        lanes[i].vehicles = 0;
        lanes[i].signal = 0; // RED
        lanes[i].waitingTime = 0;
        lanes[i].served = 0;
    }

    lanes[0].signal = 2; // North gets GREEN first
}

void generateVehicles(Lane lanes[]) {
    int i, num;

    printf("\nEnter number of vehicles to add in each lane:\n");
    for (i = 0; i < 4; i++) {
        printf("%s: ", lanes[i].name);

        while (scanf("%d", &num) != 1 || num < 0) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Please enter 0 or a positive number for %s: ", lanes[i].name);
        }

        lanes[i].vehicles += num;
    }

    printf("Vehicles updated.\n");
    // TODO: also add option for random vehicles using rand()
}

void displayStatus(Lane lanes[]) {
    int i;
    int totalVehicles = 0;

    printf("\n========================================\n");
    printf("       TRAFFIC SIGNAL SIMULATION\n");
    printf("========================================\n");

    for (i = 0; i < 4; i++) {
        char state[10];

        if (lanes[i].signal == 2) {
            strcpy(state, "GREEN");
        } else if (lanes[i].signal == 1) {
            strcpy(state, "YELLOW");
        } else {
            strcpy(state, "RED");
        }

        printf("%-6s : %-7s Vehicles: %d\n", lanes[i].name, state, lanes[i].vehicles);
        totalVehicles += lanes[i].vehicles;
    }

    printf("\nTotal waiting vehicles: %d\n", totalVehicles);
    printf("========================================\n");
}

int changeSignal(Lane lanes[], int current) {
    int next = (current + 1) % 4; // 0->1->2->3->0

    printf("\nChanging signal...\n");

    lanes[current].signal = 1;
    printf("%s : YELLOW\n", lanes[current].name);

    lanes[current].signal = 0;
    printf("%s : RED\n", lanes[current].name);

    lanes[next].signal = 2;
    printf("%s : GREEN\n", lanes[next].name);

    return next;
}
