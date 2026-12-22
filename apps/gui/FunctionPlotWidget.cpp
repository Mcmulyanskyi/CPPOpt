#include "FunctionPlotWidget.h"
#include <QMouseEvent>
#include <QPainter>
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

FunctionPlotWidget::FunctionPlotWidget(std::shared_ptr<const AbstractFunction> function,
                                     const QRectF& bounds, QWidget* parent)
    : QWidget(parent), function_(std::move(function)), bounds_(bounds),
      selected_(bounds.center()) {
    if (!function_ || function_->getDimension() != 2 ||
        !std::isfinite(bounds.x()) || !std::isfinite(bounds.y()) ||
        !std::isfinite(bounds.width()) || !std::isfinite(bounds.height()) ||
        bounds.width() <= 0 || bounds.height() <= 0)
        throw std::invalid_argument("Plot requires a 2D function and finite nonempty bounds");
    setMinimumSize(360, 360);
    setCursor(Qt::CrossCursor);
    setToolTip(tr("Click inside the map to select the starting point"));
    buildMap();
}

QRectF FunctionPlotWidget::plotRect() const {
    const double side = std::max(1.0, std::min(width() - 100.0, height() - 80.0));
    return QRectF((width() - side) / 2, (height() - side) / 2, side, side);
}

QPointF FunctionPlotWidget::toFunction(const QPointF& pixel) const {
    const QRectF r = plotRect();
    return {bounds_.left() + (pixel.x() - r.left()) / r.width() * bounds_.width(),
            bounds_.bottom() - (pixel.y() - r.top()) / r.height() * bounds_.height()};
}

QPointF FunctionPlotWidget::toPixel(const QPointF& point) const {
    const QRectF r = plotRect();
    return {r.left() + (point.x() - bounds_.left()) / bounds_.width() * r.width(),
            r.top() + (bounds_.bottom() - point.y()) / bounds_.height() * r.height()};
}

void FunctionPlotWidget::buildMap() {
    const int n = 240;
    std::vector<double> values(n * n);
    double low = std::numeric_limits<double>::infinity(), high = -low;
    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < n; ++col) {
            double x = bounds_.left() + bounds_.width() * col / (n - 1);
            double y = bounds_.bottom() - bounds_.height() * row / (n - 1);
            double value = (*function_)(Point(std::vector<double>{x, y}));
            if (!std::isfinite(value)) throw std::runtime_error("Non-finite plot value");
            values[row * n + col] = value;
            low = std::min(low, value);
            high = std::max(high, value);
        }
    }
    std::vector<double> levels;
    if (high > low)
        for (int i = 1; i < 16; ++i) levels.push_back(low + (high-low) * i / 16);
    contours_ = ContourBuilder::build(values, n, n, bounds_.left(), bounds_.top(),
                                     bounds_.width(), bounds_.height(), levels);
    map_ = QImage(n, n, QImage::Format_RGB32);
    for (int row = 0; row < n; ++row)
        for (int col = 0; col < n; ++col) {
            double t = high == low ? 0.5 : (values[row * n + col] - low) / (high - low);
            t = std::floor(t * 24) / 24;
            map_.setPixelColor(col, row, QColor::fromRgbF(0.08 + 0.82*t, 0.18 + 0.76*t, 0.4 + 0.56*t));
        }
}

void FunctionPlotWidget::setTrajectory(const std::vector<Point>& points) {
    for (const Point& point : points)
        if (point.getDim() != 2 || !std::isfinite(point[0]) || !std::isfinite(point[1]))
            throw std::invalid_argument("Trajectory requires finite 2D points");
    if (!points.empty()) {
        const Point& end = points.back();
        resultText_ = QString("x = %1\ny = %2\nf = %3\nIterations = %4")
            .arg(end[0], 0, 'g', 7).arg(end[1], 0, 'g', 7)
            .arg((*function_)(end), 0, 'g', 7)
            .arg(static_cast<qulonglong>(points.size()-1));
    }
    trajectory_ = points;
    update();
}

void FunctionPlotWidget::setReferenceMinima(const std::vector<Point>& points) {
    std::vector<Point> visible;
    for (const Point& point : points) {
        if (point.getDim() != 2 || !std::isfinite(point[0]) || !std::isfinite(point[1]))
            throw std::invalid_argument("Reference minimum must be a finite 2D point");
        if (bounds_.contains(QPointF(point[0], point[1]))) visible.push_back(point);
    }
    referenceMinima_ = std::move(visible);
    update();
}

void FunctionPlotWidget::setProblem(std::shared_ptr<const AbstractFunction> function, const QRectF& bounds) {
    FunctionPlotWidget prepared(std::move(function),bounds);
    function_ = std::move(prepared.function_);
    bounds_ = bounds;
    map_ = std::move(prepared.map_);
    contours_ = std::move(prepared.contours_);
    selected_ = prepared.selected_;
    trajectory_.clear();
    referenceMinima_.clear();
    update();
}

void FunctionPlotWidget::setStartPoint(const QPointF& point) {
    if (!std::isfinite(point.x()) || !std::isfinite(point.y()) || !bounds_.contains(point))
        throw std::invalid_argument("Starting point is outside the displayed area");
    selected_ = point;
    trajectory_.clear();
    update();
}

void FunctionPlotWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), palette().window());
    const QRectF r = plotRect();
    p.drawImage(r, map_);
    p.save();
    p.setClipRect(r);
    p.setPen(QPen(QColor(255,255,255,170), 1));
    for (const auto& segment : contours_)
        p.drawLine(toPixel({segment.x1, segment.y1}), toPixel({segment.x2, segment.y2}));
    p.restore();
    p.setPen(QPen(QColor(255,255,255,150), 1, Qt::DashLine));
    if (bounds_.left() <= 0 && bounds_.right() >= 0)
        p.drawLine(toPixel({0, bounds_.top()}), toPixel({0, bounds_.bottom()}));
    if (bounds_.top() <= 0 && bounds_.bottom() >= 0)
        p.drawLine(toPixel({bounds_.left(), 0}), toPixel({bounds_.right(), 0}));
    p.setPen(palette().text().color());
    p.setBrush(Qt::NoBrush);
    p.drawRect(r);
    p.drawText(QRectF(r.left(), r.bottom()+8, r.width(), 22), Qt::AlignCenter,
               QString("x: [%1, %2]").arg(bounds_.left()).arg(bounds_.right()));
    p.drawText(QRectF(r.left(), r.top()-28, r.width(), 22), Qt::AlignCenter,
               QString("y: [%1, %2]").arg(bounds_.top()).arg(bounds_.bottom()));
    // One label per level. Choose a visible segment away from previous labels.
    p.save();
    p.setClipRect(r);
    std::vector<QRectF> occupied;
    const QFontMetricsF metrics(p.font());
    const QPointF marker = toPixel(selected_);
    constexpr int minimumRadius = 15;
    constexpr int minimumMarkerExtent = minimumRadius + 3;
    const QColor minimumColor(45, 230, 105);
    for (const Point& point : referenceMinima_)
        occupied.emplace_back(toPixel({point[0],point[1]}) - QPointF(minimumMarkerExtent,minimumMarkerExtent),
                              QSizeF(2*minimumMarkerExtent,2*minimumMarkerExtent));
    QPointF finish;
    QRectF resultBox;
    if (!trajectory_.empty()) {
        const Point& end = trajectory_.back();
        finish = toPixel({end[0], end[1]});
        const QSizeF size = metrics.boundingRect(QRectF(), Qt::AlignLeft, resultText_).size()
                          + QSizeF(18, 12);
        const double left = std::clamp(finish.x() - size.width()/2, r.left()+4,
                                       std::max(r.left()+4, r.right()-size.width()-4));
        const int labelGap = minimumMarkerExtent + 6;
        resultBox = QRectF(QPointF(left, finish.y()-size.height()-labelGap), size);
        const QRectF below = resultBox.translated(0, size.height()+2*labelGap);
        const auto coversMinimum = [&occupied](const QRectF& box) {
            return std::any_of(occupied.begin(), occupied.end(),
                [&box](const QRectF& minimum) { return box.intersects(minimum); });
        };
        // Prefer the side opposite the incoming trajectory.
        QPointF previous = marker;
        for (auto it = trajectory_.rbegin(); it != trajectory_.rend(); ++it) {
            previous = toPixel({(*it)[0], (*it)[1]});
            if ((previous - finish).manhattanLength() > 10) break;
        }
        if (resultBox.top() < r.top()+4 ||
            (below.bottom() <= r.bottom()-4 &&
             ((coversMinimum(resultBox) && !coversMinimum(below)) ||
              resultBox.adjusted(-8,-8,8,8).contains(marker) ||
              (previous.y() < finish.y() && !below.adjusted(-8,-8,8,8).contains(marker)))))
            resultBox = below;
        occupied.push_back(resultBox);
        occupied.emplace_back(finish - QPointF(7,7), QSizeF(14,14));
    }
    std::size_t begin = 0;
    while (begin < contours_.size()) {
        const double level = contours_[begin].level;
        std::size_t end = begin;
        while (end < contours_.size() && contours_[end].level == level) ++end;
        const QString text = QString::number(level, 'g', 4);
        const QSizeF size(metrics.horizontalAdvance(text) + 10, metrics.height() + 4);
        const double angle = occupied.size() * 2.399963;
        const QPointF target = r.center() + QPointF(std::cos(angle)*r.width()*0.27,
                                                    std::sin(angle)*r.height()*0.27);
        QRectF best;
        double bestScore = std::numeric_limits<double>::infinity();
        for (std::size_t i = begin; i < end; ++i) {
            const auto& segment = contours_[i];
            const QPointF center = toPixel({(segment.x1+segment.x2)/2,
                                           (segment.y1+segment.y2)/2});
            const QRectF label(center-QPointF(size.width()/2,size.height()/2), size);
            if (!r.adjusted(8,8,-8,-8).contains(label)) continue;
            if (label.adjusted(-9,-9,9,9).contains(marker)) continue;
            bool overlaps = false;
            for (const auto& previous : occupied)
                if (previous.adjusted(-10,-8,10,8).intersects(label)) {
                    overlaps = true;
                    break;
                }
            if (overlaps) continue;
            const QPointF distance = center-target;
            const double score = distance.x()*distance.x()+distance.y()*distance.y();
            if (score < bestScore) {
                bestScore = score;
                best = label;
            }
        }
        if (!best.isEmpty()) {
            occupied.push_back(best);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(20,35,60,220));
            p.drawRoundedRect(best,3,3);
            p.setPen(Qt::white);
            p.drawText(best,Qt::AlignCenter,text);
        }
        begin = end;
    }
    p.restore();
    p.save();
    p.setClipRect(r.adjusted(-7,-7,7,7));
    p.setPen(QPen(QColor(255,90,35), 2));
    for (std::size_t i = 1; i < trajectory_.size(); ++i)
        p.drawLine(toPixel({trajectory_[i-1][0], trajectory_[i-1][1]}),
                   toPixel({trajectory_[i][0], trajectory_[i][1]}));
    p.setBrush(QColor(255,190,50));
    for (const auto& point : trajectory_)
        p.drawEllipse(toPixel({point[0],point[1]}), 2, 2);
    const QColor resultColor(255, 75, 190);
    if (!trajectory_.empty()) {
        p.setPen(QPen(resultColor, 2));
        p.setBrush(QColor(20,35,60,240));
        p.drawRoundedRect(resultBox, 5, 5);
        p.setPen(Qt::white);
        p.drawText(resultBox.adjusted(9,6,-9,-6), Qt::AlignLeft | Qt::AlignVCenter, resultText_);
    }
    p.restore();
    // Mark the exact center of each reference minimum.
    p.setPen(Qt::NoPen);
    p.setBrush(minimumColor);
    for (const Point& point : referenceMinima_)
        p.drawEllipse(toPixel({point[0],point[1]}), 3, 3);
    if (!trajectory_.empty()) {
        p.setPen(QPen(Qt::white, 2));
        p.setBrush(resultColor);
        p.drawEllipse(finish, 6, 6);
    }
    p.setPen(QPen(Qt::white, 2));
    p.setBrush(QColor(220, 40, 40));
    const int radius = !trajectory_.empty() && (marker-finish).manhattanLength() < 5 ? 3 : 6;
    p.drawEllipse(marker, radius, radius);
    // Keep the outline visible over the trajectory, start and result markers.
    p.setBrush(Qt::NoBrush);
    for (const Point& point : referenceMinima_) {
        const QPointF center = toPixel({point[0],point[1]});
        p.setPen(QPen(QColor(20,35,60), 5));
        p.drawEllipse(center, minimumRadius, minimumRadius);
        p.setPen(QPen(minimumColor, 3));
        p.drawEllipse(center, minimumRadius, minimumRadius);
    }
}

void FunctionPlotWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton || !plotRect().contains(event->position())) {
        QWidget::mousePressEvent(event);
        return;
    }
    selected_ = toFunction(event->position());
    trajectory_.clear();
    emit startPointChanged(selected_.x(), selected_.y());
    update();
}
