#ifndef SIMULATION_H
#define SIMULATION_H

#include "individual.h"
#include "information.h"

void populate_input(float input[INPUT_SIZE], Individual *individual, Individual*** grid);

void execute_neuron_action(int neuron_fired, Individual* individual, Individual*** grid, InformationItem* information);

void sort_by_best(Individual poblation[POBLATION_SIZE]);

void kill_worst_ones(Individual poblation[POBLATION_SIZE]);

void breed_next_generation(Individual poblation[POBLATION_SIZE]);

#endif