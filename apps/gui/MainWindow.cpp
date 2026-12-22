#include "MainWindow.h"
#include "FunctionPlotWidget.h"
#include "OptimizationSettingsWidget.h"
#include "RectArea.h"
#include <QLabel>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QStringList>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("CPPOpt");
    resize(1200,850);
    auto* central = new QWidget(this);
    auto* layout = new QHBoxLayout(central);
    auto* panel = new OptimizationSettingsWidget(central);
    auto initial = panel->settings();
    auto* plot = new FunctionPlotWidget(initial.function,initial.bounds,central);
    auto* left = new QVBoxLayout;
    auto* legend = new QLabel("White: level curves | Orange: trajectory | Red: start | Pink: result | Green circle: unconstrained global minimum",central);
    legend->setWordWrap(true);
    auto* referenceLabel = new QLabel(central);
    referenceLabel->setWordWrap(true);
    auto showReferenceMinima = [plot,referenceLabel](const RunSettings& settings) {
        const auto minima = OptimizationCatalog::referenceMinima2D(settings.functionId);
        plot->setReferenceMinima(minima);
        QStringList outside;
        for (const Point& point : minima)
            if (!settings.bounds.contains(QPointF(point[0],point[1])))
                outside << QString("(%1, %2)").arg(point[0],0,'g',7).arg(point[1],0,'g',7);
        if (minima.empty())
            referenceLabel->setText("No isolated global minimum on the entire plane.");
        else if (!outside.isEmpty())
            referenceLabel->setText("Global minima outside the map: " + outside.join(", "));
        else
            referenceLabel->clear();
        referenceLabel->setVisible(!referenceLabel->text().isEmpty());
    };
    showReferenceMinima(initial);
    auto* resultLabel = new QLabel("Select parameters and click Run.",central);
    resultLabel->setObjectName("optimizationResult");
    resultLabel->setWordWrap(true);
    resultLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    left->addWidget(legend);
    left->addWidget(referenceLabel);
    left->addWidget(plot,1);
    left->addWidget(resultLabel);
    layout->addLayout(left,1);
    auto* scroll = new QScrollArea(central);
    scroll->setWidget(panel);
    scroll->setWidgetResizable(true);
    scroll->setMinimumWidth(420);
    scroll->setMaximumWidth(500);
    layout->addWidget(scroll);
    connect(panel,&OptimizationSettingsWidget::settingsEdited,this,[plot,resultLabel]() {
        plot->setTrajectory({});
        resultLabel->setText("Settings changed. Apply function and area to refresh the map, or click Run.");
    });
    connect(panel,&OptimizationSettingsWidget::startEdited,this,[plot,resultLabel](double x,double y) {
        try { plot->setStartPoint({x,y}); }
        catch (const std::exception&) {
            resultLabel->setText("Start is outside the displayed area. Check bounds and apply the new area.");
        }
    });
    connect(plot,&FunctionPlotWidget::startPointChanged,panel,&OptimizationSettingsWidget::setStartPoint);
    connect(plot,&FunctionPlotWidget::startPointChanged,this,[resultLabel](double,double) {
        resultLabel->setText("Starting point changed. Click Run.");
    });
    auto execute = [panel,plot,resultLabel,showReferenceMinima](bool run) {
        try {
            auto settings = panel->settings();
            plot->setProblem(settings.function,settings.bounds);
            showReferenceMinima(settings);
            plot->setStartPoint(settings.start);
            if (!run) {
                resultLabel->setText("Map updated. Select a starting point or click Run.");
                return;
            }
            const QRectF& b = settings.bounds;
            RectArea area(Point(std::vector<double>{b.left(),b.top()}),
                          Point(std::vector<double>{b.right(),b.bottom()}));
            auto result = settings.optimizer->optimize(*settings.function,*settings.criterion,area,
                settings.maxIterations,settings.step,
                Point(std::vector<double>{settings.start.x(),settings.start.y()}));
            plot->setTrajectory(result.trajectory);
            resultLabel->setText(QString("x = %1, y = %2; f = %3; iterations = %4; stop: %5")
                .arg(result.point[0],0,'g',7).arg(result.point[1],0,'g',7)
                .arg(result.value,0,'g',7).arg(static_cast<qulonglong>(result.iterations))
                .arg(QString::fromStdString(result.stop_reason)));
        } catch (const std::exception& error) {
            resultLabel->setText(QString("Error: %1").arg(QString::fromUtf8(error.what())));
        }
    };
    connect(panel,&OptimizationSettingsWidget::previewRequested,this,[execute]() { execute(false); });
    connect(panel,&OptimizationSettingsWidget::runRequested,this,[execute]() { execute(true); });
    setCentralWidget(central);
    statusBar()->showMessage("Choose parameters on the right; click the map to select the starting point.");
}
