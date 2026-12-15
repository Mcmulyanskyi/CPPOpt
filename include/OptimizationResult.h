/** @file OptimizationResult.h
 * @brief Результат завершённого запуска с полной траекторией.
 */
#pragma once

#include "Point.h"
#include <string>

/** @brief Результат завершённого запуска с полной траекторией. */
struct OptimizationResult {
    Point point; ///< Точка, в которой завершён поиск; глобальность не гарантируется.
    double value; ///< Значение целевой функции в point.
    std::size_t iterations; ///< Число выполненных шагов, без начальной точки.
    std::string stop_reason; ///< Название сработавшего критерия или лимита.
    std::vector<Point> trajectory; ///< Старт и все последующие состояния текущей точки.
};
