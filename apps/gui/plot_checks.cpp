#include "FunctionPlotWidget.h"
#include "QuadraticFunction.h"
#include "MainWindow.h"
#include <QApplication>
#include <QMouseEvent>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QRegularExpression>
#include <cmath>
#include <iostream>
#include <stdexcept>

void requireImpl(bool condition, int line) {
    if (!condition) throw std::runtime_error("Plot check failed at line " + std::to_string(line));
}
#define require(condition) requireImpl((condition), __LINE__)

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    auto function = std::make_shared<QuadraticFunction>(
        std::vector<std::vector<double>>{{2,4},{4,2}}, std::vector<double>{0,0});
    FunctionPlotWidget plot(function, QRectF(-1,-1,2,2));
    plot.resize(700,500);
    plot.show();
    app.processEvents();
    int signalCount = 0;
    QObject::connect(&plot, &FunctionPlotWidget::startPointChanged,
                     [&signalCount](double, double) { ++signalCount; });
    auto click = [&plot](QPointF position, Qt::MouseButton button) {
        QMouseEvent event(QEvent::MouseButtonPress, position,
                         plot.mapToGlobal(position), button, button, Qt::NoModifier);
        QApplication::sendEvent(&plot, &event);
    };
    click(plot.toPixel({0.5,-0.75}), Qt::LeftButton);
    require(signalCount == 1);
    require(std::abs(plot.selectedPoint().x() - 0.5) < 1e-12);
    require(std::abs(plot.selectedPoint().y() + 0.75) < 1e-12);
    click({1,1}, Qt::LeftButton);
    click(plot.toPixel({0,0}), Qt::RightButton);
    require(signalCount == 1);
    plot.resize(450,700);
    click(plot.toPixel({-1,1}), Qt::LeftButton);
    require(signalCount == 2 && plot.selectedPoint() == QPointF(-1,1));
    auto segments = ContourBuilder::build({0,1,0,1}, 2,2, 0,0,1,1, {0.25,0.75});
    require(segments.size() == 4);
    for (const auto& segment : segments) {
        require(std::abs(segment.x1 - segment.level) < 1e-12);
        require(std::abs(segment.x2 - segment.level) < 1e-12);
        require(segment.y1 >= 0 && segment.y1 <= 1 && segment.y2 >= 0 && segment.y2 <= 1);
    }
    require(ContourBuilder::build({1,1,1,1},2,2,0,0,1,1,{1}).empty());
    const QImage before = plot.grab().toImage();
    plot.setReferenceMinima({Point(std::vector<double>{3,2})});
    require(plot.grab().toImage() == before);
    plot.setReferenceMinima({Point(std::vector<double>{1,-1})});
    require(plot.grab().toImage() != before);
    plot.setReferenceMinima({Point(std::vector<double>{0,0})});
    for (double x : {0.0, 0.02}) {
        plot.setTrajectory({Point(std::vector<double>{-1,1}),
                            Point(std::vector<double>{x,0})});
        const QImage overlap = plot.grab().toImage();
        const auto colorAt = [&overlap](const QPointF& pixel) {
            return overlap.pixelColor((pixel * overlap.devicePixelRatio()).toPoint());
        };
        const QPointF minimum = plot.toPixel({0,0});
        require(colorAt(minimum + QPointF(0,-15)) == QColor(45,230,105));
        require(colorAt(minimum + QPointF(0,15)) == QColor(45,230,105));
        require(colorAt(plot.toPixel({x,0})) == QColor(255,75,190));
    }
    plot.setReferenceMinima({});
    plot.setTrajectory({Point(std::vector<double>{-1,1}),
                        Point(std::vector<double>{0.2,0.4}),
                        Point(std::vector<double>{0.7,-0.5})});
    const QImage after = plot.grab().toImage();
    require(before != after);
    require(after.save("plot-preview.png"));
    bool invalidRejected = false;
    try { plot.setTrajectory({Point(3)}); }
    catch (const std::invalid_argument&) { invalidRejected = true; }
    require(invalidRejected);
    click(plot.toPixel({-1,1}), Qt::LeftButton);
    require(plot.grab().toImage() == before);
    MainWindow window;
    window.show();
    app.processEvents();
    auto* method = window.findChild<QComboBox*>("methodChoice");
    auto* run = window.findChild<QPushButton*>("runOptimization");
    auto* result = window.findChild<QLabel*>("optimizationResult");
    auto* windowPlot = window.findChild<FunctionPlotWidget*>();
    require(method && run && result && windowPlot);
    method->setCurrentIndex(1);
    const QPointF position = windowPlot->toPixel({0.6,-0.3});
    QMouseEvent startEvent(QEvent::MouseButtonPress, position,
                          windowPlot->mapToGlobal(position), Qt::LeftButton,
                          Qt::LeftButton, Qt::NoModifier);
    QApplication::sendEvent(windowPlot, &startEvent);
    run->click();
    require(result->text().contains("f = -2;"));
    require(result->text().contains("Projected gradient tolerance"));
    method->setCurrentIndex(0);
    require(!result->text().contains("f ="));
    run->click();
    require(result->text().contains("iterations ="));
    auto* startX = window.findChild<QDoubleSpinBox*>("startX");
    auto* startY = window.findChild<QDoubleSpinBox*>("startY");
    require(std::abs(startX->value()-0.6)<1e-6 && std::abs(startY->value()+0.3)<1e-6);
    auto* functionChoice = window.findChild<QComboBox*>("functionChoice");
    auto* criterionChoice = window.findChild<QComboBox*>("criterionChoice");
    auto* limit = window.findChild<QSpinBox*>("iterationLimit");
    auto* patience = window.findChild<QSpinBox*>("patience");
    criterionChoice->setCurrentIndex(2);
    require(patience && patience->isEnabled());
    patience->setValue(5);
    limit->setValue(4);
    run->click();
    require(result->text().contains("iterations = 4; stop: Iteration limit"));
    limit->setValue(30000);
    functionChoice->setCurrentIndex(1);
    method->setCurrentIndex(1);
    startX->setValue(0);
    startY->setValue(0);
    run->click();
    auto match = QRegularExpression("x = ([^,]+), y = ([^;]+);").match(result->text());
    require(match.hasMatch());
    require(std::abs(match.captured(1).toDouble()-1)<1e-4);
    require(std::abs(match.captured(2).toDouble()-1)<1e-4);
    criterionChoice->setCurrentIndex(3);
    limit->setValue(1);
    run->click();
    require(result->text().contains("iterations = 1; stop: Iteration limit"));
    auto* xmin = window.findChild<QDoubleSpinBox*>("xmin");
    xmin->setValue(2);
    run->click();
    require(result->text().startsWith("Error:"));
    xmin->setValue(-2);
    auto* xmax = window.findChild<QDoubleSpinBox*>("xmax");
    xmax->setValue(2);
    startX->setValue(1.5);
    window.findChild<QPushButton*>("applyPreview")->click();
    require(std::abs(windowPlot->toFunction(windowPlot->plotRect().topRight()).x()-2)<1e-12);
    require(windowPlot->selectedPoint().x()==1.5);
    functionChoice->setCurrentIndex(2);
    require(window.findChild<QDoubleSpinBox*>("stepSize")->value()==0.001);
    require(xmin->value()==-6 && xmax->value()==6);
    criterionChoice->setCurrentIndex(1);
    limit->setValue(10000);
    run->click();
    require(result->text().contains("Projected gradient tolerance"));
    require(windowPlot->toFunction(windowPlot->plotRect().topRight())==QPointF(6,6));
    require(window.grab().save("settings-preview.png"));
    std::cout << "Plot and both optimizer GUI checks passed\n";
}

