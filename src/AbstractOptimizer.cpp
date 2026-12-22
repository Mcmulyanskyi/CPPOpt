#include "AbstractOptimizer.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

OptimizationResult AbstractOptimizer::optimize(const AbstractFunction& function,const AbstractStopCriterion& criterion,const AbstractArea& area, std::size_t maxSteps, double lr,const Point& startPoint) {
        if (function.getDimension() != startPoint.getDim() || area.getDim() != startPoint.getDim())
            throw std::invalid_argument("Function, area and start dimensions must agree");
        if (!area.contains(startPoint)) throw std::invalid_argument("Start point outside area");
        if (!std::isfinite(lr) || lr <= 0 || maxSteps == 0)
            throw std::invalid_argument("Step and iteration limit must be positive");
        current_function_ = &function;
        current_area_ = &area;
        state.curPoint = startPoint;
        state.prevPoint = startPoint;
        state.iter = 0;
        initialize();
        state.prev_func = state.cur_func;
        state.best_func = state.cur_func;
        state.last_improvement = 0;
        state.small_changes = 0;
        validateState();
        updateProjectedGradient(lr);
        std::vector<Point> trajectory{startPoint};
        if (criterion.stop(state))
            return {state.curPoint, state.cur_func, state.iter, criterion.name(), trajectory};
        for (std::size_t i = 0; i < maxSteps; ++i) {
            step(lr);
            validateState();
            updateProjectedGradient(lr);
            if (state.cur_func < state.best_func) {
                state.best_func = state.cur_func;
                state.last_improvement = state.iter;
            }
            trajectory.push_back(state.curPoint);
            criterion.update(state);
            if (criterion.stop(state)) {
                return {state.curPoint, state.cur_func, state.iter, criterion.name(), trajectory};
            }
        }
        return {state.curPoint, state.cur_func, state.iter, "Iteration limit", trajectory};
    }

void AbstractOptimizer::validateState() const {
        if (!std::isfinite(state.cur_func) || !std::isfinite(state.cur_grad.norm()))
            throw std::runtime_error("Non-finite function or gradient");
    }

void AbstractOptimizer::updateProjectedGradient(double lr) {
        state.projected_grad_norm =
            (state.curPoint - current_area_->project(state.curPoint - lr * state.cur_grad)).norm() / lr;
    }
