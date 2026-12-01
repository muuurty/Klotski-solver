#include "graph_find.h"

typedef struct Node{
    void* memory;
    struct Node *parent;
} Node;

Output BFS(Output(*adjacent_states)(void*), bool(*goal_condition)(void*), void* start_state, int size_of_state){
    int step = 10;
    Output meta_output;
    meta_output.count = 0;
    int next_node = 1;
    int node_list_size = step;
    Node *node_list = malloc(step * sizeof(Node));
    if (node_list == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    node_list[0].memory = start_state;
    Output output;
    Node *parent;
    while (true){
        output = (*adjacent_states)((void*)&node_list[meta_output.count]);
        for (int i = 0; i < output.count; i++){
            node_list[next_node].memory = output.states;
            node_list[next_node].parent = &node_list[meta_output.count];
            if((*goal_condition)(node_list[next_node].memory)){
                meta_output.states = malloc(meta_output.count*sizeof(int*));
                if (meta_output.states == NULL) {
                    printf("Memory allocation failed.\n");
                    exit(1);
                }
                meta_output.states[0] = (int *)(node_list[next_node].memory);
                parent = node_list[next_node].parent;
                for (int node = 1; node < next_node; node++){
                    if (&node_list[next_node-node] == parent){
                        parent = node_list[next_node-node].parent;
                        meta_output.states[node] = node_list[next_node-node].memory;
                    }else{
                        free(node_list[next_node-node].memory);
                    }
                    free(node_list);
                    return meta_output;
                }
            }
            next_node++;
            if(next_node > node_list_size){
                node_list_size += step;
                node_list = realloc(node_list, node_list_size);
                if (node_list == NULL) {
                    printf("Memory allocation failed.\n");
                    exit(1);
                }
            }
        }
        meta_output.count++;
    }
}
