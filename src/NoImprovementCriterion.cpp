#include "NoImprovementCriterion.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

NoImprovementCriterion::NoImprovementCriterion(std::size_t patience) : patience_(patience) {
        if (patience == 0) throw std::invalid_argument("Patience must be positive");
    }

bool NoImprovementCriterion::stop(const State& s) const  { return s.iter - s.last_improvement >= patience_; }

std::string NoImprovementCriterion::name() const  { return "No improvement limit"; }
