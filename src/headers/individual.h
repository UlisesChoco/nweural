#ifndef INDIVIDUAL_H
#define INDIVIDUAL_H

#include "brain.h"

typedef struct {
    int pos_x;
    int pos_y;
    int alive;
    Brain brain;
} Individual;

Individual* create_individual(Individual *i);

void print_individual(Individual individual);

int process_input(Individual *individual, float input[INPUT_SIZE]);

#endif