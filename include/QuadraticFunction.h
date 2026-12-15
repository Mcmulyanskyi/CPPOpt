/** @file QuadraticFunction.h
 * @brief Функция f(x) = x^T A x / 2 + b^T x с симметричной матрицей A.
 */
#pragma once

#include "AbstractFunction.h"
#include "Matrix.h"

/** @brief Функция f(x) = x^T A x / 2 + b^T x с симметричной матрицей A. */
class QuadraticFunction: public AbstractFunction {
private:
    Matrix matrix;
    Point b;
public:
    /** @brief Копирует симметричную матрицу Matrix_ и вектор b_. @throws std::invalid_argument При несовпадении размерностей, несимметричной матрице или неконечных коэффициентах b_. */
    QuadraticFunction(const std::vector<std::vector<double>>& Matrix_, const std::vector<double> b_);
    /** @brief Возвращает размерность целевой функции. */
    std::size_t getDimension() const override;
    /** @brief Вычисляет значение функции в point. */
    virtual double operator()(const Point& point) const override;
    /** @brief Вычисляет аналитический градиент в point. */
    virtual Point grad(const Point& point) const override;
};
