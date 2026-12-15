#include "Matrix.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

Matrix::Matrix(const std::vector<std::vector<double>>& Matrix) : matrix(Matrix) {
        if (matrix.empty()) throw std::invalid_argument("Empty matrix");
        for (const auto& row : matrix) {
            if (row.size() != matrix.size()) throw std::invalid_argument("Matrix must be square");
            
        }
    }

std::size_t Matrix::getDim() const { return matrix.size(); }

bool Matrix::isSymmetric() const {
        for (std::size_t i = 0; i < matrix.size(); ++i)
            for (std::size_t j = 0; j < i; ++j)
                if (matrix[i][j] != matrix[j][i]) return false;
        return true;
    }

Point Matrix::operator*(const Point& point) const {
        if (point.getDim() != matrix.size()) throw std::invalid_argument("Matrix dimension mismatch");
        std::size_t len = point.getDim();
        std::vector<double> answer = std::vector<double>(len);
        for (std::size_t i = 0; i < matrix.size(); ++i) {
            for (std::size_t j = 0; j < len; ++j) {
                answer[i] += matrix[i][j] * point[j];
            }
        }
        return Point(answer);
    }
