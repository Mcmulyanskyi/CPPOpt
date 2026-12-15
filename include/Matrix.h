/** @file Matrix.h
 * @brief Квадратная матрица для вычисления квадратичной функции.
 */
#pragma once

#include "Point.h"

/** @brief Квадратная матрица для вычисления квадратичной функции. */
class Matrix {
protected:
    std::vector<std::vector<double>> matrix; ///< Строки квадратной матрицы.
public:
    /** @brief Копирует непустую квадратную матрицу. @throws std::invalid_argument Если форма неверна. */
    Matrix(const std::vector<std::vector<double>>& Matrix);
    /** @brief Возвращает число строк и столбцов. */
    std::size_t getDim() const;
    /** @brief Проверяет точное равенство симметричных элементов. */
    bool isSymmetric() const;
    /** @brief Вычисляет произведение матрицы на вектор. @throws std::invalid_argument При несовпадении размерностей. */
    Point operator*(const Point& point) const;
};
