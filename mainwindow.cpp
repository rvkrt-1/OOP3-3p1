#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QColorDialog>
#include <QFileDialog>
#include "ObjectTree.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    paintArea = new PaintArea(ui->drawingContainer);

    QVBoxLayout* layout = new QVBoxLayout(ui->drawingContainer);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(paintArea);

    objectTree = new ObjectTree(ui->treeWidget, &paintArea->getStorage(), this);

    connect(ui->actionCircle, &QAction::triggered, this, [this]() {
        paintArea->setTool(0);
    });
    connect(ui->actionCquare, &QAction::triggered, this, [this]() {
        paintArea->setTool(1);
    });
    connect(ui->actionLine, &QAction::triggered, this, [this]() {
        paintArea->setTool(2);
    });
    connect(ui->actionArrow, &QAction::triggered, this, [this]() {
        paintArea->setTool(3);
    });
    connect(ui->actionChoose_color, &QAction::triggered, this, [this]() {
        QColor color = QColorDialog::getColor(Qt::black, this, "Выбор цвета");
        if (color.isValid()) paintArea->setSelectedColor(color);
    });

    connect(ui->actionGroup_selected, &QAction::triggered, this, [this]() {
        paintArea->groupSelected();
    });
    connect(ui->actionUngroup_selected, &QAction::triggered, this, [this]() {
        paintArea->unGroupSelected();
    });

    connect(ui->actionSave, &QAction::triggered, this, [this]() {
        QString path = QFileDialog::getSaveFileName(this, "Сохранить", "shapes.txt", "Text (*.txt)");
        if (!path.isEmpty()) paintArea->saveToFile(path);
    });
    connect(ui->actionLoad_save, &QAction::triggered, this, [this]() {
        QString path = QFileDialog::getOpenFileName(this, "Загрузить", "shapes.txt", "Text (*.txt)");
        if (!path.isEmpty()) paintArea->loadFromFile(path);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
