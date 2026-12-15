#include "Point.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

Point::Point(std::size_t Dim) : coordinates(Dim, 0.0),dim(Dim) {}

Point::Point(const std::vector<double>& coords): coordinates(coords),dim(coords.size()) {
    }

Point::Point() : coordinates(), dim(0) {}

std::size_t Point::getDim() const {
        return dim;
    }

double Point::operator[](std::size_t i) const {
        return coordinates.at(i);
    }

double Point::scalar(const Point& another) const {
        if (dim != another.dim) throw std::invalid_argument("Point dimensions differ");
        double result = 0;
        for (std::size_t i = 0; i < dim; ++i) {
            result += this->operator[](i) * another[i];
        }
        return result;
    }

double Point::norm() const {
        return std::sqrt(this->scalar(*this));
    }

Point Point::operator+(const Point& point) const {
        if (dim != point.dim) throw std::invalid_argument("Point dimensions differ");
        std::vector<double> answer = std::vector<double>(dim);
        for (std::size_t i = 0; i < dim; ++i) {
            answer[i] = this->operator[](i) + point[i];
        }
        return Point(answer);
    }

Point Point::operator*(double scalar) const {
        std::vector<double> answer = std::vector<double>(dim);
        for (std::size_t i = 0; i < dim; ++i) {
            answer[i] = scalar * this->operator[](i);
        }
        return Point(answer);
    }

Point Point::operator-(const Point& point) const {
        return *this +  point* (-1);
    }

Point operator*(double scalar, const Point& point) {
    return point * scalar;
}
