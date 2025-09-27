# Simple Neural Network Implementation

This project implements a basic feedforward neural network in C++, designed for educational purposes.

## Project Structure

- `src/`: Contains all C++ source files (`.cpp`)
- `include/`: Contains header files (`.h`)
- `bin/`: Output directory for compiled binaries and object files
- `lib/`: Directory for libraries (if any)

## How to Use the Makefile

The project includes a Makefile with several useful commands:

```
make build     # Compiles the project
make run       # Builds and runs the application
make clean     # Removes all compiled files
make valgrind  # Runs the application with Valgrind memory checker
```

### Makefile Details

- Compiler: g++
- Debug symbols are enabled (-g flag)
- Object files are stored in `bin/obj/`
- The compiled binary is named `main` and stored in the `bin/` directory
- Valgrind output is saved to `valgrind-out.txt`

## Code Overview

The project implements a simple neural network with the following components:

1. **Matrix Class**: Handles matrix operations needed for neural network computations
2. **Activation Class**: Implements activation functions (ReLU and sigmoid)
3. **Layer Class**: Represents a neural network layer with weights, biases, and activation
4. **Network Class**: Connects multiple layers to form a complete neural network

The example in `main.cpp` demonstrates a neural network for the XOR problem with:
- Input layer: 2 neurons
- Hidden layer: 3 neurons with ReLU activation
- Output layer: 1 neuron with sigmoid activation

## Build and Run

Run `make build` to compile the project or `make run` to compile and execute the application

## Memory Leak Detection

For memory leak detection and debugging:
- Use `make valgrind` to run the application with Valgrind
