#pragma once

#include "AbstractFunction.h"
#include "AbstractOptimizer.h"
#include "AbstractStopCriterion.h"
#include <memory>
#include <string>
#include <vector>

enum class FunctionId { Saddle2D, Convex2D, Himmelblau, Quadratic3D, Quadratic4D };
enum class MethodId { RandomSearch, Nesterov };
enum class CriterionId { NoImprovement, GradientNorm, FunctionChange, IterationLimit };

struct FunctionInfo {
    FunctionId id;
    std::string name;
    std::size_t dimension;
    Point lower, upper, start;
    double recommendedStep;
};
struct MethodInfo { MethodId id; std::string name; };
struct CriterionInfo { CriterionId id; std::string name; };

/** Shared, Qt-independent lists and object creation for console and GUI. */
namespace OptimizationCatalog {
    const std::vector<FunctionInfo>& functions();
    const std::vector<MethodInfo>& methods();
    const std::vector<CriterionInfo>& criteria();
    const FunctionInfo& functionInfo(FunctionId id);
    std::shared_ptr<const AbstractFunction> createFunction(FunctionId id);
    std::unique_ptr<AbstractOptimizer> createOptimizer(
        MethodId id, unsigned int seed = 42, double globalProbability = 0.2);
    std::unique_ptr<AbstractStopCriterion> createCriterion(
        CriterionId id, double tolerance, std::size_t patience, std::size_t iterationLimit);
}
