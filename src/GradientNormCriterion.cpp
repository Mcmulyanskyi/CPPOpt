#include "GradientNormCriterion.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

GradientNormCriterion::GradientNormCriterion(double tolerance) : tolerance_(tolerance) {
        if (!std::isfinite(tolerance) || tolerance <= 0) throw std::invalid_argument("Invalid tolerance");
    }

std::string GradientNormCriterion::name() const  { return "Projected gradient tolerance"; }

bool GradientNormCriterion::stop(const State& opt_state) const  {
        return opt_state.projected_grad_norm < tolerance_;
    }
