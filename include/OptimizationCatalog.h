/** @file OptimizationCatalog.h
 * @brief Общий каталог объектов оптимизации.
 */
#pragma once

#include "AbstractFunction.h"
#include "AbstractOptimizer.h"
#include "AbstractStopCriterion.h"
#include <memory>
#include <string>
#include <vector>

/** @brief Идентификаторы встроенных функций. */
enum class FunctionId {
    Saddle2D, ///< Невыпуклая двумерная квадратичная функция.
    Convex2D, ///< Выпуклая двумерная квадратичная функция.
    Himmelblau, ///< Четыре глобальных минимума на плоскости.
    Quadratic3D, ///< Связанная выпуклая квадратичная функция в R3.
    Quadratic4D ///< Связанная выпуклая квадратичная функция в R4.
};
/** @brief Идентификаторы методов. */
enum class MethodId {
    RandomSearch, ///< Случайные предложения из области или шара.
    Nesterov ///< Ускоренный градиентный метод.
};
/** @brief Идентификаторы критериев остановки. */
enum class CriterionId {
    NoImprovement, ///< Число шагов без улучшения.
    GradientNorm, ///< Норма проецированного градиента.
    FunctionChange, ///< Серия малых изменений функции.
    IterationLimit ///< Только обязательный лимит шагов.
};

/** @brief Описание встроенной функции и начальные настройки запуска. */
struct FunctionInfo {
    FunctionId id; ///< Идентификатор для создания функции.
    std::string name; ///< Название для пользовательского интерфейса.
    std::size_t dimension; ///< Размерность функции.
    Point lower; ///< Начальные нижние границы.
    Point upper; ///< Начальные верхние границы.
    Point start; ///< Предлагаемая начальная точка.
    double recommendedStep; ///< Предлагаемый фиксированный шаг Нестерова.
};
/** @brief Идентификатор и отображаемое название метода. */
struct MethodInfo {
    MethodId id; ///< Идентификатор метода.
    std::string name; ///< Название для интерфейса.
};
/** @brief Идентификатор и отображаемое название критерия. */
struct CriterionInfo {
    CriterionId id; ///< Идентификатор критерия.
    std::string name; ///< Название для интерфейса.
};

/** @brief Общие списки и создание объектов для консоли и GUI, без зависимости от Qt. */
namespace OptimizationCatalog {
    /** @brief Все функции с настройками по умолчанию. Список живёт до завершения программы. */
    const std::vector<FunctionInfo>& functions();
    /** @brief Возвращает список доступных методов. */
    const std::vector<MethodInfo>& methods();
    /** @brief Возвращает список доступных критериев. */
    const std::vector<CriterionInfo>& criteria();
    /** @brief Находит описание по id. @throws std::invalid_argument При неизвестном id. */
    const FunctionInfo& functionInfo(FunctionId id);
    /** @brief Создаёт неизменяемую функцию по id. @throws std::invalid_argument При неизвестном id. */
    std::shared_ptr<const AbstractFunction> createFunction(FunctionId id);
    /** @brief Известные глобальные минимумы на всей плоскости. Пустой список, если глобальных минимумов нет или их бесконечно много. */
    std::vector<Point> referenceMinima2D(FunctionId id);
    /** @brief Создаёт новый оптимизатор.
     * @param id Метод поиска.
     * @param seed Начальное состояние генератора случайного метода.
     * @param globalProbability Вероятность глобального предложения в случайном методе.
     * @return Объект, которым владеет вызывающая сторона.
     * @throws std::invalid_argument При неизвестном id или неверной вероятности для случайного метода.
     */
    std::unique_ptr<AbstractOptimizer> createOptimizer(
        MethodId id, unsigned int seed = 42, double globalProbability = 0.2);
    /** @brief Создаёт выбранный критерий; параметры остальных критериев игнорируются.
     * @param id Тип критерия.
     * @param tolerance Положительная точность для градиента или изменения функции.
     * @param patience Число шагов подряд без улучшений или с малым изменением функции.
     * @param iterationLimit Положительный предел числа шагов.
     * @return Новый объект критерия.
     * @throws std::invalid_argument При неизвестном id или неверном используемом параметре.
     */
    std::unique_ptr<AbstractStopCriterion> createCriterion(
        CriterionId id, double tolerance, std::size_t patience, std::size_t iterationLimit);
}
