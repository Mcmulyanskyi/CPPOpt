#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <iomanip>
class Point {
protected:
    std::vector<double> coordinates;
    size_t dim;
public:
    Point(size_t Dim) : coordinates(Dim, 0.0),dim(Dim) {}
    Point(const std::vector<double>& coords): coordinates(coords),dim(coords.size()) {
    }
    Point() : coordinates(), dim(0) {}
     size_t getDim() const {
        return dim;
    }
    double operator[](size_t i) const {
        return coordinates.at(i);
    }
    double scalar(const Point& another) const {
        if (dim != another.dim) throw std::invalid_argument("Point dimensions differ");
        double result = 0;
        for (size_t i = 0; i < dim; ++i) {
            result += this->operator[](i) * another[i];
        }
        return result;
    }
    double norm() const {
        return std::sqrt(this->scalar(*this));
    }
    Point operator+(const Point& point) const {
        if (dim != point.dim) throw std::invalid_argument("Point dimensions differ");
        std::vector<double> answer = std::vector<double>(dim);
        for (size_t i = 0; i < dim; ++i) {
            answer[i] = this->operator[](i) + point[i];
        }
        return Point(answer);
    }
    Point operator*(double scalar) const {
        std::vector<double> answer = std::vector<double>(dim);
        for (size_t i = 0; i < dim; ++i) {
            answer[i] = scalar * this->operator[](i);
        }
        return Point(answer);
    }
    Point operator-(const Point& point) const {
        return *this +  point* (-1);
    }
    friend Point operator*(double scalar, const Point& point);
};
Point operator*(double scalar, const Point& point) {
    return point * scalar;
}
class RectArea {
    Point lower_, upper_;
public:
    RectArea(const Point& lower, const Point& upper) : lower_(lower), upper_(upper) {
        if (lower.getDim() == 0 || lower.getDim() != upper.getDim())
            throw std::invalid_argument("Invalid area dimension");
        for (size_t i = 0; i < getDim(); ++i)
            if (!std::isfinite(lower[i]) || !std::isfinite(upper[i]) || lower[i] > upper[i])
                throw std::invalid_argument("Invalid area bounds");
    }
    size_t getDim() const { return lower_.getDim(); }
    bool contains(const Point& p) const {
        if (p.getDim() != getDim()) return false;
        for (size_t i = 0; i < getDim(); ++i)
            if (!std::isfinite(p[i]) || p[i] < lower_[i] || p[i] > upper_[i]) return false;
        return true;
    }
    Point project(const Point& p) const {
        if (p.getDim() != getDim()) throw std::invalid_argument("Area dimension mismatch");
        std::vector<double> result(getDim());
        for (size_t i = 0; i < getDim(); ++i) {
            if (!std::isfinite(p[i])) throw std::runtime_error("Non-finite coordinate");
            result[i] = std::max(lower_[i], std::min(upper_[i], p[i]));
        }
        return Point(result);
    }
};
class AbstractFunction {
public:
    AbstractFunction() = default;
    virtual size_t getDimension() const = 0;
	virtual double operator()(const Point& point) const = 0;
	virtual Point grad(const Point& point) const = 0;
	virtual ~AbstractFunction() = default;

};

class Matrix {
protected:
    std::vector<std::vector<double>> matrix;
public:
    Matrix(const std::vector<std::vector<double>>& Matrix) : matrix(Matrix)  {
        if (matrix.empty()) throw std::invalid_argument("Empty matrix");
        for (const auto& row : matrix) {
            if (row.size() != matrix.size()) throw std::invalid_argument("Matrix must be square");
            for (double value : row)
                if (!std::isfinite(value)) throw std::invalid_argument("Non-finite matrix element");
        }
    }
    size_t getDim() const { return matrix.size(); }
    bool isSymmetric() const {
        for (size_t i = 0; i < matrix.size(); ++i)
            for (size_t j = 0; j < i; ++j)
                if (matrix[i][j] != matrix[j][i]) return false;
        return true;
    }
    Point operator*(const Point& point) const{
        if (point.getDim() != matrix.size()) throw std::invalid_argument("Matrix dimension mismatch");
        size_t len = point.getDim();
        std::vector<double> answer = std::vector<double>(len);
        for (size_t i = 0; i < matrix.size(); ++i) {
            for (size_t j = 0; j < len; ++j) {
                answer[i] += matrix[i][j] * point[j];
            }
        }
        return Point(answer);
    }
    //transpose и т.д. + 
};

struct State {
    Point prevPoint;
    Point curPoint;
    Point cur_grad;
    double prev_func = 0;
    double cur_func = 0;
    double best_func = 0;
    double projected_grad_norm = 0;
    size_t iter = 0;
    size_t last_improvement = 0;
};
struct OptimizationResult {
    Point point;
    double value;
    size_t iterations;
    std::string stop_reason;
    std::vector<Point> trajectory;
};
class AbstractStopCriterion {
protected:
public:
    AbstractStopCriterion() = default;
    virtual ~AbstractStopCriterion() = default;
    virtual std::string name() const = 0;
    virtual bool stop(const State& opt_state) const = 0;
};
class AbstractOptimizer {
protected:
    State state;
    const AbstractFunction* current_function_ = nullptr;
    const RectArea* current_area_ = nullptr;
public:
    AbstractOptimizer() = default;
    virtual ~AbstractOptimizer() = default;
    OptimizationResult optimize(const AbstractFunction& function,const AbstractStopCriterion& criterion,const RectArea& area, size_t maxSteps, double lr,const Point& startPoint) {
        if (function.getDimension() != startPoint.getDim() || area.getDim() != startPoint.getDim())
            throw std::invalid_argument("Function, area and start dimensions must agree");
        if (!area.contains(startPoint)) throw std::invalid_argument("Start point outside area");
        if (!std::isfinite(lr) || lr <= 0 || maxSteps == 0)
            throw std::invalid_argument("Step and iteration limit must be positive");
        current_function_ = &function;
        current_area_ = &area;
        state.curPoint = startPoint;
        state.prevPoint = startPoint;
        state.iter = 0;
        initialize();
        state.prev_func = state.cur_func;
        state.best_func = state.cur_func;
        state.last_improvement = 0;
        validateState();
        updateProjectedGradient(lr);
        std::vector<Point> trajectory{startPoint};
        if (criterion.stop(state))
            return {state.curPoint, state.cur_func, state.iter, criterion.name(), trajectory};
        for (size_t i = 0; i < maxSteps; ++i) {
            step(lr);
            validateState();
            updateProjectedGradient(lr);
            if (state.cur_func < state.best_func) {
                state.best_func = state.cur_func;
                state.last_improvement = state.iter;
            }
            trajectory.push_back(state.curPoint);
            if (criterion.stop(state)) {
                return {state.curPoint, state.cur_func, state.iter, criterion.name(), trajectory};
            }
        }
        return {state.curPoint, state.cur_func, state.iter, "Iteration limit", trajectory};
    }
private:
    virtual void initialize() = 0;
    void validateState() const {
        if (!std::isfinite(state.cur_func) || !std::isfinite(state.cur_grad.norm()))
            throw std::runtime_error("Non-finite function or gradient");
    }
    void updateProjectedGradient(double lr) {
        state.projected_grad_norm =
            (state.curPoint - current_area_->project(state.curPoint - lr * state.cur_grad)).norm() / lr;
    }
    virtual void step(double lr) = 0;
};
class NesterovAG : public AbstractOptimizer {
public:
private:
    virtual void initialize() override {
        state.cur_func = current_function_->operator()(state.curPoint);
        state.cur_grad = current_function_->grad(state.curPoint);
        state.iter = 0;
    }
    virtual void step(double lr) override {
        double k = static_cast<double>(state.iter);
        double beta_k = (k - 1.0) / (k + 2.0);
        if (k == 0.0) beta_k = 0.0;
        Point y_k = current_area_->project(state.curPoint + beta_k * (state.curPoint - state.prevPoint));
        Point grad_at_y = current_function_->grad(y_k);
        Point x_new = current_area_->project(y_k - lr * grad_at_y);
        state.prevPoint = state.curPoint;
        state.prev_func = state.cur_func;
        state.curPoint = x_new;
        state.cur_func = current_function_->operator()(state.curPoint);
        state.cur_grad = current_function_->grad(state.curPoint); 
        state.iter++;
    }
};

class QuadraticFunction: public AbstractFunction {
private:
    Matrix matrix;
    Point b;
public:
    QuadraticFunction(const std::vector<std::vector<double>>& Matrix_, const std::vector<double> b_) : matrix(Matrix_), b(b_) {
        if (matrix.getDim() != b.getDim() || !matrix.isSymmetric())
            throw std::invalid_argument("Quadratic function requires a symmetric matrix matching b");
        for (double value : b_)
            if (!std::isfinite(value)) throw std::invalid_argument("Non-finite linear coefficient");
    }
    size_t getDimension() const override { return b.getDim(); }
    //функция вида x^t*A*x
    virtual double operator()(const Point& point) const override{
        return point.scalar(matrix * point)/2 + b.scalar(point);
    }
    virtual Point grad(const Point& point) const override {
        //симметричная считаем(для простоты)
        return matrix * point + b;
    }
};
class GradientNormCriterion : public AbstractStopCriterion {
private:
    double tolerance_;
public:
    GradientNormCriterion(double tolerance) : tolerance_(tolerance) {
        if (!std::isfinite(tolerance) || tolerance <= 0) throw std::invalid_argument("Invalid tolerance");
    }
    std::string name() const override { return "Projected gradient tolerance"; }
    bool stop(const State& opt_state) const override {
        return opt_state.projected_grad_norm < tolerance_;
    }
};

// Small change between consecutive iterates; distinct from the ambiguous j criterion in the notes.
class FunctionChangeCriterion : public AbstractStopCriterion {
    double tolerance_;
public:
    explicit FunctionChangeCriterion(double tolerance) : tolerance_(tolerance) {
        if (!std::isfinite(tolerance) || tolerance <= 0) throw std::invalid_argument("Invalid tolerance");
    }
    bool stop(const State& s) const override {
        return s.iter > 0 && std::abs(s.cur_func - s.prev_func) < tolerance_;
    }
    std::string name() const override { return "Function change tolerance"; }
};

class NoImprovementCriterion : public AbstractStopCriterion {
    size_t patience_;
public:
    explicit NoImprovementCriterion(size_t patience) : patience_(patience) {
        if (patience == 0) throw std::invalid_argument("Patience must be positive");
    }
    bool stop(const State& s) const override { return s.iter - s.last_improvement >= patience_; }
    std::string name() const override { return "No improvement limit"; }
};


int main() try {
    std::vector<std::vector<double>> A = {{4.0, 1.0, 0.0},{1.0, 3.0, 1.0},{0.0, 1.0, 2.0}};
    std::vector<double> b_vec = { -5.0, -5.0, -3.0 };
    QuadraticFunction func(A, b_vec);
    GradientNormCriterion criterion(1e-5);
    NesterovAG optimizer;
    RectArea area(Point(std::vector<double>{-5, -5, -5}), Point(std::vector<double>{5, 5, 5}));
    Point startPoint(std::vector<double>{3, 3, 3});
    OptimizationResult report = optimizer.optimize(func, criterion, area, 10000, 0.15, startPoint);
    Point result = report.point;
    std::cout << std::setprecision(10);
    std::cout << "Result: [" << result[0] << ", " << result[1] << ", " << result[2] << "]"<<std::endl;
    std::cout << "Expected: [1, 1, 1]"<<std::endl;
    std::cout << "Function value: " << func(result) << std::endl;
    std::cout << "Iterations: " << report.iterations << '\n';
    std::cout << "Stop reason: " << report.stop_reason << '\n';
    return 0;
} catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
}
