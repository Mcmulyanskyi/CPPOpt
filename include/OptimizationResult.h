#pragma once

#include "Point.h"
#include <string>

struct OptimizationResult {
    Point point;
    double value;
    std::size_t iterations;
    std::string stop_reason;
    std::vector<Point> trajectory;
};
