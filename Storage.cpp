#include "Storage.h"

Storage::~Storage() {
    for (CShape* shape : shapes) {
        delete shape;
    }
}

void Storage::add(CShape* shape) {
    if (shape != nullptr) {
        shapes.push_back(shape);
    }
}

CShape* Storage::get(int index) {
    if (index >= 0 && index < static_cast<int>(shapes.size())) {
        return shapes[index];
    }

    return nullptr;
}

int Storage::size() const {
    return static_cast<int>(shapes.size());
}

void Storage::removeSelected() {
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

void Storage::moveSelected(QPoint point) {
    for (CShape* shape : shapes) {
        if (shape->isSelected()) {
            shape->move(point);
        }
    }
}

bool Storage::canMoveSelected(QPoint delta, const QRect& canvas) const {
    for (CShape* shape : shapes) {
        if (shape->isSelected()) {
            QRect newRect = shape->getBoundingRect().translated(delta);

            if (!canvas.contains(newRect)) {
                return false;
            }
        }
    }

    return true;
}

void Storage::scaleSelected(int value) {
    for (CShape* shape : shapes) {
        if (shape->isSelected()) {
            shape->scale(value);
        }
    }
}

bool Storage::canScaleSelected(int value, const QRect& canvas) const {
    for (CShape* shape : shapes) {
        if (shape->isSelected()) {
            QRect r = shape->getScaledBoundingRect(value);

            if (!canvas.contains(r))
                return false;
        }
    }
    return true;
}

void Storage::setSelectedColor(const QColor& color) {
    for (CShape* shape : shapes) {
        if (shape->isSelected()) {
            shape->setColor(color);
        }
    }
}

CShape* Storage::getShapeAt(QPoint point) {
    for (int i = static_cast<int>(shapes.size()) - 1; i >= 0; --i) {
        if (shapes[i]->contains(point)) {
            return shapes[i];
        }
    }

    return nullptr;
}
