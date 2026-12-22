/** @file OptimizationSettingsWidget.h
 * @brief Панель ввода параметров с созданием объектов через общий каталог.
 */
#pragma once

#include <QWidget>
#include <QPointF>
#include <QRectF>
#include "AbstractFunction.h"
#include "AbstractStopCriterion.h"
#include "AbstractOptimizer.h"
#include "OptimizationCatalog.h"
#include <memory>

class QComboBox;
class QDoubleSpinBox;
class QSpinBox;

/** @brief Проверенные настройки одного запуска графической программы. */
struct RunSettings {
    FunctionId functionId; ///< Идентификатор встроенной функции.
    std::shared_ptr<const AbstractFunction> function; ///< Выбранная функция.
    std::unique_ptr<AbstractOptimizer> optimizer; ///< Новый экземпляр метода.
    std::unique_ptr<AbstractStopCriterion> criterion; ///< Новый экземпляр критерия.
    QRectF bounds; ///< Математические границы, не экранный прямоугольник.
    QPointF start; ///< Начальная точка.
    std::size_t maxIterations; ///< Обязательный лимит.
    double step; ///< Шаг Нестерова или радиус случайного поиска.
};

/** @brief Панель ввода параметров с созданием объектов через общий каталог. */
class OptimizationSettingsWidget : public QWidget {
    Q_OBJECT
public:
    /** @brief Создаёт поля со значениями по умолчанию из общего каталога. */
    explicit OptimizationSettingsWidget(QWidget* parent = nullptr);
    /** @brief Проверяет границы и старт, создаёт функцию, метод и критерий. @throws std::invalid_argument При ошибке настроек. */
    RunSettings settings() const;
    /** @brief Возвращает координаты из полей ввода. */
    QPointF startPoint() const;
    /** @brief Меняет поля координат без повторной отправки сигналов. */
    void setStartPoint(double x, double y);
signals:
    /** @brief Сигнал ручного изменения координат старта. */
    void startEdited(double x, double y);
    /** @brief Сигнал изменения параметров и необходимости нового запуска. */
    void settingsEdited();
    /** @brief Запрос обновления функции и области отображения. */
    void previewRequested();
    /** @brief Запрос запуска оптимизации. */
    void runRequested();
private:
    QComboBox *function_, *method_, *criterion_;
    QDoubleSpinBox *xmin_, *xmax_, *ymin_, *ymax_, *x0_, *y0_;
    QDoubleSpinBox *step_, *radius_, *probability_, *tolerance_;
    QSpinBox *limit_, *patience_, *seed_;
    /** @brief Включает только поля, относящиеся к выбранному методу и критерию. */
    void updateControls();
};
