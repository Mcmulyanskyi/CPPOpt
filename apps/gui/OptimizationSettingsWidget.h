#pragma once

#include <QWidget>
#include <QPointF>
#include <QRectF>
#include "AbstractFunction.h"
#include "AbstractStopCriterion.h"
#include "AbstractOptimizer.h"
#include <memory>

class QComboBox;
class QDoubleSpinBox;
class QSpinBox;

struct RunSettings {
    std::shared_ptr<const AbstractFunction> function;
    std::unique_ptr<AbstractOptimizer> optimizer;
    std::unique_ptr<AbstractStopCriterion> criterion;
    QRectF bounds;
    QPointF start;
    std::size_t maxIterations;
    double step;
};

class OptimizationSettingsWidget : public QWidget {
    Q_OBJECT
public:
    explicit OptimizationSettingsWidget(QWidget* parent = nullptr);
    RunSettings settings() const;
    QPointF startPoint() const;
    void setStartPoint(double x, double y);
signals:
    void startEdited(double x, double y);
    void settingsEdited();
    void previewRequested();
    void runRequested();
private:
    QComboBox *function_, *method_, *criterion_;
    QDoubleSpinBox *xmin_, *xmax_, *ymin_, *ymax_, *x0_, *y0_;
    QDoubleSpinBox *step_, *radius_, *probability_, *tolerance_;
    QSpinBox *limit_, *patience_, *seed_;
    void updateControls();
};
