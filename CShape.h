
#pragma once
#ifndef CSHAPE_H
#define CSHAPE_H

#include <QPainter>
#include <QPoint>
#include <QRect>
#include <QColor>

class CShape {
private:
    bool selected = false;
    QColor color = Qt::black;

public:
    // Отображение фигуры
    virtual void draw(QPainter& painter) = 0;

    // Геометрические операции
    virtual void move(QPoint point) = 0;
    //virtual void resize(QPoint point) = 0;
    virtual void scale(int value) = 0;

    // Проверка попадания курсора
    virtual bool contains(QPoint point) = 0;

    // Получение текущих и предполагаемых границ
    virtual QRect getBoundingRect() const = 0;
    //virtual QRect getResizedBoundingRect(QPoint point) const = 0;
    virtual QRect getScaledBoundingRect(int value) const = 0;

    // Выделение
    void setSelected(bool value) {
        selected = value;
    }

    bool isSelected() const {
        return selected;
    }

    // Цвет
    void setColor(const QColor& newColor) {
        color = newColor;
    }

    QColor getColor() const {
        return color;
    }

    // Проверка выхода за рабочую область
    bool isInside(const QRect& area) const {
        return area.contains(getBoundingRect());
    }

    // Проверка границ после изменения размера
    // bool canResize(QPoint point, const QRect& area) const {
    //     return area.contains(getResizedBoundingRect(point));
    // }

    virtual ~CShape() = default;
};

class CCircle : public CShape {
private:
    QPoint center;
    int radius = 30;

public:
    CCircle(int x, int y);

    void move(QPoint point) override;
    //void resize(QPoint point) override;
    void scale(int value) override;
    void draw(QPainter& painter) override;
    bool contains(QPoint point) override;
    QRect getBoundingRect() const override;
    QRect getScaledBoundingRect(int value) const override;
};

class CSquare : public CShape {
private:
    QPoint center;
    int size = 60;

public:
    CSquare(int x, int y);

    void move(QPoint point) override;
    //void resize(QPoint point) override;
    void scale(int value) override;
    void draw(QPainter& painter) override;
    bool contains(QPoint point) override;
    QRect getBoundingRect() const override;
    QRect getScaledBoundingRect(int value) const override;
};

class CLine : public CShape {
private:
    QPoint start;
    QPoint end;

public:
    CLine(QPoint start, QPoint end);

    void move(QPoint point) override;
    //void resize(QPoint point) override;
    void scale(int value) override;
    void draw(QPainter& painter) override;
    bool contains(QPoint point) override;
    QRect getBoundingRect() const override;
    QRect getScaledBoundingRect(int value) const override;
};

#endif // CSHAPE_H
