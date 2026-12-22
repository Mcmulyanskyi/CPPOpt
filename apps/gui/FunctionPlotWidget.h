/** @file FunctionPlotWidget.h
 * @brief Карта двумерной функции, изолинии, подписи, траектория и выбор старта мышью.
 */
#pragma once

#include "AbstractFunction.h"
#include "ContourBuilder.h"
#include <QImage>
#include <QRectF>
#include <QWidget>
#include <memory>

/** @brief Карта двумерной функции, изолинии, подписи, траектория и выбор старта мышью. */
class FunctionPlotWidget : public QWidget {
    Q_OBJECT
public:
    /** @brief Создаёт карту function в bounds. Нижние математические границы — x/y, диапазоны — width/height. Требуется конечная непустая область и двумерная функция. */
    explicit FunctionPlotWidget(std::shared_ptr<const AbstractFunction> function,
                                const QRectF& bounds, QWidget* parent = nullptr);
    /** @brief Возвращает текущую начальную точку в математических координатах. */
    QPointF selectedPoint() const { return selected_; }
    /** @brief Возвращает прямоугольник рисования в координатах виджета. */
    QRectF plotRect() const;
    /** @brief Преобразует пиксели виджета в математические координаты; экранная вертикаль инвертируется. */
    QPointF toFunction(const QPointF& pixel) const;
    /** @brief Преобразует математические координаты в пиксели виджета. */
    QPointF toPixel(const QPointF& point) const;
    /** @brief Копирует траекторию. Пустой список очищает её. @throws std::invalid_argument При неконечных или не двумерных точках. */
    void setTrajectory(const std::vector<Point>& points);
    /** @brief Устанавливает маркеры известных минимумов, показывая только видимые точки. */
    void setReferenceMinima(const std::vector<Point>& points);
    /** @brief Перестраивает сетку и изолинии; очищает траекторию и ставит старт в центр новой области. */
    void setProblem(std::shared_ptr<const AbstractFunction> function, const QRectF& bounds);
    /** @brief Меняет маркер и очищает траекторию без отправки сигнала. @throws std::invalid_argument Если точка вне отображаемой области. */
    void setStartPoint(const QPointF& point);

signals:
    /** @brief Сигнал выбора точки левой кнопкой внутри карты; x и y — математические координаты. */
    void startPointChanged(double x, double y);

protected:
    /** @brief Рисует сохранённую карту, изолинии и траекторию без повторного вычисления сетки. */
    void paintEvent(QPaintEvent*) override;
    /** @brief Обрабатывает только левый клик внутри поля графика. */
    void mousePressEvent(QMouseEvent* event) override;

private:
    std::shared_ptr<const AbstractFunction> function_;
    QRectF bounds_; // x/y are mathematical minima; width/height are ranges.
    QPointF selected_;
    QImage map_;
    std::vector<ContourSegment> contours_;
    std::vector<Point> trajectory_;
    std::vector<Point> referenceMinima_;
    QString resultText_;
    /** @brief Вычисляет сетку 240 на 240, цвета и 15 внутренних уровней. */
    void buildMap();
};
