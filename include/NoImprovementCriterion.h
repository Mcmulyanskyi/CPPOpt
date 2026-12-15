#pragma once

#include "AbstractStopCriterion.h"

class NoImprovementCriterion : public AbstractStopCriterion {
    std::size_t patience_;
public:
    explicit NoImprovementCriterion(std::size_t patience);
    bool stop(const State& s) const override;
    std::string name() const override;
};
