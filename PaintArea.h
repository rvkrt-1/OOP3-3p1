
#pragma once
#ifndef PAINTAREA_H
#define PAINTAREA_H

#include <QWidget>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QResizeEvent>
#include <QColorDialog>
#include <QColor>

#include "Storage.h"

class PaintArea : public QWidget {
    Q_OBJECT

private:
    Storage storage;
    int currentTool = 0;

    // Рисование линии
    QPoint lineStart;
    QPoint lineEnd;
    bool drawingLine = false;

    // Перемещение и изменение размера
    bool isDragging = false;
    QPoint lastMousePos;

    // Поиск всех фигур под курсором
    bool multipleSelections(QPoint point);


protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

public:
    // Изменение цвета выделенных фигур
    void setSelectedColor(const QColor& color);

    explicit PaintArea(QWidget* parent = nullptr);

    void setTool(int tool);

};

#endif // PAINTAREA_H
