#ifndef BRAIN_H
#define BRAIN_H

#include "config.h"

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

float activation_function(float input);

void forward(Brain *b, float input[INPUT_SIZE], float z[OUTPUT_LAYER_SIZE]);

float random_number();

void create_brain(Brain *b);

void print_brain(Brain b);

#endif