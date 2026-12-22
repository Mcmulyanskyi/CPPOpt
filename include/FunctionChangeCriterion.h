/** @file FunctionChangeCriterion.h
 * @brief Остановка после серии малых изменений функции.
 */
#pragma once

#include "AbstractStopCriterion.h"

/** @brief Остановка после patience шагов подряд с abs(f_k - f_(k-1)) < tolerance.
 * @note Отклонённое предложение даёт одно нулевое изменение. */
class FunctionChangeCriterion : public AbstractStopCriterion {
    double tolerance_;
    std::size_t patience_;
public:
    /** @brief Задаёт положительные допуск и длину серии. @throws std::invalid_argument При неверных параметрах. */
    explicit FunctionChangeCriterion(double tolerance, std::size_t patience = 1);
    /** @brief Увеличивает длину серии или сбрасывает её при достижении порога. */
    void update(State& s) const override;
    /** @brief Проверяет выполнение критерия по переданному состоянию. */
    bool stop(const State& s) const override;
    /** @brief Возвращает название причины остановки. */
    std::string name() const override;
};
