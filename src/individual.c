#include <stdio.h>
#include <stdlib.h>
#include "individual.h"
#include "grid.h"

Individual* create_individual(Individual *i) {
    create_brain(&i->brain);
    i->pos_x = rand() % WIDTH;
    i->pos_y = rand() % HEIGHT;
    i->alive = ALIVE;
    return i;
}

void print_individual(Individual individual) {
    printf("--- grid coordinates ---\n");
    printf("(%d, %d)\n", individual.pos_x, individual.pos_y);
    print_brain(individual.brain);
}

int process_input(Individual *individual, float input[INPUT_SIZE]) {
    float z[OUTPUT_LAYER_SIZE] = {0};
    forward(&individual->brain, input, z);
    float max = z[0];
    int neuron_fired = 0;
    for (int i = 0 ; i < OUTPUT_LAYER_SIZE ; i++) {
        if (z[i] > max) {
            max = z[i];
            neuron_fired = i;
        }
    }
    return neuron_fired;
}