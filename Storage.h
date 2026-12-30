#pragma once
#ifndef STORAGE_H
#define STORAGE_H

#include "CShape.h"
#include <vector>
#include <QFile>
#include <QTextStream>
#include <set>

class IStorageObserver {
public:
    virtual void onStorageChanged() = 0;
    virtual void onSelectionChanged() = 0;
    virtual ~IStorageObserver() = default;
};

class Storage {
private:
    std::vector<CShape*> shapes;
    std::vector<IStorageObserver*> observers;

    CShape* findById(int id, CShape* root) {
        if (!root) return nullptr;
        if (root->getId() == id) return root;
        if (auto* g = dynamic_cast<CGroup*>(root)) {
            for (int i = 0; i < g->size(); ++i) {
                if (CShape* f = findById(id, g->get(i))) return f;
            }
        }
        return nullptr;
    }

    CShape* findById(int id) {
        for (CShape* s : shapes) {
            if (CShape* f = findById(id, s)) return f;
        }
        return nullptr;
    }

    bool isInsideGroup(CGroup* g, CShape* target) {
        if (!g || !target) return false;
        for (int i = 0; i < g->size(); ++i) {
            CShape* child = g->get(i);
            if (child == target) return true;
            if (auto* sub = dynamic_cast<CGroup*>(child))
                if (isInsideGroup(sub, target)) return true;
        }
        return false;
    }

    void moveWithDeps(CShape* shape, QPoint delta, const QRect& canvas,
                      std::set<CShape*>& visited) {
        if (!shape || visited.count(shape)) return;
        visited.insert(shape);

        QRect r = shape->getBoundingRect();
        QRect nr = r.translated(delta);
        if (canvas.contains(nr)) shape->move(delta);

        auto* grp = dynamic_cast<CGroup*>(shape);

        for (CShape* s : shapes) {
            auto* a = dynamic_cast<CArrow*>(s);
            if (!a || a->getFrom() != shape || !a->getTo()) continue;
            if (grp && isInsideGroup(grp, a->getTo())) continue;
            moveWithDeps(a->getTo(), delta, canvas, visited);
        }
    }

    void removeArrowsReferencing(CShape* dead) {
        for (int i = 0; i < static_cast<int>(shapes.size()); ) {
            auto* a = dynamic_cast<CArrow*>(shapes[i]);
            if (a && (a->getFrom() == dead || a->getTo() == dead)) {
                delete a;
                shapes.erase(shapes.begin() + i);
            } else ++i;
        }
    }

    void deleteShape(CShape* shape) {
        if (!shape) return;
        removeArrowsReferencing(shape);
        if (auto* g = dynamic_cast<CGroup*>(shape)) {
            std::vector<CShape*> children = g->giveElements();
            for (CShape* child : children) deleteShape(child);
            delete g;
        } else {
            delete shape;
        }
    }

public:
    Storage() = default;
    ~Storage() { for (CShape* s : shapes) delete s; }
    Storage(const Storage&) = delete;
    Storage& operator=(const Storage&) = delete;

    void addObserver(IStorageObserver* o) { if (o) observers.push_back(o); }
    void notifyChanged() { for (auto* o : observers) o->onStorageChanged(); }
    void notifySelection() { for (auto* o : observers) o->onSelectionChanged(); }

    void add(CShape* shape) {
        if (shape) { shapes.push_back(shape); notifyChanged(); }
    }

    bool contains(QPoint point) {
        for (CShape* s : shapes) if (s && s->contains(point)) return true;
        return false;
    }

    CShape* getShapeAt(QPoint point) {
        for (int i = static_cast<int>(shapes.size()) - 1; i >= 0; --i) {
            if (shapes[i] && shapes[i]->contains(point)) return shapes[i];
        }
        return nullptr;
    }

    void setSelected_byPoint(QPoint point, bool ctrl) {
        for (CShape* shape : shapes) {
            if (!shape) continue;
            if (auto* sub = dynamic_cast<CGroup*>(shape))
                sub->setSelected_byPoint(point, ctrl);
            else if (shape->contains(point) && ctrl)
                shape->setSelected(shape->isSelected() ? false : true);
            else if (shape->contains(point) && !ctrl)
                shape->setSelected(true);
            else if (!ctrl && !(shape->contains(point)))
                shape->setSelected(false);
        }
        notifySelection();
    }

    void clearSelection() {
        for (CShape* shape : shapes) {
            if (!shape) continue;
            if (auto* sub = dynamic_cast<CGroup*>(shape)) sub->setSelected(false);
            else shape->setSelected(false);
        }
        notifySelection();
    }

    CShape* get(int index) {
        if (index >= 0 && index < static_cast<int>(shapes.size())) return shapes[index];
        return nullptr;
    }
    int size() const { return static_cast<int>(shapes.size()); }

    void removeSelected() {
        for (int i = 0; i < static_cast<int>(shapes.size()); ) {
            if (shapes[i]->isSelected()) {
                CShape* dead = shapes[i];
                shapes.erase(shapes.begin() + i);
                deleteShape(dead);
            } else i++;
        }
        notifyChanged();
    }

    void moveSelected(QPoint delta, const QRect& canvas) {
        std::set<CShape*> visited;
        for (CShape* shape : shapes) {
            if (!shape || !shape->isSelected()) continue;
            moveWithDeps(shape, delta, canvas, visited);
        }
        notifySelection();
    }

    void scaleSelected(int value, const QRect& canvas) {
        for (CShape* shape : shapes) {
            if (!shape->isSelected()) continue;
            QRect newRect = shape->getScaledBoundingRect(value);
            if (canvas.contains(newRect)) shape->scale(value);
            else {
                int step = value > 0 ? 1 : -1;
                int cs = value;
                while (cs != 0) {
                    QRect tr = shape->getScaledBoundingRect(cs);
                    if (canvas.contains(tr)) { shape->scale(cs); break; }
                    cs -= step;
                }
            }
        }
        notifySelection();
    }

    void setSelectedColor(const QColor& color) {
        for (CShape* shape : shapes) if (shape && shape->isSelected()) shape->setColor(color);
        notifyChanged();
    }

    void groupSelected() {
        // рекурсивно внутри групп
        for (CShape* s : shapes)
            if (auto* g = dynamic_cast<CGroup*>(s))
                g->groupSelected();

        // на верхнем уровне
        int selectedCount = 0;
        for (CShape* s : shapes)
            if (s && s->isSelected() && !dynamic_cast<CArrow*>(s)) selectedCount++;
        if (selectedCount < 2) { notifyChanged(); return; }

        CGroup* newGroup = new CGroup();
        for (int i = 0; i < static_cast<int>(shapes.size()); ) {
            if (shapes[i]->isSelected() && !dynamic_cast<CArrow*>(shapes[i])) {
                newGroup->add(shapes[i]);
                shapes.erase(shapes.begin() + i);
            } else i++;
        }
        if (newGroup->isEmpty()) delete newGroup;
        else { newGroup->setSelected(true); shapes.push_back(newGroup); }
        notifyChanged();
    }

    void unGroupSelected() {
        // рекурсивно внутри групп
        for (CShape* s : shapes)
            if (auto* g = dynamic_cast<CGroup*>(s))
                g->unGroupSelected();

        // на верхнем уровне
        for (int i = 0; i < static_cast<int>(shapes.size()); ) {
            if (!shapes[i] || !shapes[i]->isSelected()) { ++i; continue; }
            if (auto* sub = dynamic_cast<CGroup*>(shapes[i])) {
                std::vector<CShape*> children = sub->giveElements();

                for (int j = 0; j < static_cast<int>(shapes.size()); ) {
                    auto* a = dynamic_cast<CArrow*>(shapes[j]);
                    if (a && (a->getFrom() == sub || a->getTo() == sub)) {
                        delete a;
                        shapes.erase(shapes.begin() + j);
                    } else ++j;
                }

                for (CShape* child : children) {
                    if (!child) continue;
                    child->setSelected(false);
                    shapes.push_back(child);
                }
                delete sub;
                shapes.erase(shapes.begin() + i);
            } else ++i;
        }
        notifyChanged();
    }

    void saveToFile(const QString& path) {
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
        QTextStream out(&file);
        out << static_cast<int>(shapes.size()) << "\n";
        for (CShape* shape : shapes) if (shape) shape->save(out);
        file.close();
    }

    void loadFromFile(const QString& path) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
        QTextStream in(&file);

        for (CShape* s : shapes) delete s;
        shapes.clear();

        int count; in >> count;
        std::vector<CArrow*> arrows;

        for (int i = 0; i < count; ++i) {
            QString type; in >> type;
            if (type == "arrow") {
                auto* a = new CArrow();
                a->load(in);
                arrows.push_back(a);
            } else {
                CShape* shape = ShapeFactory::create(type);
                if (shape) { shape->load(in); shapes.push_back(shape); }
            }
        }

        for (CArrow* a : arrows) {
            CShape* f = findById(a->getFromId());
            CShape* t = findById(a->getToId());
            if (f && t) {
                a->setEndpoints(f, t);
                shapes.push_back(a);
            } else {
                delete a;
            }
        }
        file.close();
        notifyChanged();
    }
};

#endif // STORAGE_H
