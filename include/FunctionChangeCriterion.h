#pragma once

#include "AbstractStopCriterion.h"

class FunctionChangeCriterion : public AbstractStopCriterion {
    double tolerance_;
public:
    explicit FunctionChangeCriterion(double tolerance);
    bool stop(const State& s) const override;
    std::string name() const override;
};
