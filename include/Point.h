/** @file Point.h
 * @brief Точка и вектор произвольной размерности с арифметическими операциями.
 */
#pragma once

#include <cstddef>
#include <vector>

/** @brief Точка и вектор произвольной размерности с арифметическими операциями. */
class Point {
protected:
    std::vector<double> coordinates; ///< Координаты точки.
    std::size_t dim; ///< Число координат.
public:
    /** @brief Создаёт нулевой вектор размерности Dim. */
    Point(std::size_t Dim);
    /** @brief Копирует координаты; размерность определяется длиной coords. */
    Point(const std::vector<double>& coords);
    /** @brief Создаёт пустую точку размерности 0. */
    Point();
    /** @brief Возвращает число координат. */
     std::size_t getDim() const;
    /** @brief Возвращает координату i. @throws std::out_of_range Если индекс вне диапазона. */
    double operator[](std::size_t i) const;
    /** @brief Скалярное произведение. @throws std::invalid_argument Если размерности различаются. */
    double scalar(const Point& another) const;
    /** @brief Возвращает евклидову норму. */
    double norm() const;
    /** @brief Сумма векторов одинаковой размерности. */
    Point operator+(const Point& point) const;
    /** @brief Умножение вектора на скаляр. */
    Point operator*(double scalar) const;
    /** @brief Разность векторов одинаковой размерности. */
    Point operator-(const Point& point) const;
    /** @brief Умножение вектора на скаляр. */
    friend Point operator*(double scalar, const Point& point);
};

    /** @brief Умножение вектора на скаляр. */
Point operator*(double scalar, const Point& point);
