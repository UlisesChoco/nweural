#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

//brain
#define INPUT_SIZE        6
#define MEDIUM_LAYER_SIZE 4
#define OUTPUT_LAYER_SIZE 8
#define GENOME_SIZE       (INPUT_SIZE + 1) * MEDIUM_LAYER_SIZE + (MEDIUM_LAYER_SIZE + 1) * OUTPUT_LAYER_SIZE

//inputs
#define I_NEURON_UP    0
#define I_NEURON_DOWN  1
#define I_NEURON_RIGHT 2
#define I_NEURON_LEFT  3
#define I_X_POSITION   4
#define I_Y_POSITION   5

//outputs
#define O_NEURON_UP         0
#define O_NEURON_DOWN       1
#define O_NEURON_RIGHT      2
#define O_NEURON_LEFT       3
#define O_NEURON_KILL_UP    4
#define O_NEURON_KILL_DOWN  5
#define O_NEURON_KILL_RIGHT 6
#define O_NEURON_KILL_LEFT  7

//poblation
#define GENERATIONS               500
#define POBLATION_SIZE            1000
#define BEST_POBLATION_PERCENTAGE 20
#define BEST_POBLATION_SIZE       (BEST_POBLATION_PERCENTAGE * POBLATION_SIZE) / 100
#define MUTATION_PROBABILITY      0.02

//poblation status
#define DEAD    0
#define ALIVE   1
#define UNKNOWN 2

//world
#define WIDTH  128
#define HEIGHT 128

//simulation
#define STEPS WIDTH * 2

typedef struct {
    float weight[INPUT_SIZE];
    float bias;
} ML_Neuron;

typedef struct {
    float weight[MEDIUM_LAYER_SIZE];
    float bias;
} OL_Neuron;

typedef struct {
    float genome[GENOME_SIZE];
    ML_Neuron ml[MEDIUM_LAYER_SIZE];
    OL_Neuron ol[OUTPUT_LAYER_SIZE];
} Brain;

float activation_function(float input) {
    return tanh(input);
    //return input;
}

float forward(Brain b, float input[INPUT_SIZE], float z[OUTPUT_LAYER_SIZE]) {
    //forward layer 1
    float x[MEDIUM_LAYER_SIZE] = {0};
    for (int j = 0 ; j < MEDIUM_LAYER_SIZE ; j++) {
        for (int i = 0 ; i < INPUT_SIZE ; i++) {
            x[j] += b.ml[j].weight[i] * input[i];
        }
        x[j] += b.ml[j].bias;
    }
    //apply activation function
    for (int i = 0 ; i < MEDIUM_LAYER_SIZE ; i++) {
        x[i] = activation_function(x[i]);
    }
    //forward output layer
    float y[OUTPUT_LAYER_SIZE] = {0};
    for (int j = 0 ; j < OUTPUT_LAYER_SIZE ; j++) {
        for (int i = 0 ; i < MEDIUM_LAYER_SIZE ; i++) {
            y[j] += b.ol[j].weight[i] * x[i];
        }
        y[j] += b.ol[j].bias;
    }
    //apply activation function to get final outputs
    for (int i = 0 ; i < OUTPUT_LAYER_SIZE ; i++) {
        z[i] = activation_function(y[i]);
    }
}

float random_number() {
    return 2.0f * ((float)rand() / RAND_MAX) - 1.0f; //number between -1 and 1
    //return (float) rand() / RAND_MAX;
}

void create_brain(Brain *b) {
    for (int i = 0 ; i < GENOME_SIZE ; i++) {
        b->genome[i] = random_number();
    }
    //       ML_NEURON,              ML_NEURON             OL_NEURON        OL_NEURON
    //{ 2.0, 2.0, 2.0, 2.0 1.0,   2.0, 2.0, 2.0, 2.0, 1.0, 2.0, 2.0, 1.0, 2.0, 2.0, 1.0 }
    // maps the genome to the brain
    for (int i = 0; i < MEDIUM_LAYER_SIZE; i++) {
        int offset = i * (INPUT_SIZE + 1);
        for (int j = 0; j < INPUT_SIZE + 1; j++) {
            if (j == INPUT_SIZE) {
                b->ml[i].bias = b->genome[offset + j];
            } else {
                b->ml[i].weight[j] = b->genome[offset + j];
            }
        }
    }
    for (int i = 0 ; i < OUTPUT_LAYER_SIZE ; i++) {
        int offset = MEDIUM_LAYER_SIZE * (INPUT_SIZE + 1) + i * (MEDIUM_LAYER_SIZE + 1);
        for (int j = 0; j < MEDIUM_LAYER_SIZE + 1; j++) {
            if (j == MEDIUM_LAYER_SIZE) {
                b->ol[i].bias = b->genome[offset + j];
            } else {
                b->ol[i].weight[j] = b->genome[offset + j];
            }
        }
    }
}

void print_brain(Brain b) {
    printf("--- genome ---\n");
    for (int i = 0 ; i < GENOME_SIZE ; i++) {
        printf("%.2f ", b.genome[i]);
    }
    printf("\n--- medium layer ---\n");
    for (int i = 0 ; i < MEDIUM_LAYER_SIZE ; i++) {
        ML_Neuron n = b.ml[i];
        printf("(%d). ", i);
        for (int j = 0 ; j < INPUT_SIZE ; j++) {
            printf(" weight%d = %.2f,", j, n.weight[j]);
        }
        printf(" bias = %.2f\n", n.bias);
    }
    printf("--- output layer ---\n");
    for (int i = 0 ; i < OUTPUT_LAYER_SIZE ; i++) {
        OL_Neuron n = b.ol[i];
        printf("(%d). ", i);
        for (int j = 0 ; j < MEDIUM_LAYER_SIZE ; j++) {
            printf(" weight%d = %.2f,", j, n.weight[j]);
        }
        printf(" bias = %.2f\n", n.bias);
    }
}

typedef struct {
    int pos_x;
    int pos_y;
    int alive;
    Brain brain;
} Individual;

Individual* create_individual() {
    Individual* i = malloc(sizeof(Individual));
    create_brain(&(i->brain));
    i->pos_x = rand() % 128;
    i->pos_y = rand() % 128;
    i->alive = ALIVE;
    return i;
}

void print_individual(Individual individual) {
    printf("--- world coordinates ---\n");
    printf("(%d, %d)\n", individual.pos_x, individual.pos_y);
    print_brain(individual.brain);
}

int process_input(Individual individual, float input[INPUT_SIZE]) {
    float z[OUTPUT_LAYER_SIZE] = {0};
    forward(individual.brain, input, z);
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

Individual** create_world() {
    Individual **w = malloc(WIDTH * sizeof(Individual*));
    for (int i = 0; i < WIDTH; i++) {
        w[i] = malloc(HEIGHT * sizeof(Individual));
    }
    for (int i = 0 ; i < WIDTH ; i++) {
        for (int j = 0 ; j < HEIGHT ; j++) {
            w[i][j].alive = UNKNOWN;
        }
    }
    return w;
}

void create_initial_poblation(Individual* poblation, int size, Individual** world) {
    for (int i = 0 ; i < size ; i++) {
        int inserted = 0;
        poblation[i] = *create_individual();
        do {
            int pos_x = poblation[i].pos_x;
            int pos_y = poblation[i].pos_y;
            if (world[pos_x][pos_y].alive == UNKNOWN) {
                world[pos_x][pos_y] = poblation[i];
                inserted = 1;
            } else {
                poblation[i].pos_x = rand() % WIDTH;
                poblation[i].pos_y = rand() % HEIGHT;
            }
        } while (inserted != 1);
    }
}

void populate_input(float input[INPUT_SIZE], Individual individual, Individual** world) {
    int pos_x = individual.pos_x;
    int pos_y = individual.pos_y;
    if (pos_y - 1 > 0) {
        if (world[pos_x][pos_y - 1].alive != UNKNOWN) {
            input[I_NEURON_UP] = 1.0;
        }
    }
    if (pos_y + 1 < HEIGHT) {
        if (world[pos_x][pos_y + 1].alive != UNKNOWN) {
            input[I_NEURON_DOWN] = 1.0;
        }
    }
    if (pos_x + 1 < WIDTH) {
        if (world[pos_x + 1][pos_y].alive != UNKNOWN) {
            input[I_NEURON_RIGHT] = 1.0;
        }
    }
    if (pos_x - 1 > 0) {
        if (world[pos_x - 1][pos_y].alive != UNKNOWN) {
            input[I_NEURON_LEFT] = 1.0;
        }
    }
    input[I_X_POSITION] = (float) individual.pos_x / (WIDTH - 1);
    input[I_Y_POSITION] = (float) individual.pos_y / (HEIGHT - 1);
}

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

Information* create_information() {
    //return calloc(1, sizeof(Information));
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

void execute_neuron_action(int neuron_fired, Individual* individual, Individual** world, InformationItem* information) {
    Individual empty;
    empty.alive = UNKNOWN;
    if (neuron_fired == O_NEURON_UP) {
        information->percentage_neuron_up++;
        if (individual->pos_y - 1 > 0) {
            if (world[individual->pos_x][individual->pos_y - 1].alive == UNKNOWN) {
                world[individual->pos_x][individual->pos_y] = empty;
                individual->pos_y -= 1;
                world[individual->pos_x][individual->pos_y] = *individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_DOWN) {
        information->percentage_neuron_down++;
        if (individual->pos_y + 1 < HEIGHT) {
            if (world[individual->pos_x][individual->pos_y + 1].alive == UNKNOWN) {
                world[individual->pos_x][individual->pos_y] = empty;
                individual->pos_y += 1;
                world[individual->pos_x][individual->pos_y] = *individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_RIGHT) {
        information->percentage_neuron_right++;
        if (individual->pos_x + 1 < WIDTH) {
            if (world[individual->pos_x + 1][individual->pos_y].alive == UNKNOWN) {
                world[individual->pos_x][individual->pos_y] = empty;
                individual->pos_x += 1;
                world[individual->pos_x][individual->pos_y] = *individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_LEFT) {
        information->percentage_neuron_left++;
        if (individual->pos_x - 1 > 0) {
            if (world[individual->pos_x - 1][individual->pos_y].alive == UNKNOWN) {
                world[individual->pos_x][individual->pos_y] = empty;
                individual->pos_x -= 1;
                world[individual->pos_x][individual->pos_y] = *individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_KILL_UP) {
        information->percentage_neuron_kill_up++;
        if (individual->pos_y - 2 > 0 && world[individual->pos_x][individual->pos_y - 2].alive == UNKNOWN) {
            if (world[individual->pos_x][individual->pos_y - 1].alive == ALIVE) {
                world[individual->pos_x][individual->pos_y - 1].alive = DEAD;
                world[individual->pos_x][individual->pos_y] = empty;
                individual->pos_y -= 2;
                world[individual->pos_x][individual->pos_y] = *individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_KILL_DOWN) {
        information->percentage_neuron_kill_down++;
        if (individual->pos_y + 2 < HEIGHT && world[individual->pos_x][individual->pos_y + 2].alive == UNKNOWN) {
            if (world[individual->pos_x][individual->pos_y + 1].alive == ALIVE) {
                world[individual->pos_x][individual->pos_y + 1].alive = DEAD;
                world[individual->pos_x][individual->pos_y] = empty;
                individual->pos_y += 2;
                world[individual->pos_x][individual->pos_y] = *individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_KILL_RIGHT) {
        information->percentage_neuron_kill_right++;
        if (individual->pos_x + 2 < WIDTH && world[individual->pos_x + 2][individual->pos_y].alive == UNKNOWN) {
            if (world[individual->pos_x + 1][individual->pos_y].alive == ALIVE) {
                world[individual->pos_x + 1][individual->pos_y].alive = DEAD;
                world[individual->pos_x][individual->pos_y] = empty;
                individual->pos_x += 2;
                world[individual->pos_x][individual->pos_y] = *individual;
            }
        }
    }
    if (neuron_fired == O_NEURON_KILL_LEFT) {
        information->percentage_neuron_kill_left++;
        if (individual->pos_x - 2 > 0 && world[individual->pos_x - 2][individual->pos_y].alive == UNKNOWN) {
            if (world[individual->pos_x - 1][individual->pos_y].alive == ALIVE) {
                world[individual->pos_x - 1][individual->pos_y].alive = DEAD;
                world[individual->pos_x][individual->pos_y] = empty;
                individual->pos_x -= 2;
                world[individual->pos_x][individual->pos_y] = *individual;
            }
        }
    }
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

        Individual child;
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
        for (int i = 0; i < MEDIUM_LAYER_SIZE; i++) {
            int offset = i * (INPUT_SIZE + 1);
            for (int j = 0; j < INPUT_SIZE + 1; j++) {
                if (j == INPUT_SIZE) {
                    child.brain.ml[i].bias = child.brain.genome[offset + j];
                } else {
                    child.brain.ml[i].weight[j] = child.brain.genome[offset + j];
                }
            }
        }
        for (int i = 0 ; i < OUTPUT_LAYER_SIZE ; i++) {
            int offset = MEDIUM_LAYER_SIZE * (INPUT_SIZE + 1) + i * (MEDIUM_LAYER_SIZE + 1);
            for (int j = 0; j < MEDIUM_LAYER_SIZE + 1; j++) {
                if (j == MEDIUM_LAYER_SIZE) {
                    child.brain.ol[i].bias = child.brain.genome[offset + j];
                } else {
                    child.brain.ol[i].weight[j] = child.brain.genome[offset + j];
                }
            }
        }

        children[i] = child;
    }
    for (int i = 0 ; i < POBLATION_SIZE ; i++) {
        poblation[i] = children[i];
    }
}

void clean_world(Individual** world) {
    for (int i = 0 ; i < WIDTH ; i++) {
        for (int j = 0 ; j < HEIGHT ; j++) {
            world[i][j].alive = UNKNOWN;
        }
    }
}

void place_children_in_world(Individual poblation[POBLATION_SIZE], Individual** world) {
    for (int i = 0 ; i < POBLATION_SIZE ; i++) {
        int inserted = 0;
        poblation[i].alive = ALIVE;
        do {
            int pos_x = rand() % WIDTH;
            int pos_y = rand() % HEIGHT;
            poblation[i].pos_x = pos_x;
            poblation[i].pos_y = pos_y;
            if (world[pos_x][pos_y].alive == UNKNOWN) {
                world[pos_x][pos_y] = poblation[i];
                inserted = 1;
            }
        } while (inserted != 1);
    }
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

//todo: optimize memory management ;3;
int main() {
    srand(time(0));

    //grid d:
    Individual **world = create_world();
    
    //create poblation
    printf("creating poblation...\n");
    float mutation_probability = 0.02;
    Individual poblation[POBLATION_SIZE];
    create_initial_poblation(poblation, POBLATION_SIZE, world);
    printf("poblation created\n");

    //create information storage
    Information* information = create_information();

    //run simulation
    printf("running simulation, please wait...\n");
    for (int generation = 0 ; generation < GENERATIONS ; generation++) {
        save_start_average_coordinates(&information->items[generation], poblation);
        for (int step = 0 ; step < STEPS ; step++) {
            save_poblation_snapshot(&information->items[generation], poblation, step);
            for (int i = 0 ; i < POBLATION_SIZE ; i++) {
                float input[INPUT_SIZE] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
                populate_input(input, poblation[i], world);
                int neuron_fired = process_input(poblation[i], input);
                execute_neuron_action(neuron_fired, &poblation[i], world, &information->items[generation]);
            }
        }
        save_end_average_coordinates(&information->items[generation], poblation);        
        calculate_percentages(&information->items[generation]);
        sort_by_best(poblation);
        kill_worst_ones(poblation);
        breed_next_generation(poblation);
        clean_world(world);
        place_children_in_world(poblation, world);
    }
    print_simulation_results(information);
    return 0;
}
