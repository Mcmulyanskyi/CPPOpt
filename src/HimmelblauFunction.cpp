#include "HimmelblauFunction.h"
#include <stdexcept>

namespace {
void checkDimension(const Point& point) {
    if (point.getDim() != 2) throw std::invalid_argument("Himmelblau requires a 2D point");
}
}

std::size_t HimmelblauFunction::getDimension() const { return 2; }

double HimmelblauFunction::operator()(const Point& point) const {
    checkDimension(point);
    double a = point[0]*point[0] + point[1] - 11;
    double b = point[0] + point[1]*point[1] - 7;
    return a*a + b*b;
}

Point HimmelblauFunction::grad(const Point& point) const {
    checkDimension(point);
    double x = point[0], y = point[1];
    double a = x*x + y - 11, b = x + y*y - 7;
    return Point(std::vector<double>{4*x*a + 2*b, 2*a + 4*y*b});
}
