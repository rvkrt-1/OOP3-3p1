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
#include <QString>
#include "Storage.h"

class PaintArea : public QWidget {
    Q_OBJECT
private:
    Storage storage;
    int currentTool = 0; // 0 круг, 1 квадрат, 2 линия, 3 стрелка
    QColor currentColor = Qt::black;

    QPoint lineStart, lineEnd;
    bool drawingLine = false;

    bool isDragging = false;
    QPoint lastMousePos;

    // для создания стрелки: первый клик по A, второй по B
    CShape* arrowFrom = nullptr;

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

public:
    explicit PaintArea(QWidget* parent = nullptr);
    void setTool(int tool);
    void setSelectedColor(const QColor& color);
    void groupSelected();
    void unGroupSelected();
    void saveToFile(const QString& path);
    void loadFromFile(const QString& path);
    Storage& getStorage() { return storage; }
};

#endif // PAINTAREA_H
