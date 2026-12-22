/** @file State.h
 * @brief Внутреннее состояние поиска, доступное критериям остановки.
 */
#pragma once

#include "Point.h"

/** @brief Внутреннее состояние поиска, доступное критериям остановки. */
struct State {
    Point prevPoint; ///< Точка перед последним шагом.
    Point curPoint; ///< Текущая точка поиска.
    Point cur_grad; ///< Градиент в текущей точке.
    double prev_func = 0; ///< Значение до последнего шага.
    double cur_func = 0; ///< Значение в текущей точке.
    double best_func = 0; ///< Наименьшее значение за запуск.
    double projected_grad_norm = 0; ///< Норма проецированного градиента с текущим lr.
    std::size_t iter = 0; ///< Число шагов, включая отклонённые предложения.
    std::size_t last_improvement = 0; ///< Номер последнего строгого улучшения best_func.
    std::size_t small_changes = 0; ///< Число последовательных изменений функции меньше допуска.
};
