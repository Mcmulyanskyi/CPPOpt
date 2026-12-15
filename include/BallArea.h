#pragma once

#include "AbstractArea.h"

class BallArea : public AbstractArea {
    Point center_;
    double radius_;
public:
    BallArea(const Point& center, double radius);
    std::size_t getDim() const override;
    bool contains(const Point& p) const override;
    Point project(const Point& p) const override;
    Point randomPoint(std::mt19937& generator) const override;
};
