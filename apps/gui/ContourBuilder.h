#pragma once

#include <cstddef>
#include <vector>

struct ContourSegment {
    double x1, y1, x2, y2, level;
};

// Qt-independent contour geometry. Rows of the grid go from ymax to ymin.
class ContourBuilder {
public:
    static std::vector<ContourSegment> build(
        const std::vector<double>& values, std::size_t columns, std::size_t rows,
        double xmin, double ymin, double width, double height,
        const std::vector<double>& levels);
};
