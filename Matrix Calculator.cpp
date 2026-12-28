#include <iostream>
#include <vector>
#include <string>
#include <complex>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <cstdlib>

using Complex = std::complex<double>;

struct Matrix {
    int rows = 0;
    int cols = 0;
    std::vector<std::vector<Complex>> data;

    Matrix(int r = 0, int c = 0)
        : rows(r), cols(c), data(r, std::vector<Complex>(c, Complex(0.0, 0.0))) {}
};

// Shared error helper: prints strictly ERROR and exits
void throwError() {
    std::cout << "ERROR\n";
    std::exit(0);
}

// ============================================================
// PART 1: Input & Parsing
// ============================================================

static Complex parseComplexToken(const std::string& token) {
    if (token.empty()) throwError();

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

    if (iPos != token.size() - 1) throwError();

    std::string body = token.substr(0, iPos);
    if (body.empty() || body == "+") return Complex(0.0, 1.0);
    if (body == "-") return Complex(0.0, -1.0);

    size_t splitPos = std::string::npos;
    for (size_t i = 1; i < body.size(); ++i) {
        if (body[i] == '+' || body[i] == '-') {
            if (body[i - 1] != 'e' && body[i - 1] != 'E') {
                splitPos = i;
            }
        }
    }

    try {
        if (splitPos == std::string::npos) {
            size_t idx = 0;
            double imag = std::stod(body, &idx);
            if (idx != body.size()) throwError();
            return Complex(0.0, imag);
        } else {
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
            throwError();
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

// ============================================================
// PART 2: Basic Operations (+, -, *)
// ============================================================

Matrix add(const Matrix& a, const Matrix& b) {
    if (a.rows != b.rows || a.cols != b.cols) throwError();
    Matrix result(a.rows, a.cols);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    return result;
}

Matrix subtract(const Matrix& a, const Matrix& b) {
    if (a.rows != b.rows || a.cols != b.cols) throwError();
    Matrix result(a.rows, a.cols);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            result.data[i][j] = a.data[i][j] - b.data[i][j];
        }
    }
    return result;
}

Matrix multiply(const Matrix& a, const Matrix& b) {
    if (a.cols != b.rows) throwError();
    Matrix result(a.rows, b.cols);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < b.cols; ++j) {
            Complex sum(0.0, 0.0);
            for (int k = 0; k < a.cols; ++k) {
                sum += a.data[i][k] * b.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }
    return result;
}

// ============================================================
// PART 4: Advanced Operations (D, I)
// ============================================================

Complex determinant(const Matrix& a) {
    if (a.rows != a.cols || a.rows == 0) throwError();

    int n = a.rows;
    Matrix temp = a;
    Complex det(1.0, 0.0);
    const double EPS = 1e-12;

    for (int i = 0; i < n; ++i) {
        int pivotRow = i;
        double maxMag = std::abs(temp.data[i][i]);
        for (int k = i + 1; k < n; ++k) {
            double mag = std::abs(temp.data[k][i]);
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = k;
            }
        }

        if (maxMag < EPS) return Complex(0.0, 0.0);

        if (pivotRow != i) {
            std::swap(temp.data[i], temp.data[pivotRow]);
            det = -det;
        }

        det *= temp.data[i][i];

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
    if (a.rows != a.cols || a.rows == 0) throwError();

    int n = a.rows;
    const double EPS = 1e-12;

    std::vector<std::vector<Complex>> aug(n, std::vector<Complex>(2 * n, Complex(0.0, 0.0)));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            aug[i][j] = a.data[i][j];
        }
        aug[i][n + i] = Complex(1.0, 0.0);
    }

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

        if (maxMag < EPS) throwError();

        if (pivotRow != i) {
            std::swap(aug[i], aug[pivotRow]);
        }

        Complex pivot = aug[i][i];
        for (int j = 0; j < 2 * n; ++j) {
            aug[i][j] /= pivot;
        }

        for (int k = 0; k < n; ++k) {
            if (k == i) continue;
            Complex factor = aug[k][i];
            for (int j = 0; j < 2 * n; ++j) {
                aug[k][j] -= factor * aug[i][j];
            }
        }
    }

    Matrix inv(n, n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            inv.data[i][j] = aug[i][n + j];
        }
    }
    return inv;
}

// ============================================================
// PART 3: Intermediate Operations (/, ^, T)
// ============================================================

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
    if (a.rows != a.cols || exp <= 0) throwError();

    int n = a.rows;
    Matrix result(n, n);
    for (int i = 0; i < n; ++i) {
        result.data[i][i] = Complex(1.0, 0.0);
    }

    Matrix base = a;
    int p = exp;
    while (p > 0) {
        if (p % 2 == 1) result = multiply(result, base);
        p /= 2;
        if (p > 0) base = multiply(base, base);
    }
    return result;
}

Matrix divide(const Matrix& a, const Matrix& b) {
    Matrix bInv = inverse(b);
    return multiply(a, bInv);
}

// ============================================================
// MAIN ENTRY POINT
// ============================================================

int main() {
    std::string line1, op, line2;

    if (!std::getline(std::cin, line1) || line1.empty()) throwError();
    Matrix A = parseMatrix(line1);

    if (!std::getline(std::cin, op) || op.empty()) throwError();
    while (!op.empty() && (op.back() == ' ' || op.back() == '\r')) op.pop_back();
    while (!op.empty() && op.front() == ' ') op.erase(op.begin());
    if (op.size() != 1) throwError();

    char operation = op[0];

    switch (operation) {
        case 'T':
            printMatrix(transpose(A));
            break;
        case 'D':
            printComplex(determinant(A));
            std::cout << "\n";
            break;
        case 'I':
            printMatrix(inverse(A));
            break;
        case '^': {
            if (!std::getline(std::cin, line2) || line2.empty()) throwError();
            while (!line2.empty() && (line2.back() == ' ' || line2.back() == '\r')) line2.pop_back();
            int exp = 0;
            try {
                size_t idx = 0;
                exp = std::stoi(line2, &idx);
                if (idx != line2.size() || exp <= 0) throwError();
            } catch (...) {
                throwError();
            }
            printMatrix(power(A, exp));
            break;
        }
        case '+':
        case '-':
        case '*':
        case '/': {
            if (!std::getline(std::cin, line2) || line2.empty()) throwError();
            Matrix B = parseMatrix(line2);
            if (operation == '+')      printMatrix(add(A, B));
            else if (operation == '-') printMatrix(subtract(A, B));
            else if (operation == '*') printMatrix(multiply(A, B));
            else if (operation == '/') printMatrix(divide(A, B));
            break;
        }
        default:
            throwError();
    }

    return 0;
}