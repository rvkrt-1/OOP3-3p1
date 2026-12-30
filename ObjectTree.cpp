#include "ObjectTree.h"

ObjectTree::ObjectTree(QTreeWidget* treeWidget, Storage* storage, QObject* parent)
    : QObject(parent), tree(treeWidget), storage(storage)
{
    if (tree) {
        tree->setHeaderLabel("Объекты");
        connect(tree, &QTreeWidget::itemSelectionChanged,
                this, &ObjectTree::onItemSelectionChanged);
    }
    if (storage) storage->addObserver(this);
    rebuild();
}

void ObjectTree::onStorageChanged() { rebuild(); }
void ObjectTree::onSelectionChanged() { syncSelectionFromStorage(); }

void ObjectTree::rebuild() {
    if (!tree || !storage) return;
    rebuilding = true;
    tree->clear();
    for (int i = 0; i < storage->size(); ++i) addNode(nullptr, storage->get(i));
    syncSelectionFromStorage();
    rebuilding = false;
}

void ObjectTree::onItemSelectionChanged() {
    if (rebuilding) return;
    syncSelectionToStorage();
    if (storage) storage->notifySelection();
}

void ObjectTree::addNode(QTreeWidgetItem* parent, CShape* shape) {
    if (!shape) return;
    auto* item = new QTreeWidgetItem();
    item->setText(0, shape->getType());
    item->setData(0, Qt::UserRole, QVariant::fromValue<void*>(shape));
    if (parent) parent->addChild(item); else tree->addTopLevelItem(item);
    item->setExpanded(true);
    // if (auto* g = dynamic_cast<CGroup*>(shape)) {
    //     for (int i = 0; i < g->size(); ++i) addNode(item, g->get(i));
    // }
}

void ObjectTree::syncSelectionFromStorage() {
    if (!tree || !storage || rebuilding) return;
    rebuilding = true;
    QTreeWidgetItemIterator it(tree);
    while (*it) {
        CShape* s = reinterpret_cast<CShape*>((*it)->data(0, Qt::UserRole).value<void*>());
        if (s) (*it)->setSelected(s->isSelected());
        ++it;
    }
    rebuilding = false;
}

void ObjectTree::syncSelectionToStorage() {
    if (!tree || !storage) return;
    QTreeWidgetItemIterator it(tree);
    while (*it) {
        CShape* s = reinterpret_cast<CShape*>((*it)->data(0, Qt::UserRole).value<void*>());
        if (s) s->setSelected((*it)->isSelected());
        ++it;
    }
}
