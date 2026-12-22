#include "QuadraticFunction.h"
#include "RectArea.h"
#include "NesterovAG.h"
#include "StochasticOptimizer.h"
#include "GradientNormCriterion.h"
#include "NoImprovementCriterion.h"
#include "BallArea.h"
#include "FunctionChangeCriterion.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <cassert>
// Test the shared catalog through the same abstract interfaces as the UI.
#include "OptimizationCatalog.h"
#include "HimmelblauFunction.h"

int main() {
    QuadraticFunction f({{4,1,0},{1,3,1},{0,1,2}}, {-5,-5,-3});
    RectArea area(Point(std::vector<double>{-5,-5,-5}), Point(std::vector<double>{5,5,5}));
    NesterovAG opt;
    GradientNormCriterion gradient(1e-5);
    auto r = opt.optimize(f, gradient, area, 10000, 0.15, Point(3));
    assert((r.point - Point(std::vector<double>{1,1,1})).norm() < 1e-4);
    assert(std::abs(r.value + 6.5) < 1e-8);
    assert(r.trajectory.size() == r.iterations + 1);
    r = opt.optimize(f, gradient, area, 10, 0.15, Point(std::vector<double>{1,1,1}));
    assert(r.iterations == 0);
    r = opt.optimize(f, gradient, area, 1, 0.15, Point(3));
    assert(r.iterations == 1 && r.stop_reason == "Iteration limit");
    QuadraticFunction boundary({{2,0},{0,2}}, {-4,-4});
    RectArea box(Point(std::vector<double>{0,0}), Point(std::vector<double>{1,1}));
    r = opt.optimize(boundary, gradient, box, 1000, 0.2, Point(2));
    assert((r.point - Point(std::vector<double>{1,1})).norm() < 1e-5);
    for (const auto& p : r.trajectory) assert(box.contains(p));
    FunctionChangeCriterion change(1e-9);
    r = opt.optimize(f, change, area, 10000, 0.15, Point(3));
    assert(r.stop_reason == change.name());
    QuadraticFunction constant({{0,0},{0,0}}, {0,0});
    auto series = OptimizationCatalog::createCriterion(CriterionId::FunctionChange,0.5,3,100);
    StochasticOptimizer randomSearch(42,0.2);
    for (int run = 0; run < 2; ++run) {
        r = randomSearch.optimize(constant,*series,box,100,0.2,Point(2));
        assert(r.iterations == 3 && r.stop_reason == series->name());
    }
    r = randomSearch.optimize(constant,*series,box,2,0.2,Point(2));
    assert(r.iterations == 2 && r.stop_reason == "Iteration limit");
    State sequence;
    sequence.cur_func = 5;
    for (double delta : {-0.25, 0.0, -0.5, -0.125, 0.0, -0.25}) {
        sequence.prev_func = sequence.cur_func;
        sequence.cur_func += delta;
        ++sequence.iter;
        series->update(sequence);
        assert(series->stop(sequence) == (sequence.iter == 6));
    }
    NoImprovementCriterion patience(3);
    r = opt.optimize(constant, patience, box, 100, 0.2, Point(2));
    assert(r.iterations == 3);
    bool rejected = false;
    try { opt.optimize(f, gradient, area, 100, 0.15, Point(2)); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
    std::mt19937 generator(42);
    BallArea ball(Point(3), 0.5);
    for (int i = 0; i < 1000; ++i) {
        assert(ball.contains(ball.randomPoint(generator)));
        assert(area.contains(area.randomPoint(generator)));
    }
    for (double probability : {0.0, 0.2, 1.0}) {
        StochasticOptimizer first(42, probability), second(42, probability);
        NoImprovementCriterion longPatience(10001);
        auto a = first.optimize(f, longPatience, area, 10000, 0.3, Point(3));
        auto b = second.optimize(f, longPatience, area, 10000, 0.3, Point(3));
        assert(a.iterations == 10000);
        assert(a.trajectory.size() == a.iterations + 1);
        assert(a.value < f(Point(3)));
        for (size_t i = 0; i < a.trajectory.size(); ++i) {
            assert(area.contains(a.trajectory[i]));
            assert((a.trajectory[i] - b.trajectory[i]).norm() == 0);
            if (i > 0) {
                assert(f(a.trajectory[i]) <= f(a.trajectory[i - 1]));
                if (probability == 0)
                    assert((a.trajectory[i] - a.trajectory[i - 1]).norm() <= 0.3 + 1e-12);
            }
        }
    }
    auto himmelblau = OptimizationCatalog::createFunction(FunctionId::Himmelblau);
    assert(OptimizationCatalog::referenceMinima2D(FunctionId::Saddle2D).empty());
    auto convexReference = OptimizationCatalog::referenceMinima2D(FunctionId::Convex2D);
    assert(convexReference.size() == 1);
    assert(convexReference[0][0] == 1 && convexReference[0][1] == 1);
    auto himmelblauReference = OptimizationCatalog::referenceMinima2D(FunctionId::Himmelblau);
    assert(himmelblauReference.size() == 4);
    for (const Point& p : himmelblauReference) assert((*himmelblau)(p) < 1e-24);
    assert((*himmelblau)(Point(std::vector<double>{3,2})) == 0);
    for (const auto& xy : std::vector<std::vector<double>>{{-4,-3},{0,0},{2,3}}) {
        Point p(xy);
        Point derivative = himmelblau->grad(p);
        for (size_t i = 0; i < 2; ++i) {
            auto plus = xy, minus = xy;
            plus[i] += 1e-5;
            minus[i] -= 1e-5;
            double numeric = ((*himmelblau)(Point(plus))-(*himmelblau)(Point(minus)))/2e-5;
            assert(std::abs(derivative[i]-numeric)<1e-5);
        }
    }
    const auto& info = OptimizationCatalog::functionInfo(FunctionId::Himmelblau);
    RectArea himmelblauArea(info.lower,info.upper);
    auto nesterov = OptimizationCatalog::createOptimizer(MethodId::Nesterov);
    std::vector<Point> minima;
    for (const auto& xy : std::vector<std::vector<double>>{{3,1},{-3,3},{-4,-3},{4,-2}}) {
        auto minimum = nesterov->optimize(*himmelblau,gradient,himmelblauArea,
            10000,info.recommendedStep,Point(xy));
        assert(minimum.value < 1e-8);
        for (const auto& previous : minima) assert((minimum.point-previous).norm()>1);
        minima.push_back(minimum.point);
    }
    for (const auto& item : OptimizationCatalog::functions()) {
        auto fn = OptimizationCatalog::createFunction(item.id);
        assert(fn->getDimension() == item.dimension);
        assert(item.lower.getDim() == item.dimension && item.upper.getDim() == item.dimension);
        assert(RectArea(item.lower,item.upper).contains(item.start));
    }
    auto four = OptimizationCatalog::createFunction(FunctionId::Quadratic4D);
    const auto& fourInfo = OptimizationCatalog::functionInfo(FunctionId::Quadratic4D);
    auto fourResult = nesterov->optimize(*four,gradient,RectArea(fourInfo.lower,fourInfo.upper),
        10000,fourInfo.recommendedStep,fourInfo.start);
    assert((fourResult.point-Point(std::vector<double>{1,1,1,1})).norm()<1e-4);
    for (const auto& entry : OptimizationCatalog::criteria())
        assert(OptimizationCatalog::createCriterion(entry.id,1e-5,10,100));
    std::cout << "All optimizer checks passed\n";
}
