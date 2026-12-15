#pragma once

#include "AbstractOptimizer.h"
#include <random>

class StochasticOptimizer : public AbstractOptimizer {
    std::mt19937 generator_;
    double global_probability_;

    void initialize() override;

    void step(double radius) override;

public:
    explicit StochasticOptimizer(unsigned int seed, double globalProbability = 0.2);
};
