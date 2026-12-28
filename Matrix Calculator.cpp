#include "matrix.h"
#include <iostream>

int main() {
    std::cout << "=== Testing Part 3: Intermediate Operations ===\n";

    Matrix A = parseMatrix("[1 2;3 4]");
    Matrix B = parseMatrix("[2 0;1 2]");
    Matrix rect = parseMatrix("[1 2 3;4 5 6]");

    // Transpose
    std::cout << "Transpose of [1 2 3;4 5 6]: ";
    printMatrix(transpose(rect));

    // Power
    std::cout << "A^3: ";
    printMatrix(power(A, 3));

    // Division (A * B^-1)
    std::cout << "A / B: ";
    printMatrix(divide(A, B));

    // Complex Power
    Matrix C = parseMatrix("[i 1;0 -i]");
    std::cout << "Complex C^2: ";
    printMatrix(power(C, 2));

    // Error case: Power on a non-square matrix
    std::cout << "Error test (non-square ^ 2 - should print ERROR): ";
    printMatrix(power(rect, 2)); // Never reached

    return 0;
}
