#include "QuadraticFunction.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

QuadraticFunction::QuadraticFunction(const std::vector<std::vector<double>>& Matrix_, const std::vector<double> b_) : matrix(Matrix_), b(b_) {
        if (matrix.getDim() != b.getDim() || !matrix.isSymmetric())
            throw std::invalid_argument("Quadratic function requires a symmetric matrix matching b");
        for (double value : b_)
            if (!std::isfinite(value)) throw std::invalid_argument("Non-finite linear coefficient");
    }

std::size_t QuadraticFunction::getDimension() const  { return b.getDim(); }

double QuadraticFunction::operator()(const Point& point) const  {
        return point.scalar(matrix * point)/2 + b.scalar(point);
    }

Point QuadraticFunction::grad(const Point& point) const  {
        //симметричная считаем(для простоты)
        return matrix * point + b;
    }
