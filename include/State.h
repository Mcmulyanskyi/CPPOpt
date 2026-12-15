#pragma once

#include "Point.h"

struct State {
    Point prevPoint;
    Point curPoint;
    Point cur_grad;
    double prev_func = 0;
    double cur_func = 0;
    double best_func = 0;
    double projected_grad_norm = 0;
    std::size_t iter = 0;
    std::size_t last_improvement = 0;
};
