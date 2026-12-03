#include <stdio.h>
#include <stdlib.h>
#include "graph_find.h"

#define g_num_blocks 10

typedef struct{
    int x[g_num_blocks];
    int y[g_num_blocks];
} State;
const State g_size = {{1,1,1,1,1,1,2,1,2,1}, {2,1,1,2,1,1,1,2,2,2}};

typedef struct{
    int x;
    int y;
} Board_dimensions;

Board_dimensions g_board_dimensions = {4,5};

int negative_to_zero(int a){
    if (a < 0) return 0;
    return a;
}

bool is_empty(State* node, int xcheck, int ycheck){
    for (int i = 0; i < g_num_blocks; i++){
        if (node->y[i] <= ycheck && node->x[i] <= xcheck && node->y[i] + g_size.y[i] > ycheck && node->x[i] + g_size.x[i] > xcheck){
            return false;
        }
    }
    return true;
}

Output all_possible_moves(void* nod){
    State* node = (State*)nod;
    State *pt_node = node;
    State positions[8];
    int position_index = 0;
    for (int shape = 0; shape < g_num_blocks; shape++){
        if(pt_node->x[shape] + g_size.x[shape] > g_board_dimensions.x){
            bool is_move_possible = true;
            for (int i = 0; i < g_size.y[shape]; i++){
                if (!is_empty(node, pt_node->x[shape]+i, pt_node->y[shape]+g_size.y[shape])){
                    is_move_possible = false;
                    break;
                }
            }
            if(is_move_possible){
                positions[position_index] = *node;
                positions[position_index].y[shape]++;
                position_index++;
            }
        }
        if(pt_node->y[shape] + g_size.y[shape] > g_board_dimensions.y){
            bool is_move_possible = true;
            for (int i = 0; i < g_size.x[shape]; i++){
                if (!is_empty(node, pt_node->y[shape]+g_size.x[shape], pt_node->x[shape]+i)){
                    is_move_possible = false;
                    break;
                }
            }
            if(is_move_possible){
                positions[position_index] = *node;
                positions[position_index].x[shape]++;
                position_index++;
            }
        }
        if(pt_node->y < 0){
            bool is_move_possible = true;
            for (int i = 0; i < g_size.y[shape]; i++){
                if(!is_empty(node, pt_node->x[shape]+i, pt_node->y[shape]-1)){
                    is_move_possible = false;
                    break;
                }
            }
            if(is_move_possible){
                positions[position_index] = *node;
                positions[position_index].y[shape]--;
                position_index++;
            }
        }
        if(pt_node->x < 0){
            bool is_move_possible = true;
            for (int i = 0; i < g_size.x[shape]; i++){
                if(!is_empty(node, pt_node->y[shape]-1, pt_node->x[shape]+i)){
                    is_move_possible = false;
                    break;
                }
            }
            if(is_move_possible){
                positions[position_index] = *node;
                positions[position_index].y[shape]--;
                position_index++;
            }
        }
    }
    // void* temp = malloc(position_index * sizeof(State));
    Output output;
    output.states = malloc(position_index * sizeof(State));
    output.count = position_index;
    for (int i = 0; i < output.count; i++){
        output.states[i] = &positions[i]; // ovo kopira samo pointer a ne sve u njemu
    }
    return output;
}

void draw_board(void* st){
    bool empty;
    for (int y = 4; y>-1; y--){
        for (int x = 0; x<4; x++){
            empty = is_empty(st, x, y);
            printf("%d ", empty);
        }
        printf("\n");
    }
}

bool is_solved(void* st){
    return ((State*)st)->x[8] == 1 && ((State*)st)->y[8] == 0;
}

int main(void){
    State start_node = {{0,1,2,3,1,2,1,0,1,3}, {0,0,0,0,1,1,2,3,3,3}};
    // State start_node = {{3,3,3,3,3,3,3,3,0,3}, {3,3,3,3,3,3,3,3,0,3}};
    Output solution = BFS(*all_possible_moves, *is_solved, &start_node);
    for (int i = 0; i < solution.count; i++){
        draw_board(solution.states[i]);
        printf("\n\n");
    }
    return 0;
}

