#include "FunctionChangeCriterion.h"
#include <cmath>
#include <stdexcept>

FunctionChangeCriterion::FunctionChangeCriterion(double tolerance, std::size_t patience)
    : tolerance_(tolerance), patience_(patience) {
    if (!std::isfinite(tolerance) || tolerance <= 0) throw std::invalid_argument("Invalid tolerance");
    if (patience == 0) throw std::invalid_argument("Patience must be positive");
}

void FunctionChangeCriterion::update(State& s) const {
    if (std::abs(s.cur_func - s.prev_func) < tolerance_)
        ++s.small_changes;
    else
        s.small_changes = 0;
}

bool FunctionChangeCriterion::stop(const State& s) const {
    return s.small_changes >= patience_;
}

std::string FunctionChangeCriterion::name() const  { return "Function change tolerance"; }
