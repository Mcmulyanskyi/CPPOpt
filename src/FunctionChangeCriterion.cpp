#include "FunctionChangeCriterion.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

FunctionChangeCriterion::FunctionChangeCriterion(double tolerance) : tolerance_(tolerance) {
        if (!std::isfinite(tolerance) || tolerance <= 0) throw std::invalid_argument("Invalid tolerance");
    }

bool FunctionChangeCriterion::stop(const State& s) const  {
        return s.iter > 0 && std::abs(s.cur_func - s.prev_func) < tolerance_;
    }

std::string FunctionChangeCriterion::name() const  { return "Function change tolerance"; }
