#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <stdexcept>
#include <algorithm>

class Matrix {
private:
    int rows, cols;
    float** data; // iki boyutlu dinamik dizi anlamina gelir *** olsaydi uc boyutlu olmus olurdu 

public:
    Matrix(int rows, int cols) : rows(rows), cols(cols) { // bu bir constructor rows(rows) gelen parametreleri sinif ici degiskenlere atar 
        data = new float*[rows]; //rows kadar float olusturur
        for (int i = 0; i < rows; ++i) {
            data[i] = new float[cols](); //columns kadar olusturur boylece () lar sayesinde de sifira initialize edilmis bos matrisi elde ederiz 
        }
    }

    ~Matrix() {
        for (int i = 0; i < rows; ++i) {
            delete[] data[i];
        }
        delete[] data;
    }

    Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) { // bu bir copy constructor 
        data = new float*[rows];
        for (int i = 0; i < rows; ++i) {
            data[i] = new float[cols];
            std::copy(other.data[i], other.data[i] + cols, data[i]); // other kelimesi tamamen kopyalanacak matrisi kopyalamak icin kullanilir 
        }
    }

    Matrix& operator=(const Matrix& other) { // burada bizden = icin operator overloading istenmemis ancak bu gerekli cunku matris esitligini kontrol eder ve ona gore silme islemlerini gerceklestirir, memory guvenligi acisindan oldukca onemlidir 
        if (this != &other) {
            for (int i = 0; i < rows; ++i) {
                delete[] data[i];
            }
            delete[] data;

            rows = other.rows;
            cols = other.cols;
            data = new float*[rows];
            for (int i = 0; i < rows; ++i) {
                data[i] = new float[cols];
                std::copy(other.data[i], other.data[i] + cols, data[i]);
            }
        }
        return *this;
    }

    Matrix operator+(const Matrix& other) const {
        if (rows != other.rows || cols != other.cols) {
            throw std::invalid_argument("Matrix addition dimension mismatch");
        }
        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                result[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return result;
    }

    Matrix operator*(const Matrix& other) const {
        if (cols != other.rows) {
            throw std::invalid_argument("Matrix multiplication dimension mismatch");
        }
        Matrix result(rows, other.cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < other.cols; ++j) {
                float sum = 0;
                for (int k = 0; k < cols; ++k) {
                    sum += data[i][k] * other.data[k][j];
                }
                result[i][j] = sum;
            }
        }
        return result;
    }

    float* operator[](int row) {
        if (row < 0 || row >= rows) {
            throw std::out_of_range("Matrix row index out of range");
        }
        return data[row];
    }
    // burada iki tane olan operator[] un amaci birinin print ve read yaparken const olanin read icin kullanilmasini saglamaktir. 
    const float* operator[](int row) const {
        if (row < 0 || row >= rows) {
            throw std::out_of_range("Matrix row index out of range");
        }
        return data[row];
    }

    void print() const {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                std::cout << data[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }
};

#endif // MATRIX_H