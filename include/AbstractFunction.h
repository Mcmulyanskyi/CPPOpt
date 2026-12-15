/** @file AbstractFunction.h
 * @brief Интерфейс целевой функции и её аналитического градиента.
 */
#pragma once

#include "Point.h"

/** @brief Интерфейс целевой функции и её аналитического градиента. */
class AbstractFunction {
public:
    /** @brief Конструктор интерфейса. */
    AbstractFunction() = default;
    /** @brief Возвращает требуемую размерность аргумента. */
    virtual std::size_t getDimension() const = 0;
    /** @brief Вычисляет значение в point. Размерность point должна совпадать с getDimension(). */
	virtual double operator()(const Point& point) const = 0;
    /** @brief Возвращает градиент в point той же размерности, что и аргумент. */
	virtual Point grad(const Point& point) const = 0;
    /** @brief Конструктор интерфейса. */
	virtual ~AbstractFunction() = default;

};
