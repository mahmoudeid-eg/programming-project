#include "matrix.h"
#include <cmath>
#include <algorithm>

Complex determinant(const Matrix& a) {
    if (a.rows != a.cols || a.rows == 0) {
        throwError();
    }

    int n = a.rows;
    Matrix temp = a;
    Complex det(1.0, 0.0);
    const double EPS = 1e-12;

    for (int i = 0; i < n; ++i) {
        // Partial pivoting: find largest magnitude in column i
        int pivotRow = i;
        double maxMag = std::abs(temp.data[i][i]);
        for (int k = i + 1; k < n; ++k) {
            double mag = std::abs(temp.data[k][i]);
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = k;
            }
        }

        if (maxMag < EPS) {
            return Complex(0.0, 0.0);
        }

        if (pivotRow != i) {
            std::swap(temp.data[i], temp.data[pivotRow]);
            det = -det; // Swapping rows flips the sign of determinant
        }

        det *= temp.data[i][i];

        // Eliminate entries below pivot
        for (int k = i + 1; k < n; ++k) {
            Complex factor = temp.data[k][i] / temp.data[i][i];
            for (int j = i; j < n; ++j) {
                temp.data[k][j] -= factor * temp.data[i][j];
            }
        }
    }
    return det;
}

Matrix inverse(const Matrix& a) {
    if (a.rows != a.cols || a.rows == 0) {
        throwError();
    }

    int n = a.rows;
    const double EPS = 1e-12;

    // Create augmented matrix [A | I]
    std::vector<std::vector<Complex>> aug(n, std::vector<Complex>(2 * n, Complex(0.0, 0.0)));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            aug[i][j] = a.data[i][j];
        }
        aug[i][n + i] = Complex(1.0, 0.0);
    }

    // Gauss-Jordan elimination with partial pivoting
    for (int i = 0; i < n; ++i) {
        int pivotRow = i;
        double maxMag = std::abs(aug[i][i]);
        for (int k = i + 1; k < n; ++k) {
            double mag = std::abs(aug[k][i]);
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = k;
            }
        }

        if (maxMag < EPS) {
            throwError(); // Singular / non-invertible matrix
        }

        if (pivotRow != i) {
            std::swap(aug[i], aug[pivotRow]);
        }

        // Normalize pivot row so pivot becomes 1
        Complex pivot = aug[i][i];
        for (int j = 0; j < 2 * n; ++j) {
            aug[i][j] /= pivot;
        }

        // Eliminate column i in all other rows
        for (int k = 0; k < n; ++k) {
            if (k == i) continue;
            Complex factor = aug[k][i];
            for (int j = 0; j < 2 * n; ++j) {
                aug[k][j] -= factor * aug[i][j];
            }
        }
    }

    // Extract right half as the inverse matrix
    Matrix inv(n, n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            inv.data[i][j] = aug[i][n + j];
        }
    }
    return inv;
}