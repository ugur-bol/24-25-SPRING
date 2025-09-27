#include "../include/Layer.h"

// Constructor for a neural network layer
Layer::Layer(int inputSize, int outputSize, const Activation& activation)
    // Initialize member variables with uniform initialization
    : m_weights{inputSize, outputSize}, 
      m_biases{1, outputSize}, 
      m_activation{activation} {
    // Initialize weights and biases
    initializeWeights();
}

// Forward pass through this layer
Matrix Layer::forward(const Matrix& input) const {
    // Perform the computation: output = activation(input * weights + biases)
    // First, multiply input by weights
    Matrix weighted = input * m_weights;
    
    // Check if matrix multiplication failed (returned a 0x0 matrix)
    if (weighted.getRows() == 0 && weighted.getCols() == 0) {
        std::cerr << "Error: Layer::forward - Matrix multiplication failed" << std::endl;
        return Matrix{0, 0}; // Propagate the error
    }
    
    // Create a result matrix with the same dimensions as the weighted matrix
    Matrix result{weighted.getRows(), weighted.getCols()};
    
    // Add biases to each row of the weighted matrix and apply activation function
    for (int i = 0; i < weighted.getRows(); i++) {
        for (int j = 0; j < weighted.getCols(); j++) {
            // Apply the bias and then the activation function
            result[i][j] = m_activation(weighted[i][j] + m_biases[0][j]);
        }
    }
    
    // Return the result of the forward pass
    return result;
}

// Initialize weights with random values and biases with zeros
void Layer::initializeWeights() {
    // Initialize weights with small random values between -0.5 and 0.5
    m_weights.randomize(-0.5f, 0.5f);
    
    // Initialize biases to zero
    for (int j = 0; j < m_biases.getCols(); j++) {
        m_biases[0][j] = 0.0f;
    }
} 