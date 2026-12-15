#include "BallArea.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

BallArea::BallArea(const Point& center, double radius) : center_(center), radius_(radius) {
        if (center.getDim() == 0 || !std::isfinite(radius) || radius <= 0)
            throw std::invalid_argument("Invalid ball");
    }

std::size_t BallArea::getDim() const  { return center_.getDim(); }

bool BallArea::contains(const Point& p) const  {
        return p.getDim() == getDim() && (p - center_).norm() <= radius_;
    }

Point BallArea::project(const Point& p) const  {
        Point offset = p - center_;
        double length = offset.norm();
        return length <= radius_ ? p : center_ + offset * (radius_ / length);
    }

Point BallArea::randomPoint(std::mt19937& generator) const  {
        std::normal_distribution<double> normal(0, 1);
        std::uniform_real_distribution<double> uniform(0, 1);
        std::vector<double> coords(getDim());
        double length;
        do {
            for (double& value : coords) value = normal(generator);
            length = Point(coords).norm();
        } while (length == 0);
        // Uniform direction and volume-uniform radius in dimension d.
        double distance = radius_ * std::pow(uniform(generator), 1.0 / getDim());
        return center_ + Point(coords) * (distance / length);
    }
