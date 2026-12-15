#pragma once

#include "AbstractFunction.h"
#include "Matrix.h"

class QuadraticFunction: public AbstractFunction {
private:
    Matrix matrix;
    Point b;
public:
    QuadraticFunction(const std::vector<std::vector<double>>& Matrix_, const std::vector<double> b_);
    std::size_t getDimension() const override;
    //функция вида x^t*A*x
    virtual double operator()(const Point& point) const override;
    virtual Point grad(const Point& point) const override;
};
