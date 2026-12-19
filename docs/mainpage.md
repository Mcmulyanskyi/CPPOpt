@mainpage CPPOpt: руководство и справочник

@section overview Назначение

CPPOpt — учебный проект поиска минимума функции на ограниченной области.
Одна библиотека `optimization_core` используется консольной программой
и приложением Qt Widgets. Ядро не зависит от Qt.
Исходники приложений находятся в `apps/console/` и `apps/gui/`, каждое
имеет собственную цель сборки. Корневой CMake позволяет включать их независимо.

@section architecture Архитектура

- Point и Matrix реализуют математические операции.
- AbstractFunction задаёт значение функции и градиент; реализации —
  QuadraticFunction и HimmelblauFunction.
- AbstractArea задаёт принадлежность, проекцию и генерацию случайной точки;
  реализации — RectArea и BallArea.
- AbstractOptimizer содержит общий цикл, лимит, проверки и траекторию;
  NesterovAG и StochasticOptimizer определяют шаг и инициализацию.
- AbstractStopCriterion проверяет State. Лимит шагов действует независимо от критерия.
- OptimizationCatalog предоставляет обеим программам одинаковые функции,
  методы и критерии.
- OptimizationResult содержит точку, значение, причину остановки и траекторию.

@section methods Алгоритмы

**Нестеров:** строит экстраполированную точку y без проекции, вычисляет в ней
градиент, затем проецирует результат градиентного шага на область.
На невыпуклой функции возможна остановка в стационарной точке, не являющейся минимумом.

**Случайный поиск:** независимо выбирает глобальное предложение из D или
локальное из шара вокруг текущей точки. Вне D предложение отклоняется.
Принимается только строгое улучшение. Seed позволяет повторить запуск в той же среде;
разные реализации стандартной библиотеки могут генерировать разные последовательности.
Конечный запуск не гарантирует обнаружение глобального минимума.

**Критерии:** норма проецированного градиента, изменение соседних значений,
число итераций без улучшения или только лимит. Отклонённое предложение
случайного метода даёт нулевое изменение функции, поэтому соответствующий
критерий может завершить поиск сразу после отказа.

@section usage Пример использования ядра

@code{.cpp}
#include "OptimizationCatalog.h"
#include "RectArea.h"

const auto& info = OptimizationCatalog::functionInfo(FunctionId::Himmelblau);
auto function = OptimizationCatalog::createFunction(info.id);
auto method = OptimizationCatalog::createOptimizer(MethodId::Nesterov);
auto criterion = OptimizationCatalog::createCriterion(
    CriterionId::GradientNorm, 1e-5, 3000, 10000);
RectArea area(info.lower, info.upper);
auto result = method->optimize(*function, *criterion, area,
    10000, info.recommendedStep, info.start);
@endcode

@section gui Графическое приложение

MainWindow связывает OptimizationSettingsWidget и FunctionPlotWidget.
Панель создаёт проверенный RunSettings; график хранит данные отображения,
но не выбирает метод поиска. ContourBuilder вычисляет отрезки линий уровня
методом marching triangles и не зависит от Qt.

Полная траектория включает старт и все шаги, в том числе повторяющиеся точки.
Левый клик выбирает старт и очищает предыдущую траекторию. Оранжевый цвет
обозначает путь, красный — старт, зелёный — результат. Функции размерности
3 и 4 доступны только в консоли.

@section build Сборка и проверка

Команды сборки консоли, Qt-программы и CTest приведены в README.md репозитория.
Для генерации этого справочника выполните из корня проекта `doxygen Doxyfile`
или соберите цель CMake `docs`. Graphviz и LaTeX не требуются.
Готовый HTML-справочник хранится в репозитории. Откройте `docs/html/index.html`.
