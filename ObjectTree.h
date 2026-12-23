#pragma once
#ifndef OBJECTTREE_H
#define OBJECTTREE_H

#include <QObject>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QTreeWidgetItemIterator>
#include "Storage.h"

class ObjectTree : public QObject, public IStorageObserver {
    Q_OBJECT
private:
    QTreeWidget* tree = nullptr;
    Storage* storage = nullptr;
    bool rebuilding = false;

public:
    explicit ObjectTree(QTreeWidget* treeWidget, Storage* storage, QObject* parent = nullptr);

    void onStorageChanged() override;
    void onSelectionChanged() override;
    void rebuild();

private slots:
    void onItemSelectionChanged();

private:
    void addNode(QTreeWidgetItem* parent, CShape* shape);
    void syncSelectionFromStorage();
    void syncSelectionToStorage();
};

#endif // OBJECTTREE_H
