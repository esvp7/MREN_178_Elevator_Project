#ifndef ELEVATOR_H
#define ELEVATOR_H

//enum to define request type: either outside the cabin (down or up)
//or inside the cabin to a target floor
typedef enum {
    CABIN,
    HALL_UP,
    HALL_DOWN,
} RequestType;

//define node in pending requests linked list
typedef struct RequestNode {
    int floor; //what floor the request is coming from
    RequestType type; //cabin, outside: up or down
    struct RequestNode *next; //pointer to next node in linked list
} RequestNode;

//one node in the stack of action history
typedef struct ActionNode {
    char action[50]; //string describing recent action
    struct ActionNode *next; //pointer to next action in stack
} ActionNode;

//enum for finite state logic => describes the elevator's state
typedef enum {
    STATIONARY,
    MOVING_UP,
    MOVING_DOWN,
    DOOR_OPEN,
    DOOR_CLOSE,
    EMERGENCY_STOP
} ElevatorState;

//elevator datatype: everything connects through this struct
typedef struct ElevatorSystem {
    int currentFloor;
    ElevatorState state;
    RequestNode *upHead; //pointer to the head of the UP linked list
    RequestNode *downHead; //pointer to the head of the DOWN linked list
    ActionNode *historyTop; //pointer to the top of the action history stack
} ElevatorSystem;

//function definitions
void initSystem(ElevatorSystem *sys);
void addRequest(ElevatorSystem *sys, int floor, RequestType type);
void stepElevator(ElevatorSystem *sys);
void printStatus(ElevatorSystem *sys);
void triggerEmergencyStop(ElevatorSystem *sys);
void resetEmergencyStop(ElevatorSystem *sys);
void freeSystem(ElevatorSystem *sys);


#endif