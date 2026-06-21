#ifndef GRID_H
#define GRID_H

#include "individual.h"

Individual*** create_grid();

void create_initial_poblation(Individual* poblation, int size, Individual*** grid);

void clean_grid(Individual*** grid);

void place_children_in_grid(Individual poblation[POBLATION_SIZE], Individual*** grid);

#endif