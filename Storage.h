#pragma once
#ifndef STORAGE_H
#define STORAGE_H

#include "CShape.h"
#include <vector>

class Storage {
private:
    std::vector<CShape*> shapes;

public:
    Storage() = default;

    ~Storage() {
        for (CShape* shape : shapes) {
            delete shape;
        }
    }

    Storage(const Storage&) = delete;
    Storage& operator=(const Storage&) = delete;

    void add(CShape* shape) {
        if (shape != nullptr) {
            shapes.push_back(shape);
        }
    }

    bool contains(QPoint point){
        for(CShape* shape : shapes){
            // if (auto* sub = dynamic_cast<CGroup*>(shape))
            //     sub->contains(point);
            /*else*/if(shape->contains(point))return true;
        }
        return false;
    }

    void setSelected_byPoint(QPoint point, bool ctrl){
        for(CShape* shape : shapes){
            if (auto* sub = dynamic_cast<CGroup*>(shape))
                sub->setSelected_byPoint(point, ctrl);
            else if(shape->contains(point) && ctrl)shape->setSelected(shape->isSelected()?false:true);
            else if(shape->contains(point) && !ctrl)shape->setSelected(true);
            else if(!ctrl &&!(shape->contains(point)))shape->setSelected(false);
        }
    }

    void clearSelection() {
        for (CShape* shape : shapes) {
            if (!shape) continue;
            if (auto* sub = dynamic_cast<CGroup*>(shape))
                sub->setSelected(false);   // рекурсивно по группе
            else
                shape->setSelected(false);
        }
    }



    CShape* get(int index) {
        if (index >= 0 && index < static_cast<int>(shapes.size())) {
            return shapes[index];
        }
        return nullptr;
    }

    int size() const {
        return static_cast<int>(shapes.size());
    }

    void removeSelected() {
        for (int i = 0; i < static_cast<int>(shapes.size());) {
            if (shapes[i]->isSelected()) {
                delete shapes[i];
                shapes.erase(shapes.begin() + i);
            }
            else {
                i++;
            }
        }
    }

    void moveSelected(QPoint delta, const QRect& canvas) {
        for (CShape* shape : shapes) {
            if (!shape->isSelected()) continue;

            QRect currentRect = shape->getBoundingRect();
            QRect newRect = currentRect.translated(delta);

            if (canvas.contains(newRect)) {
                shape->move(delta);
            }
            else {
                int dx = delta.x();
                int dy = delta.y();

                if (newRect.left() < canvas.left()) {
                    dx = canvas.left() - currentRect.left();
                }
                else if (newRect.right() > canvas.right()) {
                    dx = canvas.right() - currentRect.right();
                }

                if (newRect.top() < canvas.top()) {
                    dy = canvas.top() - currentRect.top();
                }
                else if (newRect.bottom() > canvas.bottom()) {
                    dy = canvas.bottom() - currentRect.bottom();
                }

                if (dx != 0 || dy != 0) {
                    shape->move(QPoint(dx, dy));
                }
            }
        }
    }

    void scaleSelected(int value, const QRect& canvas) {
        for (CShape* shape : shapes) {
            if (!shape->isSelected()) continue;

            QRect newRect = shape->getScaledBoundingRect(value);

            if (canvas.contains(newRect)) {
                shape->scale(value);
            }
            else {
                int step = value > 0 ? 1 : -1;
                int currentStep = value;

                while (currentStep != 0) {
                    QRect testRect = shape->getScaledBoundingRect(currentStep);
                    if (canvas.contains(testRect)) {
                        shape->scale(currentStep);
                        break;
                    }
                    currentStep -= step;
                }
            }
        }
    }

    void setSelectedColor(const QColor& color) {
        for (CShape* shape : shapes) {
            if (shape->isSelected()) {
                shape->setColor(color);
            }
        }
    }

    CShape* getShapeAt(QPoint point) {
        for (int i = static_cast<int>(shapes.size()) - 1; i >= 0; --i) {
            if (shapes[i]->contains(point)) {
                return shapes[i];
            }
        }
        return nullptr;
    }

    void groupSelected(){
        CGroup* newGroup = new CGroup();
        for (int i = 0; i < static_cast<int>(shapes.size());) {
            if (shapes[i]->isSelected()) {
                newGroup->add(shapes[i]);
                shapes.erase(shapes.begin() + i);
            }
            else {i++;}
        }
        if( newGroup->isEmpty() )delete newGroup;
        else{
            newGroup->setSelected(false);   // группа выделена как единица
            shapes.push_back(newGroup);
        }
    }
};

#endif // STORAGE_H
