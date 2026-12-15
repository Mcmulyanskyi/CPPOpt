/** @file BallArea.h
 * @brief Замкнутый евклидов шар с равномерной генерацией по объёму.
 */
#pragma once

#include "AbstractArea.h"

/** @brief Замкнутый евклидов шар с равномерной генерацией по объёму. */
class BallArea : public AbstractArea {
    Point center_;
    double radius_;
public:
    /** @brief Создаёт шар с центром center и конечным положительным radius. @throws std::invalid_argument При неверном радиусе или пустом центре. */
    BallArea(const Point& center, double radius);
    /** @brief Возвращает размерность области. */
    std::size_t getDim() const override;
    /** @brief Проверяет принадлежность точки p области, включая границу. */
    bool contains(const Point& p) const override;
    /** @brief Возвращает евклидову проекцию точки p на область. */
    Point project(const Point& p) const override;
    /** @brief Генерирует равномерную точку области; изменяет состояние generator. */
    Point randomPoint(std::mt19937& generator) const override;
};
