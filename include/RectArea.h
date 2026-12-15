/** @file RectArea.h
 * @brief Замкнутый прямоугольник или параллелепипед с покоординатными границами.
 */
#pragma once

#include "AbstractArea.h"

/** @brief Замкнутый прямоугольник или параллелепипед с покоординатными границами. */
class RectArea : public AbstractArea {
    Point lower_, upper_;
public:
    /** @brief Создаёт область lower[i] <= x[i] <= upper[i]. @throws std::invalid_argument При пустой размерности, несовпадении размерностей или неверных границах. */
    RectArea(const Point& lower, const Point& upper);
    /** @brief Возвращает размерность области. */
    std::size_t getDim() const override;
    /** @brief Проверяет принадлежность точки p области, включая границу. */
    bool contains(const Point& p) const override;
    /** @brief Возвращает евклидову проекцию точки p на область. */
    Point project(const Point& p) const override;
    /** @brief Генерирует равномерную точку области; изменяет состояние generator. */
    Point randomPoint(std::mt19937& generator) const override;
};
