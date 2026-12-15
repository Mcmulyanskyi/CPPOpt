#pragma once

#include "Point.h"

class Matrix {
protected:
    std::vector<std::vector<double>> matrix;
public:
    Matrix(const std::vector<std::vector<double>>& Matrix);
    std::size_t getDim() const;
    bool isSymmetric() const;
    Point operator*(const Point& point) const;
    //transpose и т.д. + 
};
