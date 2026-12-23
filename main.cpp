#include "mainwindow.h"
#include <QApplication>
#include "CShape.h"

static void registerShapes() {
    ShapeFactory::registerType("circle", []() { return new CCircle(0, 0); });
    ShapeFactory::registerType("square", []() { return new CSquare(0, 0); });
    ShapeFactory::registerType("line",   []() { return new CLine(QPoint(), QPoint()); });
    ShapeFactory::registerType("group",  []() { return new CGroup(); });
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    registerShapes();
    MainWindow w;
    w.show();
    return a.exec();
}
