cmake_minimum_required(VERSION 4.0)
project(elevator_project C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(elevator_project
        elevator.c
        elevator.h
        main.c)
