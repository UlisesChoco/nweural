#include <stdio.h>
#include <stdlib.h>
#include "information.h"
#include "simulation.h"
#include "grid.h"

Information* create_information() {
    //return calloc(1, sizeof(Information)); for the sake of explicity i don't use calloc
    Information* i = malloc(sizeof(Information));
    for (int j = 0 ; j < GENERATIONS ; j++) {
        i->items[j].percentage_neuron_up = 0;
        i->items[j].percentage_neuron_down = 0;
        i->items[j].percentage_neuron_right = 0;
        i->items[j].percentage_neuron_left = 0;
        i->items[j].percentage_neuron_kill_up = 0;
        i->items[j].percentage_neuron_kill_down = 0;
        i->items[j].percentage_neuron_kill_right = 0;
        i->items[j].percentage_neuron_kill_left = 0;
        i->items[j].start_average_x = 0;
        i->items[j].start_average_y = 0;
        i->items[j].end_average_x = 0;
        i->items[j].end_average_y = 0;
        IndividualSnapshot empty = {0};
        for (int k = 0 ; k < POBLATION_SIZE ; k++) {
            for (int l = 0 ; l < STEPS ; l++) {
                i->items[j].poblation[k][l] = empty;
            }
        }
    }
    return i;
}

void save_start_average_coordinates(InformationItem* item, Individual poblation[POBLATION_SIZE]) {
    item->start_average_x = 0;
    item->start_average_y = 0;
    for (int i = 0 ; i < POBLATION_SIZE ; i++) {
        item->start_average_x += poblation[i].pos_x;
        item->start_average_y += poblation[i].pos_y;
    }
    item->start_average_x /= POBLATION_SIZE;
    item->start_average_y /= POBLATION_SIZE;
}

void save_end_average_coordinates(InformationItem* item, Individual poblation[POBLATION_SIZE]) {
    item->end_average_x = 0;
    item->end_average_y = 0;
    for (int i = 0 ; i < POBLATION_SIZE ; i++) {
        item->end_average_x += poblation[i].pos_x;
        item->end_average_y += poblation[i].pos_y;
    }
    item->end_average_x /= POBLATION_SIZE;
    item->end_average_y /= POBLATION_SIZE;
}

void calculate_percentages(InformationItem* item) {
    item->percentage_neuron_up /= POBLATION_SIZE * STEPS;
    item->percentage_neuron_down /= POBLATION_SIZE * STEPS;
    item->percentage_neuron_right /= POBLATION_SIZE * STEPS;
    item->percentage_neuron_left /= POBLATION_SIZE * STEPS;
    item->percentage_neuron_kill_up /= POBLATION_SIZE * STEPS;
    item->percentage_neuron_kill_down /= POBLATION_SIZE * STEPS;
    item->percentage_neuron_kill_right /= POBLATION_SIZE * STEPS;
    item->percentage_neuron_kill_left /= POBLATION_SIZE * STEPS;
}

void print_simulation_results(Information* information) {
    printf("simulation ended!\nresults:\n");
    for (int i = 0 ; i < GENERATIONS ; i++) {
        InformationItem* item = &information->items[i];
        printf("--- GENERATION %d ---\n", i + 1);
        printf("average start coordinates: (%d,%d)\n", item->start_average_x, item->start_average_y);
        printf("average end coordinates: (%d,%d)\n", item->end_average_x, item->end_average_y);
        printf("average neuron up fired: %.2f\n", item->percentage_neuron_up);
        printf("average neuron down fired: %.2f\n", item->percentage_neuron_down);
        printf("average neuron right fired: %.2f\n", item->percentage_neuron_right);
        printf("average neuron left fired: %.2f\n", item->percentage_neuron_left);
        printf("average neuron's kill up fired: %.2f\n", item->percentage_neuron_kill_up);
        printf("average neuron's kill down fired: %.2f\n", item->percentage_neuron_kill_down);
        printf("average neuron's kill right fired: %.2f\n", item->percentage_neuron_kill_right);
        printf("average neuron's kill left fired: %.2f\n\n", item->percentage_neuron_kill_left);
    }
}

void save_poblation_snapshot(InformationItem* item, Individual poblation[POBLATION_SIZE], int step) {
    for (int i = 0 ; i < POBLATION_SIZE ; i++) {
        IndividualSnapshot snapshot;
        snapshot.pos_x = poblation[i].pos_x;
        snapshot.pos_y = poblation[i].pos_y;
        snapshot.alive = poblation[i].alive;
        item->poblation[i][step] = snapshot;
    }
}

void write_information(char* file_name, Information* information) {
    FILE* f = fopen(file_name, "wb");
    fwrite(information, sizeof(Information), 1, f);
    fclose(f);
}