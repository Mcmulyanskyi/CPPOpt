/** @file AbstractOptimizer.h
 * @brief Общий цикл поиска с обязательным лимитом и сохранением траектории.
 */
#pragma once

#include "AbstractArea.h"
#include "AbstractFunction.h"
#include "AbstractStopCriterion.h"
#include "OptimizationResult.h"

/** @brief Общий цикл поиска с обязательным лимитом и сохранением траектории. */
class AbstractOptimizer {
protected:
    /** @brief Состояние текущего запуска. */
    State state;
    /** @brief Невладеющий указатель; используется только во время optimize(). */
    const AbstractFunction* current_function_ = nullptr;
    /** @brief Невладеющий указатель; используется только во время optimize(). */
    const AbstractArea* current_area_ = nullptr;
public:
    /** @brief Создаёт оптимизатор без привязанной функции и области. */
    AbstractOptimizer() = default;
    /** @brief Создаёт оптимизатор без привязанной функции и области. */
    virtual ~AbstractOptimizer() = default;
    /** @brief Выполняет новый запуск поиска и возвращает его результат.
     * @param function Целевая функция, живущая до завершения вызова.
     * @param criterion Критерий остановки; проверяется также до первого шага.
     * @param area Область поиска той же размерности, что и функция.
     * @param maxSteps Обязательный положительный предел числа шагов.
     * @param lr Положительный шаг Нестерова или радиус шара случайного поиска.
     * @param startPoint Начальная точка внутри area.
     * @return Текущая точка, значение, причина остановки и траектория со стартом.
     * @throws std::invalid_argument При неверных размерностях или параметрах.
     * @throws std::runtime_error При неконечном значении функции или градиента.
     * @note Траектория содержит iterations + 1 точек, включая повторения при отказах.
     * Один объект допускает последовательные, но не параллельные запуски.
     */
    OptimizationResult optimize(const AbstractFunction& function,const AbstractStopCriterion& criterion,const AbstractArea& area, std::size_t maxSteps, double lr,const Point& startPoint);
private:
    /** @brief Инициализация функции и градиента перед циклом. */
    virtual void initialize() = 0;
    /** @brief Проверяет конечность значения функции и нормы градиента. */
    void validateState() const;
    /** @brief Обновляет норму проецированного градиента для критерия. */
    void updateProjectedGradient(double lr);
    /** @brief Выполняет шаг и обновляет состояние; lr интерпретируется конкретным методом. */
    virtual void step(double lr) = 0;
};
