/** @file StochasticOptimizer.h
 * @brief Случайный поиск со строгим принятием улучшений.
 */
#pragma once

#include "AbstractOptimizer.h"
#include <random>

/** @brief Случайный поиск со строгим принятием улучшений.
 * @details С вероятностью globalProbability кандидат выбирается из всей области,
 * иначе из шара радиуса lr вокруг текущей точки. Кандидат вне области отклоняется.
 * Любое предложение считается итерацией, включая отклонённое.
 * Градиент вычисляется для критерия остановки, но не используется при генерации.
 * Это поиск с улучшениями, а не имитация отжига: ухудшения не принимаются. */
class StochasticOptimizer : public AbstractOptimizer {
    std::mt19937 generator_;
    double global_probability_;

    void initialize() override;

    void step(double radius) override;

public:
    /** @brief Создаёт поиск с собственным генератором.
     * @param seed Начальное состояние mt19937; одинаковые запуски воспроизводимы в одной среде.
     * @param globalProbability Вероятность выбора кандидата из всей области, от 0 до 1.
     * @throws std::invalid_argument Если вероятность неконечна или вне диапазона. */
    explicit StochasticOptimizer(unsigned int seed, double globalProbability = 0.2);
};
