#pragma once

#include "Point.h"
#include <random>

class AbstractArea {
public:
    virtual ~AbstractArea() = default;
    virtual std::size_t getDim() const = 0;
    virtual bool contains(const Point& point) const = 0;
    virtual Point project(const Point& point) const = 0;
    virtual Point randomPoint(std::mt19937& generator) const = 0;
};
