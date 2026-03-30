#include <stdio.h>
#include "elevator.h"

//define functions
void printMenu(void);
int getIntInput(void);
int isValidFloor(int floor);
int isValidHallUpFloor(int floor);
int isValidHallDownFloor(int floor);

int main(void) {
    ElevatorSystem sys;
    int choice;
    int floor;

    initSystem(&sys);

    printf("=====================================\n");
    printf(" Elevator Control System Simulation\n");
    printf("=====================================\n");
    printf("Initial elevator state:\n");
    printStatus(&sys);

    //keep running, unless user prompts the program to quit
    //so loop while the user input isn't 8
    do {
        printMenu();
        choice = getIntInput();
        //handle all possible inputs with a switch statement
        switch (choice) {
            case 1:
                printf("Enter destination floor (1-10): ");
                floor = getIntInput();

                if (isValidFloor(floor)) {
                    addRequest(&sys, floor, CABIN);
                } else {
                    printf("Invalid floor. Please enter a floor from 1 to 10.\n");
                }
                break;

            case 2:
                printf("Enter floor where UP button was pressed (1-9): ");
                floor = getIntInput();

                if (isValidHallUpFloor(floor)) {
                    addRequest(&sys, floor, HALL_UP);
                } else {
                    printf("Invalid hall UP request. Top floor cannot request UP.\n");
                }
                break;

            case 3:
                printf("Enter floor where DOWN button was pressed (2-10): ");
                floor = getIntInput();

                if (isValidHallDownFloor(floor)) {
                    addRequest(&sys, floor, HALL_DOWN);
                } else {
                    printf("Invalid hall DOWN request. Ground floor cannot request DOWN.\n");
                }
                break;

            case 4:
                stepElevator(&sys);
                break;

            case 5:
                printStatus(&sys);
                break;

            case 6:
                triggerEmergencyStop(&sys);
                break;
            case 7:
                resetEmergencyStop(&sys);
                break;

            case 8:
                printf("Exiting simulation...\n");
                printf("Final elevator state:\n");
                printStatus(&sys);
                break;

            default:
                printf("Invalid choice. Please select a number from 1 to 8.\n");
        }

    } while (choice != 8);

    freeSystem(&sys);
    return 0;
}

//possible user menu choices
void printMenu(void) {
    printf("\n========== MENU ==========\n");
    printf("1. Add cabin request\n");
    printf("2. Add hall UP request\n");
    printf("3. Add hall DOWN request\n");
    printf("4. Step simulation\n");
    printf("5. Print elevator status\n");
    printf("6. Trigger emergency stop\n");
    printf("7. Reset emergency stop\n");
    printf("8. Quit\n");
    printf("==========================\n");
    printf("Enter your choice: ");
}

int getIntInput(void) {
    int value;
    int result;

    while (1) {
        result = scanf("%d", &value);

        if (result == 1) {
            return value;
        }

        printf("Invalid input. Please enter an integer: ");

        while (getchar() != '\n')
            ;
    }
}

int isValidFloor(int floor) {
    return (floor >= 1 && floor <= 10);
}

int isValidHallUpFloor(int floor) {
    return (floor >= 1 && floor <= 9);
}

int isValidHallDownFloor(int floor) {
    return (floor >= 2 && floor <= 10);
}
