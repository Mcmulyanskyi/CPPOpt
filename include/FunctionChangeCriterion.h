/** @file FunctionChangeCriterion.h
 * @brief Остановка при abs(f_k - f_(k-1)) < tolerance после хотя бы одного шага.
 */
#pragma once

#include "AbstractStopCriterion.h"

/** @brief Остановка при abs(f_k - f_(k-1)) < tolerance после хотя бы одного шага.
 * @note При отклонённом случайном предложении разность равна нулю.
 * Это сравнение соседних значений, а не неоднозначный критерий с j из конспекта. */
class FunctionChangeCriterion : public AbstractStopCriterion {
    double tolerance_;
public:
    /** @brief Задаёт конечную положительную tolerance. @throws std::invalid_argument При неверной точности. */
    explicit FunctionChangeCriterion(double tolerance);
    /** @brief Проверяет выполнение критерия по переданному состоянию. */
    bool stop(const State& s) const override;
    /** @brief Возвращает название причины остановки. */
    std::string name() const override;
};
