/** @file GradientNormCriterion.h
 * @brief Остановка при норме проецированного градиента меньше tolerance.
 */
#pragma once

#include "AbstractStopCriterion.h"

/** @brief Остановка при норме проецированного градиента меньше tolerance.
 * @details Проверяется norm(x - P_D(x - lr*grad f(x))) / lr.
 * Критерий учитывает границы, но не подтверждает глобальность минимума. */
class GradientNormCriterion : public AbstractStopCriterion {
private:
    double tolerance_;
public:
    /** @brief Задаёт конечную положительную tolerance. @throws std::invalid_argument При неверной точности. */
    GradientNormCriterion(double tolerance);
    /** @brief Возвращает название причины остановки. */
    std::string name() const override;
    /** @brief Проверяет выполнение критерия по переданному состоянию. */
    bool stop(const State& opt_state) const override;
};
