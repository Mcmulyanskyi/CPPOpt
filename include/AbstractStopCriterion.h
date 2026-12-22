/** @file AbstractStopCriterion.h
 * @brief Интерфейс дополнительного критерия остановки по состоянию поиска.
 */
#pragma once

#include "State.h"
#include <string>

/** @brief Интерфейс дополнительного критерия остановки по состоянию поиска. */
class AbstractStopCriterion {
protected:
public:
    /** @brief Конструктор интерфейса. */
    AbstractStopCriterion() = default;
    /** @brief Конструктор интерфейса. */
    virtual ~AbstractStopCriterion() = default;
    /** @brief Возвращает текст причины остановки для результата. */
    virtual std::string name() const = 0;
    /** @brief Обновляет счётчики критерия один раз после каждого шага. */
    virtual void update(State&) const {}
    /** @brief Возвращает true, если opt_state удовлетворяет критерию. */
    virtual bool stop(const State& opt_state) const = 0;
};
