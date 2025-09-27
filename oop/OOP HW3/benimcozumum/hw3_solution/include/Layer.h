#ifndef LAYER_H
#define LAYER_H

#include "Matrix.h"
#include "Activation.h"

class Layer {
public:
    Layer(int inputSize, int outputSize, const Activation& activation);
    
    // Forward pass through this layer
    Matrix forward(const Matrix& input) const;
    
    // Initialize weights with random values
    void initializeWeights();
    
    // Getters
    const Matrix& getWeights() const { return m_weights; }
    const Matrix& getBiases() const { return m_biases; }
    const Activation& getActivation() const { return m_activation; }

private:
    Matrix m_weights;
    Matrix m_biases;
    const Activation& m_activation;
};

#endif // LAYER_H 