#include "matrix.h"

Matrix transpose(const Matrix& a) {
    Matrix result(a.cols, a.rows);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            result.data[j][i] = a.data[i][j];
        }
    }
    return result;
}

Matrix power(const Matrix& a, int exp) {
    if (a.rows != a.cols || exp <= 0) {
        throwError();
    }

    int n = a.rows;
    // Start with Identity Matrix
    Matrix result(n, n);
    for (int i = 0; i < n; ++i) {
        result.data[i][i] = Complex(1.0, 0.0);
    }

    // Binary exponentiation for speed
    Matrix base = a;
    int p = exp;
    while (p > 0) {
        if (p % 2 == 1) {
            result = multiply(result, base);
        }
        p /= 2;
        if (p > 0) {
            base = multiply(base, base);
        }
    }
    return result;
}

Matrix divide(const Matrix& a, const Matrix& b) {
    Matrix bInv = inverse(b);
    return multiply(a, bInv);
}