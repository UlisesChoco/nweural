#include <stdio.h>
#include <stdlib.h>
#include "simulation.h"

void populate_input(float input[INPUT_SIZE], Individual *individual, Individual*** grid) {
    int pos_x = individual->pos_x;
    int pos_y = individual->pos_y;
    if (pos_y - 1 >= 0) {
        if (grid[pos_x][pos_y - 1] != NULL && grid[pos_x][pos_y - 1]->alive != UNKNOWN) {
            input[I_NEURON_UP] = 1.0;
        }
    }
    if (pos_y + 1 < HEIGHT) {
        if (grid[pos_x][pos_y + 1] != NULL && grid[pos_x][pos_y + 1]->alive != UNKNOWN) {
            input[I_NEURON_DOWN] = 1.0;
        }
    }
    if (pos_x + 1 < WIDTH) {
        if (grid[pos_x + 1][pos_y] != NULL && grid[pos_x + 1][pos_y]->alive != UNKNOWN) {
            input[I_NEURON_RIGHT] = 1.0;
        }
    }
    if (pos_x - 1 >= 0) {
        if (grid[pos_x - 1][pos_y] != NULL && grid[pos_x - 1][pos_y]->alive != UNKNOWN) {
            input[I_NEURON_LEFT] = 1.0;
        }
    }
    input[I_X_POSITION] = (float) individual->pos_x / (WIDTH - 1);
    input[I_Y_POSITION] = (float) individual->pos_y / (HEIGHT - 1);
}

void execute_neuron_action(int neuron_fired, Individual* individual, Individual*** grid, InformationItem* information) {
    if (individual->alive == DEAD) return;

    if (neuron_fired == O_NEURON_UP) {
        information->percentage_neuron_up++;
        if (individual->pos_y - 1 > 0) {
            if (grid[individual->pos_x][individual->pos_y - 1] == NULL) {
                grid[individual->pos_x][individual->pos_y] = NULL;
                individual->pos_y -= 1;
                grid[individual->pos_x][individual->pos_y] = individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_DOWN) {
        information->percentage_neuron_down++;
        if (individual->pos_y + 1 < HEIGHT) {
            if (grid[individual->pos_x][individual->pos_y + 1] == NULL) {
                grid[individual->pos_x][individual->pos_y] = NULL;
                individual->pos_y += 1;
                grid[individual->pos_x][individual->pos_y] = individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_RIGHT) {
        information->percentage_neuron_right++;
        if (individual->pos_x + 1 < WIDTH) {
            if (grid[individual->pos_x + 1][individual->pos_y] == NULL) {
                grid[individual->pos_x][individual->pos_y] = NULL;
                individual->pos_x += 1;
                grid[individual->pos_x][individual->pos_y] = individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_LEFT) {
        information->percentage_neuron_left++;
        if (individual->pos_x - 1 > 0) {
            if (grid[individual->pos_x - 1][individual->pos_y] == NULL) {
                grid[individual->pos_x][individual->pos_y] = NULL;
                individual->pos_x -= 1;
                grid[individual->pos_x][individual->pos_y] = individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_KILL_UP) {
        information->percentage_neuron_kill_up++;
        if (individual->pos_y - 2 > 0 && grid[individual->pos_x][individual->pos_y - 2] == NULL) {
            Individual *kill_me = grid[individual->pos_x][individual->pos_y - 1];
            if (kill_me != NULL && kill_me->alive == ALIVE) {
                kill_me->alive = DEAD;
                grid[individual->pos_x][individual->pos_y] = NULL;
                individual->pos_y -= 2;
                grid[individual->pos_x][individual->pos_y] = individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_KILL_DOWN) {
        information->percentage_neuron_kill_down++;
        if (individual->pos_y + 2 < HEIGHT && grid[individual->pos_x][individual->pos_y + 2] == NULL) {
            Individual *kill_me = grid[individual->pos_x][individual->pos_y + 1];
            if (kill_me != NULL && kill_me->alive == ALIVE) {
                kill_me->alive = DEAD;
                grid[individual->pos_x][individual->pos_y] = NULL;
                individual->pos_y += 2;
                grid[individual->pos_x][individual->pos_y] = individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_KILL_RIGHT) {
        information->percentage_neuron_kill_right++;
        if (individual->pos_x + 2 < WIDTH && grid[individual->pos_x + 2][individual->pos_y] == NULL) {
            Individual *kill_me = grid[individual->pos_x + 1][individual->pos_y];
            if (kill_me != NULL && kill_me->alive == ALIVE) {
                kill_me->alive = DEAD;
                grid[individual->pos_x][individual->pos_y] = NULL;
                individual->pos_x += 2;
                grid[individual->pos_x][individual->pos_y] = individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_KILL_LEFT) {
        information->percentage_neuron_kill_left++;
        if (individual->pos_x - 2 > 0 && grid[individual->pos_x - 2][individual->pos_y] == NULL) {
            Individual *kill_me = grid[individual->pos_x - 1][individual->pos_y];
            if (kill_me != NULL && kill_me->alive == ALIVE) {
                kill_me->alive = DEAD;
                grid[individual->pos_x][individual->pos_y] = NULL;
                individual->pos_x -= 2;
                grid[individual->pos_x][individual->pos_y] = individual;
            }
        }
    }
}

void sort_by_best(Individual poblation[POBLATION_SIZE]) {
    for (int i = 0 ; i < POBLATION_SIZE ; i++) {
        for (int j = 0 ; j < POBLATION_SIZE - 1 ; j++) {
            if (poblation[j].pos_x < poblation[j + 1].pos_x) {
                Individual temp = poblation[j];
                poblation[j] = poblation[j + 1];
                poblation[j + 1] = temp;
            }
        }
    }
}

void kill_worst_ones(Individual poblation[POBLATION_SIZE]) {
    for (int i = 0 ; i < BEST_POBLATION_SIZE ; i++) {
        poblation[i].alive = ALIVE;
    }
    for (int i = BEST_POBLATION_SIZE ; i < POBLATION_SIZE ; i++) {
        poblation[i].alive = DEAD;
    }
}

void breed_next_generation(Individual poblation[POBLATION_SIZE]) {
    Individual children[POBLATION_SIZE];
    for (int i = 0 ; i < POBLATION_SIZE ; i++) {
        Individual father = poblation[rand() % BEST_POBLATION_SIZE];
        Individual mother = poblation[rand() % BEST_POBLATION_SIZE];

        Individual child = {0};
        for (int j = 0 ; j <= GENOME_SIZE / 2 ; j++) {
            float mutation_roll = (float) rand() / RAND_MAX;
            if (mutation_roll < MUTATION_PROBABILITY) {
                child.brain.genome[j] = random_number();
            } else {
                child.brain.genome[j] = father.brain.genome[j];
            }
        }
        for (int j = GENOME_SIZE / 2 ; j < GENOME_SIZE ; j++) {
            float mutation_roll = (float) rand() / RAND_MAX;
            if (mutation_roll < MUTATION_PROBABILITY) {
                child.brain.genome[j] = random_number();
            } else {
                child.brain.genome[j] = mother.brain.genome[j];
            }
        }

        //map genome to the brain
        for (int j = 0; j < MEDIUM_LAYER_SIZE; j++) {
            int offset = j * (INPUT_SIZE + 1);
            for (int k = 0; k < INPUT_SIZE + 1; k++) {
                if (k == INPUT_SIZE) {
                    child.brain.ml[j].bias = child.brain.genome[offset + k];
                } else {
                    child.brain.ml[j].weight[k] = child.brain.genome[offset + k];
                }
            }
        }
        for (int j = 0 ; j < OUTPUT_LAYER_SIZE ; j++) {
            int offset = MEDIUM_LAYER_SIZE * (INPUT_SIZE + 1) + j * (MEDIUM_LAYER_SIZE + 1);
            for (int k = 0; k < MEDIUM_LAYER_SIZE + 1; k++) {
                if (k == MEDIUM_LAYER_SIZE) {
                    child.brain.ol[j].bias = child.brain.genome[offset + k];
                } else {
                    child.brain.ol[j].weight[k] = child.brain.genome[offset + k];
                }
            }
        }

        children[i] = child;
    }
    for (int i = 0 ; i < POBLATION_SIZE ; i++) {
        poblation[i] = children[i];
    }
}