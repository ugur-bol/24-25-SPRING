#include "../include/Activation.h"
#include <cmath>
#include <iostream>

// Constructor that takes an activation function type
Activation::Activation(const std::string& type) : m_type{type} {
    // Check if the activation type is supported
    if (m_type != "relu" && m_type != "sigmoid") {
        // Instead of throwing an exception, print an error and default to relu
        std::cerr << "Error: Unsupported activation type: " << type << ". Defaulting to relu." << std::endl;
        m_type = "relu";
    }
}

// Function call operator that applies the activation function to a value
float Activation::operator()(float x) const {
    // Apply the appropriate activation function based on the type
    if (m_type == "relu") {
        return relu(x);
    } else if (m_type == "sigmoid") {
        return sigmoid(x);
    }
    
    // This should never happen due to the check in the constructor
    // but as a fallback, return the input unchanged
    std::cerr << "Warning: Unknown activation type encountered. Returning input unchanged." << std::endl;
    return x;
}

// ReLU activation function: returns x if x > 0, otherwise returns 0
float Activation::relu(float x) {
    return (x > 0) ? x : 0;
}

// Sigmoid activation function: squashes values between 0 and 1
float Activation::sigmoid(float x) {
    // Formula: 1 / (1 + e^(-x))
    return 1.0f / (1.0f + std::exp(-x));
} 