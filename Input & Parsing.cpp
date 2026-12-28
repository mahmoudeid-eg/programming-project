#include "matrix.h"
#include <sstream>
#include <iomanip>
#include <cmath>

static Complex parseComplexToken(const std::string& token) {
    if (token.empty()) throwError();

    // Check if it's purely real or contains 'i'
    size_t iPos = token.find('i');
    if (iPos == std::string::npos) {
        try {
            size_t idx = 0;
            double real = std::stod(token, &idx);
            if (idx != token.size()) throwError();
            return Complex(real, 0.0);
        } catch (...) {
            throwError();
        }
    }

    // Must end with 'i'
    if (iPos != token.size() - 1) throwError();

    std::string body = token.substr(0, iPos);
    if (body.empty() || body == "+") return Complex(0.0, 1.0);
    if (body == "-") return Complex(0.0, -1.0);

    // Find split between real and imaginary part (ignore leading sign)
    size_t splitPos = std::string::npos;
    for (size_t i = 1; i < body.size(); ++i) {
        if (body[i] == '+' || body[i] == '-') {
            // Avoid splitting inside scientific notation like 1e-5
            if (body[i - 1] != 'e' && body[i - 1] != 'E') {
                splitPos = i;
            }
        }
    }

    try {
        if (splitPos == std::string::npos) {
            // Purely imaginary, e.g., "3i" or "-2.5i"
            size_t idx = 0;
            double imag = std::stod(body, &idx);
            if (idx != body.size()) throwError();
            return Complex(0.0, imag);
        } else {
            // Both real and imaginary, e.g., "1+2i" or "-3-4.5i"
            std::string realStr = body.substr(0, splitPos);
            std::string imagStr = body.substr(splitPos);

            size_t rIdx = 0;
            double real = std::stod(realStr, &rIdx);
            if (rIdx != realStr.size()) throwError();

            double imag = 0.0;
            if (imagStr == "+") imag = 1.0;
            else if (imagStr == "-") imag = -1.0;
            else {
                size_t iIdx = 0;
                imag = std::stod(imagStr, &iIdx);
                if (iIdx != imagStr.size()) throwError();
            }
            return Complex(real, imag);
        }
    } catch (...) {
        throwError();
    }
    return Complex(0.0, 0.0);
}

Matrix parseMatrix(const std::string& input) {
    // Trim leading/trailing spaces and \r
    size_t start = input.find_first_not_of(" \t\r\n");
    size_t end = input.find_last_not_of(" \t\r\n");
    if (start == std::string::npos || end == std::string::npos) throwError();

    std::string s = input.substr(start, end - start + 1);
    if (s.size() < 2 || s.front() != '[' || s.back() != ']') throwError();

    std::string content = s.substr(1, s.size() - 2);
    if (content.empty()) throwError();

    std::vector<std::vector<Complex>> rows;
    std::stringstream rowStream(content);
    std::string rowStr;
    size_t expectedCols = 0;

    while (std::getline(rowStream, rowStr, ';')) {
        std::stringstream elemStream(rowStr);
        std::string token;
        std::vector<Complex> currentRow;

        while (elemStream >> token) {
            currentRow.push_back(parseComplexToken(token));
        }

        if (currentRow.empty()) throwError();
        if (rows.empty()) {
            expectedCols = currentRow.size();
        } else if (currentRow.size() != expectedCols) {
            throwError(); // Mismatched row lengths
        }
        rows.push_back(currentRow);
    }

    if (rows.empty() || rows.size() > 100 || expectedCols > 100) {
        throwError();
    }

    Matrix m(static_cast<int>(rows.size()), static_cast<int>(expectedCols));
    m.data = std::move(rows);
    return m;
}

void printComplex(const Complex& c) {
    double r = c.real();
    double im = c.imag();
    const double EPS = 1e-9;

    if (std::abs(r) < EPS) r = 0.0;
    if (std::abs(im) < EPS) im = 0.0;

    if (im == 0.0) {
        std::cout << r;
    } else if (r == 0.0) {
        if (im == 1.0) std::cout << "i";
        else if (im == -1.0) std::cout << "-i";
        else std::cout << im << "i";
    } else {
        std::cout << r;
        if (im > 0.0) {
            std::cout << "+";
            if (im == 1.0) std::cout << "i";
            else std::cout << im << "i";
        } else {
            if (im == -1.0) std::cout << "-i";
            else std::cout << im << "i";
        }
    }
}

void printMatrix(const Matrix& m) {
    std::cout << "[";
    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            printComplex(m.data[i][j]);
            if (j < m.cols - 1) std::cout << " ";
        }
        if (i < m.rows - 1) std::cout << ";";
    }
    std::cout << "]\n";
}