#include "NesterovAG.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

void NesterovAG::initialize()  {
        state.cur_func = current_function_->operator()(state.curPoint);
        state.cur_grad = current_function_->grad(state.curPoint);
        state.iter = 0;
    }

void NesterovAG::step(double lr)  {
        double k = static_cast<double>(state.iter);
        double beta_k = (k - 1.0) / (k + 2.0);
        if (k == 0.0) beta_k = 0.0;
        Point y_k = state.curPoint + beta_k * (state.curPoint - state.prevPoint);
        Point grad_at_y = current_function_->grad(y_k);
        Point x_new = current_area_->project(y_k - lr * grad_at_y);
        state.prevPoint = state.curPoint;
        state.prev_func = state.cur_func;
        state.curPoint = x_new;
        state.cur_func = current_function_->operator()(state.curPoint);
        state.cur_grad = current_function_->grad(state.curPoint); 
        state.iter++;
    }
