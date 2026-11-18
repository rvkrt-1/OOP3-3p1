/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QWidget *drawingContainer;
    QPushButton *btnLine;
    QPushButton *btnSquare;
    QPushButton *btnCircle;
    QPushButton *btnSelect;
    QMenuBar *menubar;
    QMenu *menuBETTERPAINT;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(MainWindow->sizePolicy().hasHeightForWidth());
        MainWindow->setSizePolicy(sizePolicy);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        drawingContainer = new QWidget(centralwidget);
        drawingContainer->setObjectName("drawingContainer");
        drawingContainer->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));

        gridLayout->addWidget(drawingContainer, 0, 0, 1, 4);

        btnLine = new QPushButton(centralwidget);
        btnLine->setObjectName("btnLine");

        gridLayout->addWidget(btnLine, 1, 0, 1, 1);

        btnSquare = new QPushButton(centralwidget);
        btnSquare->setObjectName("btnSquare");

        gridLayout->addWidget(btnSquare, 1, 1, 1, 1);

        btnCircle = new QPushButton(centralwidget);
        btnCircle->setObjectName("btnCircle");

        gridLayout->addWidget(btnCircle, 1, 2, 1, 1);

        btnSelect = new QPushButton(centralwidget);
        btnSelect->setObjectName("btnSelect");

        gridLayout->addWidget(btnSelect, 1, 3, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 17));
        menuBETTERPAINT = new QMenu(menubar);
        menuBETTERPAINT->setObjectName("menuBETTERPAINT");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuBETTERPAINT->menuAction());

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        btnLine->setText(QCoreApplication::translate("MainWindow", "Line", nullptr));
        btnSquare->setText(QCoreApplication::translate("MainWindow", "Square", nullptr));
        btnCircle->setText(QCoreApplication::translate("MainWindow", "Circle", nullptr));
        btnSelect->setText(QCoreApplication::translate("MainWindow", "Select", nullptr));
        menuBETTERPAINT->setTitle(QCoreApplication::translate("MainWindow", "BETTERPAINT", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
