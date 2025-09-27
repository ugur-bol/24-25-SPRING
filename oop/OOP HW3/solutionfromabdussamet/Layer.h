#ifndef LAYER_H
#define LAYER_H

#include "Activation.h"
#include <cstdlib>

#include "Matrix.h"

class Layer {
private:
    Matrix weights;
    Matrix biases;
    const Activation& activation;

public:
    Layer(int inputSize, int outputSize, const Activation& activation)
        : weights(inputSize, outputSize), biases(1, outputSize), activation(activation) {
        initializeWeights();
        for (int j = 0; j < outputSize; ++j) {
            biases[0][j] = 0.0f;
        }
    }

    void initializeWeights() {
        for (int i = 0; i < weights.getRows(); ++i) {
            for (int j = 0; j < weights.getCols(); ++j) {
                weights[i][j] = static_cast<float>(rand()) / RAND_MAX - 0.5f;
            }
        }
    }

    Matrix forward(const Matrix& input) const {
        Matrix weighted = input * weights;
        for (int i = 0; i < weighted.getRows(); ++i) {
            for (int j = 0; j < weighted.getCols(); ++j) {
                weighted[i][j] += biases[0][j];
            }
        }
        Matrix result(weighted.getRows(), weighted.getCols());
        for (int i = 0; i < result.getRows(); ++i) {
            for (int j = 0; j < result.getCols(); ++j) {
                result[i][j] = activation(weighted[i][j]);
            }
        }
        return result;
    }
};

#endif // LAYER_H