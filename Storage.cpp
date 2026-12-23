// #include "Storage.h"

// Storage::~Storage() {
//     for (CShape* shape : shapes) {
//         delete shape;
//     }
// }

// void Storage::add(CShape* shape) {
//     if (shape != nullptr) {
//         shapes.push_back(shape);
//     }
// }

// CShape* Storage::get(int index) {
//     if (index >= 0 && index < static_cast<int>(shapes.size())) {
//         return shapes[index];
//     }
//     return nullptr;
// }

// int Storage::size() const {
//     return static_cast<int>(shapes.size());
// }

// void Storage::removeSelected() {
//     for (int i = 0; i < static_cast<int>(shapes.size());) {
//         if (shapes[i]->isSelected()) {
//             delete shapes[i];
//             shapes.erase(shapes.begin() + i);
//         }
//         else {
//             i++;
//         }
//     }
// }

// void Storage::moveSelected(QPoint delta, const QRect& canvas) {
//     for (CShape* shape : shapes) {
//         if (!shape->isSelected()) continue;

//         QRect currentRect = shape->getBoundingRect();
//         QRect newRect = currentRect.translated(delta);

//         // Если фигура полностью влезает в новые координаты — двигаем целиком
//         if (canvas.contains(newRect)) {
//             shape->move(delta);
//         }
//         else {
//             // Иначе вычисляем, на сколько пикселей можно сдвинуть по каждой оси
//             int dx = delta.x();
//             int dy = delta.y();

//             // Корректировка по X
//             if (newRect.left() < canvas.left()) {
//                 dx = canvas.left() - currentRect.left();
//             }
//             else if (newRect.right() > canvas.right()) {
//                 dx = canvas.right() - currentRect.right();
//             }

//             // Корректировка по Y
//             if (newRect.top() < canvas.top()) {
//                 dy = canvas.top() - currentRect.top();
//             }
//             else if (newRect.bottom() > canvas.bottom()) {
//                 dy = canvas.bottom() - currentRect.bottom();
//             }

//             // Если после корректировки сдвиг не нулевой — двигаем
//             if (dx != 0 || dy != 0) {
//                 shape->move(QPoint(dx, dy));
//             }
//         }
//     }
// }

// void Storage::scaleSelected(int value, const QRect& canvas) {
//     for (CShape* shape : shapes) {
//         if (!shape->isSelected()) continue;

//         // Проверяем, поместится ли ИМЕННО ЭТА фигура после изменения размера
//         QRect newRect = shape->getScaledBoundingRect(value);

//         if (canvas.contains(newRect)) {
//             shape->scale(value);
//         }
//         else {
//             // Если не помещается, пробуем уменьшить шаг, чтобы дотянуть до края
//             int step = value > 0 ? 1 : -1;
//             int currentStep = value;

//             while (currentStep != 0) {
//                 QRect testRect = shape->getScaledBoundingRect(currentStep);
//                 if (canvas.contains(testRect)) {
//                     shape->scale(currentStep);
//                     break;
//                 }
//                 currentStep -= step;
//             }
//         }
//     }
// }

// void Storage::setSelectedColor(const QColor& color) {
//     for (CShape* shape : shapes) {
//         if (shape->isSelected()) {
//             shape->setColor(color);
//         }
//     }
// }

// CShape* Storage::getShapeAt(QPoint point) {
//     for (int i = static_cast<int>(shapes.size()) - 1; i >= 0; --i) {
//         if (shapes[i]->contains(point)) {
//             return shapes[i];
//         }
//     }
//     return nullptr;
// }
