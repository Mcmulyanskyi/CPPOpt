/** @file NoImprovementCriterion.h
 * @brief Остановка после patience итераций без строгого улучшения лучшего значения.
 */
#pragma once

#include "AbstractStopCriterion.h"

/** @brief Остановка после patience итераций без строгого улучшения лучшего значения. */
class NoImprovementCriterion : public AbstractStopCriterion {
    std::size_t patience_;
public:
    /** @brief Задаёт положительное число итераций patience. @throws std::invalid_argument Если patience равно 0. */
    explicit NoImprovementCriterion(std::size_t patience);
    /** @brief Проверяет выполнение критерия по переданному состоянию. */
    bool stop(const State& s) const override;
    /** @brief Возвращает название причины остановки. */
    std::string name() const override;
};
