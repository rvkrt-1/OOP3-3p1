#pragma once
#ifndef CSHAPE_H
#define CSHAPE_H

#include <QPainter>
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
    int id = 0;

public:
    virtual void draw(QPainter& painter) = 0;
    virtual void move(QPoint point) = 0;
    virtual void scale(int value) = 0;
    virtual bool contains(QPoint point) = 0;
    virtual QRect getBoundingRect() const = 0;
    virtual QRect getScaledBoundingRect(int value) const = 0;

    virtual void setSelected(bool value) { selected = value; }
    bool isSelected() const { return selected; }

    virtual void setColor(const QColor& newColor) { color = newColor; }
    QColor getColor() const { return color; }

    int getId() const { return id; }
    void setId(int newId) { id = newId; }

    static int& idCounter() {
        static int counter = 1;
        return counter;
    }
    static int nextId() { return idCounter()++; }
    static void bumpId(int usedId) {
        if (usedId >= idCounter()) idCounter() = usedId + 1;
    }

    bool isInside(const QRect& area) const {
        return area.contains(getBoundingRect());
    }

    virtual QString getType() const = 0;
    virtual void save(QTextStream& out) const = 0;
    virtual void load(QTextStream& in) = 0;

    virtual ~CShape() = default;
};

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

class CCircle : public CShape {
private:
    QPoint center;
    int radius = 30;
public:
    CCircle(int x, int y) : center(x, y) { setId(CShape::nextId()); }
    void move(QPoint point) override { center += point; }
    void scale(int value) override { radius = std::max(1, radius + value); }
    void draw(QPainter& painter) override {
        painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 1));
        painter.setBrush(Qt::NoBrush);
        painter.drawEllipse(center.x() - radius, center.y() - radius, radius * 2, radius * 2);
    }
    bool contains(QPoint point) override {
        int dx = point.x() - center.x();
        int dy = point.y() - center.y();
        return dx * dx + dy * dy <= radius * radius;
    }
    QRect getBoundingRect() const override {
        return QRect(center.x() - radius, center.y() - radius, radius * 2, radius * 2);
    }
    QRect getScaledBoundingRect(int value) const override {
        int newRadius = std::max(1, radius + value);
        return QRect(center.x() - newRadius, center.y() - newRadius, newRadius * 2, newRadius * 2);
    }
    QString getType() const override { return "circle"; }
    void save(QTextStream& out) const override {
        out << "circle " << getId() << " " << center.x() << " " << center.y() << " "
            << radius << " " << getColor().name() << "\n";
    }
    void load(QTextStream& in) override {
        int x, y, r, id; QString c;
        in >> id >> x >> y >> r >> c;
        setId(id);
        CShape::bumpId(id);
        center = QPoint(x, y); radius = r; setColor(QColor(c));
    }
};

class CSquare : public CShape {
private:
    QPoint center;
    int size = 60;
public:
    CSquare(int x, int y) : center(x, y) { setId(CShape::nextId()); }
    void move(QPoint point) override { center += point; }
    void scale(int value) override { size = std::max(5, size + value * 2); }
    void draw(QPainter& painter) override {
        painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 1));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(center.x() - size / 2, center.y() - size / 2, size, size);
    }
    bool contains(QPoint point) override {
        int l = center.x() - size / 2, r = center.x() + size / 2;
        int t = center.y() - size / 2, b = center.y() + size / 2;
        return point.x() >= l && point.x() <= r && point.y() >= t && point.y() <= b;
    }
    QRect getBoundingRect() const override {
        return QRect(center.x() - size / 2, center.y() - size / 2, size, size);
    }
    QRect getScaledBoundingRect(int value) const override {
        int s = std::max(5, size + value * 2);
        return QRect(center.x() - s / 2, center.y() - s / 2, s, s);
    }
    QString getType() const override { return "square"; }
    void save(QTextStream& out) const override {
        out << "square " << getId() << " " << center.x() << " " << center.y() << " "
            << size << " " << getColor().name() << "\n";
    }
    void load(QTextStream& in) override {
        int x, y, s, id; QString c;
        in >> id >> x >> y >> s >> c;
        setId(id);
        CShape::bumpId(id);
        center = QPoint(x, y); size = s; setColor(QColor(c));
    }
};

class CLine : public CShape {
private:
    QPoint start, end;
public:
    CLine(QPoint start, QPoint end) : start(start), end(end) { setId(CShape::nextId()); }
    void move(QPoint point) override { start += point; end += point; }
    void scale(int value) override {
        QLineF line(start, end);
        if (line.length() == 0) return;
        double nl = std::max(1.0, line.length() + value * 2);
        double f = nl / line.length();
        QPointF c = (QPointF(start) + QPointF(end)) / 2.0;
        start = (c + (QPointF(start) - c) * f).toPoint();
        end = (c + (QPointF(end) - c) * f).toPoint();
    }
    void draw(QPainter& painter) override {
        painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 1));
        painter.setBrush(Qt::NoBrush);
        painter.drawLine(start, end);
    }
    bool contains(QPoint point) override {
        double dx = end.x() - start.x(), dy = end.y() - start.y();
        double ls = dx * dx + dy * dy;
        if (ls == 0) return false;
        double t = ((point.x() - start.x()) * dx + (point.y() - start.y()) * dy) / ls;
        t = std::max(0.0, std::min(1.0, t));
        double cx = start.x() + t * dx, cy = start.y() + t * dy;
        double ex = point.x() - cx, ey = point.y() - cy;
        return ex * ex + ey * ey <= 25;
    }
    QRect getBoundingRect() const override { return QRect(start, end).normalized(); }
    QRect getScaledBoundingRect(int value) const override {
        QLineF line(start, end);
        if (line.length() == 0) return QRect(start, end).normalized();
        double nl = std::max(1.0, line.length() + value * 2);
        double f = nl / line.length();
        QPointF c = (QPointF(start) + QPointF(end)) / 2.0;
        QPoint ns = (c + (QPointF(start) - c) * f).toPoint();
        QPoint ne = (c + (QPointF(end) - c) * f).toPoint();
        return QRect(ns, ne).normalized();
    }
    QString getType() const override { return "line"; }
    void save(QTextStream& out) const override {
        out << "line " << getId() << " " << start.x() << " " << start.y() << " "
            << end.x() << " " << end.y() << " " << getColor().name() << "\n";
    }
    void load(QTextStream& in) override {
        int x1, y1, x2, y2, id; QString c;
        in >> id >> x1 >> y1 >> x2 >> y2 >> c;
        setId(id);
        CShape::bumpId(id);
        start = QPoint(x1, y1); end = QPoint(x2, y2); setColor(QColor(c));
    }
};

class CGroup : public CShape {
private:
    std::vector<CShape*> group;
public:
    CGroup() { setId(CShape::nextId()); }
    ~CGroup() override { for (CShape* s : group) delete s; }
    CGroup(const CGroup&) = delete;
    CGroup& operator=(const CGroup&) = delete;

    bool isEmpty() { return group.empty(); }
    int size() { return static_cast<int>(group.size()); }
    CShape* get(int i) { return group[i]; }
    void add(CShape* shape) { group.push_back(shape); }

    void draw(QPainter& painter) override {
        for (CShape* s : group) if (s) s->draw(painter);
        painter.setPen(QPen(Qt::blue, 1, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(getBoundingRect());
    }
    void move(QPoint point) override { for (CShape* s : group) if (s) s->move(point); }
    void scale(int value) override { for (CShape* s : group) if (s) s->scale(value); }
    // bool contains(QPoint point) override {
    //     for (CShape* s : group) if (s && s->contains(point)) return true;
    //     return false;
    // }
    void setSelected(bool value) override {
        CShape::setSelected(value);
        for (CShape* s : group) if (s) s->setSelected(value);
    }
    bool contains(QPoint point) override {
        for (CShape* s : group) if (s && s->contains(point)) return true;
        return getBoundingRect().contains(point);   // рамка группы
    }

    void setSelected_byPoint(QPoint point, bool ctrl) {
        bool hit = false;
        // попал в лист или в рамку группы
        if (getBoundingRect().contains(point)) hit = true;
        else {
            for (CShape* s : group) if (s && s->contains(point)) { hit = true; break; }
        }
        if (hit) {
            if (ctrl) setSelected(isSelected() ? false : true);
            else setSelected(true);
        } else if (!ctrl) setSelected(false);
    }
    void setColor(const QColor& newColor) override {
        CShape::setColor(newColor);
        for (CShape* s : group) if (s) s->setColor(newColor);
    }
    std::vector<CShape*> giveElements() {
        std::vector<CShape*> r; group.swap(r); return r;
    }

    void groupSelected() {
        for (CShape* s : group)
            if (auto* sub = dynamic_cast<CGroup*>(s))
                sub->groupSelected();

        int selectedCount = 0;
        for (CShape* s : group)
            if (s && s->isSelected() && s->getType() != "arrow") selectedCount++;
        if (selectedCount < 2) return;

        CGroup* newGroup = new CGroup();
        for (int i = 0; i < static_cast<int>(group.size()); ) {
            if (group[i]->isSelected() && group[i]->getType() != "arrow") {
                newGroup->add(group[i]);
                group.erase(group.begin() + i);
            } else i++;
        }
        if (newGroup->isEmpty()) delete newGroup;
        else {
            newGroup->setSelected(true);
            group.push_back(newGroup);
        }
    }

    void unGroupSelected() {
        for (int i = 0; i < static_cast<int>(group.size()); ) {
            if (!group[i] || !group[i]->isSelected()) { ++i; continue; }
            if (auto* sub = dynamic_cast<CGroup*>(group[i])) {
                std::vector<CShape*> children = sub->giveElements();
                for (CShape* child : children) {
                    if (!child) continue;
                    child->setSelected(false);
                    group.push_back(child);
                }
                delete sub;
                group.erase(group.begin() + i);
            } else ++i;
        }
        for (CShape* s : group)
            if (auto* sub = dynamic_cast<CGroup*>(s))
                sub->unGroupSelected();
    }

    QRect getBoundingRect() const override {
        if (group.empty()) return QRect();
        QRect r = group.front()->getBoundingRect();
        for (size_t i = 1; i < group.size(); ++i)
            if (group[i]) r = r.united(group[i]->getBoundingRect());
        return r;
    }
    QRect getScaledBoundingRect(int value) const override {
        if (group.empty()) return QRect();
        QRect r = group.front()->getScaledBoundingRect(value);
        for (size_t i = 1; i < group.size(); ++i)
            if (group[i]) r = r.united(group[i]->getScaledBoundingRect(value));
        return r;
    }
    QString getType() const override { return "group"; }
    void save(QTextStream& out) const override {
        out << "group " << getId() << " " << static_cast<int>(group.size()) << "\n";
        for (CShape* s : group) if (s) s->save(out);
    }
    void load(QTextStream& in) override {
        int id, count; in >> id >> count;
        setId(id);
        CShape::bumpId(id);
        for (int i = 0; i < count; ++i) {
            QString type; in >> type;
            CShape* s = ShapeFactory::create(type);
            if (s) { s->load(in); group.push_back(s); }
        }
    }
};

class CArrow : public CShape {
private:
    CShape* from = nullptr;
    CShape* to = nullptr;
    int fromId = 0;
    int toId = 0;
    bool bidirectional = false;
public:
    CArrow(CShape* from, CShape* to, bool bidirectional = false)
        : from(from), to(to), bidirectional(bidirectional) {
        if (from) fromId = from->getId();
        if (to) toId = to->getId();
        setId(CShape::nextId());
    }
    CArrow() { setId(CShape::nextId()); }

    CShape* getFrom() const { return from; }
    CShape* getTo() const { return to; }
    int getFromId() const { return fromId; }
    int getToId() const { return toId; }

    void setEndpoints(CShape* f, CShape* t) {
        from = f; to = t;
        fromId = f ? f->getId() : 0;
        toId = t ? t->getId() : 0;
    }

    void draw(QPainter& painter) override {
        if (!from || !to) return;
        QPoint p1 = from->getBoundingRect().center();
        QPoint p2 = to->getBoundingRect().center();
        painter.setPen(isSelected() ? QPen(Qt::red, 3) : QPen(getColor(), 2));
        painter.setBrush(Qt::NoBrush);
        painter.drawLine(p1, p2);
        QLineF l(p1, p2);
        double angle = std::atan2(-l.dy(), l.dx());
        double a1 = angle + M_PI / 7.0, a2 = angle - M_PI / 7.0;
        painter.drawLine(p2, p2 - QPoint(15 * std::cos(a1), -15 * std::sin(a1)));
        painter.drawLine(p2, p2 - QPoint(15 * std::cos(a2), -15 * std::sin(a2)));
        if (bidirectional) {
            double b1 = angle + M_PI - M_PI / 7.0;
            double b2 = angle + M_PI + M_PI / 7.0;
            painter.drawLine(p1, p1 - QPoint(15 * std::cos(b1), -15 * std::sin(b1)));
            painter.drawLine(p1, p1 - QPoint(15 * std::cos(b2), -15 * std::sin(b2)));
        }
    }

    void move(QPoint) override {}
    void scale(int) override {}

    bool contains(QPoint point) override {
        if (!from || !to) return false;
        QPoint p1 = from->getBoundingRect().center();
        QPoint p2 = to->getBoundingRect().center();
        double dx = p2.x() - p1.x(), dy = p2.y() - p1.y();
        double ls = dx * dx + dy * dy;
        if (ls == 0) return false;
        double t = ((point.x() - p1.x()) * dx + (point.y() - p1.y()) * dy) / ls;
        t = std::max(0.0, std::min(1.0, t));
        double cx = p1.x() + t * dx, cy = p1.y() + t * dy;
        double ex = point.x() - cx, ey = point.y() - cy;
        return ex * ex + ey * ey <= 25;
    }

    QRect getBoundingRect() const override {
        if (!from || !to) return QRect();
        return QRect(from->getBoundingRect().center(),
                     to->getBoundingRect().center()).normalized();
    }
    QRect getScaledBoundingRect(int value) const override {
        Q_UNUSED(value);
        return getBoundingRect();
    }
    QString getType() const override { return "arrow"; }

    void save(QTextStream& out) const override {
        out << "arrow " << getId() << " " << fromId << " " << toId << " "
            << (bidirectional ? 1 : 0) << "\n";
    }
    void load(QTextStream& in) override {
        int id, bidir = 0;
        in >> id >> fromId >> toId >> bidir;
        setId(id);
        CShape::bumpId(id);
        bidirectional = (bidir != 0);
    }
};

#endif // CSHAPE_H
