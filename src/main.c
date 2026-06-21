#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "individual.h"
#include "information.h"
#include "simulation.h"

int main2() {
    printf("recovering simulation data...\n");
    FILE* f = fopen("simulation.bin", "rb");
    Information* i = malloc(sizeof(Information));
    fread(i, sizeof(Information), 1, f);
    print_simulation_results(i);
    printf("\nsimulation data recovered!\n");
    fclose(f);
}

int main() {
    srand(time(0));

    //grid d:
    printf("creating grid...\n");
    Individual ***grid = create_grid();
    printf("grid created\n");
    
    //create poblation
    printf("creating poblation...\n");
    Individual poblation[POBLATION_SIZE];
    create_initial_poblation(poblation, POBLATION_SIZE, grid);
    printf("poblation created\n");

    //create information storage
    printf("creating information storage...\n");
    Information* information = create_information();
    printf("information storage created\n");

    //run simulation
    printf("running simulation, please wait...\n");
    for (int generation = 0 ; generation < GENERATIONS ; generation++) {
        save_start_average_coordinates(&information->items[generation], poblation);
        for (int step = 0 ; step < STEPS ; step++) {
            save_poblation_snapshot(&information->items[generation], poblation, step);
            for (int i = 0 ; i < POBLATION_SIZE ; i++) {
                float input[INPUT_SIZE] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
                populate_input(input, &poblation[i], grid);
                int neuron_fired = process_input(&poblation[i], input);
                execute_neuron_action(neuron_fired, &poblation[i], grid, &information->items[generation]);
            }
        }
        save_end_average_coordinates(&information->items[generation], poblation);        
        calculate_percentages(&information->items[generation]);
        sort_by_best(poblation);
        kill_worst_ones(poblation);
        breed_next_generation(poblation);
        clean_grid(grid);
        place_children_in_grid(poblation, grid);
    }
    printf("simulation ended\n");
    char* file_name = "simulation.bin";
    printf("writing results to %s...\n", file_name);
    write_information(file_name, information);
    printf("results written!");
    return 0;
}
