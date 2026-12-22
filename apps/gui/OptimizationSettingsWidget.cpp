#include "OptimizationSettingsWidget.h"
#include "OptimizationCatalog.h"
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QSignalBlocker>
#include <stdexcept>

OptimizationSettingsWidget::OptimizationSettingsWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    auto group = [layout](const QString& name) {
        auto* box = new QGroupBox(name);
        layout->addWidget(box);
        return new QFormLayout(box);
    };
    auto real = [this](QFormLayout* form, const QString& label, const char* name,
                       double value, double minimum, double maximum, int decimals = 6) {
        auto* field = new QDoubleSpinBox(this);
        field->setObjectName(name);
        field->setDecimals(decimals);
        field->setRange(minimum, maximum);
        field->setValue(value);
        field->setKeyboardTracking(false);
        form->addRow(label, field);
        connect(field, &QDoubleSpinBox::valueChanged, this, [this](double) { emit settingsEdited(); });
        return field;
    };
    auto integer = [this](QFormLayout* form, const QString& label, const char* name,
                          int value, int minimum, int maximum) {
        auto* field = new QSpinBox(this);
        field->setObjectName(name);
        field->setRange(minimum, maximum);
        field->setValue(value);
        field->setKeyboardTracking(false);
        form->addRow(label, field);
        connect(field, &QSpinBox::valueChanged, this, [this](int) { emit settingsEdited(); });
        return field;
    };
    auto* problem = group("Function and search area");
    function_ = new QComboBox(this);
    function_->setObjectName("functionChoice");
    for (const auto& item : OptimizationCatalog::functions())
        if (item.dimension == 2)
            function_->addItem(QString::fromStdString(item.name), static_cast<int>(item.id));
    problem->addRow("Function", function_);
    xmin_ = real(problem,"x min","xmin",-1,-1000,1000);
    xmax_ = real(problem,"x max","xmax",1,-1000,1000);
    ymin_ = real(problem,"y min","ymin",-1,-1000,1000);
    ymax_ = real(problem,"y max","ymax",1,-1000,1000);
    auto* start = group("Starting point (or click the map)");
    x0_ = real(start,"x0","startX",0,-1000,1000);
    y0_ = real(start,"y0","startY",0,-1000,1000);
    auto startChanged = [this](double) { emit startEdited(x0_->value(), y0_->value()); };
    connect(x0_, &QDoubleSpinBox::valueChanged, this, startChanged);
    connect(y0_, &QDoubleSpinBox::valueChanged, this, startChanged);
    auto* method = group("Optimization method");
    method_ = new QComboBox(this);
    method_->setObjectName("methodChoice");
    for (const auto& item : OptimizationCatalog::methods())
        method_->addItem(QString::fromStdString(item.name), static_cast<int>(item.id));
    method->addRow("Method",method_);
    step_ = real(method,"Step","stepSize",0.1,0.000001,10);
    radius_ = real(method,"Ball radius","ballRadius",0.2,0.000001,1000);
    probability_ = real(method,"Global probability","globalProbability",0.2,0,1);
    seed_ = integer(method,"Seed","randomSeed",42,0,2147483647);
    auto* stop = group("Stopping conditions");
    criterion_ = new QComboBox(this);
    criterion_->setObjectName("criterionChoice");
    for (const auto& item : OptimizationCatalog::criteria())
        criterion_->addItem(QString::fromStdString(item.name), static_cast<int>(item.id));
    stop->addRow("Criterion",criterion_);
    tolerance_ = real(stop,"Tolerance","tolerance",0.00001,0.000000000001,100,12);
    patience_ = integer(stop,"Patience","patience",3000,1,100000);
    limit_ = integer(stop,"Iteration limit (always)","iterationLimit",30000,1,100000);
    auto* note = new QLabel("Function change stops after Patience consecutive steps with |change| below Tolerance. Rejected proposals count as zero change. Nesterov may stop at the saddle (0,0).",this);
    note->setWordWrap(true);
    layout->addWidget(note);
    auto* preview = new QPushButton("Apply function and area",this);
    preview->setObjectName("applyPreview");
    layout->addWidget(preview);
    auto* run = new QPushButton("Run",this);
    run->setObjectName("runOptimization");
    layout->addWidget(run);
    layout->addStretch();
    connect(preview,&QPushButton::clicked,this,&OptimizationSettingsWidget::previewRequested);
    connect(run,&QPushButton::clicked,this,&OptimizationSettingsWidget::runRequested);
    for (auto* combo : {function_,method_,criterion_})
        connect(combo,&QComboBox::currentIndexChanged,this,[this](int) {
            updateControls();
            emit settingsEdited();
        });
    connect(method_,&QComboBox::currentIndexChanged,this,[this](int index) {
        criterion_->setCurrentIndex(index == 1 ? 1 : 0);
    });
    connect(function_, &QComboBox::currentIndexChanged, this, [this](int) {
        const auto& info = OptimizationCatalog::functionInfo(
            static_cast<FunctionId>(function_->currentData().toInt()));
        xmin_->setValue(info.lower[0]);
        xmax_->setValue(info.upper[0]);
        ymin_->setValue(info.lower[1]);
        ymax_->setValue(info.upper[1]);
        setStartPoint(info.start[0], info.start[1]);
        step_->setValue(info.recommendedStep);
        emit startEdited(x0_->value(), y0_->value());
        emit settingsEdited();
    });
    updateControls();
}

void OptimizationSettingsWidget::updateControls() {
    bool random = method_->currentIndex() == 0;
    step_->setEnabled(!random);
    radius_->setEnabled(random);
    probability_->setEnabled(random);
    seed_->setEnabled(random);
    tolerance_->setEnabled(criterion_->currentIndex() == 1 || criterion_->currentIndex() == 2);
    patience_->setEnabled(criterion_->currentIndex() == 0 || criterion_->currentIndex() == 2);
}

QPointF OptimizationSettingsWidget::startPoint() const { return {x0_->value(),y0_->value()}; }

void OptimizationSettingsWidget::setStartPoint(double x, double y) {
    const QSignalBlocker blockX(x0_), blockY(y0_);
    x0_->setValue(x);
    y0_->setValue(y);
}

RunSettings OptimizationSettingsWidget::settings() const {
    if (xmin_->value() >= xmax_->value() || ymin_->value() >= ymax_->value())
        throw std::invalid_argument("Each lower bound must be smaller than its upper bound");
    QRectF bounds(xmin_->value(),ymin_->value(),xmax_->value()-xmin_->value(),ymax_->value()-ymin_->value());
    if (!bounds.contains(startPoint())) throw std::invalid_argument("Starting point is outside the search area");
    RunSettings result;
    result.bounds = bounds;
    result.start = startPoint();
    result.maxIterations = limit_->value();
    result.functionId = static_cast<FunctionId>(function_->currentData().toInt());
    result.function = OptimizationCatalog::createFunction(result.functionId);
    const auto methodId = static_cast<MethodId>(method_->currentData().toInt());
    result.optimizer = OptimizationCatalog::createOptimizer(methodId, seed_->value(), probability_->value());
    result.step = methodId == MethodId::RandomSearch ? radius_->value() : step_->value();
    result.criterion = OptimizationCatalog::createCriterion(
        static_cast<CriterionId>(criterion_->currentData().toInt()),
        tolerance_->value(), patience_->value(), result.maxIterations);
    return result;
}
