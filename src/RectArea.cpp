#include "RectArea.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

RectArea::RectArea(const Point& lower, const Point& upper) : lower_(lower), upper_(upper) {
        if (lower.getDim() == 0 || lower.getDim() != upper.getDim())
            throw std::invalid_argument("Invalid area dimension");
        for (std::size_t i = 0; i < getDim(); ++i)
            if (!std::isfinite(lower[i]) || !std::isfinite(upper[i]) || lower[i] > upper[i])
                throw std::invalid_argument("Invalid area bounds");
    }

std::size_t RectArea::getDim() const  {
         return lower_.getDim(); }

bool RectArea::contains(const Point& p) const  {
        if (p.getDim() != getDim()) return false;
        for (std::size_t i = 0; i < getDim(); ++i)
            if (!std::isfinite(p[i]) || p[i] < lower_[i] || p[i] > upper_[i]) return false;
        return true;
    }

Point RectArea::project(const Point& p) const  {
        if (p.getDim() != getDim()) throw std::invalid_argument("Area dimension mismatch");
        std::vector<double> result(getDim());
        for (std::size_t i = 0; i < getDim(); ++i) {
            result[i] = std::max(lower_[i], std::min(upper_[i], p[i]));
        }
        return Point(result);
    }

Point RectArea::randomPoint(std::mt19937& generator) const  {
        std::vector<double> coords(getDim());
        for (std::size_t i = 0; i < getDim(); ++i) {
            std::uniform_real_distribution<double> distribution(lower_[i], upper_[i]);
            coords[i] = distribution(generator);
        }
        return Point(coords);
    }
