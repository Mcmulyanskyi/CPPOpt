#pragma once

#include <cstddef>
#include <vector>

class Point {
protected:
    std::vector<double> coordinates;
    std::size_t dim;
public:
    Point(std::size_t Dim);
    Point(const std::vector<double>& coords);
    Point();
     std::size_t getDim() const;
    double operator[](std::size_t i) const;
    double scalar(const Point& another) const;
    double norm() const;
    Point operator+(const Point& point) const;
    Point operator*(double scalar) const;
    Point operator-(const Point& point) const;
    friend Point operator*(double scalar, const Point& point);
};

Point operator*(double scalar, const Point& point);
