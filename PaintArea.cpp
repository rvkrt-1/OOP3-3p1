#include "PaintArea.h"
#include <vector>
#include <QColorDialog>

PaintArea::PaintArea(QWidget* parent) : QWidget(parent) {
    setMinimumSize(400, 300);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    setStyleSheet("background-color: white;");
}

void PaintArea::setTool(int tool) {
    currentTool = tool;
    arrowFrom = nullptr;
}

void PaintArea::setSelectedColor(const QColor& color) {
    currentColor = color;
    storage.setSelectedColor(color);
    update();
}

void PaintArea::groupSelected() { storage.groupSelected(); update(); }
void PaintArea::unGroupSelected() { storage.unGroupSelected(); update(); }
void PaintArea::saveToFile(const QString& path) { storage.saveToFile(path); }
void PaintArea::loadFromFile(const QString& path) { storage.loadFromFile(path); update(); }

void PaintArea::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);
    for (int i = 0; i < storage.size(); i++) storage.get(i)->draw(painter);
    if (drawingLine) painter.drawLine(lineStart, lineEnd);
}

void PaintArea::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    int w = width(), h = height();
    bool changed = false;
    for (int i = 0; i < storage.size(); i++) {
        CShape* shape = storage.get(i);
        QRect r = shape->getBoundingRect();
        int dx = 0, dy = 0;
        if (r.right() >= w) dx = w - 1 - r.right();
        if (r.left() < 0) dx = -r.left();
        if (r.bottom() >= h) dy = h - 1 - r.bottom();
        if (r.top() < 0) dy = -r.top();
        if (dx != 0 || dy != 0) { shape->move(QPoint(dx, dy)); changed = true; }
    }
    if (changed) update();
}

void PaintArea::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton) return;
    setFocus();

    QPoint point = event->pos();
    bool ctrl = event->modifiers() & Qt::ControlModifier;

    // --- Инструмент «стрелка» (3): два клика ---
    if (currentTool == 3) {
        CShape* hit = storage.getShapeAt(point);
        if (!hit) return;
        if (dynamic_cast<CArrow*>(hit)) return;
        if (!arrowFrom) {
            arrowFrom = hit;
        } else {
            if (arrowFrom != hit) {
                storage.add(new CArrow(arrowFrom, hit));
            }
            arrowFrom = nullptr;
        }
        update();
        return;
    }

    if (storage.contains(point)) {
        storage.setSelected_byPoint(point, ctrl);
        isDragging = true;
        lastMousePos = point;
        update();
        return;
    } else {
        storage.clearSelection();
        update();
    }

    if (currentTool == 0) {
        auto* c = new CCircle(point.x(), point.y());
        c->setColor(currentColor);
        storage.add(c);
    } else if (currentTool == 1) {
        auto* s = new CSquare(point.x(), point.y());
        s->setColor(currentColor);
        storage.add(s);
    } else if (currentTool == 2) {
        lineStart = point; lineEnd = point; drawingLine = true;
    }

    lastMousePos = point;
    update();
}

void PaintArea::mouseMoveEvent(QMouseEvent* event) {
    if (drawingLine) {
        lineEnd = event->pos();
        lineEnd.setX(qBound(0, lineEnd.x(), width() - 1));
        lineEnd.setY(qBound(0, lineEnd.y(), height() - 1));
        update();
    } else if (isDragging) {
        QPoint delta = event->pos() - lastMousePos;
        storage.moveSelected(delta, rect());
        lastMousePos = event->pos();
        update();
    }
}

void PaintArea::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton) return;
    if (drawingLine) {
        lineEnd = event->pos();
        lineEnd.setX(qBound(0, lineEnd.x(), width() - 1));
        lineEnd.setY(qBound(0, lineEnd.y(), height() - 1));
        auto* l = new CLine(lineStart, lineEnd);
        l->setColor(currentColor);
        storage.add(l);
        drawingLine = false;
        update();
    } else if (isDragging) isDragging = false;
}

void PaintArea::keyPressEvent(QKeyEvent* event) {
    int step = 3;
    QPoint delta(0, 0);
    switch (event->key()) {
    case Qt::Key_Left: delta.setX(-step); break;
    case Qt::Key_Right: delta.setX(step); break;
    case Qt::Key_Up: delta.setY(-step); break;
    case Qt::Key_Down: delta.setY(step); break;
    case Qt::Key_Delete: storage.removeSelected(); update(); return;
    case Qt::Key_G: storage.groupSelected(); update(); return;
    case Qt::Key_H: storage.unGroupSelected(); update(); return;
    case Qt::Key_Plus:
    case Qt::Key_Equal: storage.scaleSelected(step, rect()); update(); break;
    case Qt::Key_Minus: storage.scaleSelected(-step, rect()); update(); break;
    default: QWidget::keyPressEvent(event); return;
    }
    storage.moveSelected(delta, rect());
    update();
}
