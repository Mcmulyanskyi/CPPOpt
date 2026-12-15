#pragma once

#include "AbstractFunction.h"

/** Two-dimensional function (x*x+y-11)^2 + (x+y*y-7)^2. */
class HimmelblauFunction : public AbstractFunction {
public:
    std::size_t getDimension() const override;
    double operator()(const Point& point) const override;
    Point grad(const Point& point) const override;
};
