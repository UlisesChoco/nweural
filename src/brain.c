#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "brain.h"

float activation_function(float input) {
    return tanh(input);
    //return input;
}

void forward(Brain *b, float input[INPUT_SIZE], float z[OUTPUT_LAYER_SIZE]) {
    //forward layer 1
    float x[MEDIUM_LAYER_SIZE] = {0};
    for (int j = 0 ; j < MEDIUM_LAYER_SIZE ; j++) {
        for (int i = 0 ; i < INPUT_SIZE ; i++) {
            x[j] += b->ml[j].weight[i] * input[i];
        }
        x[j] += b->ml[j].bias;
    }
    //apply activation function
    for (int i = 0 ; i < MEDIUM_LAYER_SIZE ; i++) {
        x[i] = activation_function(x[i]);
    }
    //forward output layer
    float y[OUTPUT_LAYER_SIZE] = {0};
    for (int j = 0 ; j < OUTPUT_LAYER_SIZE ; j++) {
        for (int i = 0 ; i < MEDIUM_LAYER_SIZE ; i++) {
            y[j] += b->ol[j].weight[i] * x[i];
        }
        y[j] += b->ol[j].bias;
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