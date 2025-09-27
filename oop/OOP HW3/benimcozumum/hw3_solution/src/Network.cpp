#include "../include/Network.h"
#include <iostream>

// Constructor that creates a network with a maximum number of layers
Network::Network(int maxLayers) : m_layer_count{0}, m_max_layers{maxLayers} {
    // Allocate memory for the array of layer pointers
    m_layers = new Layer*[m_max_layers];
}

// Destructor to free allocated memory
Network::~Network() {
    // Free the array of layer pointers
    // Note: This does not delete the Layer objects themselves,
    // as they are owned by the caller
    delete[] m_layers;
}

// Add a layer to the network
bool Network::addLayer(Layer* layer) {
    // Check if we've reached maximum capacity
    if (m_layer_count >= m_max_layers) {
        std::cerr << "Error: Cannot add more layers. Maximum capacity reached." << std::endl;
        return false;
    }
    
    // Add the new layer and increment the layer count
    m_layers[m_layer_count++] = layer;
    return true;
}

// Forward pass through all layers of the network
Matrix Network::forward(const Matrix& input) const {
    // If there are no layers, return the input unchanged
    if (m_layer_count == 0) {
        return input; // No layers to process
    }
    
    // First layer's input is the network input
    Matrix current = m_layers[0]->forward(input);
    
    // Check if the first layer's forward pass failed
    if (current.getRows() == 0 && current.getCols() == 0) {
        std::cerr << "Error: Network::forward - First layer forward pass failed" << std::endl;
        return Matrix{0, 0}; // Propagate the error
    }
    
    // Pass output of each layer as input to the next layer
    for (int i = 1; i < m_layer_count; i++) {
        Matrix next = m_layers[i]->forward(current);
        
        // Check if this layer's forward pass failed
        if (next.getRows() == 0 && next.getCols() == 0) {
            std::cerr << "Error: Network::forward - Layer " << i << " forward pass failed" << std::endl;
            return Matrix{0, 0}; // Propagate the error
        }
        
        current = next;
    }
    
    // Return the output of the last layer
    return current;
}