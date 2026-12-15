#pragma once

#include "Point.h"

class AbstractFunction {
public:
    AbstractFunction() = default;
    virtual std::size_t getDimension() const = 0;
	virtual double operator()(const Point& point) const = 0;
	virtual Point grad(const Point& point) const = 0;
	virtual ~AbstractFunction() = default;

};
