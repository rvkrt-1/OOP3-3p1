#pragma once
#ifndef CSHAPE_H
#define CSHAPE_H

#include <QPainter>
#include <QEvent>
#include <QKeyEvent>
#include <QPoint>
#include <QRect>
#include <QColor>
#include <QLineF>
#include <vector>
#include <algorithm>
#include <cmath>

class CShape {
private:
    bool selected = false;
    QColor color = Qt::black;

public:
    virtual void draw(QPainter& painter) = 0;
    virtual void move(QPoint point) = 0;
    virtual void scale(int value) = 0;
    virtual bool contains(QPoint point) = 0;
    virtual QRect getBoundingRect() const = 0;
    virtual QRect getScaledBoundingRect(int value) const = 0;

    virtual void setSelected(bool value) { selected = value; }
    bool isSelected() const { return selected; }

    void setColor(const QColor& newColor) { color = newColor; }
    QColor getColor() const { return color; }

    bool isInside(const QRect& area) const {
        return area.contains(getBoundingRect());
    }
    virtual ~CShape() = default;
};

// ==================== CIRCLE ============================================================

class CCircle : public CShape {
private:
    QPoint center;
    int radius = 30;

public:
    CCircle(int x, int y) {
        center = QPoint(x, y);
    }

    void move(QPoint point) override {
        center += point;
    }

    void scale(int value) override {
        radius = std::max(1, radius + value);
    }

    void draw(QPainter& painter) override {
        painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 1));
        painter.setBrush(Qt::NoBrush);

        painter.drawEllipse(
            center.x() - radius,
            center.y() - radius,
            radius * 2,
            radius * 2
            );
    }

    bool contains(QPoint point) override {
        int dx = point.x() - center.x();
        int dy = point.y() - center.y();

        return dx * dx + dy * dy <= radius * radius;
    }

    QRect getBoundingRect() const override {
        return QRect(
            center.x() - radius,
            center.y() - radius,
            radius * 2,
            radius * 2
            );
    }

    QRect getScaledBoundingRect(int value) const override {
        int newRadius = std::max(1, radius + value);

        return QRect(
            center.x() - newRadius,
            center.y() - newRadius,
            newRadius * 2,
            newRadius * 2
            );
    }
};

// ==================== SQUARE ============================================================

class CSquare : public CShape {
private:
    QPoint center;
    int size = 60;

public:
    CSquare(int x, int y) {
        center = QPoint(x, y);
    }

    void move(QPoint point) override {
        center += point;
    }

    void scale(int value) override {
        size = std::max(5, size + value * 2);
    }

    void draw(QPainter& painter) override {
        painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 1));
        painter.setBrush(Qt::NoBrush);

        painter.drawRect(
            center.x() - size / 2,
            center.y() - size / 2,
            size,
            size
            );
    }

    bool contains(QPoint point) override {
        int left   = center.x() - size / 2;
        int right  = center.x() + size / 2;
        int top    = center.y() - size / 2;
        int bottom = center.y() + size / 2;

        return point.x() >= left &&
               point.x() <= right &&
               point.y() >= top &&
               point.y() <= bottom;
    }

    QRect getBoundingRect() const override {
        return QRect(
            center.x() - size / 2,
            center.y() - size / 2,
            size,
            size
            );
    }

    QRect getScaledBoundingRect(int value) const override {
        int newSize = std::max(5, size + value * 2);

        return QRect(
            center.x() - newSize / 2,
            center.y() - newSize / 2,
            newSize,
            newSize
            );
    }
};

// ==================== LINE ============================================================

class CLine : public CShape {
private:
    QPoint start;
    QPoint end;

public:
    CLine(QPoint start, QPoint end) {
        this->start = start;
        this->end = end;
    }

    void move(QPoint point) override {
        start += point;
        end += point;
    }

    void scale(int value) override {
        QLineF line(start, end);

        if (line.length() == 0) return;

        double newLength = std::max(1.0, line.length() + value * 2);
        double factor = newLength / line.length();

        QPointF center = (QPointF(start) + QPointF(end)) / 2.0;

        start = (center + (QPointF(start) - center) * factor).toPoint();
        end   = (center + (QPointF(end)   - center) * factor).toPoint();
    }

    void draw(QPainter& painter) override {
        painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 1));
        painter.setBrush(Qt::NoBrush);

        painter.drawLine(start, end);
    }

    bool contains(QPoint point) override {
        double dx = end.x() - start.x();
        double dy = end.y() - start.y();

        double lengthSquared = dx * dx + dy * dy;

        if (lengthSquared == 0) {
            return false;
        }

        double t = ((point.x() - start.x()) * dx + (point.y() - start.y()) * dy) / lengthSquared;

        t = std::max(0.0, std::min(1.0, t));

        double closestX = start.x() + t * dx;
        double closestY = start.y() + t * dy;

        double distanceX = point.x() - closestX;
        double distanceY = point.y() - closestY;

        return distanceX * distanceX + distanceY * distanceY <= 25;
    }

    QRect getBoundingRect() const override {
        return QRect(start, end).normalized();
    }

    QRect getScaledBoundingRect(int value) const override {
        QLineF line(start, end);

        if (line.length() == 0)
            return QRect(start, end).normalized();

        double newLength = std::max(1.0, line.length() + value * 2);
        double factor = newLength / line.length();

        QPointF center = (QPointF(start) + QPointF(end)) / 2.0;

        QPoint newStart = (center + (QPointF(start) - center) * factor).toPoint();
        QPoint newEnd   = (center + (QPointF(end)   - center) * factor).toPoint();

        return QRect(newStart, newEnd).normalized();
    }
};

// ==================== GROUP ============================================================

class CGroup : public CShape {
private:
    std::vector<CShape*> group;

public:
    CGroup() = default;

    ~CGroup() override {
        for (CShape* shape : group) {
            delete shape;
        }
    }

    CGroup(const CGroup&) = delete;
    CGroup& operator=(const CGroup&) = delete;

    bool isEmpty(){
        return group.empty();
    }

    void add(CShape* shape) {
        group.push_back(shape);
    }

    void draw(QPainter& painter) override {
        for (CShape* shape : group) {
            if (!shape) continue;
            shape->draw(painter);
        }
        // if (isSelected() && !group.empty()) {
        painter.setPen(QPen(Qt::blue, 1, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(getBoundingRect());
        //}
    }

    void move(QPoint point) override {
        for (CShape* shape : group) {
            if (shape) shape->move(point);   // полиморфно
        }
    }

    void scale(int value) override {
        for (CShape* shape : group) {
            if (shape) shape->scale(value);  // полиморфно
        }
    }

    bool contains(QPoint point)override{
        for (CShape* shape : group) {
            if(shape->contains(point))return true;
        }
        return false;
    }

    void setSelected(bool value) override {
        CShape::setSelected(value);
        for (CShape* shape : group) {
            if(CGroup* cgr = dynamic_cast<CGroup*>(shape))cgr->setSelected(value);
            if (!shape) continue;
            else shape->setSelected(value);
        }
    }

    // попал ли клик в кого-то из детей (лист или вложенная группа)
    void setSelected_byPoint(QPoint point, bool ctrl) {
        bool hit = false;
        for (CShape* shape : group) {
            if (!shape) continue;
            if (shape->contains(point)) { hit = true; break; }
        }

        if (hit) {
            if (ctrl) setSelected(isSelected()?false:true);   // toggle группы
            else if(!ctrl) setSelected(true);                    // выделить всю группу
        }
        else if (!hit && !ctrl) {
            setSelected(false);                             // клик мимо — снять группу
        }
    }

    QRect getBoundingRect() const override {
        if (group.empty()) return QRect();

        QRect result = group.front()->getBoundingRect();
        for (size_t i = 1; i < group.size(); ++i) {
            if (!group[i]) continue;
            result = result.united(group[i]->getBoundingRect());
        }
        return result;
    }

    QRect getScaledBoundingRect(int value) const override {
        if (group.empty()) return QRect();

        QRect result = group.front()->getScaledBoundingRect(value);
        for (size_t i = 1; i < group.size(); ++i) {
            if (!group[i]) continue;
            result = result.united(group[i]->getScaledBoundingRect(value));
        }
        return result;
    }

};

#endif // CSHAPE_H
