#define main optimizer_demo_main
#include "main.cpp"
#undef main
#include <cassert>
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
    NoImprovementCriterion patience(3);
    r = opt.optimize(constant, patience, box, 100, 0.2, Point(2));
    assert(r.iterations == 3);
    bool rejected = false;
    try { opt.optimize(f, gradient, area, 100, 0.15, Point(2)); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
    std::cout << "All optimizer checks passed\n";
}
