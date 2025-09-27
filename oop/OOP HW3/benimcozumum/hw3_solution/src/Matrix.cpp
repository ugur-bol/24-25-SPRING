#include "../include/Matrix.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <iomanip>

// Constructor that creates a matrix with specified dimensions
Matrix::Matrix(int rows, int cols) : m_rows{rows}, m_cols{cols} {
    // Allocate memory for the matrix data
    m_data = new float*[m_rows];
    for (int i = 0; i < m_rows; i++) {
        m_data[i] = new float[m_cols];
        // Initialize all elements to zero
        for (int j = 0; j < m_cols; j++) {
            m_data[i][j] = 0.0f;
        }
    }
}

// Destructor to free allocated memory
Matrix::~Matrix() {
    // Free each row
    for (int i = 0; i < m_rows; i++) {
        delete[] m_data[i];
    }
    // Free the array of row pointers
    delete[] m_data;
}

// Copy constructor for deep copying
Matrix::Matrix(const Matrix& other) : m_rows{other.m_rows}, m_cols{other.m_cols} {
    // Allocate memory for the new matrix
    m_data = new float*[m_rows];
    for (int i = 0; i < m_rows; i++) {
        m_data[i] = new float[m_cols];
        // Copy each element from the other matrix
        for (int j = 0; j < m_cols; j++) {
            m_data[i][j] = other.m_data[i][j];
        }
    }
}

// Assignment operator for deep copying
Matrix& Matrix::operator=(const Matrix& other) {
    // Check for self-assignment
    if (this != &other) {
        // Delete old data
        for (int i = 0; i < m_rows; i++) {
            delete[] m_data[i];
        }
        delete[] m_data;
        
        // Copy new data
        m_rows = other.m_rows;
        m_cols = other.m_cols;
        m_data = new float*[m_rows];
        for (int i = 0; i < m_rows; i++) {
            m_data[i] = new float[m_cols];
            for (int j = 0; j < m_cols; j++) {
                m_data[i][j] = other.m_data[i][j];
            }
        }
    }
    return *this;
}

// Addition operator for matrices
Matrix Matrix::operator+(const Matrix& other) const {
    // Check if dimensions match for addition
    if (m_rows != other.m_rows || m_cols != other.m_cols) {
        std::cerr << "Error: Matrix dimensions don't match for addition" << std::endl;
        return Matrix{0, 0}; // Return a zero-sized matrix to indicate error
    }
    
    // Create result matrix with same dimensions
    Matrix result{m_rows, m_cols};
    // Add corresponding elements
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            result.m_data[i][j] = m_data[i][j] + other.m_data[i][j];
        }
    }
    return result;
}

// Multiplication operator for matrices
Matrix Matrix::operator*(const Matrix& other) const {
    // Check if dimensions match for multiplication
    if (m_cols != other.m_rows) {
        std::cerr << "Error: Matrix dimensions don't match for multiplication" << std::endl;
        return Matrix{0, 0}; // Return a zero-sized matrix to indicate error
    }
    
    // Create result matrix with appropriate dimensions
    Matrix result{m_rows, other.m_cols};
    // Perform matrix multiplication
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < other.m_cols; j++) {
            // Calculate dot product of row i and column j
            for (int k = 0; k < m_cols; k++) {
                result.m_data[i][j] += m_data[i][k] * other.m_data[k][j];
            }
        }
    }
    return result;
}

// Row access operator (non-const version)
float* Matrix::operator[](int row) {
    // Check if row index is valid
    if (row < 0 || row >= m_rows) {
        std::cerr << "Error: Row index out of range" << std::endl;
        static float dummy[1] = {0.0f};
        return dummy;
    }
    return m_data[row];
}

// Row access operator (const version)
const float* Matrix::operator[](int row) const {
    // Check if row index is valid
    if (row < 0 || row >= m_rows) {
        std::cerr << "Error: Row index out of range" << std::endl;
        static float dummy[1] = {0.0f};
        return dummy;
    }
    return m_data[row];
}

// Print the matrix to the console
void Matrix::print() const {
    std::cout << "Matrix " << m_rows << "x" << m_cols << ":" << std::endl;
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            // Format each element with fixed width and precision
            std::cout << std::setw(8) << std::fixed << std::setprecision(4) << m_data[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

// Fill the matrix with random values in the specified range
void Matrix::randomize(float min, float max) {
    // Initialize random seed only once
    static bool seeded = false;
    if (!seeded) {
        srand(static_cast<unsigned>(time(nullptr)));
        seeded = true;
    }
    
    // Calculate the range for random values
    float range = max - min;
    // Fill each element with a random value
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            // Generate random value between 0 and 1, then scale to desired range
            float random = static_cast<float>(rand()) / RAND_MAX;
            m_data[i][j] = min + random * range;
        }
    }
} 