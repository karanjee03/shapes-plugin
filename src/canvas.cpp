
#include "../include/canvas.h"
#include <iostream>

bool Canvas::addShape(Shape* shape) {
    if (shapes.size() >= MAX_SHAPES || shape == nullptr) {
        return false;
    }

    shapes.push_back(shape);
    return true;
}

void Canvas::drawAll() {
    for (Shape* shape : shapes) {
        shape->draw();
    }
}

void Canvas::clear() {
    for (Shape* shape : shapes) {
        delete shape;
    }

    shapes.clear();
}

std::size_t Canvas::size() const {
    return shapes.size();
}
