#pragma once

#include "AbstractFunction.h"
#include "ContourBuilder.h"
#include <QImage>
#include <QRectF>
#include <QWidget>
#include <memory>

class FunctionPlotWidget : public QWidget {
    Q_OBJECT
public:
    explicit FunctionPlotWidget(std::shared_ptr<const AbstractFunction> function,
                                const QRectF& bounds, QWidget* parent = nullptr);
    QPointF selectedPoint() const { return selected_; }
    QRectF plotRect() const;
    QPointF toFunction(const QPointF& pixel) const;
    QPointF toPixel(const QPointF& point) const;
    void setTrajectory(const std::vector<Point>& points);
    void setProblem(std::shared_ptr<const AbstractFunction> function, const QRectF& bounds);
    void setStartPoint(const QPointF& point);

signals:
    void startPointChanged(double x, double y);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    std::shared_ptr<const AbstractFunction> function_;
    QRectF bounds_; // x/y are mathematical minima; width/height are ranges.
    QPointF selected_;
    QImage map_;
    std::vector<ContourSegment> contours_;
    std::vector<Point> trajectory_;
    void buildMap();
};
