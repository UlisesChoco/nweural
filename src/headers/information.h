#ifndef INFORMATION_H
#define INFORMATION_H

#include "individual.h"

typedef struct {
    int pos_x;
    int pos_y;
    int alive;
} IndividualSnapshot;

typedef struct {
    float percentage_neuron_up;
    float percentage_neuron_down;
    float percentage_neuron_right;
    float percentage_neuron_left;
    float percentage_neuron_kill_up;
    float percentage_neuron_kill_down;
    float percentage_neuron_kill_right;
    float percentage_neuron_kill_left;
    int start_average_x;
    int start_average_y;
    int end_average_x;
    int end_average_y;
    IndividualSnapshot poblation[POBLATION_SIZE][STEPS];
} InformationItem;

typedef struct {
    InformationItem items[GENERATIONS];
} Information;

Information* create_information();

void save_start_average_coordinates(InformationItem* item, Individual poblation[POBLATION_SIZE]);

void save_end_average_coordinates(InformationItem* item, Individual poblation[POBLATION_SIZE]);

void calculate_percentages(InformationItem* item);

void print_simulation_results(Information* information);

void save_poblation_snapshot(InformationItem* item, Individual poblation[POBLATION_SIZE], int step);

void write_information(char* file_name, Information* information);

#endif