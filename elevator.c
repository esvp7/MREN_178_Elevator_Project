#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "elevator.h"

//initialize system to base conditions
void initSystem(ElevatorSystem *sys) {
    sys->currentFloor = 1;
    sys->state = STATIONARY;
    sys->upHead = NULL;
    sys->downHead = NULL;
    sys->historyTop = NULL;
}

//helper function for sorted insertion in the UP linked list
static void insertUpSorted(RequestNode **head, RequestNode *newNode) {

//check the newNode is NULL
if (head == NULL || newNode==NULL) return;
//next node is null
newNode -> next = NULL;

//case1 - list is empty
if (*head == NULL){
    *head = newNode;
    return;
}

// case2 - head is the same as floor?
if ((*head) -> floor == newNode -> floor){
    free(newNode);
    return;
}

//case3 - need to update the list
if (newNode -> floor < (*head) -> floor){
    newNode -> next = *head;
    *head = newNode;
    return;
}

//put input floor
RequestNode *curr;
curr = *head;
    //Searching the position to be sorted
while (curr -> next != NULL && curr -> next -> floor < newNode -> floor){
    curr = curr -> next;
}
//request floor == elevator floor
//Free the request if the same floor request is already exist
if (curr -> next != NULL && curr -> next -> floor == newNode -> floor){
    free (newNode);
    return;
    }
//Connecting
newNode -> next = curr -> next;
curr -> next = newNode;
}

//helper function for sorted insertion in the DOWN linked list
static void insertDownSorted(RequestNode **head, RequestNode *newNode) {

    if (head == NULL || newNode == NULL) return;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    if ((*head)->floor == newNode->floor) {
        free(newNode);
        return;
    }

    if (newNode->floor > (*head)->floor) {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    RequestNode *curr;
    curr = *head;

    while (curr->next != NULL && curr->next->floor > newNode->floor) {
        curr = curr->next;
    }
    if (curr->next != NULL && curr->next->floor == newNode->floor) {
        free(newNode);
        return;
    }
    newNode->next = curr->next;
    curr->next = newNode;


}

//push into stack history
static void pushAction(ActionNode **top, const char *actionText) {

    if (top == NULL || actionText == NULL) return;

    ActionNode *newNode = malloc(sizeof(ActionNode));
    if (newNode == NULL) return;

    strncpy(newNode->action, actionText, 49);
    newNode->action[49] = '\0';
    newNode->next = *top;
    *top = newNode;

};

//helper function to turn state enum into string for printing purposes
//otherwise state will print an integer
static const char *stateToString(ElevatorState state) {
    //switch statement is probably the cleanest way to do it
    switch(state){
        case STATIONARY:
            return "STATIONARY";
        case MOVING_UP:
            return "MOVING_UP";
        case MOVING_DOWN:
            return "MOVING_DOWN";
        case DOOR_OPEN:
            return "DOOR_OPEN";
        case DOOR_CLOSE:
            return "DOOR_CLOSE";
        case EMERGENCY_STOP:
            return "EMERGENCY_STOP";
        default:
            return "UNKNOWN";
    }
};

static void printRequestList(RequestNode *head) {
    if (head == NULL) {
        printf("none");
        return;
    }

    while (head != NULL) {
        printf("%d", head->floor);
        if (head->next != NULL) {
            printf(" -> ");
        }
        head = head->next;
    }
}

static void printHistory(ActionNode *top) {
    if (top == NULL) {
        printf("No recent actions stored.\n");
        return;
    }

    printf("Recent action history:\n");
    while (top != NULL) {
        printf("- %s\n", top->action);
        top = top->next;
    }
}

//adds a new request in the elevator system
//it should create a new request node and insert it into the appropriate sorted list
void addRequest(ElevatorSystem *sys, int floor, RequestType type) {
    if (sys == NULL) return;

    printf("Request added for floor %d\n", floor);
    RequestNode *newNode;
    newNode = NULL;

    //handle if someone requests the floor they're already on
    //two case here:
    //1. CABIN request the same floor.
    //2. User request the same floor when the elevactor is on the same floor.
    if (floor == sys -> currentFloor){
        printf("Elevator is already on the requested floor.\n");
        sys->state = DOOR_OPEN;
        pushAction(&(sys->historyTop), "Same floor request serviced immediately");
        return;
    }

    //decide if request goes in the up or down linked list
    if (floor != sys -> currentFloor){

        newNode = malloc(sizeof(RequestNode));
        if (newNode ==NULL) return;
        newNode -> floor = floor;
        newNode -> type = type;
        newNode -> next = NULL;
    }

    //case 1: request is above current floor so it belongs in UP list
    if (floor > sys -> currentFloor){
        insertUpSorted(&(sys -> upHead), newNode);
        pushAction(&(sys->historyTop), "Request added to up list");
    }
    //case 2: request is below current floor so it belongs in DOWN list
    else if(floor < sys -> currentFloor){
        insertDownSorted(&(sys -> downHead), newNode);
        pushAction(&(sys->historyTop), "Request added to down list");
    }

    else{
        printf("Invalid request direction for this floor.\n");
        free(newNode);
        pushAction(&(sys->historyTop), "Invalid request rejected");
    }
}

//update elevator system one step based on its current state and pending requests
//basically the simulation engine for the elevator system
void stepElevator(ElevatorSystem *sys) {

    if (sys == NULL) return;

    //Check the state whether emergency or not. Check the upHead is NULL or not.
    if (sys -> state == EMERGENCY_STOP){
        printf("Emergency situation detected. Elevator stop. \n");
        return;
    }

    if (sys->state == DOOR_OPEN){
        printf("Doors are open.\n");
        sys->state = DOOR_CLOSE;
        pushAction(&(sys->historyTop), "Door open state processed");
        printf("Simulation step executed\n");
        return;
    }

    if (sys->state == DOOR_CLOSE){
        printf("Doors are closing.\n");

        if (sys->upHead != NULL && sys->downHead == NULL) {
            sys->state = MOVING_UP;
        }
        else if (sys->downHead != NULL && sys->upHead == NULL) {
            sys->state = MOVING_DOWN;
        }
        else {
            sys->state = STATIONARY;
        }

        pushAction(&(sys->historyTop), "Doors closed");
        printf("Simulation step executed\n");
        return;
    }

    if (sys -> upHead == NULL && sys -> downHead == NULL){
        sys -> state = STATIONARY;
        printf("Elevator is waiting request.\n");
        printf("Simulation step executed\n");
        return;
    }

    //if stationary, choose a direction based on pending requests
    if (sys->state == STATIONARY) {
        if (sys->upHead != NULL) {
            sys->state = MOVING_UP;
        }
        else if (sys->downHead != NULL) {
            sys->state = MOVING_DOWN;
        }
    }

    //MOVING_UP
    if (sys -> state == MOVING_UP){
        if (sys -> upHead == NULL) {
            if (sys->downHead != NULL) {
                sys->state = MOVING_DOWN;
            }
            else {
                sys->state = STATIONARY;
            }
        }
        else {
            sys -> currentFloor += 1;
            printf("Elevator is moving up.\n");
            pushAction(&(sys->historyTop), "Moved up one floor");

            //Delete the requested floor after complete the up action
            if (sys -> currentFloor == sys -> upHead -> floor){
                RequestNode *temp = sys -> upHead;
                sys -> upHead = sys -> upHead -> next;
                free(temp);
                sys->state = DOOR_OPEN;
                pushAction(&(sys->historyTop), "Reached requested up floor");
            }

            printf("Elevator is on %d floor.\n", sys->currentFloor);
            printf("Simulation step executed\n");
            return;
        }
    }

    //MOVING_DOWN
    if (sys->state == MOVING_DOWN){
        if (sys->downHead == NULL) {
            if (sys->upHead != NULL) {
                sys->state = MOVING_UP;
            }
            else {
                sys->state = STATIONARY;
            }
        }
        else {
            sys->currentFloor -= 1;
            printf("Elevator is moving down.\n");
            pushAction(&(sys->historyTop), "Moved down one floor");

            if (sys->currentFloor == sys->downHead->floor){
                RequestNode *temp = sys->downHead;
                sys->downHead = sys->downHead->next;
                free(temp);
                sys->state = DOOR_OPEN;
                pushAction(&(sys->historyTop), "Reached requested down floor");
            }

            printf("Elevator is on %d floor.\n", sys->currentFloor);
            printf("Simulation step executed\n");
            return;
        }
    }

    printf("Elevator is on %d floor.\n", sys->currentFloor);

    printf("Simulation step executed\n");
}


//print current status upon user request
void printStatus(ElevatorSystem *sys) {
    if (sys == NULL) return;

    printf("Current floor: %d\n", sys->currentFloor);
    printf("State: %s\n", stateToString(sys->state));
    //could also print pending requests
    printf("Pending UP requests: ");
    printRequestList(sys->upHead);
    printf("\n");
    printf("Pending DOWN requests: ");
    printRequestList(sys->downHead);
    printf("\n");
}

    //handle emergency stop
    void triggerEmergencyStop(ElevatorSystem *sys) {
        if (sys == NULL) return;

        if (sys->state == EMERGENCY_STOP) {
            printf("Emergency stop already active.\n");
            return;
        }

        sys->state = EMERGENCY_STOP;
        printf("EMERGENCY STOP ACTIVATED\n");
        pushAction(&(sys->historyTop), "Emergency stop activated");
        printHistory(sys->historyTop);
    }

    void resetEmergencyStop(ElevatorSystem *sys) {
        if (sys == NULL) return;

        if (sys->state != EMERGENCY_STOP) {
            printf("No emergency to reset.\n");
            return;
        }

        sys->state = STATIONARY;
        printf("Emergency cleared. Elevator ready.\n");
        pushAction(&(sys->historyTop), "Emergency stop reset");
    }

//free pointers to prevent memory leaks / memory unsafe behavior
    void freeSystem(ElevatorSystem *sys) {
        if (sys == NULL) return;
         RequestNode *tempReq;
         ActionNode *tempAct;

        while (sys->upHead != NULL){
            tempReq = sys->upHead;
             sys->upHead = sys->upHead->next;
            free(tempReq);
        }
    while (sys->downHead != NULL){
            tempReq = sys->downHead;
            sys->downHead = sys->downHead->next;
             free(tempReq);
        }

         while (sys->historyTop != NULL){
            tempAct = sys->historyTop;
              sys->historyTop = sys->historyTop->next;
             free(tempAct);
        }
    }
