#include <stdio.h>
#include <stdlib.h>
#include "grid.h"

Individual*** create_grid() {
    Individual ***w = malloc(WIDTH * sizeof(Individual**));
    for (int i = 0; i < WIDTH; i++) {
        w[i] = malloc(HEIGHT * sizeof(Individual*));
    }
    for (int i = 0 ; i < WIDTH ; i++) {
        for (int j = 0 ; j < HEIGHT ; j++) {
            w[i][j] = NULL;
        }
    }
    return w;
}

void create_initial_poblation(Individual* poblation, int size, Individual*** grid) {
    for (int i = 0 ; i < size ; i++) {
        int inserted = 0;
        create_individual(&poblation[i]);
        do {
            int pos_x = poblation[i].pos_x;
            int pos_y = poblation[i].pos_y;
            if (grid[pos_x][pos_y] == NULL) {
                grid[pos_x][pos_y] = &poblation[i];
                inserted = 1;
            } else {
                poblation[i].pos_x = rand() % WIDTH;
                poblation[i].pos_y = rand() % HEIGHT;
            }
        } while (inserted != 1);
    }
}

void clean_grid(Individual*** grid) {
    for (int i = 0 ; i < WIDTH ; i++) {
        for (int j = 0 ; j < HEIGHT ; j++) {
            grid[i][j] = NULL;
        }
    }
}

void place_children_in_grid(Individual poblation[POBLATION_SIZE], Individual*** grid) {
    for (int i = 0 ; i < POBLATION_SIZE ; i++) {
        int inserted = 0;
        poblation[i].alive = ALIVE;
        do {
            int pos_x = rand() % WIDTH;
            int pos_y = rand() % HEIGHT;
            poblation[i].pos_x = pos_x;
            poblation[i].pos_y = pos_y;
            if (grid[pos_x][pos_y] == NULL) {
                grid[pos_x][pos_y] = &poblation[i];
                inserted = 1;
            }
        } while (inserted != 1);
    }
}