#pragma once

#include "State.h"
#include <string>

class AbstractStopCriterion {
protected:
public:
    AbstractStopCriterion() = default;
    virtual ~AbstractStopCriterion() = default;
    virtual std::string name() const = 0;
    virtual bool stop(const State& opt_state) const = 0;
};
