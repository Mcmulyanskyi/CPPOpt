#pragma once

#include "AbstractArea.h"

class RectArea : public AbstractArea {
    Point lower_, upper_;
public:
    RectArea(const Point& lower, const Point& upper);
    std::size_t getDim() const override;
    bool contains(const Point& p) const override;
    Point project(const Point& p) const override;
    Point randomPoint(std::mt19937& generator) const override;
};
