
#ifndef STORAGE_H
#define STORAGE_H
#pragma once

#include "CShape.h"
#include <vector>

class Storage {
private:
    std::vector<CShape*> shapes;

public:
    Storage() = default;
    ~Storage();

    // Запрет копирования
    Storage(const Storage&) = delete;
    Storage& operator=(const Storage&) = delete;

    // Управление фигурами
    void add(CShape* shape);
    CShape* get(int index);
    int size() const;

    // Удаление
    void removeSelected();

    // Перемещение
    void moveSelected(QPoint point);
    bool canMoveSelected(QPoint delta, const QRect& canvas) const;


    bool canScaleSelected(int value, const QRect& canvas) const;
    void scaleSelected(int value);

    // Изменение цвета
    void setSelectedColor(const QColor& color);

    // Поиск фигур
    CShape* getShapeAt(QPoint point);
};

#endif // STORAGE_H
