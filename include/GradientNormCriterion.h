#pragma once

#include "AbstractStopCriterion.h"

class GradientNormCriterion : public AbstractStopCriterion {
private:
    double tolerance_;
public:
    GradientNormCriterion(double tolerance);
    std::string name() const override;
    bool stop(const State& opt_state) const override;
};
