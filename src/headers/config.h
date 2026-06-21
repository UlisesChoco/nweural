#ifndef CONFIG_H
#define CONFIG_H

#define GENERATIONS               250
#define POBLATION_SIZE            1000
#define BEST_POBLATION_PERCENTAGE 20
#define BEST_POBLATION_SIZE       (BEST_POBLATION_PERCENTAGE * POBLATION_SIZE) / 100
#define MUTATION_PROBABILITY      0.02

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

//grid
#define WIDTH  128
#define HEIGHT 128

#define STEPS WIDTH * 2

//individual status
#define DEAD    0
#define ALIVE   1
#define UNKNOWN 2

#endif