/** @file ContourBuilder.h
 * @brief Построение геометрии изолиний без зависимости от Qt.
 * @details Метод marching triangles: каждая ячейка разделяется диагональю на два
 * треугольника, пересечения уровня с рёбрами находятся линейной интерполяцией.
 * Результат — отдельные отрезки, без объединения в полилинии.
 */
#pragma once

#include <cstddef>
#include <vector>

/** @brief Отрезок изолинии в математических координатах и его уровень. */
struct ContourSegment {
    double x1; ///< Абсцисса начала.
    double y1; ///< Ордината начала.
    double x2; ///< Абсцисса конца.
    double y2; ///< Ордината конца.
    double level; ///< Значение функции вдоль отрезка в линейном приближении.
};

/** @brief Построение геометрии изолиний без зависимости от Qt.
 * @details Метод marching triangles: каждая ячейка разделяется диагональю на два
 * треугольника, пересечения уровня с рёбрами находятся линейной интерполяцией.
 * Результат — отдельные отрезки, без объединения в полилинии. */
class ContourBuilder {
public:
    /** @brief Строит отрезки для всех заданных уровней.
     * @param values Построчная сетка; первая строка соответствует ymax.
     * @param columns Число столбцов, не меньше 2.
     * @param rows Число строк, не меньше 2.
     * @param xmin Нижняя граница x.
     * @param ymin Нижняя граница y.
     * @param width Положительный диапазон x.
     * @param height Положительный диапазон y.
     * @param levels Конечные значения уровней.
     * @return Отрезки, сгруппированные в порядке levels.
     * @throws std::invalid_argument При неверной сетке или неконечных значениях.
     */
    static std::vector<ContourSegment> build(
        const std::vector<double>& values, std::size_t columns, std::size_t rows,
        double xmin, double ymin, double width, double height,
        const std::vector<double>& levels);
};
