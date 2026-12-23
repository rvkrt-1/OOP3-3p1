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
    int currentTool = 0;

    QPoint lineStart;
    QPoint lineEnd;
    bool drawingLine = false;

    bool isDragging = false;
    QPoint lastMousePos;
    bool multipleSelections(QPoint point);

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
};

#endif // PAINTAREA_H
