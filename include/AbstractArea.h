/** @file AbstractArea.h
 * @brief Интерфейс области: принадлежность, проекция и случайная точка.
 */
#pragma once

#include "Point.h"
#include <random>

/** @brief Интерфейс области: принадлежность, проекция и случайная точка. */
class AbstractArea {
public:
    /** @brief Виртуальный деструктор для удаления через интерфейс. */
    virtual ~AbstractArea() = default;
    /** @brief Возвращает размерность области. */
    virtual std::size_t getDim() const = 0;
    /** @brief Проверяет принадлежность point, включая границу. */
    virtual bool contains(const Point& point) const = 0;
    /** @brief Возвращает евклидову проекцию point на область. */
    virtual Point project(const Point& point) const = 0;
    /** @brief Возвращает равномерно распределённую по области точку; generator передаётся по ссылке и меняет состояние. */
    virtual Point randomPoint(std::mt19937& generator) const = 0;
};
