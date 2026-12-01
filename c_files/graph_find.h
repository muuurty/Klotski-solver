#ifndef GRAPH_FIND_LIB

#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    void** states;
    int count;
} Output;

Output BFS(Output(*adjacent_states)(void*), bool(*goal_condition)(void*), void* start_state, int size_of_state);

#define GRAPH_FIND_LIB

#endif