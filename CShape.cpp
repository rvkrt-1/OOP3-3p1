// #include "CShape.h"
// #include <cmath>
// #include <algorithm>
// #include <QLineF>

// // ==================== CIRCLE ====================

// CCircle::CCircle(int x, int y) {
//     center = QPoint(x, y);
// }

// void CCircle::move(QPoint point) {
//     center += point;
// }

// void CCircle::scale(int value) {
//     radius = std::max(1, radius + value);
// }

// void CCircle::draw(QPainter& painter) {
//     painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 1));
//     painter.setBrush(Qt::NoBrush);

//     painter.drawEllipse(
//         center.x() - radius,
//         center.y() - radius,
//         radius * 2,
//         radius * 2
//         );
// }

// bool CCircle::contains(QPoint point) {
//     int dx = point.x() - center.x();
//     int dy = point.y() - center.y();

//     return dx * dx + dy * dy <= radius * radius;
// }

// QRect CCircle::getBoundingRect() const {
//     return QRect(
//         center.x() - radius,
//         center.y() - radius,
//         radius * 2,
//         radius * 2
//         );
// }

// QRect CCircle::getScaledBoundingRect(int value) const {
//     int newRadius = std::max(1, radius + value);

//     return QRect(
//         center.x() - newRadius,
//         center.y() - newRadius,
//         newRadius * 2,
//         newRadius * 2
//         );
// }

// // ==================== SQUARE ====================

// CSquare::CSquare(int x, int y) {
//     center = QPoint(x, y);
// }

// void CSquare::move(QPoint point) {
//     center += point;
// }

// void CSquare::scale(int value) {
//     size = std::max(5, size + value * 2);
// }


// void CSquare::draw(QPainter& painter) {
//     painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 1));
//     painter.setBrush(Qt::NoBrush);

//     painter.drawRect(
//         center.x() - size / 2,
//         center.y() - size / 2,
//         size,
//         size
//         );
// }

// bool CSquare::contains(QPoint point) {
//     int left = center.x() - size / 2;
//     int right = center.x() + size / 2;
//     int top = center.y() - size / 2;
//     int bottom = center.y() + size / 2;

//     return point.x() >= left &&
//            point.x() <= right &&
//            point.y() >= top &&
//            point.y() <= bottom;
// }

// QRect CSquare::getBoundingRect() const {
//     return QRect(
//         center.x() - size / 2,
//         center.y() - size / 2,
//         size,
//         size
//         );
// }

// QRect CSquare::getScaledBoundingRect(int value) const {
//     int newSize = std::max(5, size + value * 2);

//     return QRect(
//         center.x() - newSize / 2,
//         center.y() - newSize / 2,
//         newSize,
//         newSize
//         );
// }

// // ==================== LINE ====================

// CLine::CLine(QPoint start, QPoint end) {
//     this->start = start;
//     this->end = end;
// }

// void CLine::move(QPoint point) {
//     start += point;
//     end += point;
// }

// void CLine::scale(int value) {
//     QLineF line(start, end);

//     if (line.length() == 0)
//         return;

//     double newLength = std::max(1.0, line.length() + value * 2);
//     double factor = newLength / line.length();

//     QPointF center = (QPointF(start) + QPointF(end)) / 2.0;

//     start = (center + (QPointF(start) - center) * factor).toPoint();
//     end = (center + (QPointF(end) - center) * factor).toPoint();
// }

// void CLine::draw(QPainter& painter) {
//     painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 1));
//     painter.setBrush(Qt::NoBrush);

//     painter.drawLine(start, end);
// }

// bool CLine::contains(QPoint point) {
//     double dx = end.x() - start.x();
//     double dy = end.y() - start.y();

//     double lengthSquared = dx * dx + dy * dy;

//     if (lengthSquared == 0) {
//         return false;
//     }

//     double t = ((point.x() - start.x()) * dx +
//                 (point.y() - start.y()) * dy) / lengthSquared;

//     t = std::max(0.0, std::min(1.0, t));

//     double closestX = start.x() + t * dx;
//     double closestY = start.y() + t * dy;

//     double distanceX = point.x() - closestX;
//     double distanceY = point.y() - closestY;

//     return distanceX * distanceX +
//                distanceY * distanceY <= 25;
// }

// QRect CLine::getBoundingRect() const {
//     return QRect(start, end).normalized();
// }


// QRect CLine::getScaledBoundingRect(int value) const {
//     QLineF line(start, end);

//     if (line.length() == 0)
//         return QRect(start, end).normalized();

//     double newLength = std::max(1.0, line.length() + value * 2);
//     double factor = newLength / line.length();

//     QPointF center = (QPointF(start) + QPointF(end)) / 2.0;

//     QPoint newStart = (
//                           center + (QPointF(start) - center) * factor
//                           ).toPoint();

//     QPoint newEnd = (
//                         center + (QPointF(end) - center) * factor
//                         ).toPoint();

//     return QRect(newStart, newEnd).normalized();
// }
