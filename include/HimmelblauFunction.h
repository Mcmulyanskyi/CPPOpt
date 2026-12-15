/** @file HimmelblauFunction.h
 * @brief Функция Химмельблау (x*x+y-11)^2 + (x+y*y-7)^2 с четырьмя минимумами.
 */
#pragma once

#include "AbstractFunction.h"

/** @brief Функция Химмельблау (x*x+y-11)^2 + (x+y*y-7)^2 с четырьмя минимумами. */
class HimmelblauFunction : public AbstractFunction {
public:
    /** @brief Возвращает размерность целевой функции. */
    std::size_t getDimension() const override;
    /** @brief Вычисляет значение функции в point. */
    double operator()(const Point& point) const override;
    /** @brief Вычисляет аналитический градиент в point. */
    Point grad(const Point& point) const override;
};
