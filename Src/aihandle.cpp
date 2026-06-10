/*
 * aihandle.cpp
 *
 *  Created on: Jun 10, 2026
 *      Author: ivanov.y
 */

#include "aihandle.h"

ai_handle::ai_handle() {
    // Инициализация буферов
    for (int i = 0; i < 16; i++) hidden1[i] = 0.0f;
    for (int i = 0; i < 8; i++) hidden2[i] = 0.0f;
}

ai_handle::~ai_handle() {
    // Нечего освобождать
}

bool ai_handle::NN_Init(void) {
    printf("=== Neural Network Initialized (Manual Inference) ===\n");
    printf("Model architecture: 8 -> 16 -> 8 -> 1\n");
    printf("Weights size: %d bytes\n",
           (nn_weights.layer_0_size + nn_weights.layer_1_size +
            nn_weights.layer_2_size + nn_weights.layer_3_size +
            nn_weights.layer_4_size + nn_weights.layer_5_size) * sizeof(float));
    printf("RAM usage: %d bytes (hidden layers)\n",
           (16 + 8) * sizeof(float));
    printf("=====================================================\n");

    return true;
}

float ai_handle::NN_Predict(const uint16_t* inputs) {
    // Шаг 1: Нормализация входов (uint16 0-4095 -> float 0-1)
    float normalized[8];
    for (int i = 0; i < 8; i++) {
        normalized[i] = (float)inputs[i] / 4095.0f;
    }

    // Шаг 2: Слой 0 - Dense(16) + ReLU
    // W0: [8x16], B0: [16]
    // hidden1[j] = ReLU(sum_i(normalized[i] * W0[i*16 + j]) + B0[j])
    for (int j = 0; j < 16; j++) {
        float sum = nn_weights.layer_1[j];  // bias
        for (int i = 0; i < 8; i++) {
            sum += normalized[i] * nn_weights.layer_0[i * 16 + j];
        }
        hidden1[j] = relu(sum);
    }

    // Шаг 3: Слой 1 - Dense(8) + ReLU
    // W1: [16x8], B1: [8]
    // hidden2[j] = ReLU(sum_i(hidden1[i] * W1[i*8 + j]) + B1[j])
    for (int j = 0; j < 8; j++) {
        float sum = nn_weights.layer_3[j];  // bias
        for (int i = 0; i < 16; i++) {
            sum += hidden1[i] * nn_weights.layer_2[i * 8 + j];
        }
        hidden2[j] = relu(sum);
    }

    // Шаг 4: Слой 2 - Dense(1) + Sigmoid
    // W2: [8x1], B2: [1]
    // output = Sigmoid(sum_i(hidden2[i] * W2[i]) + B2[0])
    float sum = nn_weights.layer_5[0];  // bias
    for (int i = 0; i < 8; i++) {
        sum += hidden2[i] * nn_weights.layer_4[i];
    }

    float prediction = sigmoid(sum);
    return prediction;
}

