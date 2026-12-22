#include "OptimizationCatalog.h"
#include "QuadraticFunction.h"
#include "HimmelblauFunction.h"
#include "NesterovAG.h"
#include "StochasticOptimizer.h"
#include "GradientNormCriterion.h"
#include "FunctionChangeCriterion.h"
#include "NoImprovementCriterion.h"
#include <stdexcept>

namespace {
class IterationCriterion : public AbstractStopCriterion {
    std::size_t limit_;
public:
    explicit IterationCriterion(std::size_t limit) : limit_(limit) {
        if (limit == 0) throw std::invalid_argument("Iteration limit must be positive");
    }
    bool stop(const State& state) const override { return state.iter >= limit_; }
    std::string name() const override { return "Iteration limit"; }
};
Point point(std::initializer_list<double> values) { return Point(std::vector<double>(values)); }

}

const std::vector<FunctionInfo>& OptimizationCatalog::functions() {
    static const std::vector<FunctionInfo> items = {
        {FunctionId::Saddle2D,"Saddle: x^2 + 4xy + y^2",2,
         point({-1,-1}),point({1,1}),point({0,0}),0.1},
        {FunctionId::Convex2D,"Convex: 2x^2 + xy + y^2 - 5x - 3y",2,
         point({-1,-1}),point({1,1}),point({0,0}),0.1},
        {FunctionId::Himmelblau,"Himmelblau: (x^2+y-11)^2 + (x+y^2-7)^2",2,
         point({-6,-6}),point({6,6}),point({0,0}),0.001},
        {FunctionId::Quadratic3D,"Coupled convex quadratic (3D)",3,
         point({-5,-5,-5}),point({5,5,5}),point({3,3,3}),0.15},
        {FunctionId::Quadratic4D,"Coupled convex quadratic (4D)",4,
         point({-5,-5,-5,-5}),point({5,5,5,5}),point({3,3,3,3}),0.1}
    };
    return items;
}

const std::vector<MethodInfo>& OptimizationCatalog::methods() {
    static const std::vector<MethodInfo> items = {
        {MethodId::RandomSearch,"Random search"}, {MethodId::Nesterov,"Nesterov"}};
    return items;
}

const std::vector<CriterionInfo>& OptimizationCatalog::criteria() {
    static const std::vector<CriterionInfo> items = {
        {CriterionId::NoImprovement,"No improvement"},
        {CriterionId::GradientNorm,"Projected gradient"},
        {CriterionId::FunctionChange,"Function change"},
        {CriterionId::IterationLimit,"Iteration limit only"}};
    return items;
}

const FunctionInfo& OptimizationCatalog::functionInfo(FunctionId id) {
    for (const auto& item : functions()) if (item.id == id) return item;
    throw std::invalid_argument("Unknown function");
}

std::shared_ptr<const AbstractFunction> OptimizationCatalog::createFunction(FunctionId id) {
    switch (id) {
    case FunctionId::Saddle2D:
        return std::make_shared<QuadraticFunction>(std::vector<std::vector<double>>{{2,4},{4,2}},std::vector<double>{0,0});
    case FunctionId::Convex2D:
        return std::make_shared<QuadraticFunction>(std::vector<std::vector<double>>{{4,1},{1,2}},std::vector<double>{-5,-3});
    case FunctionId::Himmelblau: return std::make_shared<HimmelblauFunction>();
    case FunctionId::Quadratic3D:
        return std::make_shared<QuadraticFunction>(std::vector<std::vector<double>>{{4,1,0},{1,3,1},{0,1,2}},std::vector<double>{-5,-5,-3});
    case FunctionId::Quadratic4D:
        return std::make_shared<QuadraticFunction>(std::vector<std::vector<double>>{{4,1,0,0},{1,4,1,0},{0,1,4,1},{0,0,1,4}},std::vector<double>{-5,-6,-6,-5});
    }
    throw std::invalid_argument("Unknown function");
}

std::vector<Point> OptimizationCatalog::referenceMinima2D(FunctionId id) {
    switch (id) {
    case FunctionId::Saddle2D:
        return {}; // Unbounded below on R^2.
    case FunctionId::Convex2D:
        return {point({1,1})};
    case FunctionId::Himmelblau:
        // The four unconstrained global minima solve both squared terms = 0.
        return {point({3,2}),
                point({-2.805118086952745,3.131312518250573}),
                point({-3.779310253377747,-3.283185991286170}),
                point({3.584428340330492,-1.848126526964404})};
    default:
        throw std::invalid_argument("Reference minima require a 2D function");
    }
}

std::unique_ptr<AbstractOptimizer> OptimizationCatalog::createOptimizer(MethodId id, unsigned int seed, double probability) {
    switch (id) {
    case MethodId::RandomSearch: return std::unique_ptr<AbstractOptimizer>(new StochasticOptimizer(seed,probability));
    case MethodId::Nesterov: return std::unique_ptr<AbstractOptimizer>(new NesterovAG);
    }
    throw std::invalid_argument("Unknown method");
}

std::unique_ptr<AbstractStopCriterion> OptimizationCatalog::createCriterion(
    CriterionId id, double tolerance, std::size_t patience, std::size_t limit) {
    switch (id) {
    case CriterionId::NoImprovement: return std::unique_ptr<AbstractStopCriterion>(new NoImprovementCriterion(patience));
    case CriterionId::GradientNorm: return std::unique_ptr<AbstractStopCriterion>(new GradientNormCriterion(tolerance));
    case CriterionId::FunctionChange: return std::unique_ptr<AbstractStopCriterion>(new FunctionChangeCriterion(tolerance, patience));
    case CriterionId::IterationLimit: return std::unique_ptr<AbstractStopCriterion>(new IterationCriterion(limit));
    }
    throw std::invalid_argument("Unknown criterion");
}
