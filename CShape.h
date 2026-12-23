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
#include <QTextStream>
#include <QString>
#include <vector>
#include <algorithm>
#include <cmath>
#include <functional>
#include <map>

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

    virtual QString getType() const = 0;
    virtual void save(QTextStream& out) const = 0;
    virtual void load(QTextStream& in) = 0;

    virtual ~CShape() = default;
};

// ==================== FACTORY ============================================================

class ShapeFactory {
public:
    using Creator = std::function<CShape*()>;

    static std::map<QString, Creator>& registry() {
        static std::map<QString, Creator> map;
        return map;
    }

    static void registerType(const QString& type, Creator creator) {
        registry()[type] = creator;
    }

    static CShape* create(const QString& type) {
        auto it = registry().find(type);
        if (it != registry().end()) return it->second();
        return nullptr;
    }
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

    QString getType() const override { return "circle"; }

    void save(QTextStream& out) const override {
        out << "circle "
            << center.x() << " " << center.y() << " "
            << radius << " "
            << getColor().name() << "\n";
    }

    void load(QTextStream& in) override {
        int x, y, r;
        QString colorName;
        in >> x >> y >> r >> colorName;
        center = QPoint(x, y);
        radius = r;
        setColor(QColor(colorName));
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

    QString getType() const override { return "square"; }

    void save(QTextStream& out) const override {
        out << "square "
            << center.x() << " " << center.y() << " "
            << size << " "
            << getColor().name() << "\n";
    }

    void load(QTextStream& in) override {
        int x, y, s;
        QString colorName;
        in >> x >> y >> s >> colorName;
        center = QPoint(x, y);
        size = s;
        setColor(QColor(colorName));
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

    QString getType() const override { return "line"; }

    void save(QTextStream& out) const override {
        out << "line "
            << start.x() << " " << start.y() << " "
            << end.x() << " " << end.y() << " "
            << getColor().name() << "\n";
    }

    void load(QTextStream& in) override {
        int x1, y1, x2, y2;
        QString colorName;
        in >> x1 >> y1 >> x2 >> y2 >> colorName;
        start = QPoint(x1, y1);
        end   = QPoint(x2, y2);
        setColor(QColor(colorName));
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

    bool isEmpty() {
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
        painter.setPen(QPen(Qt::blue, 1, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(getBoundingRect());
    }

    void move(QPoint point) override {
        for (CShape* shape : group) {
            if (shape) shape->move(point);
        }
    }

    void scale(int value) override {
        for (CShape* shape : group) {
            if (shape) shape->scale(value);
        }
    }

    bool contains(QPoint point) override {
        for (CShape* shape : group) {
            if (shape && shape->contains(point)) return true;
        }
        return false;
    }

    void setSelected(bool value) override {
        CShape::setSelected(value);
        for (CShape* shape : group) {
            if (shape) shape->setSelected(value);
        }
    }

    void setSelected_byPoint(QPoint point, bool ctrl) {
        bool hit = false;
        for (CShape* shape : group) {
            if (!shape) continue;
            if (shape->contains(point)) { hit = true; break; }
        }

        if (hit) {
            if (ctrl) setSelected(isSelected() ? false : true);
            else      setSelected(true);
        }
        else if (!ctrl) {
            setSelected(false);
        }
    }

    std::vector<CShape*> giveElements() {
        std::vector<CShape*> result;
        group.swap(result);
        return result;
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

    QString getType() const override { return "group"; }

    void save(QTextStream& out) const override {
        out << "group " << static_cast<int>(group.size()) << "\n";
        for (CShape* shape : group) {
            if (shape) shape->save(out);
        }
    }

    void load(QTextStream& in) override {
        int count;
        in >> count;
        for (int i = 0; i < count; ++i) {
            QString type;
            in >> type;
            CShape* shape = ShapeFactory::create(type);
            if (shape) {
                shape->load(in);
                group.push_back(shape);
            }
        }
    }
};

#endif // CSHAPE_H
