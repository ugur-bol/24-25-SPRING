#include <iostream>
#include "../include/Matrix.h"
#include "../include/Activation.h"
#include "../include/Layer.h"
#include "../include/Network.h"

int main() 
{
    // Create activation functions for different layers
    Activation relu{"relu"};
    Activation sigmoid{"sigmoid"};
    
    // Create a simple neural network for XOR problem
    // Input layer: 2 neurons (implicit)
    // Hidden layer: 3 neurons with ReLU activation
    // Output layer: 1 neuron with Sigmoid activation
    
    // Create layers with specified dimensions and activation functions
    Layer hiddenLayer{2, 3, relu};     // 2 inputs, 3 outputs, ReLU activation
    Layer outputLayer{3, 1, sigmoid};  // 3 inputs, 1 output, Sigmoid activation
    
    // Create network with a maximum of 2 layers and add layers
    Network network{2};
    network.addLayer(&hiddenLayer);
    network.addLayer(&outputLayer);
    
    std::cout << "Neural Network with " << network.getLayerCount() << " layers created." << std::endl;
    
    // Create input data for XOR problem
    // [0,0], [0,1], [1,0], [1,1]
    Matrix input{4, 2};  // 4 samples, 2 features each
    // Initialize the input matrix with XOR input patterns
    input[0][0] = 0.0f; input[0][1] = 0.0f;  // First sample: [0,0]
    input[1][0] = 0.0f; input[1][1] = 1.0f;  // Second sample: [0,1]
    input[2][0] = 1.0f; input[2][1] = 0.0f;  // Third sample: [1,0]
    input[3][0] = 1.0f; input[3][1] = 1.0f;  // Fourth sample: [1,1]
    
    std::cout << "Input data:" << std::endl;
    input.print();
    
    // Forward pass through the network
    // Forward pass through the network
    Matrix output = network.forward(input);

    // Check if forward pass was successful
    if (output.getRows() == 0 && output.getCols() == 0) {
        std::cerr << "Error: Forward pass through network failed" << std::endl;
        return 1; // Exit with error code
    }

    std::cout << "Network output:" << std::endl;
    output.print();
    
    std::cout << "Note: Since weights are randomly initialized, the output won't match XOR truth table yet." << std::endl;
    std::cout << "Training would be needed to adjust weights for correct predictions." << std::endl;
    
    return 0;
} 