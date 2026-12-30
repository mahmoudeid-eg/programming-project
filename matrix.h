#ifndef MATRIX_H
#define MATRIX_H
#include <complex>
#include <vector>
#include <string>
#include <iostream>
#include <cstdlib>

using Complex = std::complex<double>;

struct Matrix {
    int rows = 0;
    int cols = 0;
    std::vector<std::vector<Complex>> data;

    Matrix(int r = 0, int c = 0)
        : rows(r), cols(c), data(r, std::vector<Complex>(c, Complex(0.0, 0.0))) {
    }
};

// Shared error helper: prints ERROR strictly and exits
inline void throwError() {
    std::cout << "ERROR\n";
    std::exit(0);
}

// ---------- Member 1: Input & Parsing (parsing.cpp) ----------
Matrix parseMatrix(const std::string& input);
void printMatrix(const Matrix& m);
void printComplex(const Complex& c);

// ---------- Member 2: Basic Operations (basic_ops.cpp) ----------
Matrix add(const Matrix& a, const Matrix& b);
Matrix subtract(const Matrix& a, const Matrix& b);
Matrix multiply(const Matrix& a, const Matrix& b);

// ---------- Member 3: Intermediate Operations (intermediate_ops.cpp) ----------
Matrix divide(const Matrix& a, const Matrix& b);
Matrix power(const Matrix& a, int exp);
Matrix transpose(const Matrix& a);

// ---------- Member 4: Advanced Operations (advanced_ops.cpp) ----------
Complex determinant(const Matrix& a);
Matrix inverse(const Matrix& a);

#endif // MATRIX_H