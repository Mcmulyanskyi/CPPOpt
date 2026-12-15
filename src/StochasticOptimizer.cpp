#include "StochasticOptimizer.h"
#include "BallArea.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

void StochasticOptimizer::initialize()  {
        state.cur_func = (*current_function_)(state.curPoint);
        state.cur_grad = current_function_->grad(state.curPoint);
    }

void StochasticOptimizer::step(double radius)  {
        std::bernoulli_distribution chooseGlobal(global_probability_);
        Point candidate = chooseGlobal(generator_)
            ? current_area_->randomPoint(generator_)
            : BallArea(state.curPoint, radius).randomPoint(generator_);

        state.prevPoint = state.curPoint;
        state.prev_func = state.cur_func;
        // An infeasible local proposal is rejected and still counts as an iteration.
        if (current_area_->contains(candidate)) {
            double value = (*current_function_)(candidate);
            if (!std::isfinite(value)) throw std::runtime_error("Non-finite candidate value");
            if (value < state.cur_func) {
                state.curPoint = candidate;
                state.cur_func = value;
            }
        }
        state.cur_grad = current_function_->grad(state.curPoint);
        ++state.iter;
    }

StochasticOptimizer::StochasticOptimizer(unsigned int seed, double globalProbability)
        : generator_(seed), global_probability_(globalProbability) {
        if (!std::isfinite(globalProbability) || globalProbability < 0 || globalProbability > 1)
            throw std::invalid_argument("Probability must be in [0, 1]");
    }
