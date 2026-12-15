/** @file NesterovAG.h
 * @brief Ускоренный градиентный метод Нестерова с проекцией итогового шага.
 */
#pragma once

#include "AbstractOptimizer.h"

/** @brief Ускоренный градиентный метод Нестерова с проекцией итогового шага.
 * @details y_k = x_k + beta_k * (x_k - x_(k-1)),
 * x_(k+1) = P_D(y_k - lr * grad f(y_k)).
 * beta_k = (k-1)/(k+2) при k > 0, иначе 0.
 * Точка y_k не проецируется: функция и градиент должны быть определены вне D.
 * Фиксированный шаг выбирает пользователь. Глобальный минимум невыпуклой функции не гарантируется. */
class NesterovAG : public AbstractOptimizer {
public:
private:
    virtual void initialize() override;
    virtual void step(double lr) override;
};
