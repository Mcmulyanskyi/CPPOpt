#pragma once

#include "AbstractArea.h"
#include "AbstractFunction.h"
#include "AbstractStopCriterion.h"
#include "OptimizationResult.h"

class AbstractOptimizer {
protected:
    State state;
    const AbstractFunction* current_function_ = nullptr;
    const AbstractArea* current_area_ = nullptr;
public:
    AbstractOptimizer() = default;
    virtual ~AbstractOptimizer() = default;
    OptimizationResult optimize(const AbstractFunction& function,const AbstractStopCriterion& criterion,const AbstractArea& area, std::size_t maxSteps, double lr,const Point& startPoint);
private:
    virtual void initialize() = 0;
    void validateState() const;
    void updateProjectedGradient(double lr);
    virtual void step(double lr) = 0;
};
