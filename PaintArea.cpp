
#include "PaintArea.h"
#include <vector>
#include <QColorDialog>

PaintArea::PaintArea(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(400, 300);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    setStyleSheet("background-color: white;");
}

void PaintArea::setTool(int tool) {
    currentTool = tool;
}

void PaintArea::setSelectedColor(const QColor& color) {
    storage.setSelectedColor(color);
    update();
}

void PaintArea::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);

    for (int i = 0; i < storage.size(); i++) {
        storage.get(i)->draw(painter);
    }

    if (drawingLine) {
        painter.drawLine(lineStart, lineEnd);
    }
}

void PaintArea::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);

    int w = width();
    int h = height();
    bool changed = false;

    for (int i = 0; i < storage.size(); i++) {
        CShape* shape = storage.get(i);
        QRect r = shape->getBoundingRect();

        int dx = 0, dy = 0;

        if (r.right() >= w) dx = w - 1 - r.right();
        if (r.left() < 0) dx = -r.left();

        if (r.bottom() >= h) dy = h - 1 - r.bottom();
        if (r.top() < 0) dy = -r.top();

        if (dx != 0 || dy != 0) {
            shape->move(QPoint(dx, dy));
            changed = true;
        }
    }

    if (changed) {
        update();
    }
}

void PaintArea::mousePressEvent(QMouseEvent* event) {

    if (event->button() != Qt::LeftButton)
        return;

    setFocus();

    QPoint point = event->pos();
    bool ctrl = event->modifiers() & Qt::ControlModifier;

    std::vector<CShape*> clickedShapes;

    for (int i = 0; i < storage.size(); i++) {
        CShape* shape = storage.get(i);

        if (shape->contains(point)) {
            clickedShapes.push_back(shape);
        }
    }

    if (clickedShapes.empty()) {
        isDragging = false;
        //isResizing = false;
        //resizingShape = nullptr;

        if (!ctrl) {
            for (int i = 0; i < storage.size(); i++) {
                storage.get(i)->setSelected(false);
            }

            if (currentTool == 0) {
                storage.add(new CCircle(point.x(), point.y()));
            }
            else if (currentTool == 1) {
                storage.add(new CSquare(point.x(), point.y()));
            }
            else if (currentTool == 2) {
                lineStart = point;
                lineEnd = point;
                drawingLine = true;
            }
        }

        update();
        return;
    }

    if (ctrl) {
        for (CShape* shape : clickedShapes) {
            shape->setSelected(!shape->isSelected());
        }

        isDragging = false;
        //isResizing = false;
        //resizingShape = nullptr;

        update();
        return;
    }

    bool alreadySelected = false;

    for (CShape* shape : clickedShapes) {
        if (shape->isSelected()) {
            alreadySelected = true;
            break;
        }
    }

    if (!alreadySelected) {
        for (int i = 0; i < storage.size(); i++) {
            storage.get(i)->setSelected(false);
        }
    }

    for (CShape* shape : clickedShapes) {
        shape->setSelected(true);
    }
    isDragging = true;
    lastMousePos = point;
    update();
}

void PaintArea::mouseMoveEvent(QMouseEvent* event) {

    if (drawingLine) {
        lineEnd = event->pos();

        lineEnd.setX(qBound(0, lineEnd.x(), width() - 1));
        lineEnd.setY(qBound(0, lineEnd.y(), height() - 1));

        update();
    }
    else if (isDragging) {
        QPoint delta = event->pos() - lastMousePos;

        if (storage.canMoveSelected(delta, rect())) {
            storage.moveSelected(delta);
            lastMousePos = event->pos();
            update();
        }
    }
}

void PaintArea::mouseReleaseEvent(QMouseEvent* event) {

    if (event->button() != Qt::LeftButton)
        return;

    if (drawingLine) {
        lineEnd = event->pos();

        lineEnd.setX(qBound(0, lineEnd.x(), width() - 1));
        lineEnd.setY(qBound(0, lineEnd.y(), height() - 1));

        storage.add(new CLine(lineStart, lineEnd));

        drawingLine = false;
        update();
    }
    else if (isDragging) {
        isDragging = false;
    }
}

void PaintArea::keyPressEvent(QKeyEvent* event) {
    int step = 3;

    QPoint delta(0, 0);

    switch (event->key()) {
    case Qt::Key_Left:
        delta.setX(-step);
        break;

    case Qt::Key_Right:
        delta.setX(step);
        break;

    case Qt::Key_Up:
        delta.setY(-step);
        break;

    case Qt::Key_Down:
        delta.setY(step);
        break;

    case Qt::Key_Delete:
        storage.removeSelected();
        update();
        return;

    case Qt::Key_Plus:
    case Qt::Key_Equal:
        if (storage.canScaleSelected(step, rect())) {
            storage.scaleSelected(step);
            update();
        }
        break;

    case Qt::Key_Minus:
        if (storage.canScaleSelected(-step, rect())) {
            storage.scaleSelected(-step);
            update();
        }
        break;

    default:
        QWidget::keyPressEvent(event);
        return;
    }

    if (storage.canMoveSelected(delta, rect())) {
        storage.moveSelected(delta);
        update();
    }
}
