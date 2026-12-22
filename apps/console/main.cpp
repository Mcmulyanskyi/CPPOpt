#include "OptimizationCatalog.h"
#include "RectArea.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
struct EndOfInput {};

template<class T>
T readNumber(const std::string& prompt, T fallback, T minimum, T maximum) {
    for (;;) {
        std::cout << prompt << " [" << fallback << "]: ";
        std::string line;
        if (!std::getline(std::cin,line)) throw EndOfInput{};
        if (line.find_first_not_of(" \t\r") == std::string::npos) return fallback;
        std::replace(line.begin(),line.end(),',','.');
        std::istringstream input(line);
        T value;
        if ((input >> value) && (input >> std::ws).eof() &&
            std::isfinite(static_cast<double>(value)) && value >= minimum && value <= maximum)
            return value;
        std::cout << "Enter a number in [" << minimum << ", " << maximum << "].\n";
    }
}

void printPoint(const Point& point) {
    std::cout << '[';
    for (std::size_t i=0; i<point.getDim(); ++i) {
        if (i) std::cout << ", ";
        std::cout << point[i];
    }
    std::cout << ']';
}

void runOnce(const FunctionInfo& info) {
    const auto& methods = OptimizationCatalog::methods();
    std::cout << "\nMethod:\n";
    for (std::size_t i=0; i<methods.size(); ++i)
        std::cout << i+1 << ". " << methods[i].name << '\n';
    const auto method = methods[readNumber<int>("Method",1,1,static_cast<int>(methods.size()))-1].id;
    const bool random = method == MethodId::RandomSearch;

    std::cout << "\nDefault area: ";
    printPoint(info.lower);
    std::cout << " to ";
    printPoint(info.upper);
    std::cout << "\n1. Use default area\n2. Enter bounds\n";
    int areaChoice = readNumber<int>("Area",1,1,2);
    std::vector<double> lower(info.dimension), upper(info.dimension), start(info.dimension);
    for (std::size_t i=0; i<info.dimension; ++i) {
        lower[i] = info.lower[i];
        upper[i] = info.upper[i];
        if (areaChoice == 2) {
            for (;;) {
                const std::string coord = std::to_string(i+1);
                lower[i] = readNumber<double>("Lower bound " + coord,info.lower[i],-1e6,1e6);
                upper[i] = readNumber<double>("Upper bound " + coord,info.upper[i],-1e6,1e6);
                if (lower[i] < upper[i]) break;
                std::cout << "Lower bound must be smaller than upper bound. Try again.\n";
            }
        }
    }
    std::cout << "\nStarting point:\n";
    for (std::size_t i=0; i<info.dimension; ++i) {
        double fallback = info.start[i];
        if (fallback < lower[i] || fallback > upper[i]) fallback = (lower[i]+upper[i])/2;
        start[i] = readNumber<double>("Coordinate " + std::to_string(i+1),fallback,lower[i],upper[i]);
    }
    double step;
    double probability = 0.2;
    int seed = 42;
    if (random) {
        step = readNumber<double>("Local ball radius",0.2,1e-12,1e6);
        probability = readNumber<double>("Probability of sampling from the entire area",0.2,0,1);
        seed = readNumber<int>("Random seed",42,0,2147483647);
    } else {
        step = readNumber<double>("Nesterov step",info.recommendedStep,1e-12,10);
    }
    const auto& criteria = OptimizationCatalog::criteria();
    std::cout << "\nStop criterion (iteration limit is always active):\n";
    for (std::size_t i=0; i<criteria.size(); ++i)
        std::cout << i+1 << ". " << criteria[i].name << '\n';
    auto criterionId = criteria[readNumber<int>("Criterion",random?1:2,1,static_cast<int>(criteria.size()))-1].id;
    double tolerance = 1e-5;
    int patience = 3000;
    if (criterionId == CriterionId::NoImprovement)
        patience = readNumber<int>("Iterations without improvement",3000,1,100000);
    if (criterionId == CriterionId::GradientNorm || criterionId == CriterionId::FunctionChange)
        tolerance = readNumber<double>("Tolerance",1e-5,1e-12,1e6);
    if (criterionId == CriterionId::FunctionChange)
        patience = readNumber<int>("Consecutive steps with |change| below tolerance",3000,1,100000);
    int limit = readNumber<int>("Maximum iterations",random?30000:10000,1,100000);
    auto function = OptimizationCatalog::createFunction(info.id);
    auto optimizer = OptimizationCatalog::createOptimizer(method,seed,probability);
    auto criterion = OptimizationCatalog::createCriterion(criterionId,tolerance,patience,limit);
    auto result = optimizer->optimize(*function,*criterion,RectArea(Point(lower),Point(upper)),
                                      limit,step,Point(start));
    std::cout << "\nResult: ";
    printPoint(result.point);
    std::cout << "\nFunction value: " << result.value
              << "\nIterations: " << result.iterations
              << "\nStop reason: " << result.stop_reason << "\n\n";
}
}

int main() {
    std::cout << std::setprecision(10)
              << "CPPOpt console\nEnter accepts the default in brackets. Decimal separator: dot or comma.\n";
    try {
        for (;;) {
            const auto& functions = OptimizationCatalog::functions();
            std::cout << "\nFunction:\n0. Exit\n";
            for (std::size_t i=0; i<functions.size(); ++i)
                std::cout << i+1 << ". " << functions[i].name << " (" << functions[i].dimension << "D)\n";
            int choice = readNumber<int>("Function",1,0,static_cast<int>(functions.size()));
            if (choice == 0) return 0;
            try { runOnce(functions[choice-1]); }
            catch (const std::exception& error) { std::cout << "Error: " << error.what() << '\n'; }
        }
    } catch (const EndOfInput&) {
        std::cout << "\nInput closed.\n";
        return 0;
    }
}
