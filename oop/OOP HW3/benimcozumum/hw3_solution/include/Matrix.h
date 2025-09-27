#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>

class Matrix {
public:
    // Constructor and Destructor
    Matrix(int rows, int cols);
    ~Matrix();
    
    // Copy constructor and assignment operator
    Matrix(const Matrix& other);
    Matrix& operator=(const Matrix& other);
    
    // Arithmetic operators
    Matrix operator+(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    
    // Access operator
    float* operator[](int row);
    const float* operator[](int row) const;
    
    // Getters
    int getRows() const { return m_rows; }
    int getCols() const { return m_cols; }
    
    // Utility methods
    void print() const;
    void randomize(float min = -0.5f, float max = 0.5f);

private:
    float** m_data;
    int m_rows;
    int m_cols;
};

#endif // MATRIX_H 